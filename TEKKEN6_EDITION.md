# PPSSPP Tekken 6 Edition

Dedicated Android build project for **Tekken 6 PSP USA (ULUS10466)**.

## Target device
- Redmi Note 15 4G (ARM64), Android 16, 8 GB RAM.
- Landscape gameplay.
- Initial graphics profile will prioritize stable frame pacing while retaining good image quality.

## Project rules
- Based on upstream PPSSPP; keep emulator core changes to a minimum.
- Keep the user's legally dumped game image outside the APK and outside this repository.
- First launch opens Android's Storage Access Framework picker for the user's own ISO/CSO.
- The selected document URI is stored locally and its persistable read permission is requested.
- Later launches reuse the stored URI when it is still readable; otherwise the picker is shown again.
- The selected URI is passed to the existing PPSSPP activity and ContentUri grant handling.
- Preserve PPSSPP save data, save states, input customization, and settings wherever possible.
- Do not claim performance targets until tested on the target device.

## Game identity
- Title: Tekken 6
- Platform: PlayStation Portable
- Region: USA
- Game ID: ULUS10466

## Current implementation status
- Dedicated branch: `tekken6-edition`
- Android app branding and separate application ID configured.
- Landscape orientation configured.
- Dedicated launcher activity added for first-run ISO/CSO selection and remembered launch.
- Standard Android build flavor restricted to ARM64.
- Existing upstream manual APK workflow inspected; `NormalOptimized` is the intended build variant.
- APK compilation and device testing have **not** started. The workflow is manual-only; select branch `tekken6-edition` in GitHub Actions and run `NormalOptimized`. The branch-specific workflow file is not on the repository default branch, so a push trigger in this branch alone cannot reliably start the workflow. The connected GitHub tool exposes workflow-run reads but not the workflow-dispatch write operation.


## Native touch-control visual theme

- Applied a dark graphite base tint (0x24242B) to native touch controls in `UI/GamepadEmu.cpp` and the touch-layout editor in `UI/TouchControlLayoutScreen.cpp`.
- Applied a Tekken red pressed-state tint (0xD7193F) in the native touch-button renderer.
- Kept the existing PSP button image IDs, draw geometry, touch bounds, hit testing, pointer handling, and control mapping unchanged.
- `Core/ControlMapper.cpp` was not modified.
- Not yet compiled or runtime-tested; visual contrast and touch behavior still require device testing.

## Expanded Tekken touch-control design brief (approved direction)

The user approved extending the Tekken visual identity beyond the four face buttons. This section records the intended design before asset implementation:

### Face buttons
- Keep each original PSP face-button glyph visible as a small secondary mark at the top edge of its circular button border.
- Main center artwork communicates the action: left punch for Square, right punch for Triangle, left kick for Cross, and right kick for Circle.
- Use a consistent fighting-game illustration language: high-contrast monochrome action silhouettes, restrained impact marks, graphite surfaces, metallic dark edging, and Tekken red accents.
- Preserve distinct button identities and avoid clutter that could reduce legibility at mobile touch sizes.

### D-pad, L/R, and analog
- D-pad: retain the four directional arrows and their existing geometry; add only subtle graphite/metal bevel treatment and restrained red directional accents.
- L/R: retain the L and R labels and shoulder-button shape; add a slim red edge/indicator and dark metallic finish.
- Analog: retain the original stick cap, ring, center, and touch geometry; add a dark machined-ring treatment with a small red position marker/accent. No decorative overlay may obscure the stick center or movement direction.
- Do not change control mapping, touch bounds, pointer handling, layout positions, or sizing.

### Implementation constraints
- The current atlas loads named SVG shapes from the existing UI image source; new artwork must be integrated through the supported atlas/image-ID path, not added as an unused standalone SVG.
- Keep the original PPSSPP glyphs available as secondary face-button marks.
- Verify atlas IDs, rasterization bounds, draw order, opacity/pressed states, and editor preview before considering the visual implementation complete.
- This is a design specification only; new action artwork has not yet been integrated, and no APK build or device test has been run.



## Audit tambahan launcher dan kontrol (10 Desember 2026)

- Launcher menyimpan URI dokumen yang dipilih dan meneruskan URI sebagai data Intent ke `PpssppActivity`.
- `PpssppActivity.onCreate()` membaca URI awal melalui `parseIntent(getIntent())` dan mendaftarkan URI shortcut melalui `ContentUri.queueShortcutUri()`. Jalur ini konsisten dengan mekanisme URI PPSSPP yang sudah ada; tetap perlu uji runtime pada Android 16.
- Pemeriksaan ulang grant tersimpan kini memakai try-with-resources dan menangani kemungkinan provider mengembalikan file descriptor null.
- Pemeriksaan file launcher saat ini hanya berdasarkan ekstensi ISO/CSO. Belum ada pemeriksaan Game ID ULUS10466, jadi launcher belum membatasi pilihan hanya ke Tekken 6.
- Activity emulator tetap memakai `singleInstance`; jalur startup dari launcher memakai Intent baru dan diproses di `onCreate`. Jalur pemanggilan ulang ketika instance sudah hidup belum diuji pada perangkat.
- Belum ada bukti build Gradle sukses, APK, uji SAF pada perangkat, atau uji performa/gameplay.

