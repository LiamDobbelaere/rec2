/*
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * Copyright 2022-2026 rec2 developers
 */

#include "01-network.h"
#include "52-errors.h"
#include "globvrpb.h"
#include "platform.h"
#include "sdl3_platform.h"

#include <SDL3/SDL.h>
#include <SDL3_net/SDL_net.h>

#ifdef SDL_PLATFORM_WINDOWS
#include <windows.h>
#else
#include <unistd.h>
#endif

#define DISCOVERY_REQUEST "XXXXCAR2MSG1"
#define DISCOVERY_REPLY "XXXXCAR2MSG2"
#define DISCOVERY_PORT 12286
#define JOINABLE_GAMES_CAPACITY 16
#define MAX_DATAGRAM_SIZE 512
#define ADDRESS_CACHE_CAPACITY 32
#define DIRECT_HOSTS_CAPACITY 4

/*
 * A network address in the game's records (tPD_net_player_info::addr) is stored like a sockaddr_in:
 * family (2, little endian), port (big endian), IPv4 address.
 */
#define ENDPOINT_SIZE 8
#define ENDPOINT_FAMILY_IPV4 2
SDL_COMPILE_TIME_ASSERT(endpoint_fits_address, ENDPOINT_SIZE <= PD_NET_ADDRESS_SIZE);

typedef struct tNet_address_cache_entry {
    Uint8 ipv4[4];
    NET_Address* address;
} tNet_address_cache_entry;

/* A game given with -JOIN host:port. The join list asks it for its details from the game socket, as it does
 * for games found on the LAN, which also opens the client's NAT for the host's replies. */
typedef struct tDirect_host {
    char name[256];
    Uint16 port;
    NET_Address* address; /* while resolving and after */
    bool resolved;
    bool failed;          /* don't retry until the next join list */
    Uint8 endpoint[ENDPOINT_SIZE];
} tDirect_host;

static NET_DatagramSocket* gSocket;
static NET_DatagramSocket* gDiscovery_socket;
static NET_DatagramSocket** gBroadcast_sockets;
static int gNumber_of_broadcast_sockets;
static NET_Address* gAny_address;
static tNet_address_cache_entry gAddress_cache[ADDRESS_CACHE_CAPACITY];
static int gNext_cached_address;
/* SDL3_net does not tell the port it bound to, and a host with several interfaces doesn't know which one a
 * client reaches, so the host's own record is a 0.0.0.0:0 placeholder. Joiners send to it through gJoined_host,
 * the endpoint they discovered the game at (PDNetSendMessageToAddress). */
static tPD_net_player_info gLocal_address = { { ENDPOINT_FAMILY_IPV4 } };
static tPD_net_player_info gJoined_host;
static bool gJoined_host_valid;
static tPD_net_player_info gLast_received_address;
static tU32 gLocal_player_id;
static tU32 gNext_broadcast_time;
static int gNumber_of_hosts;
static tPD_net_game_info* gJoinable_games;
static Uint16 gGame_port;
static tDirect_host gDirect_hosts[DIRECT_HOSTS_CAPACITY];
static int gNumber_of_direct_hosts;

void SDL3NetSetGamePort(int pPort) {

    gGame_port = (Uint16)pPort;
}

int SDL3NetAddDirectHost(const char* pHost_and_port) {
    const char* colon;
    char* end;
    long port;
    size_t length;
    tDirect_host* host;

    colon = SDL_strrchr(pHost_and_port, ':');
    if (colon == NULL || colon == pHost_and_port || gNumber_of_direct_hosts >= DIRECT_HOSTS_CAPACITY) {
        return 0;
    }
    port = SDL_strtol(colon + 1, &end, 10);
    length = colon - pHost_and_port;
    if (*end != '\0' || port <= 0 || port > 65535 || length >= sizeof(gDirect_hosts[0].name)) {
        return 0;
    }
    host = &gDirect_hosts[gNumber_of_direct_hosts];
    SDL_zerop(host);
    SDL_memcpy(host->name, pHost_and_port, length);
    host->name[length] = '\0';
    host->port = (Uint16)port;
    gNumber_of_direct_hosts++;
    return 1;
}

