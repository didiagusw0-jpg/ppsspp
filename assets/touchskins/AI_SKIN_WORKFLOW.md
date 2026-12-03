# AI touch-skin workflow

Use the blank starter ZIP as a design handoff: upload it to GPT or another image-capable AI, describe the desired visual theme, and ask for one completed ZIP.

## Steps
1. Attach `PPSSPP_AI_TouchSkin_Blank_Template.zip` to an image-capable AI.
2. Describe the design (example: "Kingdom Hearts-inspired black and red, high contrast, transparent background").
3. Ask it to create button PNGs, fill `skin.json`, and return one ZIP.
4. In PPSSPP open Settings > Controls > Import touch button skin (ZIP), select the result, then choose it under Touch button skin.
5. Use a new unique `id` for each separate skin.

## Copy-ready prompt
"Use the attached ZIP as the exact PPSSPP touch-skin package template. Create a complete skin matching this brief: [YOUR DESIGN BRIEF].

Return one completed ZIP, not loose images. Keep skin.json at the ZIP root and preserve format version 1. Set a unique id using only letters, numbers, dots, underscores, or hyphens; set name, author to AI-generated, and description.

Create transparent RGBA PNG artwork for the supported keys below. Save each image as buttons/<key>.png and add its path to the images object in skin.json. Do not include executable files or change source code.

Keys:
triangle, circle, cross, square, start, select, pause, fast_forward, l, r,
dpad, dpad_line, dpad_arrow,
analog_base, analog_base_line, analog_stick, analog_stick_line,
custom_1, custom_2, custom_3, custom_4, custom_5, custom_6,
custom_a, custom_b, custom_c, custom_d, custom_e, custom_f,
custom_gear, custom_rotate_left, custom_rotate_right,
custom_arrow_left, custom_arrow_right, custom_arrow_up, custom_arrow_down, custom_more.

Use 256x256 square transparent PNG canvases, centered art, consistent scale and line weight, crisp edges, and transparent padding. At runtime each PNG is aspect-fitted into the corresponding native atlas canvas, so do not expect the source PNG dimensions to change control size. Read assets/touchskins/NATIVE_MAPPING.md for the native control map. Keep symbols recognizable at small phone sizes. dpad_arrow is one arrow image that PPSSPP rotates. pause replaces the in-game menu/hamburger icon; fast_forward replaces the fast-forward icon. Custom-button icons change artwork only, never input behavior. Do not draw a full controller layout into each PNG. Add preview.png if possible. Verify every manifest path exists and the ZIP opens."

## Constraints
- Native geometry reference: [NATIVE_MAPPING.md](NATIVE_MAPPING.md).
- PNG with RGBA transparency; 256x256 recommended.
- Keep the visible art centered and leave transparent padding.
- Do not alter button hitboxes, positions, sizes, opacity, mappings, combo behavior, or input logic.
- Missing image keys are allowed and use built-in artwork.
- Keep skin.json at ZIP root. Never include executable code.
- Import limits: 64 ZIP entries, 8 MiB per PNG, 32 MiB total uncompressed, 2048x2048 maximum dimensions.
