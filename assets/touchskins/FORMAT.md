# PPSSPP Custom Touch Skin Package (draft format)

This directory documents the external skin package format planned for this fork.
A package is a ZIP file containing a `skin.json` manifest and transparent PNG images.
The manifest is deliberately simple so new designs can be generated without changing
C++ source code.

## Package layout

```
MySkin.zip
  skin.json
  preview.png
  buttons/
    triangle.png
    circle.png
    cross.png
    square.png
    start.png
    select.png
    l.png
    r.png
    dpad.png
    dpad_line.png
    dpad_arrow.png
    analog_base.png
    analog_base_line.png
    analog_stick.png
    analog_stick_line.png
    custom_1.png ... custom_6.png
    custom_a.png ... custom_f.png
    custom_gear.png
    custom_rotate_left.png
    custom_rotate_right.png
    custom_arrow_left.png
    custom_arrow_right.png
    custom_arrow_up.png
    custom_arrow_down.png
    custom_more.png
```

## Image rules

- PNG with transparency (RGBA).
- Square button artwork should use a 1:1 canvas; 256x256 is the recommended source size.
- Keep the visible artwork centered with transparent padding.
- The renderer must preserve the original touch hitboxes and configured positions/scales.
- Missing optional images must fall back to the built-in PPSSPP artwork.
- The skin package must never contain executable code.

## Manifest

See `template/skin.json` for the current manifest schema example.
The `id` must be unique and stable. `name` and `author` are display metadata.
The `images` object maps logical control names to package-relative PNG paths.

## Supported image keys

- `triangle`, `circle`, `cross`, `square`: face-button symbols.
- `start`, `select`, `l`, `r`: Start, Select, and shoulder-button symbols.
- `dpad`: classic D-pad body; `dpad_line`: line-style D-pad body.
- `dpad_arrow`: directional arrow overlay. PPSSPP rotates this one image for each direction.
- `analog_base` / `analog_base_line`: classic / line-style analog background.
- `analog_stick` / `analog_stick_line`: classic / line-style analog stick head.
- `custom_1` through `custom_6`, and `custom_a` through `custom_f`: numbered and lettered icons used by PPSSPP's configurable extra/combo buttons.
- `custom_gear`, `custom_rotate_left`, `custom_rotate_right`, `custom_arrow_left`, `custom_arrow_right`, `custom_arrow_up`, `custom_arrow_down`, and `custom_more`: optional alternate symbols available in the custom-button layout editor.
- Custom-button artwork changes only the icon. It does not change the button's assigned input combination, toggle, repeat behavior, hitbox, or configured position and size. Symbols shared with standard controls (such as the PSP face buttons and D-pad arrow) use the corresponding standard skin keys above.

Use the variant matching the PPSSPP button style selected in settings. If only one variant is
provided, the other style continues to use its built-in artwork.

## Per-game selection

The selected skin ID is stored in PPSSPP's per-game configuration. Each game can therefore
select a different touch skin. Choosing **Built-in** restores the built-in artwork for that game.

## Import validation

The importer treats every ZIP entry and manifest field as untrusted input:

- Require `skin.json` at the ZIP root; do not search arbitrary nested folders for it.
- Accept only relative, forward-slash paths below the package root. Reject absolute paths, drive prefixes, backslashes, empty path segments, and any `..` segment.
- Read only the PNG files referenced by the manifest and the optional `preview.png`; ignore all other entries.
- Reject encrypted entries, duplicate normalized paths, duplicate skin IDs, and unsupported manifest versions.
- Apply strict limits before allocation: at most 64 ZIP entries, a 256 KiB manifest, 8 MiB per PNG, 32 MiB total uncompressed package data, and 2048x2048 maximum image dimensions.
- Validate PNG dimensions before creating a GPU texture. Reject malformed images and images with zero or excessive dimensions.
- Do not extract archive paths directly to the filesystem. Read validated entries into bounded memory buffers to avoid path traversal and ZIP-bomb extraction.
- Keep the decoded source data available for renderer/device recreation, and release GPU textures when the device is lost.

The current importer validates referenced PNG data in memory, stores the original validated ZIP under
PPSSPP's system `touchskins` directory, and the UI atlas applies the selected images during atlas generation.
The skin selector lists validated packages found in that directory.
