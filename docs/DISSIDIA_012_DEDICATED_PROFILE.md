# Dissidia 012 Final Fantasy — Dedicated Android PPSSPP Profile

Status: existing custom-button engine and layout editor audited. Dedicated runtime preset and APK validation remain pending.

## Target

- Game: Dissidia 012 Final Fantasy (PSP)
- Expected USA game ID: ULUS10566 (confirm against the user's own dump before game-specific auto-detection).
- Base code: `feature/native-touch-skin-mapping-v1`
- Dedicated branch: `feature/dissidia-012-dedicated`
- Orientation: landscape.
- Product goal: PPSSPP-derived Android app focused on this title, with game-specific touch artwork and layout. Preserve core emulator features.

## Verified existing functionality

- 20 configurable custom-button slots.
- Each custom button stores a PSP key bitmask, image, shape, toggle, and repeat settings.
- The custom-button mapping screen lets the user select multiple PSP inputs for one virtual button. Its key mask sends the selected PSP inputs simultaneously while pressed.
- The touch layout editor includes each visible custom button as a separate draggable/resizable control.
- Each custom button has its own saved X/Y position, scale, and visibility.
- Custom buttons use the existing shared global touch opacity and fade behavior.
- The custom button mapping screen and visibility screen save changes to the PPSSPP configuration.

Therefore, independent combo-button movement and sizing, simultaneous input, persistence, and global opacity are already supported by the inherited PPSSPP implementation. Do not add a second combo engine or duplicate editor/configuration features unless device testing exposes a specific defect.

## Dedicated Dissidia work still required

1. Confirm the user's game ID and in-game control preset.
2. Decide which custom-button slots should be preconfigured for Dissidia. Do not assume candidate combinations are universal.
3. Set up Dissidia-themed artwork and an initial landscape layout using existing controls.
4. Build the dedicated branch and test the existing custom-button mapping/editor on Android.
5. Only add runtime code if testing identifies a concrete gap.

## Verified Dissidia 012 Action-style battle controls

Cross-checked against the Dissidia 012 starter guide and the USA PSP manual:

| PSP input | Battle function |
|---|---|
| Left analog | Move character |
| D-pad | Camera direction |
| Circle | Bravery attack |
| Square | HP attack |
| Cross | Jump / Chase confirmation |
| Triangle | Quickmove / interact with wall or rail prompts |
| L | Lock / unlock target |
| R | Block |
| L + Circle | Assist Bravery attack / context-sensitive Assist Change |
| L + Square | Assist HP attack / context-sensitive Assist Change |
| R + Circle | Manual Summon (when available) |
| R + Cross | Dodge |
| R + Square | EX Mode / EX Revenge, depending on combat state |
| R + Triangle | Dash |
| Start | Pause |
| Select | Reset camera position |

These combinations are Action-style battle controls. RPG Mode has a different control scheme; the dedicated touch preset is intended for Action-style unless the user requests otherwise.

## Initial combo-button preset

Use the following six confirmed combo slots, subject to checking the user's actual game control settings:
1. L + Circle — Assist Bravery
2. L + Square — Assist HP
3. R + Circle — Manual Summon
4. R + Cross — Dodge
5. R + Square — EX Mode / EX Revenge
6. R + Triangle — Dash

All six use the existing Custom Button Mapping screen and existing independent custom-button layout positions/sizes. No per-button opacity is added; all touch controls retain global opacity and fade.

## Proposed landscape layout

- Large left analog in the lower-left quadrant.
- L shoulder near Circle/Square.
- Four-button diamond in lower-right.
- R shoulder near face buttons.
- D-pad smaller as a secondary camera control, subject to gameplay test.
- Start and Select small and separated from combat controls.
- Pause visible but outside the combat cluster.
- Place custom combo buttons near related controls initially; each remains independently movable and resizable.

## Build and safety rules

1. Keep work isolated on `feature/dissidia-012-dedicated`.
2. Preserve save data, save states, cheats, texture replacement/import, and controller/touch editor.
3. Do not bundle a copyrighted game ISO into the APK.
4. Do not claim APK-size or FPS improvements without measurement.
5. Keep the regular PPSSPP engine and emulation compatibility intact.

## Acceptance tests

- App launches on Android and reaches gameplay.
- Standard controls respond independently.
- Every configured combo sends the correct simultaneous PSP inputs.
- Each combo can be moved and resized independently.
- Position, size, and visibility persist after app restart and can be reset.
- All touch controls follow the same global opacity and auto-hide/fade.
- Combo multi-touch works alongside analog movement and other buttons.
- Skin images preserve aspect ratio and fall back to native artwork when absent.
- Save/load, cheats, texture import, and control editor remain usable.
- Test at least one ground battle and one aerial/Chase sequence.
