#include <algorithm>
#include <string>
#include <cstring>
#include <cstdlib>
#include <utility>
#include <vector>

#include "Common/File/Path.h"
#include "Common/File/FileUtil.h"
#include "Common/File/VFS/VFS.h"
#include "Common/TimeUtil.h"
#include "Common/GPU/thin3d.h"
#include "Common/StringUtils.h"
#include "Common/UI/Context.h"
#include "Common/Data/Format/PNGLoad.h"
#include "Common/Render/AtlasGen.h"
#include "Common/Render/ManagedTexture.h"
#include "Common/Common.h"
#include "Common/Thread/ParallelLoop.h"
#include "Common/Log.h"
#include "Common/Data/Convert/ColorConv.h"
#include "Core/Util/PathUtil.h"
#include "Core/Config.h"
#include "UI/TouchSkinPackage.h"

#include "UI/UIAtlas.h"

#define NANOSVG_IMPLEMENTATION
#define NANOSVGRAST_IMPLEMENTATION
#include "ext/nanosvg/src/nanosvg.h"
#include "ext/nanosvg/src/nanosvgrast.h"

constexpr bool SAVE_DEBUG_IMAGES = false;
constexpr bool SAVE_DEBUG_ATLAS = false;

static Atlas ui_atlas;
static Atlas font_atlas;

const Atlas *GetFontAtlas() {
	return &font_atlas;
}

Atlas *GetUIAtlas() {
	return &ui_atlas;
}

struct ImageMeta {
	std::string_view id;
	bool addShadow = false;
};