static NET_Address* ResolveAddress(const char* pName) {
    NET_Address* address;

    address = NET_ResolveHostname(pName);
    if (address != NULL && NET_WaitUntilResolved(address, -1) != NET_SUCCESS) {
        NET_UnrefAddress(address);
        return NULL;
    }
    return address;
}

static NET_DatagramSocket* OpenSocket(NET_Address* pAddress, Uint16 pPort, bool pBroadcast) {
    SDL_PropertiesID props;
    NET_DatagramSocket* socket;

    socket = NULL;
    props = SDL_CreateProperties();
    if (props != 0) {
        if (SDL_SetBooleanProperty(props, NET_PROP_DATAGRAM_SOCKET_ALLOW_BROADCAST_BOOLEAN, pBroadcast)) {
            socket = NET_CreateDatagramSocket(pAddress, pPort, props);
        }
        SDL_DestroyProperties(props);
    }
    if (socket == NULL) {
        dr_dprintf("UDP socket setup failed on port %u: %s", (unsigned int)pPort, SDL_GetError());
    }
    return socket;
}

static NET_Datagram* ReceiveDatagram(NET_DatagramSocket* pSocket) {
    NET_Datagram* datagram;

    datagram = NULL;
    if (!NET_ReceiveDatagram(pSocket, &datagram)) {
        dr_dprintf("UDP receive failed: %s", SDL_GetError());
    }
    return datagram;
}

static int SendDatagram(NET_DatagramSocket* pSocket, NET_Address* pAddress, Uint16 pPort, const void* pBuffer, int pSize) {

    if (!NET_SendDatagram(pSocket, pAddress, pPort, pBuffer, pSize)) {
        dr_dprintf("UDP send failed: %s", SDL_GetError());
        return 1;
    }
    return 0;
}

static tNet_address_cache_entry* FindCachedAddress(const Uint8* pIPv4) {
    int i;

    for (i = 0; i < ADDRESS_CACHE_CAPACITY; i++) {
        if (gAddress_cache[i].address != NULL && SDL_memcmp(gAddress_cache[i].ipv4, pIPv4, sizeof(gAddress_cache[i].ipv4)) == 0) {
            return &gAddress_cache[i];
        }
    }
    return NULL;
}

static void CacheAddress(const Uint8* pIPv4, NET_Address* pAddress) {
    tNet_address_cache_entry* entry;

    entry = &gAddress_cache[gNext_cached_address];
    NET_UnrefAddress(entry->address);
    entry->address = NET_RefAddress(pAddress);
    SDL_memcpy(entry->ipv4, pIPv4, sizeof(entry->ipv4));
    gNext_cached_address = (gNext_cached_address + 1) % ADDRESS_CACHE_CAPACITY;
}

static bool GetIPv4Address(NET_Address* pAddress, Uint8* pIPv4) {
    const char* name;
    unsigned int octets[4];
    char extra;
    int i;

    name = NET_GetAddressString(pAddress);
    if (name == NULL || SDL_sscanf(name, "%u.%u.%u.%u%c", &octets[0], &octets[1], &octets[2], &octets[3], &extra) != 4) {
        return false;
    }
    for (i = 0; i < 4; i++) {
        if (octets[i] > 255) {
            return false;
        }
        pIPv4[i] = octets[i];
    }
    return true;
}

static bool StoreEndpoint(void* pStorage, const NET_Datagram* pDatagram) {
    Uint8* endpoint = pStorage;
    Uint8 ipv4[4];

    if (!GetIPv4Address(pDatagram->addr, ipv4)) {
        return false;
    }
    endpoint[0] = ENDPOINT_FAMILY_IPV4;
    endpoint[1] = 0;
    endpoint[2] = pDatagram->port >> 8;
    endpoint[3] = pDatagram->port & 0xff;
    SDL_memcpy(&endpoint[4], ipv4, sizeof(ipv4));
    if (FindCachedAddress(ipv4) == NULL) {
        CacheAddress(ipv4, pDatagram->addr);
    }
    return true;
}

static NET_Address* LookupAddress(const Uint8* pIPv4) {
    tNet_address_cache_entry* entry;
    char name[16];
    NET_Address* address;

    entry = FindCachedAddress(pIPv4);
    if (entry != NULL) {
        return entry->address;
    }
    /* Addresses can arrive in game and player records from the network. */
    SDL_snprintf(name, sizeof(name), "%u.%u.%u.%u", pIPv4[0], pIPv4[1], pIPv4[2], pIPv4[3]);
    address = ResolveAddress(name);
    if (address != NULL) {
        CacheAddress(pIPv4, address);
        NET_UnrefAddress(address);
    }
    return address;
}

