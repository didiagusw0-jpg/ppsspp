# Dissidia 012 Final Fantasy — Dedicated Android PPSSPP Profile

Status: touch-combo architecture audited; runtime implementation not yet started.

## Target

- Game: Dissidia 012 Final Fantasy (PSP)
- Expected USA game ID: ULUS10566 (confirm against the user's own dump before any game-specific auto-detection).
- Base code: `feature/native-touch-skin-mapping-v1`
- Dedicated branch: `feature/dissidia-012-dedicated`
- Orientation: landscape.
- Product goal: a PPSSPP-derived Android app focused on this one title, with a game-specific touch layout and artwork. Preserve core emulator capabilities.

## Codebase audit — findings

The branch already contains dedicated touch-skin atlas IDs and touch-control image substitution in `UI/UIAtlas.cpp` and `UI/GamepadEmu.cpp`. It supports custom artwork for face buttons, L/R, Start/Select, Pause, Fast Forward, D-pad, and analog sticks, with native-image fallback.

The existing PPSSPP touch architecture already has:
- 20 configurable custom-button slots.
- `ConfigTouchPos` stores normalized X/Y, scale, and visibility for each custom button.
- `ConfigCustomButton` stores a 64-bit PSP key mask plus image, shape, toggle, and repeat options.
- `CustomButton::Touch()` presses/releases all selected PSP inputs simultaneously.
- The touch layout editor already supports draggable/resizable controls, and custom-button positions persist through config.
- Custom buttons use the shared global touch opacity.

## Configurable combo touch buttons

Provide separate on-screen virtual buttons for verified multi-input combinations. Each combo sends its PSP inputs simultaneously while pressed; it is not a timed macro.

Each combo button must have:
- Independent position: freely draggable in landscape.
- Independent size: separately resizable hitbox and artwork.
- Visibility: independently show/hide each combo.
- Persistence: position, size, and visibility saved across app restarts.
- Reset: restore its default position and size.
- Multi-touch: holding a combo while using the analog stick or another button must register all intended inputs.

**Opacity remains global for every touch control.** Combo buttons use the existing PPSSPP global touch opacity and auto-hide/fade behavior. Do not add per-button opacity settings or extra opacity configuration.

The combo editor remains part of the existing touch-control editor. Each combo must remain individually selectable, movable, and resizable.

## Initial control map for layout design

Confirm in-game before finalizing layout or hiding any control:

| PSP input | Intended Dissidia 012 role |
|---|---|
| Left analog | Character movement |
| D-pad | Camera direction / adjustment |
| Circle | Bravery attack |
| Square | HP attack |
| Cross | Jump / Chase confirmation |
| Triangle | Quickmove |
| L | Lock-on |
| R | Guard |
| Start | Pause |
| Select | Camera reset / secondary function |

Keep the PlayStation face symbols intact (Triangle, Circle, Cross, Square).

## Combo slots to investigate

Candidate slots only; verify each exact key mask and action against the user's in-game control preset before enabling defaults:
- L + Circle
- L + Square
- R + Square
- R + Cross
- R + Triangle

If an action is context-sensitive or not confirmed, leave the slot unassigned or user-mappable.

## Proposed first-pass touch layout

Landscape:
- Left lower quadrant: large left analog stick.
- L shoulder near Circle/Square.
- Four-button diamond in lower-right.
- R shoulder close to face buttons.
- D-pad as smaller secondary camera control unless testing shows it is needed frequently.
- Start and Select small and separate from combat controls.
- Pause visible and away from the combat cluster.
- Place combo buttons near related controls initially, but keep their positions independent.

## Build and safety rules

1. Keep work isolated on `feature/dissidia-012-dedicated`.
2. Preserve save data, save states, cheats, texture replacement/import, and controller/touch editor.
3. Do not bundle a copyrighted game ISO into the APK.
4. Do not claim APK-size or FPS improvements without measurement.
5. First deliver a working touch-skin/layout build; then consider frontend simplification.
6. Keep the regular PPSSPP engine and emulation compatibility intact.

## Acceptance tests

- App launches on Android and reaches gameplay.
- Standard controls respond independently.
- Every enabled combo sends the correct simultaneous PSP inputs.
- Each combo can be moved and resized independently.
- Position, size, and visibility persist after app restart and can be reset.
- All touch controls follow the same global opacity and global auto-hide/fade.
- Combo multi-touch works alongside analog movement and other buttons.
- Skin images preserve aspect ratio and fall back to native artwork when absent.
- Save/load, cheats, texture import, and control editor remain usable.
- Test at least one ground battle and one aerial/Chase sequence.