// We add shadows to all line-art images that are used for buttons, to improve visibility.
// However, some images are dual-used as general UI elemnts and also as custom button images. This is a problem. (I_ROTATE_LEFT, I_ROTATE_RIGHT, I_THREE_DOTS).
// I've added shadows to most of those for now. See customKeyImages in GamepadEmu.h.
static const ImageMeta g_uiImageIDs[] = {
	{"I_SOLIDWHITE", false},
	{"I_CROSS", true},
	{"I_CIRCLE", true},
	{"I_SQUARE", true},
	{"I_TRIANGLE", true},
	{"I_SELECT", true},
	{"I_START", true},
	{"I_ARROW", false},
	{"I_ROUND", false},
	{"I_ROUND_LINE", true},
	{"I_RECT", false},
	{"I_RECT_LINE", true},
	{"I_STICK", false},
	{"I_STICK_BG", false},
	{"I_STICK_LINE", true},
	{"I_STICK_BG_LINE", true},
	{"I_SHOULDER", false},
	{"I_SHOULDER_LINE", true},
	{"I_DIR", false},
	{"I_DIR_LINE", true},
	{"I_SQUARE_SHAPE", false},
	{"I_SQUARE_SHAPE_LINE", true},
	{"I_CHECKEDBOX", false},
	{"I_UNCHECKEDBOX", false},
	{"I_BG", false},
	{"I_L", true},
	{"I_R", true},
	{"I_DROP_SHADOW", false},
	{"I_LINES", false},
	{"I_GRID", false},
	{"I_LOGO", false},
	{"I_ICON", false},
	{"I_ICON_GOLD", false},
	{"I_FOLDER", false},
	{"I_UP_DIRECTORY", false},
	{"I_GEAR", false},
	{"I_GEAR_SMALL", true},
	{"I_GEAR_STAR", false},
	{"I_1", true},
	{"I_2", true},
	{"I_3", true},
	{"I_4", true},
	{"I_5", true},
	{"I_6", true},
	{"I_PSP_DISPLAY", false},
	{"I_FLAG_JP", false},
	{"I_FLAG_US", false},
	{"I_FLAG_EU", false},
	{"I_FLAG_HK", false},
	{"I_FLAG_AS", false},
	{"I_FLAG_KO", false},
	{"I_FULLSCREEN", false},
	{"I_RESTORE", false},
	{"I_SDCARD", false},
	{"I_HOME", false},
	{"I_A", true},
	{"I_B", true},
	{"I_C", true},
	{"I_D", true},
	{"I_E", true},
	{"I_F", true},
	{"I_FOLDER_OPEN", false},
	{"I_WARNING", false},
	{"I_TRASHCAN", false},
	{"I_PLUS", false},
	{"I_MINUS", false},
	{"I_ROTATE_LEFT", true},
	{"I_ROTATE_RIGHT", true},
	{"I_ARROW_LEFT", true},
	{"I_ARROW_RIGHT", true},
	{"I_ARROW_UP", true},
	{"I_ARROW_DOWN", true},
	{"I_SLIDERS", false},
	{"I_THREE_DOTS", true},
	{"I_INFO", false},
	{"I_RETROACHIEVEMENTS_LOGO", false},
	{"I_ACHIEVEMENT", false},
	{"I_CHECKMARK", false},
	{"I_PLAY", false},
	{"I_PAUSE", false},
	{"I_STOP", false},
	{"I_PLAY_LINE", false},
	{"I_PAUSE_LINE", false},
	{"I_FAST_FORWARD", false},
	{"I_FAST_FORWARD_LINE", true},
	{"I_RECORD", false},
	{"I_SPEAKER", false},
	{"I_SPEAKER_MAX", false},
	{"I_SPEAKER_OFF", false},
	{"I_WINNER_CUP", false},
	{"I_EMPTY", false},
	{"I_PIN", false},
	{"I_UNPIN", false},
	{"I_FOLDER_PINNED", false},
	{"I_FILLED_CIRCLE_1", false},
	{"I_FILLED_CIRCLE_2", false},
	{"I_FILLED_CIRCLE_3", false},
	{"I_FILLED_CIRCLE_4", false},
	{"I_FILLED_CIRCLE_5", false},
	{"I_DISPLAY", false},
	{"I_NAVIGATE_BACK", false},
	{"I_NAVIGATE_FORWARD", false},
	{"I_FOLDER_UPLOAD", false},
	{"I_FILE", false},
	{"I_FILE_COPY", false},
	{"I_FILE_PASTE", false},
	{"I_WEB_BROWSER", false},
	{"I_WIFI", false},
	{"I_LOGO_X", false},
	{"I_LOGO_DISCORD", false},
	{"I_LINK_OUT", false},
	{"I_SHARE", false},
	{"I_LOGO_PLAY_STORE", false},
	{"I_LOGO_APP_STORE", false},
	{"I_SEARCH", false},
	{"I_DEVMENU", false},
	{"I_CONTROLLER", false},
	{"I_DEBUGGER", false},
	{"I_TOOLS", false},
	{"I_PSP", false},
	{"I_HOMEBREW_STORE", false},
	{"I_CHAT", false},
	{"I_UMD", false},
	{"I_EXIT", false},
	{"I_CHEAT", false},
	{"I_HAMBURGER", true},
	{"I_DEVICE_ROTATION_LANDSCAPE_REV", false},
	{"I_DEVICE_ROTATION_AUTO", false},
	{"I_DEVICE_ROTATION_LANDSCAPE", false},
	{"I_DEVICE_ROTATION_PORTRAIT", false},
	{"I_DEVICE_ROTATION_LANDSCAPE_AUT", false},
	{"I_MOVE", false},
	{"I_RESIZE", false},
	{"I_LINK_OUT_QUESTION", false},
	{"I_PSX_ISO", false},
	{"I_PS2_ISO", false},
	{"I_PS3_ISO", false},
	{"I_UNKNOWN_ISO", false},
	{"I_UMD_VIDEO_ISO", false},
	{"I_APP", false},
	{"I_SHORTCUT", false},
	{"I_KEYBOARD", false},
	{"I_MOUSE", false},
	{"I_FILE_SAVE", false},
	{"I_RADIO_EMPTY", false},
	{"I_RADIO_SELECTED", false},
	{"I_EDIT_TEXT", false},
	{"I_SEND", false},
	{"I_ARCHIVE_ZIP", false},
	{"I_ARCHIVE_7Z", false},
	{"I_ARCHIVE_RAR", false},
	// Dedicated skin-only atlas entries. Never replace native UI icons globally.
	{"I_SKIN_TRIANGLE", true},
	{"I_SKIN_CIRCLE", true},
	{"I_SKIN_CROSS", true},
	{"I_SKIN_SQUARE", true},
	{"I_SKIN_START", true},
	{"I_SKIN_SELECT", true},
	{"I_SKIN_PAUSE", true},
	{"I_SKIN_FAST_FORWARD", true},
	{"I_SKIN_L", true},
	{"I_SKIN_R", true},
	{"I_SKIN_DIR", false},
	{"I_SKIN_DIR_LINE", true},
	{"I_SKIN_ARROW", false},
	{"I_SKIN_STICK_BG", false},
	{"I_SKIN_STICK_BG_LINE", true},
	{"I_SKIN_STICK", false},
	{"I_SKIN_STICK_LINE", true},
	{"I_SKIN_CUSTOM_1", true},
	{"I_SKIN_CUSTOM_2", true},
	{"I_SKIN_CUSTOM_3", true},
	{"I_SKIN_CUSTOM_4", true},
	{"I_SKIN_CUSTOM_5", true},
	{"I_SKIN_CUSTOM_6", true},
	{"I_SKIN_CUSTOM_A", true},
	{"I_SKIN_CUSTOM_B", true},
	{"I_SKIN_CUSTOM_C", true},
	{"I_SKIN_CUSTOM_D", true},
	{"I_SKIN_CUSTOM_E", true},
	{"I_SKIN_CUSTOM_F", true},
	{"I_SKIN_CUSTOM_GEAR", false},
	{"I_SKIN_CUSTOM_ROTATE_LEFT", true},
	{"I_SKIN_CUSTOM_ROTATE_RIGHT", true},
	{"I_SKIN_CUSTOM_ARROW_LEFT", true},
	{"I_SKIN_CUSTOM_ARROW_RIGHT", true},
	{"I_SKIN_CUSTOM_ARROW_UP", true},
	{"I_SKIN_CUSTOM_ARROW_DOWN", true},
	{"I_SKIN_CUSTOM_MORE", true},
};

