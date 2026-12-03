# PPSSPP Custom Touch Skin Package (draft format)

A skin is a ZIP containing a root-level `skin.json` manifest and optional transparent PNG artwork. Designs can be generated or replaced without changing C++ source code.

## Package layout

```
MySkin.zip
  skin.json
  preview.png (optional)
  buttons/
    triangle.png, circle.png, cross.png, square.png
    start.png, select.png, pause.png, fast_forward.png, l.png, r.png
    dpad.png, dpad_line.png, dpad_arrow.png
    analog_base.png, analog_base_line.png
    analog_stick.png, analog_stick_line.png
    custom_1.png ... custom_6.png
    custom_a.png ... custom_f.png
    custom_gear.png, custom_rotate_left.png, custom_rotate_right.png
    custom_arrow_left.png ... custom_arrow_down.png, custom_more.png
```

## Image rules
- PNG with transparency (RGBA); 256x256 square canvases are recommended as source artwork.
- Center the visible artwork with transparent padding.
- At runtime, artwork is aspect-fitted into the original native atlas canvas. PNG pixel dimensions do not set control size or touch hitboxes.
- Preserve touch hitboxes, configured positions, sizes, and scales.
- Missing optional images fall back to built-in PPSSPP artwork.
- Never include executable code.

## Manifest
See `template/skin.json` for a full example. `ai-template/skin.json` is a valid blank starter manifest with an empty `images` object. The `id` must be unique and stable. `name` and `author` are display metadata. The `images` object maps logical control names to package-relative PNG paths.

## Supported image keys
- `triangle`, `circle`, `cross`, `square`: face-button symbols.
- `start`, `select`, `pause`, `fast_forward`, `l`, `r`: Start, Select, pause-menu (hamburger), fast-forward, and shoulder-button symbols.
- `dpad`: classic D-pad body; `dpad_line`: line-style D-pad body. The D-pad remains one native component; PPSSPP rotates one directional-arrow asset for each direction.
- `dpad_arrow`: one directional arrow overlay; PPSSPP rotates it for each direction.
- `analog_base` / `analog_base_line`: classic / line-style analog background.
- `analog_stick` / `analog_stick_line`: classic / line-style analog stick head.
- `custom_1` through `custom_6`, and `custom_a` through `custom_f`: numbered and lettered icons for configurable extra/combo buttons.
- `custom_gear`, `custom_rotate_left`, `custom_rotate_right`, `custom_arrow_left`, `custom_arrow_right`, `custom_arrow_up`, `custom_arrow_down`, and `custom_more`: alternate symbols available in the custom-button layout editor.
- Custom-button artwork changes only the icon, not input combinations, toggle/repeat behavior, hitboxes, positions, or sizes.

If only one visual variant is supplied, the other button style keeps its built-in artwork.

## Per-game selection
The selected skin ID is stored in per-game configuration. Each game can select a different skin. Choosing **Built-in** restores built-in artwork for that game.

## Import validation and limits
- Require `skin.json` at ZIP root.
- Only relative forward-slash paths; reject absolute paths, drive prefixes, backslashes, empty segments, and `..`.
- Reject encrypted entries, duplicate paths, duplicate skin IDs, and unsupported manifest versions.
- Maximum 64 entries, 256 KiB manifest, 8 MiB per PNG, 32 MiB total uncompressed data, and 2048x2048 dimensions.
- Validate PNG data before using it; do not extract arbitrary archive paths to disk.
- The importer stores the validated ZIP in PPSSPP's system `touchskins` directory and applies artwork during atlas generation.

## Native control mapping
See [NATIVE_MAPPING.md](NATIVE_MAPPING.md) for the exact native component-to-image mapping, D-pad behavior, and geometry contract.

## AI workflow
See [AI_SKIN_WORKFLOW.md](AI_SKIN_WORKFLOW.md) for the blank ZIP workflow and copy-ready prompt.
