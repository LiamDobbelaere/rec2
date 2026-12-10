# Physics test mode (SDL3 build)

`rec2_hw.exe -PHYSTEST <script> -PHYSOUT <prefix>` runs scripted driving and crash scenarios and logs the car's
physics, so it can be compared with another implementation of Carmageddon 2's car physics (the s&box mount's harness,
`tools/phystest` in sb-mount-the-suffering, is the other half and documents the script format and outputs).

- Only the SDL3 platform build defines `REC2_PHYSTEST`; the matching build compiles none of it.
- The code is `src/carma2/platform/sdl3/phystest.c`. The game calls it from `#ifdef REC2_PHYSTEST` hooks in
  DoProgram (start the script's race without the menus), MainGameLoop (a fixed 20 ms frame clock), PollCarControls
  (the scripted keys), PHILDoPhysics (log each 40 ms tick), CalcForce (its rear tyre sums) and CrushAndDamageCar.
- Run it from the game folder, as the game itself. A crash writes `<prefix>.crash.txt` with the faulting address and
  return addresses on the stack, to look up in `rec2_hw.map`.