static std::string PNGNameFromID(std::string_view id) {
	std::string output;
	output.reserve(id.size() + 3);
	for (int i = 2; i < id.size(); i++) {
		output.push_back((char)tolower(id[i]));
	}
	output.append(".png");
	return output;
}

static int GetImageIndex(const ImageMeta *imageIDs, size_t imageCount, std::string_view id) {
	for (int i = 0; i < imageCount; i++) {
		if (equals(id, imageIDs[i].id)) {
			return i;
		}
	}
	return -1;
}

static bool IsImageID(const ImageMeta *imageIDs, size_t imageCount, std::string_view id) {
	return GetImageIndex(imageIDs, imageCount, id) != -1;
}

// Replace skin artwork without changing the dimensions of the native atlas image.
// The native image dimensions are consumed by touch-control layout and rendering,
// so skin PNG dimensions must never become control geometry.
static bool ReplaceImageKeepingNativeSize(Image &target, const std::vector<uint8_t> &pngData) {
	if (target.IsEmpty() || target.w <= 0 || target.h <= 0 || pngData.empty())
		return false;

	int sourceW = 0;
	int sourceH = 0;
	unsigned char *source = nullptr;
	if (!pngLoadPtr(pngData.data(), pngData.size(), &sourceW, &sourceH, &source) || !source)
		return false;
	if (sourceW <= 0 || sourceH <= 0) {
		free(source);
		return false;
	}

	// Fit the complete skin canvas inside the native canvas. This preserves
	// aspect ratio and prevents artwork from being clipped or enlarging controls.
	const float fit = std::min((float)target.w / sourceW, (float)target.h / sourceH);
	const int drawW = std::max(1, std::min(target.w, (int)(sourceW * fit + 0.5f)));
	const int drawH = std::max(1, std::min(target.h, (int)(sourceH * fit + 0.5f)));
	const int offsetX = (target.w - drawW) / 2;
	const int offsetY = (target.h - drawH) / 2;

	std::vector<uint8_t> output((size_t)target.w * target.h * 4, 0);
	for (int y = 0; y < drawH; ++y) {
		float sy = ((y + 0.5f) * sourceH / drawH) - 0.5f;
		sy = std::max(0.0f, std::min((float)(sourceH - 1), sy));
		const int y0 = (int)sy;
		const int y1 = std::min(sourceH - 1, y0 + 1);
		const float fy = sy - y0;

		for (int x = 0; x < drawW; ++x) {
			float sx = ((x + 0.5f) * sourceW / drawW) - 0.5f;
			sx = std::max(0.0f, std::min((float)(sourceW - 1), sx));
			const int x0 = (int)sx;
			const int x1 = std::min(sourceW - 1, x0 + 1);
			const float fx = sx - x0;

			const size_t p00 = ((size_t)y0 * sourceW + x0) * 4;
			const size_t p10 = ((size_t)y0 * sourceW + x1) * 4;
			const size_t p01 = ((size_t)y1 * sourceW + x0) * 4;
			const size_t p11 = ((size_t)y1 * sourceW + x1) * 4;
			const float weights[4] = {
				(1.0f - fx) * (1.0f - fy), fx * (1.0f - fy),
				(1.0f - fx) * fy, fx * fy,
			};
			const size_t pixels[4] = { p00, p10, p01, p11 };

			float alpha = 0.0f;
			float premul[3] = { 0.0f, 0.0f, 0.0f };
			for (int i = 0; i < 4; ++i) {
				const float a = source[pixels[i] + 3] / 255.0f;
				alpha += weights[i] * a;
				for (int channel = 0; channel < 3; ++channel)
					premul[channel] += weights[i] * (source[pixels[i] + channel] / 255.0f) * a;
			}

			const size_t out = ((size_t)(y + offsetY) * target.w + (x + offsetX)) * 4;
			if (alpha > 0.0001f) {
				for (int channel = 0; channel < 3; ++channel)
					output[out + channel] = (uint8_t)std::min(255.0f, std::max(0.0f, premul[channel] / alpha * 255.0f + 0.5f));
			}
			output[out + 3] = (uint8_t)std::min(255.0f, std::max(0.0f, alpha * 255.0f + 0.5f));
		}
	}

	// Keep the native dimensions and native scale metadata unchanged.
	memcpy(target.dat.data(), output.data(), output.size());
	free(source);
	target.ConvertToPremultipliedAlpha();
	return true;
}

