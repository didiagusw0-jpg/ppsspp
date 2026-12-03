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
    dpad_up.png
    dpad_down.png
    dpad_left.png
    dpad_right.png
    analog_base.png
    analog_stick.png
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

## Per-game selection

The selected skin is stored in PPSSPP's per-game configuration using the stable manifest `id`.
Each game can therefore select a different touch skin. An empty selection uses the built-in artwork;
when a game has no explicit selection, PPSSPP's normal global/default setting remains in effect.

## Import validation requirements

The importer must treat every ZIP entry and manifest field as untrusted input:

- Require `skin.json` at the ZIP root; do not search arbitrary nested folders for it.
- Accept only relative, forward-slash paths below the package root. Reject absolute paths, drive prefixes, backslashes, empty path segments, and any `..` segment.
- Read only the PNG files referenced by the manifest and the optional `preview.png`; ignore all other entries.
- Reject encrypted entries, duplicate normalized paths, duplicate skin IDs, and unsupported manifest versions.
- Apply strict limits before allocation: at most 64 ZIP entries, a 256 KiB manifest, 8 MiB per PNG, 32 MiB total uncompressed package data, and 2048x2048 maximum image dimensions.
- Validate PNG dimensions before creating a GPU texture. Reject malformed images and images with zero or excessive dimensions.
- Do not extract archive paths directly to the filesystem. Read validated entries into bounded memory buffers to avoid path traversal and ZIP-bomb extraction.
- Keep the decoded source data available for renderer/device recreation, and release GPU textures when the device is lost.

These limits are importer requirements, not a claim that the importer is already implemented.

## Status

This is a format specification only. A bounded ZIP/manifest/PNG validation reader has been added in `UI/TouchSkinPackage.h`.
It reads referenced PNG bytes into memory and rejects unsafe archives. The Android
import screen, persistent skin registry, GPU texture lifetime management, dynamic
skin selector, and live renderer integration are not implemented yet. Do not install a ZIP based on this draft in PPSSPP until those features land.