static void OpenBroadcastSockets(void) {
    NET_Address** addresses;
    NET_DatagramSocket* socket;
    Uint8 ipv4[4];
    int count;
    int i;

    addresses = NET_GetLocalAddresses(&count);
    if (addresses == NULL) {
        return;
    }
    /* One socket per IPv4 interface: a wildcard broadcast socket would also set up IPv6 multicast. */
    gBroadcast_sockets = SDL_calloc(count, sizeof(NET_DatagramSocket*));
    if (gBroadcast_sockets != NULL) {
        for (i = 0; i < count; i++) {
            if (GetIPv4Address(addresses[i], ipv4) && ipv4[0] != 127) {
                socket = OpenSocket(addresses[i], 0, true);
                if (socket != NULL) {
                    gBroadcast_sockets[gNumber_of_broadcast_sockets] = socket;
                    gNumber_of_broadcast_sockets++;
                }
            }
        }
    }
    NET_FreeLocalAddresses(addresses);
}

static void StartResolvingDirectHosts(void) {
    tDirect_host* host;
    int i;

    for (i = 0; i < gNumber_of_direct_hosts; i++) {
        host = &gDirect_hosts[i];
        host->failed = false;
        if (host->address == NULL) {
            host->address = NET_ResolveHostname(host->name);
            if (host->address == NULL) {
                dr_dprintf("Can't resolve %s: %s", host->name, SDL_GetError());
                host->failed = true;
            }
        }
    }
}

static void PollDirectHosts(void) {
    tDirect_host* host;
    NET_Status status;
    Uint8 ipv4[4];
    int i;

    for (i = 0; i < gNumber_of_direct_hosts; i++) {
        host = &gDirect_hosts[i];
        if (host->resolved || host->failed || host->address == NULL) {
            continue;
        }
        status = NET_GetAddressStatus(host->address);
        if (status == NET_WAITING) {
            continue;
        }
        if (status == NET_SUCCESS && GetIPv4Address(host->address, ipv4)) {
            host->endpoint[0] = ENDPOINT_FAMILY_IPV4;
            host->endpoint[1] = 0;
            host->endpoint[2] = host->port >> 8;
            host->endpoint[3] = host->port & 0xff;
            SDL_memcpy(&host->endpoint[4], ipv4, sizeof(ipv4));
            if (FindCachedAddress(ipv4) == NULL) {
                CacheAddress(ipv4, host->address);
            }
            host->resolved = true;
            dr_dprintf("Direct game %s is at %u.%u.%u.%u:%u", host->name, ipv4[0], ipv4[1], ipv4[2], ipv4[3], (unsigned int)host->port);
        } else {
            dr_dprintf("Can't resolve %s to an IPv4 address: %s", host->name,
                status == NET_SUCCESS ? NET_GetAddressString(host->address) : SDL_GetError());
            NET_UnrefAddress(host->address);
            host->address = NULL;
            host->failed = true;
        }
    }
}

/* The pIndex'th resolved direct game that isn't also in the LAN list */
static const Uint8* GetDirectHostEndpoint(int pIndex) {
    tDirect_host* host;
    int i;
    int j;

    for (i = 0; i < gNumber_of_direct_hosts; i++) {
        host = &gDirect_hosts[i];
        if (!host->resolved) {
            continue;
        }
        for (j = 0; j < gNumber_of_hosts; j++) {
            if (SDL_memcmp(gJoinable_games[j].addr, host->endpoint, ENDPOINT_SIZE) == 0) {
                break;
            }
        }
        if (j < gNumber_of_hosts) {
            continue;
        }
        if (pIndex == 0) {
            return host->endpoint;
        }
        pIndex--;
    }
    return NULL;
}

static void ForgetDirectHosts(void) {
    int i;

    for (i = 0; i < gNumber_of_direct_hosts; i++) {
        NET_UnrefAddress(gDirect_hosts[i].address);
        gDirect_hosts[i].address = NULL;
        gDirect_hosts[i].resolved = false;
        gDirect_hosts[i].failed = false;
    }
}

