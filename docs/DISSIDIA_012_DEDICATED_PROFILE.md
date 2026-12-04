# Dissidia 012 Final Fantasy — Dedicated Android PPSSPP Profile

Status: existing custom-button engine and layout editor audited. Approved combo artwork direction is now specified; final atlas-sized artwork integration, runtime preset, and APK validation remain pending.

## Target

- Game: Dissidia 012 Final Fantasy (PSP)
- Expected USA game ID: ULUS10566 (confirm against the user's own dump before game-specific auto-detection).
- Base code: `feature/native-touch-skin-mapping-v1`
- Dedicated branch: `feature/dissidia-012-dedicated`
- Orientation: landscape.
- Product goal: PPSSPP-derived Android app focused on this title, with game-specific touch artwork and layout. Preserve core emulator features.

## Approved visual direction

Use the user-approved blue-violet crystal / polished silver Dissidia-inspired design shown in the icon concept sheet. The combo controls must use **wide rounded-rectangle custom-button artwork**, not circular buttons.

Each combo control must:
- Have a metallic silver frame, deep blue-violet crystal face, and restrained luminous accents matching the approved concept.
- Show a small `KOMBO` header and the action name prominently inside the button.
- Include a relevant simple action symbol where it fits.
- Keep every glyph and symbol completely inside the button's visible inner face, with safe padding on all sides.
- Use a font size that scales down for longer labels; never clip, overflow, or wrap outside the face.
- Be exported as transparent RGBA artwork, preserving the actual native atlas aspect ratio and dimensions when integrated.
- Avoid printing the underlying PSP key notation (such as `L + Circle` or `R + Square`) on the visible artwork. Those mappings remain configuration data, not user-facing labels.
- Remain separate custom controls, individually movable and resizable in PPSSPP's existing layout editor.

The approved six visible labels are:
1. `KOMBO` / `ASSIST BRAVERY`
2. `KOMBO` / `ASSIST HP`
3. `KOMBO` / `EX MODE`
4. `KOMBO` / `DASH`
5. `KOMBO` / `DODGE`
6. `KOMBO` / `SUMMON`

The generated concept sheet is a visual reference only. Its illustrative dimensions are not authoritative asset dimensions. Before exporting final images, inspect the exact native atlas entries and preserve their dimensions/aspect ratios. Do not infer hitbox dimensions from the concept sheet.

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
2. Confirm which custom-button slots should be preconfigured for Dissidia. Do not assume candidate combinations are universal.
3. Create final individual rectangular combo artwork using exact native atlas dimensions and integrate the skin mappings.
4. Set up the remaining Dissidia-themed artwork and an initial landscape layout using existing controls.
5. Build the dedicated branch and test the existing custom-button mapping/editor on Android.
6. Only add runtime code if testing identifies a concrete gap.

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

Use the following six confirmed combo slots, subject to checking the user's actual game control settings. The visible label is the action name above, never the PSP key notation:
1. L + Circle — Assist Bravery
2. L + Square — Assist HP
3. R + Square — EX Mode / EX Revenge
4. R + Triangle — Dash
5. R + Cross — Dodge
6. R + Circle — Manual Summon

All six use the existing Custom Button Mapping screen and existing independent custom-button layout positions/sizes. No per-button opacity is added; all touch controls retain global opacity and fade.

## Proposed landscape layout

- Large left analog in the lower-left quadrant.
- L shoulder near Circle/Square.
- Four-button diamond in lower-right.
- R shoulder near face buttons.
- D-pad smaller as a secondary camera control, subject to gameplay test.
- Start and Select small and separated from combat controls.
- Pause visible but outside the combat cluster.
- Place rectangular custom combo buttons near related controls initially; each remains independently movable and resizable.

## Build and safety rules

1. Keep work isolated on `feature/dissidia-012-dedicated`.
2. Preserve save data, save states, cheats, texture replacement/import, and controller/touch editor.
3. Do not bundle a copyrighted game ISO into the APK.
4. Do not claim APK-size or FPS improvements without measurement.
5. Keep the regular PPSSPP engine and emulation compatibility intact.
6. Artwork must not change the custom-button hitbox or runtime geometry. Use the existing custom-button geometry/editor; artwork only supplies the visual skin.

## Acceptance tests

- App launches on Android and reaches gameplay.
- Standard controls respond independently.
- Every configured combo sends the correct simultaneous PSP inputs.
- Each combo can be moved and resized independently.
- Position, size, and visibility persist after app restart and can be reset.
- All touch controls follow the same global opacity and auto-hide/fade.
- Combo multi-touch works alongside analog movement and other buttons.
- Every combo label and icon stays fully inside the rectangular face at default and user-resized scales.
- Skin images preserve aspect ratio and fall back to native artwork when absent.
- Save/load, cheats, texture import, and control editor remain usable.
- Test at least one ground battle and one aerial/Chase sequence.

## Runtime integration blockers found during source audit

The current source audit found two important mismatches between the concept package and runtime behavior. Do not treat the existing preview ZIP as a ready-to-install final skin.

### D-pad rendering

- `PSPDpad::Draw()` currently draws `arrowIndex_` four times at the four cardinal offsets, rotating it by 90 degrees.
- `GetContentDimensions()` uses `arrowIndex_` dimensions for the single D-pad touch component.
- The current touch-skin mapping routes manifest key `dpad` to `I_SKIN_DIR`, which is used as `arrowIndex_`; therefore mapping a complete cross-shaped D-pad image there would reproduce four complete D-pad images.
- Required code change: introduce a distinct D-pad base image ID and manifest key, draw that base exactly once centered in the component, and retain a single directional-arrow glyph for the four rotated positions. The component and hitbox remain one PSPDpad instance. Geometry must be based on the native component canvas, not four independent controls.
- Validate the four rendered directions after rotation and screen-orientation handling before accepting the artwork.

### Rectangular combo controls

- The six `custom_1` through `custom_6` manifest images map to custom-button foreground icon images, not the button's background shape.
- The current `CustomButton` uses the configured `customKeyShapes[cfg.shape]` background and its native geometry.
- The source already provides a rounded-rectangle shape at `customKeyShapes[1]`, backed by `I_RECT` and `I_RECT_LINE`. Therefore a new shape implementation is not inherently required: the six Dissidia combo slots must be configured to use shape index 1, while their artwork supplies the foreground face/label. Confirm the selected shape and bounds in the actual Android runtime before accepting the skin.
- Text fitting must be checked at the actual shape bounds and supported resize range. No label may overflow the inner face.

### Preview ZIP status

The previously generated `TU_PPSSPP_Dissidia_Crystal_Preview.zip` is a visual/mapping preview only. It must not be described as a final skin until the D-pad base/arrow separation and true rectangular combo shape are implemented and runtime-tested.