static bool RasterizeSVG(std::string_view filename, float dpiScale, int maxTextureSize, const ImageMeta *imageIDs, size_t imageCount, std::vector<Image> *images) {
	Instant svgStart = Instant::Now();

	// Load SVGs here, trying to fill in the images. The remaining images we fill from PNGs.
	// For now we only load one hardcoded SVG.
	int shapeCount = 0;
	{
		size_t sz;
		const uint8_t *file_data = g_VFS.ReadFile(filename, &sz);  // ReadFile null-terminates
		if (!file_data) {
			return false;
		}
		NSVGimage *image = nsvgParse((char *)file_data, "px", 96.0f);
		if (!image) {
			return false;
		}
		delete[] file_data;

		// There's a couple of approaches here, either we can pick apart the SVG and render each piece separately,
		// or we just rasterize the whole thing in one go and use the bounding boxes to pick out the sub-images.
		// We'll start with the latter, although the momentary memory requirements are higher.
		struct UsedShape {
			float minX = 1000000.0f;
			float maxX = -1000000.0f;
			float minY = 1000000.0f;
			float maxY = -1000000.0f;

			void Merge(NSVGshape *shape) {
				if (shape->bounds[0] < minX) minX = shape->bounds[0];
				if (shape->bounds[1] < minY) minY = shape->bounds[1];
				if (shape->bounds[2] > maxX) maxX = shape->bounds[2];
				if (shape->bounds[3] > maxY) maxY = shape->bounds[3];
			}
		};

		std::map<std::string, UsedShape> usedShapes;
		// Loop through the shapes to list them, and to hide them if irrelevant.
		NSVGshape *shape = image->shapes;
		while (shape) {
			if (!IsImageID(imageIDs, imageCount, shape->id)) {
				// Not an image we care about, hide it.
				DEBUG_LOG(Log::G3D, "Ignoring shape %s", shape->id);
				shape->flags &= ~NSVG_FLAGS_VISIBLE;
			} else {
				if (usedShapes.find(shape->id) != usedShapes.end()) {
					DEBUG_LOG(Log::G3D, "Duplicate shape ID in SVG, merging bboxes: %s", shape->id);
				} else {
					DEBUG_LOG(Log::G3D, "Found shape: %s (%0.2f %0.2f %0.2f %0.2f)", shape->id, shape->bounds[0], shape->bounds[1], shape->bounds[2], shape->bounds[3]);
				}
				usedShapes[shape->id].Merge(shape);
			}
			shape = shape->next;
		}

		NSVGrasterizer *rast = NULL;
		// Rasterize here, and add into image list.
		rast = nsvgCreateRasterizer();

		// If we can tell that the scale won't fit in a supported texture size, reduce it.
		// This is a conservative check because the SVG has some empty space around the sub-images.
		// TODO: Also, if we use multiple SVGs, this check isn't really right.
		float scale = dpiScale;
		int maxSide = (int)(std::max(image->width, image->height) * scale);
		if (maxTextureSize > 0 && maxSide > maxTextureSize) {
			float newScale = (float)maxTextureSize / (float)maxSide;
			INFO_LOG(Log::G3D, "Reducing SVG scale from %0.2f to %0.2f to fit in max texture size", scale, newScale);
			scale = newScale;
		}

		int svgWidth = image->width * scale;
		int svgHeight = image->height * scale;

		INFO_LOG(Log::G3D, "Rasterizing SVG: %d x %d at scale %0.2f", svgWidth, svgHeight, scale);

		char *svgImg = new char[svgWidth * svgHeight * 4];
		memset(svgImg, 0, svgWidth * svgHeight * 4);
		nsvgRasterize(rast, image, 0, 0, scale, (unsigned char *)svgImg, svgWidth, svgHeight, svgWidth * 4);

		// Now, loop through the shapes again and copy out the ones we care about.
		for (const auto &[shapeId, bounds] : usedShapes) {
			int index = GetImageIndex(imageIDs, imageCount, shapeId);
			_dbg_assert_(index != -1);
			if (index == -1) {
				continue;
			}

			Image &img = (*images)[index];
			if (!img.IsEmpty()) {
				WARN_LOG(Log::G3D, "%.*s: Skipping image '%.*s' (%d), already loaded from SVG", STR_VIEW(filename), STR_VIEW(imageIDs[index].id), index);
				continue;
			}

			int minX = std::max(0, (int)floorf(bounds.minX * scale));
			int minY = std::max(0, (int)floorf(bounds.minY * scale));
			int maxX = std::min(svgWidth, (int)ceilf(bounds.maxX * scale));
			int maxY = std::min(svgHeight, (int)ceilf(bounds.maxY * scale));
			int w = maxX - minX;
			int h = maxY - minY;
			if (w <= 0 || h <= 0) {
				ERROR_LOG(Log::G3D, "Invalid size for %s: %dx%d", shapeId.c_str(), w, h);
				continue;
			}
			img.resize(w, h);

			for (int y = 0; y < h; y++) {
				for (int x = 0; x < w; x++) {
					int sx = minX + x;
					int sy = minY + y;
					const u32 *src = (u32 *)svgImg + (sy * svgWidth + sx);
					u32 col = *src;
					img.set1(x, y, col);
				}
			}

			img.scale = scale;

			if (SAVE_DEBUG_IMAGES) {
				std::string name = std::string("../buttons_") + PNGNameFromID(shapeId);
				WARN_LOG(Log::G3D, "Writing debug image %s", name.c_str());
				pngSave(Path(name), img.data(), img.width(), img.height(), 4);
			}

			img.ConvertToPremultipliedAlpha();
		}

		shapeCount = (int)usedShapes.size();

		if (SAVE_DEBUG_ATLAS) {
			WARN_LOG(Log::G3D, "Writing debug image buttons_rasterized.png");
			pngSave(Path("../buttons_rasterized.png"), svgImg, svgWidth, svgHeight, 4);
		}
		delete[] svgImg;

		nsvgDeleteRasterizer(rast);
		nsvgDelete(image);
	}

	INFO_LOG(Log::G3D, " - Rasterized %d images in the svg image in %0.2f ms", shapeCount, svgStart.ElapsedMs());
	return true;
}