void C2_HOOK_FASTCALL PDNetObtainSystemUserName(char* pName, int pMax_length) {
#ifdef SDL_PLATFORM_WINDOWS
    DWORD size;

    size = pMax_length;
    if (!GetComputerNameExA(ComputerNameDnsHostname, pName, &size)) {
        SDL_strlcpy(pName, "<unknown>", pMax_length);
    }
#else
    if (gethostname(pName, pMax_length) != 0) {
        SDL_strlcpy(pName, "<unknown>", pMax_length);
    }
    pName[pMax_length - 1] = '\0';
#endif
}

int C2_HOOK_FASTCALL PDNetInitialise(void) {

    dr_dprintf("PDNetInitialise()");
    if (gSocket != NULL) {
        return 0;
    }
    if (!NET_Init()) {
        dr_dprintf("PDNetInitialise(): NET_Init() failed: %s", SDL_GetError());
        return -1;
    }
    gAny_address = ResolveAddress("0.0.0.0");
    if (gAny_address != NULL) {
        gSocket = OpenSocket(gAny_address, gGame_port, false);
    }
    if (gSocket == NULL) {
        if (gGame_port != 0) {
            dr_dprintf("PDNetInitialise(): can't use UDP port %u for the game (is another program using it?)", (unsigned int)gGame_port);
        }
        NET_UnrefAddress(gAny_address);
        gAny_address = NULL;
        NET_Quit();
        return -1;
    }
    gLocal_player_id = SDL_rand_bits();
    return 0;
}

int C2_HOOK_FASTCALL PDNetShutdown(void) {
    int i;

    dr_dprintf("PDNetShutdown()");
    if (gSocket != NULL) {
        PDNetEndJoinList();
        PDNetHostFinishGame(NULL);
        NET_DestroyDatagramSocket(gSocket);
        gSocket = NULL;
        NET_UnrefAddress(gAny_address);
        gAny_address = NULL;
        for (i = 0; i < ADDRESS_CACHE_CAPACITY; i++) {
            NET_UnrefAddress(gAddress_cache[i].address);
            gAddress_cache[i].address = NULL;
        }
        gNext_cached_address = 0;
        ForgetDirectHosts();
        NET_Quit();
    }
    return 0;
}

int C2_HOOK_FASTCALL PDNetHostGame(tNet_game_details* pDetails, char* pHost_name, void** pHost_address) {

    dr_dprintf("PDNetHostGame()");
    if (gSocket == NULL || gDiscovery_socket != NULL) {
        return 0;
    }
    gDiscovery_socket = OpenSocket(gAny_address, DISCOVERY_PORT, false);
    if (gDiscovery_socket == NULL) {
        return 0;
    }
    pDetails->pd_net_info = gLocal_address;
    *pHost_address = gLocal_address.addr;
    return 1;
}

int C2_HOOK_FASTCALL PDNetJoinGame(tNet_game_details* pGame_details, const char* pName) {

    dr_dprintf("PDNetJoinGame()");
    /* The game record holds the endpoint the host's discovery reply came from, which reaches its game socket. */
    gJoined_host = pGame_details->pd_net_info;
    gJoined_host_valid = gJoined_host.addr[0] == ENDPOINT_FAMILY_IPV4 && (gJoined_host.addr[2] != 0 || gJoined_host.addr[3] != 0);
    return 0;
}

void C2_HOOK_FASTCALL PDNetHostFinishGame(tNet_game_details* pDetails) {

    dr_dprintf("PDNetHostFinishGame()");
    NET_DestroyDatagramSocket(gDiscovery_socket);
    gDiscovery_socket = NULL;
}

int PDNetInitClient(void) {
    dr_dprintf("PDNetInitClient()");
    return 0;
}

void C2_HOOK_FASTCALL PDNetLeaveGame(tNet_game_details* pDetails) {

    dr_dprintf("PDNetLeaveGame()");
    gJoined_host_valid = false;
}

tU32 C2_HOOK_FASTCALL PDNetExtractGameID(const tNet_game_details* pDetails) {
    const Uint8* endpoint;
    tU32 ipv4;
    tU32 port;

    endpoint = (const Uint8*)pDetails->pd_net_info.addr;
    ipv4 = (tU32)endpoint[4] << 24 | (tU32)endpoint[5] << 16 | (tU32)endpoint[6] << 8 | endpoint[7];
    port = (tU32)endpoint[2] << 8 | endpoint[3];
    if (ipv4 == 0 && port == 0) {
        return gLocal_player_id;
    } else {
        return ipv4 ^ (port * 16777619u);
    }
}

