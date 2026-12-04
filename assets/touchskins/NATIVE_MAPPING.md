# TU-PPSSPP Native Touch-Control Mapping

This document records the native control composition on the `feature/custom-touch-skins-1.20.4` base. It is the reference for creating per-game artwork packages.

## Geometry contract

- The native UI atlas is rasterized from `ui_images/images.svg` and `ui_images/buttons.svg` at the device's DPI scale.
- `AtlasImage::w/h` are the rasterized native dimensions used by the control classes.
- `MultiTouchButton::GetContentDimensions()` uses the background image dimensions multiplied by the configured button scale.
- `PSPDpad::GetContentDimensions()` uses the arrow image width, D-pad radius, spacing, and scale to calculate one square component.
- `PSPStick::GetContentDimensions()` measures the native analog background image and multiplies by its configured scale.
- The selected skin must replace pixels only. It must not replace native atlas width/height, layout coordinates, configured scales, or hitboxes.
- Skin PNGs are aspect-fitted into a dedicated skin-only atlas canvas copied from the native image. Their source pixel dimensions do not become runtime control dimensions.
- Skin artwork uses separate `I_SKIN_*` atlas IDs. Native global IDs such as `I_TRIANGLE` and `I_CIRCLE` remain untouched; only `I_SKIN_*` copies are changed, so loading spinners and unrelated PPSSPP UI keep their original artwork.

## Native control map

| Logical skin key | Native source ID → skin-only ID | Runtime component / role | Notes |
|---|---|---|---|
| `triangle` | `I_TRIANGLE` → `I_SKIN_TRIANGLE` | `PSPButton` foreground | Round background remains native |
| `circle` | `I_CIRCLE` → `I_SKIN_CIRCLE` | `PSPButton` foreground | Round background remains native |
| `cross` | `I_CROSS` → `I_SKIN_CROSS` | `PSPButton` foreground | Round background remains native |
| `square` | `I_SQUARE` → `I_SKIN_SQUARE` | `PSPButton` foreground | Round background remains native |
| `start` | `I_START` → `I_SKIN_START` | `PSPButton` foreground | Rectangular background remains native |
| `select` | `I_SELECT` → `I_SKIN_SELECT` | `PSPButton` foreground | Rectangular background remains native |
| `pause` | `I_HAMBURGER` → `I_SKIN_PAUSE` | `BoolButton` foreground | Pause/menu control |
| `fast_forward` | `I_FAST_FORWARD_LINE` → `I_SKIN_FAST_FORWARD` | `BoolButton` foreground | Fast-forward control |
| `l` | `I_L` → `I_SKIN_L` | `PSPButton` foreground | Shoulder background remains native |
| `r` | `I_R` → `I_SKIN_R` | `PSPButton` foreground | Source flips this icon horizontally |
| `dpad` | `I_DIR` → `I_SKIN_DIR` | `PSPDpad` base | One native D-pad component |
| `dpad_line` | `I_DIR_LINE` → `I_SKIN_DIR_LINE` | `PSPDpad` line-style base | Selected by native button style |
| `dpad_arrow` | `I_ARROW` → `I_SKIN_ARROW` | `PSPDpad` directional overlay | One arrow is drawn four times with 90-degree rotations |
| `analog_base` | `I_STICK_BG` → `I_SKIN_STICK_BG` | `PSPStick` background | Left/right stick background |
| `analog_base_line` | `I_STICK_BG_LINE` → `I_SKIN_STICK_BG_LINE` | `PSPStick` line-style background | Selected by native button style |
| `analog_stick` | `I_STICK` → `I_SKIN_STICK` | `PSPStick` movable head | Position follows analog input |
| `analog_stick_line` | `I_STICK_LINE` → `I_SKIN_STICK_LINE` | `PSPStick` line-style head | Selected by native button style |

### Configurable extra buttons

| Logical skin key | Native atlas ID |
|---|---|
| `custom_1` ... `custom_6` | `I_1` ... `I_6` → `I_SKIN_CUSTOM_1` ... `I_SKIN_CUSTOM_6` |
| `custom_a` ... `custom_f` | `I_A` ... `I_F` → `I_SKIN_CUSTOM_A` ... `I_SKIN_CUSTOM_F` |
| `custom_gear` | `I_GEAR` → `I_SKIN_CUSTOM_GEAR` |
| `custom_rotate_left` | `I_ROTATE_LEFT` → `I_SKIN_CUSTOM_ROTATE_LEFT` |
| `custom_rotate_right` | `I_ROTATE_RIGHT` → `I_SKIN_CUSTOM_ROTATE_RIGHT` |
| `custom_arrow_left` | `I_ARROW_LEFT` → `I_SKIN_CUSTOM_ARROW_LEFT` |
| `custom_arrow_right` | `I_ARROW_RIGHT` → `I_SKIN_CUSTOM_ARROW_RIGHT` |
| `custom_arrow_up` | `I_ARROW_UP` → `I_SKIN_CUSTOM_ARROW_UP` |
| `custom_arrow_down` | `I_ARROW_DOWN` → `I_SKIN_CUSTOM_ARROW_DOWN` |
| `custom_more` | `I_THREE_DOTS` → `I_SKIN_CUSTOM_MORE` |

Custom-button artwork is copied into separate `I_SKIN_*` atlas entries and changes the visual icon only. Shape, control mapping, toggle/repeat behavior, angle/flip behavior, configured position, scale, and touch hitbox remain controlled by PPSSPP configuration.

## Directional arrow orientation — strict validation rule

The directional overlay is a **single arrow glyph asset** that PPSSPP rotates for each direction. The source artwork must point in its documented source direction, and the runtime rotation must produce the matching direction. Never substitute a left-pointing arrow for right, or otherwise mirror/swap directional artwork.

