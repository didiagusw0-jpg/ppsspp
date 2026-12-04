# Dissidia 012 Final Fantasy — Dedicated Android PPSSPP Profile

Status: implementation planning / control-map verification.

## Target

- Game: Dissidia 012 Final Fantasy (PSP)
- Expected USA game ID: ULUS10566 (confirm against the user's own dump before any game-specific auto-detection).
- Base code: `feature/native-touch-skin-mapping-v1`
- Dedicated branch: `feature/dissidia-012-dedicated`
- Orientation: landscape.
- Product goal: a PPSSPP-derived Android app focused on this one title, with a game-specific touch layout and artwork. Do not remove core emulator capabilities until their impact and dependencies are audited.

## Existing implementation we can reuse

The current branch already contains dedicated touch-skin atlas IDs and touch-control image substitution in `UI/UIAtlas.cpp` and `UI/GamepadEmu.cpp`. It supports custom artwork for the face buttons, L/R, Start/Select, Pause, Fast Forward, D-pad, and analog sticks, with native-image fallback when a skin asset is absent. The image replacement path preserves native atlas dimensions, so artwork does not redefine touch hitbox geometry.

The touch layout is configured separately through `TouchControlConfig` in `Core/Config.h`. It includes positions/scales for the face-button cluster, D-pad, analog sticks, L/R, Start/Select, Pause, and custom buttons. This gives us a route to a fixed Dissidia-oriented default layout without inventing a new input system.

## Initial control map for layout design

These are PSP input labels and intended gameplay roles to use when composing the on-screen layout. Confirm in-game before locking final positions or hiding any control:

| PSP input | Dissidia 012 role |
|---|---|
| Left analog | Character movement / directional movement |
| D-pad | Camera direction / camera adjustment |
| Circle | Bravery attack |
| Square | HP attack |
| Cross | Jump; also confirms Chase prompts |
| Triangle | Quickmove |
| L | Lock-on |
| R | Guard |
| Start | Pause |
| Select | Camera reset / secondary function |

Keep the four PlayStation face symbols intact (Triangle, Circle, Cross, Square). Do not relabel them as A/B/X/Y.

## Combo and modifier handling

Dissidia 012 has context-sensitive actions and character-specific follow-ups. The layout must preserve simultaneous touch input (for example, a shoulder button plus a face button). Do not implement a macro or remap a combo to a new virtual button until its exact default control binding is verified against the game's control settings/manual and tested in a live match.

Candidate modifier combinations to verify in-game before finalizing the skin:
- L + Circle / L + Square: Assist actions.
- R + Square: EX-related action.
- R + Cross / R + Triangle: defensive movement / dash actions.
- Character-specific follow-ups and Chase prompts: preserve direct access to the face buttons and Cross.

The above list is a verification checklist, not a claim that every combination is universal across control presets or gameplay states.

## Proposed first-pass touch layout

Landscape:
- Left lower quadrant: large left analog stick for movement.
- Left shoulder zone: L, positioned close enough to combine with Circle/Square.
- Right lower quadrant: four-button diamond, with Circle and Square easy to reach while holding R.
- Right shoulder zone: R, positioned close to the face buttons for modifier combinations.
- D-pad: retain as a smaller secondary camera control unless in-game testing shows it is needed frequently.
- Start and Select: small, separated from combat controls.
- Pause: visible but not overlapping the face-button cluster.
- Avoid extra custom buttons initially. Add them only if testing proves a repeated action needs a dedicated control.

## Build and safety rules

1. Keep this work isolated on `feature/dissidia-012-dedicated`; do not overwrite the existing skin-mapping branch.
2. Preserve save data, save states, cheats, texture replacement/import, and controller/touch editor until each subsystem is explicitly audited.
3. Do not bundle a copyrighted game ISO into the APK. The user should provide and select their own legally obtained game dump, unless a legally distributable data arrangement is established.
4. Do not claim APK-size or FPS improvements from removing UI options alone. Measure release APK size and benchmark the same gameplay scene before/after.
5. First deliver a working touch-skin/layout build; only then consider hiding unrelated menus or specializing startup.
6. Keep the regular PPSSPP engine and emulation compatibility intact. This is a dedicated frontend/profile, not a native Android port of Dissidia 012.

## Acceptance tests

- App launches on Android and reaches gameplay.
- Face buttons, L/R, analog, D-pad, Start, Select, and Pause respond independently.
- Multi-touch modifier combinations register simultaneously.
- Skin images preserve aspect ratio and are not clipped or stretched.
- Missing skin assets fall back to native artwork.
- Save/load, cheats, texture import, and control editor remain usable.
- Test at least one ground battle and one aerial/Chase sequence before approving the layout.