tU32 C2_HOOK_FASTCALL PDNetExtractPlayerID(void) {

    return gLocal_player_id;
}

void C2_HOOK_FASTCALL PDNetSetPlayerSystemInfo(tNet_game_player_info* pPlayer, void* pSender_address) {

    const Uint8* endpoint = pSender_address;

    /* Replies to this player go to the address and port its packets came from, through its NAT */
    dr_dprintf("PDNetSetPlayerSystemInfo(): player at %u.%u.%u.%u:%u", endpoint[4], endpoint[5], endpoint[6], endpoint[7],
        (unsigned int)(endpoint[2] << 8 | endpoint[3]));
    SDL_memcpy(pPlayer->pd_net_info.addr, pSender_address, PD_NET_ADDRESS_SIZE);
}

void C2_HOOK_FASTCALL PDNetDisposePlayer(tNet_game_player_info* pPlayer) {

    dr_dprintf("PDNetDisposePlayer()");
}

static void RecordHost(const NET_Datagram* pDatagram, tU32 pNow) {
    tPD_net_game_info game;
    int i;

    SDL_zero(game);
    if (pDatagram->buflen != sizeof(DISCOVERY_REPLY)
        || SDL_memcmp(pDatagram->buf, DISCOVERY_REPLY, sizeof(DISCOVERY_REPLY)) != 0
        || !StoreEndpoint(game.addr, pDatagram)) {
        return;
    }
    for (i = 0; i < gNumber_of_hosts; i++) {
        if (SDL_memcmp(gJoinable_games[i].addr, game.addr, ENDPOINT_SIZE) == 0) {
            gJoinable_games[i].last_response = pNow;
            return;
        }
    }
    if (gNumber_of_hosts < JOINABLE_GAMES_CAPACITY) {
        game.last_response = pNow;
        gJoinable_games[gNumber_of_hosts] = game;
        gNumber_of_hosts++;
    }
}

static void RespondToDiscovery(void) {
    NET_Datagram* datagram;

    /* Reply from the game socket, so the joiner sees the address to join */
    while ((datagram = ReceiveDatagram(gDiscovery_socket)) != NULL) {
        if (datagram->buflen == sizeof(DISCOVERY_REQUEST)
            && SDL_memcmp(datagram->buf, DISCOVERY_REQUEST, sizeof(DISCOVERY_REQUEST)) == 0) {
            SendDatagram(gSocket, datagram->addr, datagram->port, DISCOVERY_REPLY, sizeof(DISCOVERY_REPLY));
        }
        NET_DestroyDatagram(datagram);
    }
}

int C2_HOOK_FASTCALL PDNetGetNextJoinGame(tNet_game_details* pGame, int pIndex) {
    NET_Datagram* datagram;
    const Uint8* endpoint;
    tU32 now;
    int i;

    if (gSocket == NULL || gJoinable_games == NULL) {
        return 0;
    }
    now = PDGetTotalTime();
    if (pIndex == 0) {
        i = 0;
        while (i < gNumber_of_hosts) {
            if (now - gJoinable_games[i].last_response > 10000) {
                gNumber_of_hosts--;
                SDL_memmove(&gJoinable_games[i], &gJoinable_games[i + 1], (gNumber_of_hosts - i) * sizeof(tPD_net_game_info));
            } else {
                i++;
            }
        }
        if ((tS32)(now - gNext_broadcast_time) >= 0) {
            for (i = 0; i < gNumber_of_broadcast_sockets; i++) {
                SendDatagram(gBroadcast_sockets[i], NULL, DISCOVERY_PORT, DISCOVERY_REQUEST, sizeof(DISCOVERY_REQUEST));
            }
            gNext_broadcast_time = now + 3000;
        }
    }
    for (i = 0; i < gNumber_of_broadcast_sockets; i++) {
        while ((datagram = ReceiveDatagram(gBroadcast_sockets[i])) != NULL) {
            RecordHost(datagram, now);
            NET_DestroyDatagram(datagram);
        }
    }
    PollDirectHosts();
    if (pIndex < 0) {
        return 0;
    }
    if (pIndex < gNumber_of_hosts) {
        SDL_memcpy(pGame->pd_net_info.addr, gJoinable_games[pIndex].addr, sizeof(pGame->pd_net_info.addr));
        return 1;
    }
    /* Games given with -JOIN come after the LAN ones */
    endpoint = GetDirectHostEndpoint(pIndex - gNumber_of_hosts);
    if (endpoint == NULL) {
        return 0;
    }
    SDL_zero(pGame->pd_net_info.addr);
    SDL_memcpy(pGame->pd_net_info.addr, endpoint, ENDPOINT_SIZE);
    return 1;
}