| Runtime direction | Required visible arrow direction |
|---|---|
| Up | ↑ |
| Right | → |
| Down | ↓ |
| Left | ← |

Before accepting the directional overlay, verify all four rendered orientations in a four-way preview:
- Top must point upward.
- Right must point rightward.
- Bottom must point downward.
- Left must point leftward.

Do not rely on visual intuition about rotation order. Confirm the exact rotation order/sign used by the current PSPDpad draw implementation and test the rendered result. If the runtime rotation sequence does not match the preview table, correct the source arrow orientation or mapping—not the labels. Reject any asset set where an arrow points in the opposite direction, is mirrored, or is duplicated in the wrong quadrant.

## D-pad geometry and input — strict artwork rule

The D-pad is **one unified cross-shaped control** and one `PSPDpad` touch component. The visible base artwork must show all four directions (up, down, left, right) physically joined through one central hub. It must read as one connected D-pad, not four detached buttons.

`CreatePadLayout()` adds one `PSPDpad` instance. Its draw method renders directional arrow artwork at four offsets around the center, rotating it by 90 degrees for each direction. Its touch method calculates direction from the pointer offset relative to the single component center and applies the configured four-way/eight-way behavior.

**Never** make four full D-pad drawings, never place a complete D-pad image inside each directional segment, and never let one direction show a miniature/full D-pad. Never create four independently touchable D-pad controls. The one unified cross-shaped base is drawn once; any repeated directional-arrow overlay must be only a small single-direction arrow glyph, not a D-pad or a four-way cross. Keep the four arrow glyphs visually subordinate to the single connected base so they cannot be mistaken for four separate D-pads.

## Source references

- [GamepadEmu.cpp](../../UI/GamepadEmu.cpp): button composition, layout parameters, D-pad draw/touch logic, analog rendering.
- [GamepadEmu.h](../../UI/GamepadEmu.h): component classes and native constants.
- [UIAtlas.cpp](../../UI/UIAtlas.cpp): atlas rasterization, native-size skin copies, and isolated skin image replacement.
- [TouchSkinPackage.h](../../UI/TouchSkinPackage.h): ZIP manifest keys and PNG validation.
- [FORMAT.md](FORMAT.md): skin package structure and supported logical keys.

## Pause/menu behavior

The pause screen forces the in-game touch overlay opacity to zero while the pause/menu UI is active, then refreshes touch activity and restores normal opacity when returning to gameplay. The skin-only atlas IDs are not used by pause-menu UI elements or loading animations.

## Verified geometry from the runtime implementation

The following values and formulas were checked against `UI/GamepadEmu.cpp` and `UI/GamepadEmu.h` on the dedicated branch. They are runtime geometry rules, not suggested PNG export dimensions.

- **Ordinary PSP buttons (face, Start/Select, L/R):** `MultiTouchButton::GetContentDimensions()` reads the selected background atlas image (`bgImg_`) and sets component width/height to `AtlasImage::w/h * scale_`. The foreground icon does not define the component bounds. Thus Circle/Cross/Triangle/Square use the native round background bounds; Start/Select use the native rectangular background bounds; L/R use the native shoulder background bounds.
- **Face-button cluster:** the center is a shared configured position. The four button centers are offset by `config.fActionButtonSpacing * baseActionButtonSpacing`; `baseActionButtonSpacing = 60`. Circle is right, Cross down, Triangle up, Square left. This spacing is separate from each foreground PNG's pixel dimensions.
- **D-pad:** `D_pad_Radius = 50`. Component width and height are `2 * D_pad_Radius * spacing_ + arrowAtlasImage.w * scale_`. It remains one touch component. Four base arrows are drawn at radius offsets and rotated by 90 degrees; the optional directional overlay is drawn farther out by `10 * scale_`. Do not export four independent directional controls.
- **Analog:** `PSPStick::GetContentDimensions()` measures the native background atlas image and uses the configured scale. The movable stick head is drawn separately within that native component. The replacement must retain the background and head's original aspect ratios and transparent canvas.
- **Touch hitboxes:** ordinary `MultiTouchButton` hit testing uses its component bounds; skin artwork does not enlarge the hitbox. D-pad uses its own component bounds and directional calculation. Never use transparent padding or oversized visible artwork to imply a larger touch target.
- **Skin replacement:** `UIAtlas.cpp` first copies each native image into a skin-only atlas entry with the same width, height, and scale. `ReplaceImageKeepingNativeSize()` applies the PNG while retaining native atlas dimensions. Native atlas IDs are not overwritten. This is the protection against a skin changing layout or unrelated PPSSPP UI.

### Artwork acceptance rules for the Dissidia skin

1. Export each logical icon on a transparent RGBA canvas matching the **native atlas entry's aspect ratio**; preserve its visual center and optical margins. Do not assume all icons are square.
2. Keep all visible strokes and fills inside the native visible-art bounds. Do not draw a new outer button plate for face/shoulder controls because PPSSPP supplies the native background plate separately.
3. For D-pad, provide one base image and one arrow overlay only. For analog, provide separate base and stick-head images.
4. Do not infer export pixel size from a phone screenshot or from the 256x256 recommendation in `FORMAT.md`; the importer aspect-fits into the native atlas canvas and the runtime scales that atlas image.
5. Before approving a skin, compare each generated PNG against its corresponding native atlas image at the same display size and test for clipping, distortion, misplaced center, doubled backgrounds, and foreground/background overlap.
6. Keep global opacity global. The skin changes artwork only; it must not alter configured scale, position, spacing, component bounds, or hit testing.