static bool GenerateUIAtlasImage(Atlas *atlas, float dpiScale, Image *dest, int maxTextureSize, const ImageMeta *imageIDs, size_t imageCount) {
	Bucket bucket;

#ifdef _DEBUG
	for (int i = 0; i < imageCount; i++) {
		_dbg_assert_(imageIDs[i].id.size() < 32);
	}
#endif

	Instant svgStart = Instant::Now();

	// Script fully read, now read images and rasterize the fonts.
	std::vector<Image> images(imageCount);

	if (!RasterizeSVG("ui_images/images.svg", dpiScale, maxTextureSize, imageIDs, imageCount, &images)) {
		return false;
	}
	Path customButtons = GetSysDirectory(DIRECTORY_SYSTEM) / "buttons.svg";
	if (File::Exists(customButtons)) {
		if (!RasterizeSVG(customButtons.c_str(), dpiScale, maxTextureSize, imageIDs, imageCount, &images)) {
			return false;
		}
	} else {
		if (!RasterizeSVG("ui_images/buttons.svg", dpiScale, maxTextureSize, imageIDs, imageCount, &images)) {
			return false;
		}
	}

	// Build selected per-game artwork into skin-only atlas entries before packing.
	// Native UI images remain untouched; only GamepadEmu selects these copies.
	if (!g_Config.sTouchSkinId.empty()) {
		Path skinPath = GetSysDirectory(DIRECTORY_SYSTEM) / "touchskins" / (g_Config.sTouchSkinId + ".zip");
		TouchSkin::Package package;
		std::string skinError;
		if (TouchSkin::LoadPackageFromZip(skinPath, &package, &skinError) && package.id == g_Config.sTouchSkinId) {
			struct SkinImageMap {
				const char *key;
				const char *nativeId;
				const char *skinId;
			};
			static const SkinImageMap skinImageMap[] = {
				{"triangle", "I_TRIANGLE", "I_SKIN_TRIANGLE"},
				{"circle", "I_CIRCLE", "I_SKIN_CIRCLE"},
				{"cross", "I_CROSS", "I_SKIN_CROSS"},
				{"square", "I_SQUARE", "I_SKIN_SQUARE"},
				{"start", "I_START", "I_SKIN_START"},
				{"select", "I_SELECT", "I_SKIN_SELECT"},
				{"pause", "I_HAMBURGER", "I_SKIN_PAUSE"},
				{"fast_forward", "I_FAST_FORWARD_LINE", "I_SKIN_FAST_FORWARD"},
				{"l", "I_L", "I_SKIN_L"},
				{"r", "I_R", "I_SKIN_R"},
				{"dpad", "I_DIR", "I_SKIN_DIR"},
				{"dpad_line", "I_DIR_LINE", "I_SKIN_DIR_LINE"},
				{"dpad_arrow", "I_ARROW", "I_SKIN_ARROW"},
				{"analog_base", "I_STICK_BG", "I_SKIN_STICK_BG"},
				{"analog_base_line", "I_STICK_BG_LINE", "I_SKIN_STICK_BG_LINE"},
				{"analog_stick", "I_STICK", "I_SKIN_STICK"},
				{"analog_stick_line", "I_STICK_LINE", "I_SKIN_STICK_LINE"},
				{"custom_1", "I_1", "I_SKIN_CUSTOM_1"},
				{"custom_2", "I_2", "I_SKIN_CUSTOM_2"},
				{"custom_3", "I_3", "I_SKIN_CUSTOM_3"},
				{"custom_4", "I_4", "I_SKIN_CUSTOM_4"},
				{"custom_5", "I_5", "I_SKIN_CUSTOM_5"},
				{"custom_6", "I_6", "I_SKIN_CUSTOM_6"},
				{"custom_a", "I_A", "I_SKIN_CUSTOM_A"},
				{"custom_b", "I_B", "I_SKIN_CUSTOM_B"},
				{"custom_c", "I_C", "I_SKIN_CUSTOM_C"},
				{"custom_d", "I_D", "I_SKIN_CUSTOM_D"},
				{"custom_e", "I_E", "I_SKIN_CUSTOM_E"},
				{"custom_f", "I_F", "I_SKIN_CUSTOM_F"},
				{"custom_gear", "I_GEAR", "I_SKIN_CUSTOM_GEAR"},
				{"custom_rotate_left", "I_ROTATE_LEFT", "I_SKIN_CUSTOM_ROTATE_LEFT"},
				{"custom_rotate_right", "I_ROTATE_RIGHT", "I_SKIN_CUSTOM_ROTATE_RIGHT"},
				{"custom_arrow_left", "I_ARROW_LEFT", "I_SKIN_CUSTOM_ARROW_LEFT"},
				{"custom_arrow_right", "I_ARROW_RIGHT", "I_SKIN_CUSTOM_ARROW_RIGHT"},
				{"custom_arrow_up", "I_ARROW_UP", "I_SKIN_CUSTOM_ARROW_UP"},
				{"custom_arrow_down", "I_ARROW_DOWN", "I_SKIN_CUSTOM_ARROW_DOWN"},
				{"custom_more", "I_THREE_DOTS", "I_SKIN_CUSTOM_MORE"},
			};
			// Create skin-only copies for every supported key first. Missing
			// optional PNGs then naturally fall back to native artwork.
			for (const auto &mapping : skinImageMap) {
				int nativeIndex = GetImageIndex(imageIDs, imageCount, mapping.nativeId);
				int skinIndex = GetImageIndex(imageIDs, imageCount, mapping.skinId);
				if (nativeIndex < 0 || skinIndex < 0)
					continue;

				const Image &nativeImage = images[nativeIndex];
				Image &skinImage = images[skinIndex];
				if (nativeImage.IsEmpty() || nativeImage.w <= 0 || nativeImage.h <= 0)
					continue;

				skinImage.resize(nativeImage.w, nativeImage.h);
				memcpy(skinImage.dat.data(), nativeImage.dat.data(), nativeImage.dat.size() * sizeof(u32));
				skinImage.scale = nativeImage.scale;
			}

			int replaced = 0;
			for (const auto &mapping : skinImageMap) {
				auto pngIt = package.pngFiles.find(mapping.key);
				if (pngIt == package.pngFiles.end())
					continue;

				int skinIndex = GetImageIndex(imageIDs, imageCount, mapping.skinId);
				if (skinIndex < 0)
					continue;

				Image &skinImage = images[skinIndex];
				if (!ReplaceImageKeepingNativeSize(skinImage, pngIt->second)) {
					WARN_LOG(Log::System, "Could not apply touch skin image '%s': invalid source or missing native atlas image", mapping.key);
					continue;
				}
				replaced++;
			}
			INFO_LOG(Log::System, "Applied %d touch skin images from '%s'", replaced, package.id.c_str());
		} else {
			WARN_LOG(Log::System, "Could not load selected touch skin '%s': %s", g_Config.sTouchSkinId.c_str(), skinError.c_str());
		}
	}
	Instant shadowStart = Instant::Now();

	// We can trivially parallelize shadowing/extension of the images.
	ParallelRangeLoop(&g_threadManager, [&images, imageIDs](int start, int end) {
		for (int i = start; i < end; i++) {
			// Here we could exclude some images from the drop shadow, if desired.
			if (!images[i].IsEmpty()) {
				if (imageIDs[i].addShadow) {
					// DEBUG_LOG(Log::G3D, "Adding drop shadow to %.*s", STR_VIEW(imageIDs[i].id));
					AddDropShadow(images[i], 3, 0.66f);
				} else {
					// Make sure there are transparent pixels to filter from.
					Add1PxTransparentBorder(images[i]);
				}
			}
		}
	}, 0, (int)images.size(), 2, TaskPriority::HIGH);

	INFO_LOG(Log::G3D, " - Drop-shadowed images in %0.2f ms", shadowStart.ElapsedMs());

	Instant pngStart = Instant::Now();

	// TODO: This can be parallelized if needed.
	std::vector<int> resultIds(imageCount);
	int pngsLoaded = 0;
	for (int i = 0; i < (int)images.size(); i++) {
		resultIds[i] = i;

		Image &img = images[i];

		if (!img.IsEmpty()) {
			// Was already loaded from SVG.
			DEBUG_LOG(Log::G3D, "Skipping image '%.*s' (%d), already loaded from SVG", STR_VIEW(imageIDs[i].id), i);
			continue;
		}

		bool success = true;
		if (equals(imageIDs[i].id, "I_SOLIDWHITE")) {
			img.resize(16, 16);
			img.fill(0xFFFFFFFF);
		} else if (equals(imageIDs[i].id, "I_EMPTY")) {
			img.resize(16, 16);
			img.fill(0);
		} else if (imageIDs[i].id.substr(0, 7) == "I_SKIN_") {
			// Optional skin-only atlas entries remain empty unless a valid package
			// supplied them. They are never loaded from the built-in UI image folder.
		} else {
			std::string name = "ui_images/";
			std::string pngName = PNGNameFromID(imageIDs[i].id);
			name.append(pngName);
			bool success = img.LoadPNG(name.c_str());
			if (!success) {
				ERROR_LOG(Log::G3D, "%.*s is missing. Not present in SVG files and no suitable PNG found (%s)", STR_VIEW(imageIDs[i].id), name.c_str());
			} else {
				pngsLoaded++;
				img.ConvertToPremultipliedAlpha();
			}
		}
	}
	INFO_LOG(Log::G3D, " - Loaded %d png images in %.2f ms", pngsLoaded, pngStart.ElapsedMs());

	Instant addStart = Instant::Now();
	int area = 0;
	for (int i = 0; i < images.size(); i++) {
		bucket.AddImage(std::move(images[i]), i);
		area += images[i].width() * images[i].height();
	}

	INFO_LOG(Log::G3D, " - Added %zu images to bucket in %.2f ms", bucket.data.size(), addStart.ElapsedMs());

	int imageWidth = RoundToNextPowerOf2((int)sqrtf(area));

	Instant bucketStart = Instant::Now();
	bucket.Pack2(imageWidth);
	INFO_LOG(Log::G3D, " - Packed in %.2f ms (image size: %dx%d)", bucketStart.ElapsedMs(), bucket.w, bucket.h);

	Instant resolveStart = Instant::Now();
	std::vector<Data> results = bucket.Resolve(dest);
	INFO_LOG(Log::G3D, " - Resolved %zu images in %.2f ms (final image size: %dx%d)", results.size(), resolveStart.ElapsedMs(), dest->width(), dest->height());

	_dbg_assert_(!results.empty());
	// Fill out the atlas structure.
	std::vector<AtlasImage> genAtlasImages;
	genAtlasImages.reserve(imageCount);
	for (int i = 0; i < imageCount; i++) {
		genAtlasImages.push_back(ToAtlasImage(resultIds[i], imageIDs[i].id, (float)dest->width(), (float)dest->height(), results));
	}

	atlas->Clear();
	atlas->images = new AtlasImage[genAtlasImages.size()];
	std::copy(genAtlasImages.begin(), genAtlasImages.end(), atlas->images);
	atlas->num_images = (int)genAtlasImages.size();

	// For debug, write out the atlas.
	if (SAVE_DEBUG_ATLAS) {
		WARN_LOG(Log::G3D, "Writing debug image ui_atlas_gen.png");
		dest->SavePNG("../ui_atlas_gen.png");
	}
	INFO_LOG(Log::G3D, "UI atlas generated in %.2f ms, size %dx%d with %zu images", svgStart.ElapsedMs(), dest->width(), dest->height(), genAtlasImages.size());
	return true;
}

