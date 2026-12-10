# PPSSPP Tekken 6 Edition

Dedicated Android build project for **Tekken 6 PSP USA (ULUS10466)**.

## Target device
- Redmi Note 15 4G (ARM64), Android 16, 8 GB RAM.
- Landscape gameplay.
- Initial graphics profile will prioritize stable frame pacing while retaining good image quality.

## Project rules
- Based on upstream PPSSPP; keep emulator core changes to a minimum.
- Keep the user's legally dumped game image outside the APK and outside this repository.
- First launch should guide the user to select their own Tekken 6 ISO/CSO through Android's Storage Access Framework.
- Persist the selected document URI permission and launch that game on later starts.
- Preserve PPSSPP save data, save states, input customization, and settings wherever possible.
- Do not claim performance targets until tested on the target device.

## Game identity
- Title: Tekken 6
- Platform: PlayStation Portable
- Region: USA
- Game ID: ULUS10466

## Build status
- Dedicated branch: `tekken6-edition`
- Android app branding started.
- Native single-game launch flow, application identity, ARM64 build workflow, and device testing remain to be implemented.
