# Online multiplayer: starting notes

This branch (`online-multiplayer`) starts from `apexworm-all` (25070460c). That's rec2 master with all of
ApexWorm's open PRs merged, every game function implemented, and the regressions against master worked down.
The goal here is to make Carmageddon 2's network game playable over the internet in rec2's portable SDL3 build.

## How the game's network play works today

- **Original transport** (`src/carma2/platform/win32/win32net.c`, compiled into the matching build): Winsock
  IPX datagrams on a LAN. Games are found by broadcasting to IPX socket 0xfe2f. IPX doesn't cross the internet.
- **SDL3 transport** (`src/carma2/platform/sdl3/sdl3_net.c`, non-matching build only): UDP over IPv4 via
  SDL3_net. Games are found by broadcast on port 12286 ("XXXXCAR2MSG1"/"XXXXCAR2MSG2"). Datagrams are at most
  512 bytes. Host names can already be resolved (`ResolveAddress`). This is the code to extend.
- **Topology: a star through the host for car data, plus some direct client-to-client messages.** It isn't
  lockstep: each player simulates their own car and nobody waits for anyone's input.
  - Car data (`SendCarData`, 04-netgame.c): a client sends its own car only to the host (`ClientSendCarData`,
    `NetGetToHostContents`). The host sends every car's state to each client (`NetGetToPlayerContents`): full
    mechanics for cars within 40 units, a compressed position for the rest.
  - The host decides joining, race start, scores, car-to-car collisions (`cc_coll_time`), mines, and split and
    detach ownership.
  - Broadcasts (`NetStartBroadcastContents`, `NetSendMessageToAllPlayers`, `NetGuaranteedSendMessageToAllPlayers`)
    go from the sender to every other player directly. Most are sent by the host, but clients also broadcast
    headups and chat, powerup pickups, repulse, car crush data and oil spills.
  - So **with two players all traffic is host↔client**, and only the host must be reachable. From three players
    on, clients also need to reach each other, which is where a relay (or hole punching) is needed.
- **Game protocol** (`src/carma2/newcommon/01-network.c`, `04-netgame.c`), already tolerant of internet timing:
  - car data is sent every 80 ms (`TimeToSendData`);
  - other cars are extrapolated and smoothed between updates (`GetNetPos`);
  - "guaranteed" messages are resent after 100 ms with ×1.2 backoff and dropped after 10 s;
  - a player who's silent for 60 s is dropped.
- **Decompilation state (HW).** Every network function is implemented: 01-network.c is 97.8% average match,
  04-netgame.c 96.4%, win32net.c 97.3%. The lowest, to read first if network play misbehaves:
  - 01-network.c: `ReceivedMessage` 30%, `NetJoinGame` 79%;
  - 04-netgame.c: `ReceivedMechanics` 71%, `SendCarData` 76%, `DoNetScores2` 70%.

## Plan

1. **Build and run the SDL3 build on a LAN first.** Two machines, or two instances with different ports, to
   prove the decompiled network code works end to end before changing it.
2. **Direct connect. Done:** `-PORT n` fixes the host's game port and `-JOIN host:port` adds a game to the join
   list (see "Playing over the internet").
3. **Reachability.** For two players, a host with one forwarded UDP port is enough. From three players, clients send
   some messages to each other directly, so every pair must reach each other over UDP. The practical answer is
   a relay: a small UDP server that forwards datagrams by game and player ID, with `PDNetSendMessageTo*` sending
   through it when playing online. That works behind any NAT. UDP hole punching through the same server can
   come later.
4. **Latency.** Test with added latency and loss (clumsy on Windows, `tc netem` on Linux) and tune:
   - the first resend (raise it above round-trip time);
   - other cars' smoothing (`GetNetPos`) and the 80 ms send rate;
   - how host-decided events (damage, splits, detached bits) look when they arrive late.
5. **Validation.** Incoming packets are trusted today. Before the open internet, bounds-check chunk types,
   sizes and indices in `ReceivedMessage` and its handlers, and check versions and game IDs.

## Building