static Image g_cachedUIAtlasImage;
static float g_cachedDpiScale = 0.0f;

// The caller must cache the Atlas.
Draw::Texture *GenerateUIAtlas(Draw::DrawContext *draw, Atlas *atlas, float dpiScale, bool invalidate) {
	if (g_cachedUIAtlasImage.IsEmpty() || dpiScale != g_cachedDpiScale || invalidate) {
		INFO_LOG(Log::G3D, "Regenerating atlas (empty: %s). Dpi scale (changed: %s): %0.2f (invalidate=%d)",
			g_cachedUIAtlasImage.IsEmpty() ? "true" : "false", dpiScale != g_cachedDpiScale ? "true" : "false", dpiScale, invalidate);

		g_cachedUIAtlasImage.clear();
		if (!GenerateUIAtlasImage(atlas, dpiScale, &g_cachedUIAtlasImage, draw->GetDeviceCaps().maxTextureSize, g_uiImageIDs, ARRAY_SIZE(g_uiImageIDs))) {
			ERROR_LOG(Log::G3D, "Failed to generate UI atlas!");
			return nullptr;
		}
	}

	g_cachedDpiScale = dpiScale;

	// Create the texture.
	Draw::TextureDesc desc{};
	desc.width = g_cachedUIAtlasImage.width();
	desc.height = g_cachedUIAtlasImage.height();
	desc.depth = 1;
	desc.mipLevels = 1;
	desc.format = Draw::DataFormat::R8G8B8A8_UNORM;
	desc.type = Draw::TextureType::LINEAR2D;
	desc.initData.push_back((const u8 *)g_cachedUIAtlasImage.data());
	desc.tag = "UIAtlas";
	return draw->CreateTexture(desc);
}

