# PPSSPP Tekken 6 Edition

Dedicated Android build project for **Tekken 6 PSP USA (ULUS10466)**.

## Target device
- Redmi Note 15 4G (ARM64), Android 16, 8 GB RAM.
- Landscape gameplay.
- Initial graphics profile will prioritize stable frame pacing while retaining good image quality.

## Project rules
- Based on upstream PPSSPP; keep emulator core changes to a minimum.
- Keep the user's legally dumped game image outside the APK and outside this repository.
- First launch opens Android's Storage Access Framework picker for the user's own ISO/CSO.
- The selected document URI is stored locally and its persistable read permission is requested.
- Later launches reuse the stored URI when it is still readable; otherwise the picker is shown again.
- The selected URI is passed to the existing PPSSPP activity and ContentUri grant handling.
- Preserve PPSSPP save data, save states, input customization, and settings wherever possible.
- Do not claim performance targets until tested on the target device.

## Game identity
- Title: Tekken 6
- Platform: PlayStation Portable
- Region: USA
- Game ID: ULUS10466

## Current implementation status
- Dedicated branch: `tekken6-edition`
- Android app branding and separate application ID configured.
- Landscape orientation configured.
- Dedicated launcher activity added for first-run ISO/CSO selection and remembered launch.
- Standard Android build flavor restricted to ARM64.
- Existing upstream manual APK workflow inspected; `NormalOptimized` is the intended build variant.
- APK compilation and device testing have **not** started. User review/change window is required before compilation.


## Native touch-control visual theme

- Applied a dark graphite base tint (0x24242B) to native touch controls in `UI/GamepadEmu.cpp` and the touch-layout editor in `UI/TouchControlLayoutScreen.cpp`.
- Applied a Tekken red pressed-state tint (0xD7193F) in the native touch-button renderer.
- Kept the existing PSP button image IDs, draw geometry, touch bounds, hit testing, pointer handling, and control mapping unchanged.
- `Core/ControlMapper.cpp` was not modified.
- Not yet compiled or runtime-tested; visual contrast and touch behavior still require device testing.