int C2_HOOK_FASTCALL PDNetGetHeaderSize(void) {

    return 0;
}

tNet_message* C2_HOOK_FASTCALL PDNetGetNextMessage(tNet_game_details* pDetails, void** pSender_address) {
    NET_Datagram* datagram;
    tNet_message_header header;
    tNet_message* message;

    if (gSocket == NULL) {
        return NULL;
    }
    if (gDiscovery_socket != NULL) {
        RespondToDiscovery();
    }
    datagram = ReceiveDatagram(gSocket);
    if (datagram == NULL) {
        return NULL;
    }
    message = NULL;
    if (datagram->buflen >= (int)sizeof(header) && datagram->buflen <= MAX_DATAGRAM_SIZE) {
        SDL_memcpy(&header, datagram->buf, sizeof(header));
        if (header.field_0x16 == datagram->buflen && StoreEndpoint(gLast_received_address.addr, datagram)) {
            message = NetAllocateMessage(datagram->buflen);
            if (message != NULL) {
                SDL_memcpy(message, datagram->buf, datagram->buflen);
                *pSender_address = gLast_received_address.addr;
            }
        }
    }
    NET_DestroyDatagram(datagram);
    return message;
}

int C2_HOOK_FASTCALL PDNetSendMessageToAddress(tNet_game_details* pDetails, tNet_message* pMessage, void* pAddress) {
    const Uint8* endpoint;
    NET_Address* address;
    Uint16 port;
    int result;

    endpoint = pAddress;
    port = endpoint[2] << 8 | endpoint[3];
    /* The host's record carries the 0.0.0.0:0 placeholder (see gLocal_address) */
    if (port == 0 && gJoined_host_valid && endpoint[4] == 0 && endpoint[5] == 0 && endpoint[6] == 0 && endpoint[7] == 0) {
        endpoint = (const Uint8*)gJoined_host.addr;
        port = endpoint[2] << 8 | endpoint[3];
    }
    result = 1;
    if (gSocket != NULL && port != 0 && endpoint[0] == ENDPOINT_FAMILY_IPV4 && endpoint[1] == 0) {
        address = LookupAddress(&endpoint[4]);
        if (address != NULL) {
            result = SendDatagram(gSocket, address, port, pMessage, pMessage->header.field_0x16);
        }
    }
    NetDisposeMessage(pDetails, pMessage);
    return result;
}

void C2_HOOK_FASTCALL PDNetStartProducingJoinList(void) {

    dr_dprintf("PDNetStartProducingJoinList()");
    PDNetEndJoinList();
    if (gSocket != NULL) {
        OpenBroadcastSockets();
        StartResolvingDirectHosts();
    }
    gNumber_of_hosts = 0;
    gNext_broadcast_time = PDGetTotalTime();
    gJoinable_games = BrMemAllocate(sizeof(tPD_net_game_info) * JOINABLE_GAMES_CAPACITY, BR_MEMORY_APPLICATION);
    if (gJoinable_games == NULL) {
        PDFatalError("Can't allocate memory for joinable games");
    }
}

void C2_HOOK_FASTCALL PDNetEndJoinList(void) {
    int i;

    dr_dprintf("PDNetEndJoinList()");
    for (i = 0; i < gNumber_of_broadcast_sockets; i++) {
        NET_DestroyDatagramSocket(gBroadcast_sockets[i]);
    }
    SDL_free(gBroadcast_sockets);
    gBroadcast_sockets = NULL;
    gNumber_of_broadcast_sockets = 0;
    if (gJoinable_games != NULL) {
        BrMemFree(gJoinable_games);
        gJoinable_games = NULL;
    }
}