static void LoadAtlasMetadata(Atlas &metadata, const char *filename) {
	size_t atlas_data_size = 0;
	const uint8_t *atlas_data = g_VFS.ReadFile(filename, &atlas_data_size);
	bool load_success = atlas_data != nullptr && metadata.LoadMeta(atlas_data, atlas_data_size);
	if (!load_success) {
		ERROR_LOG(Log::G3D, "Failed to load %s - graphics may be broken", filename);
		// Stumble along with broken visuals instead of dying...
	}
	delete[] atlas_data;
}

AtlasData AtlasProvider(Draw::DrawContext *draw, AtlasChoice atlas, float dpiScale, bool invalidate) {
	// Clamp the dpiScale to sane values. Might increase the range later.
	dpiScale = std::clamp(dpiScale, 0.5f, 4.0f);

	switch (atlas) {
	case AtlasChoice::General:
	{
		// Generate the atlas from scratch.
		Draw::Texture *tex = GenerateUIAtlas(draw, &ui_atlas, dpiScale, invalidate);
		return {&ui_atlas, tex};
	}
	case AtlasChoice::Font:
	{
		Draw::Texture *fontTexture = nullptr;
#if PPSSPP_PLATFORM(WINDOWS) || PPSSPP_PLATFORM(ANDROID) || PPSSPP_PLATFORM(MAC) || PPSSPP_PLATFORM(IOS)
		// Load the smaller ascii font only, like on Android. For debug ui etc.
		// NOTE: We better be sure here that the correct metadata is loaded..
		LoadAtlasMetadata(font_atlas, "asciifont_atlas.meta");
		fontTexture = CreateTextureFromFile(draw, "asciifont_atlas.zim", ImageFileType::ZIM, false);
		if (!fontTexture) {
			WARN_LOG(Log::System, "Failed to load font_atlas.zim or asciifont_atlas.zim");
		}
#else
		// Load the full font texture.
		LoadAtlasMetadata(font_atlas, "font_atlas.meta");
		fontTexture = CreateTextureFromFile(draw, "font_atlas.zim", ImageFileType::ZIM, false);
#endif
		return {
			&font_atlas,
			fontTexture,
		};
	}
	default:
		return {};
	};
}
