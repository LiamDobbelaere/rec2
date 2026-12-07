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
- **Topology: a full mesh.** `PDNetSendMessageToAllPlayers` sends each message from every player to every other
  player directly. The host decides joining, race start, scores, and split and detach ownership, but nothing
  relays traffic.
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
2. **Direct connect.** Join by host name or IP and port, next to LAN discovery
   (`PDNetStartProducingJoinList` / `PDNetGetNextJoinGame` in `sdl3_net.c`).
3. **Reachability.** With a mesh, every pair of players must reach each other over UDP. The practical answer is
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
  `find_package(... CONFIG)`. They weren't installed on the machine this branch was prepared on, so getting
  this build to compile is the first job. It hasn't been built here yet.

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