- **Matching build** (MSVC 5.0, used to check you haven't broken matching): see the main README and
  `reccmp-project.yml`. On the machine this branch was prepared on:
  - MSVC 5.0 SP3 is at `D:\Git\msvc500`;
  - CMake and Ninja come from the VS 18 Build Tools;
  - `cmake -S . -B build -GNinja -DREC2_MATCHING=TRUE -DCMAKE_BUILD_TYPE=RelWithDebInfo -DCMAKE_C_COMPILER=cl -DREC2_VENDORED=ON`;
  - `python -m reccmp.tools.asmcmp --target CARMA2_HW` scores it.
- **SDL3 build** (where online play goes): `-DREC2_PLATFORM=SDL3` with a modern 32-bit compiler (x86 only: the
  game's structures assume 4-byte pointers). On Windows that's the VS Build Tools' x86 MSVC or MinGW i686
  (`cmake/toolchains/mingw32.cmake`); on Linux see the README.
- **Dependencies:** it needs 32-bit SDL3, SDL3_net (3.2+) and SDL3_mixer (3.2+), found through CMake
  `find_package(... CONFIG)`. On Windows the official `*-devel-*-VC.zip` packages from the libsdl-org GitHub
  releases work (x86 libraries and CMake config files included); pass their folders in `CMAKE_PREFIX_PATH` and
  copy the x86 DLLs next to the exe. The SDL3_net 3.2.0 VC zip misnames `cmake/SDL3_netConvigVersion.cmake`:
  add a copy named `SDL3_netConfigVersion.cmake`, or CMake rejects the package version.
- **Built and tested (2026-12-07)** with x86 MSVC 19.51 (VS 18 Build Tools), Debug, SDL3 3.4.22, SDL3_net
  3.2.0, SDL3_mixer 3.2.6:
  ```
  cmake -S . -B build/sdl3-x86 -GNinja -DREC2_PLATFORM=SDL3 -DCMAKE_BUILD_TYPE=Debug -DCMAKE_C_COMPILER=cl -DCMAKE_CXX_COMPILER=cl -DREC2_VENDORED=ON "-DCMAKE_PREFIX_PATH=<SDL3>;<SDL3_net>;<SDL3_mixer>"
  ```
  (from an x86 developer prompt, `vcvars32.bat`). CI doesn't build the SDL3 platform.
- **Running:** from the game folder, e.g. `rec2_hw.exe -WINDOW -NOCUTSCENE`. With the Steam version, the
  folder needs `DATA.TWT` next to `DATA` (the game mounts a folder X as `X.TWT`; `GENERAL.TXT` is in it).
  Default keys: accelerate keypad 8, brake keypad 2, steer keypad 4 and 6.

## Playing over the internet (two players)

- **Host:** forward one UDP port on the router to the hosting PC (e.g. 25565, UDP or TCP+UDP; a TCP-only
  forward doesn't work), allow the game through the firewall, and start with `-PORT 25565`. Host the game as on
  a LAN.
- **Joiner:** start with `-JOIN <host's public IP or name>:25565`. The game appears in the join list next to
  any LAN games, under the host's driver name, once the host answers. The joiner forwards nothing: its first
  packet to the host opens its own NAT, and the host replies to the address and port that packet came from
  (logged on the host as `PDNetSetPlayerSystemInfo(): player at a.b.c.d:port`).
- How it works: `-JOIN` entries come after the LAN entries in `PDNetGetNextJoinGame`. The join list asks each
  entry for its details from the game socket (`DoNextJoinPoll`), so a direct entry needs no discovery reply.
  Names resolve asynchronously (IPv4 only), again each time the join list opens after a network shutdown.
- Testing on one PC: host with `-PORT 25565`, join with `-JOIN 127.0.0.1:25565`. Joining your own public IP
  from inside your LAN only works if the router supports NAT loopback.
- With three or more players this isn't enough, because clients also message each other directly (see the
  topology above).

## Status

- **LAN works between two instances on one PC.** Discovery, join, the lobby, race start, host-to-client car
  updates, race end and scores all worked. Client-to-host car movement wasn't checked visually.
- **Direct join works on one PC** (`-PORT 25565`, `-JOIN 127.0.0.1:25565`): the joiner listed the game, joined
  through the direct entry (the host logged the player at 127.0.0.1) and the race started.
- Fixed on the way (SDL3 build only):
  - `PDNetDisposePlayer`, `StopExclusiveFFBEffect` and `PDFindJoystickEffect` were missing from the SDL3
    platform (link errors);
  - `InitSplash` (32-spark.c) called `PathCat` on an uninitialised buffer, which overran the stack while loading
    every race; removed under `REC2_FIX_BUGS`.
- Known issues:
  - a PC with several IPv4 interfaces lists the same game once per interface in the join list;
  - broadcast sockets fail to bind on unusable adapters ("requested address is not valid"); harmless;
  - an unfocused window shows "Task switched – running in background", but a network game keeps running and
    receiving (only the focused instance gets keyboard input, so test one side at a time).

## Ground rules, so matching work can continue in parallel

- Keep transport changes in `src/carma2/platform/sdl3/` and new files (e.g. a relay under `tools/`). The
  matching build doesn't compile those.
- If game-side network code needs changes (validation, bug fixes), guard behaviour changes with
  `#ifndef REC2_MATCHING` (or `REC2_FIX_BUGS` for genuine game bugs) so the matching build is unchanged.
- MSVC 5's register allocation in a file shifts with what its headers declare. Adding a declaration to a header
  the matching build includes can lower match scores in unrelated functions, so prefer declarations local to
  the SDL3 files. Run reccmp before and after if you touch shared headers.
- `01-network.c` and `04-netgame.c` belong to this work while it's active; matching work elsewhere should leave
  them alone.