## Pekerjaan yang masih terbuka

1. Integrasi artwork aksi empat tombol ke atlas dan renderer tanpa mengubah input, mapping, posisi, ukuran, atau hitbox.
2. Aksen visual D-pad, L/R, dan analog; verifikasi tampilan editor layout.
3. Validasi launcher terhadap ISO/CSO yang dipilih dan alur grant URI pada perangkat Android 16.
4. Audit ikon aplikasi, packaging normal ARM64, dan konfigurasi build.
5. Jalankan build debug ARM64, perbaiki error kompilasi, lalu checkpoint pre-build/test kepada pengguna sebelum menyerahkan APK.


## Audit dan perbaikan akses dokumen (10 Desember 2026)

- `PpssppActivity.onNewIntent()` memang menangani Intent baru ketika instance emulator sudah hidup, termasuk `ContentUri.queueShortcutUri()` dan pesan `shortcutParam` ke native core. Ini mengurangi risiko peluncuran ulang dari launcher, tetapi tetap harus diuji pada Android 16.
- Ditemukan satu masalah pada fallback SAF: launcher sebelumnya menyimpan URI walaupun provider menolak persistent read permission. URI sementara itu berpotensi gagal pada peluncuran berikutnya.
- Perbaikan diterapkan pada `Tekken6LauncherActivity.java`: URI hanya disimpan untuk peluncuran berikutnya jika `takePersistableUriPermission()` berhasil. Jika provider hanya memberi akses sementara, URI tetap diteruskan untuk sesi saat ini tetapi tidak disimpan sebagai pilihan permanen.
- Commit perbaikan: `7ee4ec7210db058a84a67bcd05e1c0c181293c6d`.
- Belum dikompilasi atau diuji pada perangkat. Kegagalan persistent permission, grant sementara, dan pemanggilan ulang saat emulator hidup tetap memerlukan pengujian nyata.


## Target ISO and first-device test

The user's reference image identifies the intended test image as **Tekken 6 (USA), ULUS10466 v1.00**, ISO, approximately **816 MB**. The image is a reference only; the ISO itself is not stored in this repository and must be selected from device storage through the Android document picker.

The launcher currently checks the selected file extension (.iso/.cso), not the internal PSP game ID. Therefore ULUS10466 is the intended test target, not an enforced runtime restriction.

### First APK test checklist

1. Install the Normal ARM64 APK on the Redmi Note 15 4G (Android 16).
2. Open the app and select the user's Tekken 6 USA ISO (ULUS10466).
3. Confirm the game starts on first launch and after closing/reopening the app.
4. Confirm the saved document permission remains valid; if the provider does not grant persistent access, confirm the launcher asks for the ISO again.
5. Test launching when PPSSPP is already running, then test portrait/landscape behavior and return from the game.
6. Test touch controls (D-pad, analog, L/R, □ △ × ○) for visual alignment and unchanged input mapping.
7. Record frame pacing, audio, heat, and crashes during a sustained session. Do not assume a fixed FPS or zero-lag result before this device test.

Build workflow: `.github/workflows/manual_generate_apk.yml` is **workflow_dispatch-only** and has no push trigger. It produces an artifact named `android-NormalOptimized build` for the `NormalOptimized` input. A workflow dispatch must be initiated by an authorized GitHub Actions interface/API; the connected GitHub tools in this session expose workflow reads and reruns, but no workflow-dispatch action.


## Integrated Tekken touch-control artwork (branch implementation)

- Added dedicated atlas image IDs `I_T6_PUNCH_LEFT`, `I_T6_PUNCH_RIGHT`, `I_T6_KICK_LEFT`, and `I_T6_KICK_RIGHT` for the four face-button action illustrations. Existing PPSSPP `I_SQUARE`, `I_TRIANGLE`, `I_CROSS`, and `I_CIRCLE` images remain the small secondary glyph badges.
- Added a Tekken-red shoulder accent to L/R controls, red direction accent artwork to the D-pad, and a red machined-ring accent to the analog stick background.
- The additions use the existing atlas SVG and registered UI image IDs. The face-button renderer draws the base control first and then the small PSP glyph badge. No touch bounds, layout positions, scale values, pointer handling, or PSP control bit mappings were changed.
- This is a source integration only. Compilation, SVG rasterization, rendering quality, and physical-device touch testing remain pending; do not describe the artwork as runtime-verified until the APK is built and tested.

- The touch-layout editor preview now uses the same four action illustrations and small PSP glyph badges as the runtime face buttons; its D-pad arrow accents and analog ring also match the runtime design. Runtime and editor preview now share the new atlas IDs. Shoulder accents are applied by the runtime PSPButton renderer; the editor's shoulder preview remains the original L/R symbol on the graphite shoulder until its preview renderer is extended.

- Completed the touch-layout editor's L/R shoulder preview accent as well, so the red shoulder trim is visible both in gameplay controls and while arranging the layout.

- Final visual pass: the PSP glyph badge and shoulder accent now follow the existing pressed-button scale behavior, while remaining decorative only. D-pad accent arrow orientation was aligned with PPSSPP's existing left-pointing arrow asset and its existing rotation logic.
