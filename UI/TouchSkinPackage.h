// Copyright (c) 2026 PPSSPP fork contributors.
//
// Validates and reads the manifest and PNG assets of an external touch skin ZIP.
// This header intentionally does not install files or create GPU textures.

#pragma once

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdlib>
#include <map>
#include <set>
#include <string>
#include <vector>

#include "Common/Data/Format/JSONReader.h"
#include "Common/Data/Format/PNGLoad.h"
#include "Common/File/FileUtil.h"
#include "Common/File/Path.h"
#include "ext/libzip/zip.h"

namespace TouchSkin {

static constexpr size_t MAX_ENTRIES = 64;
static constexpr size_t MAX_MANIFEST_SIZE = 256 * 1024;
static constexpr size_t MAX_PNG_SIZE = 8 * 1024 * 1024;
static constexpr size_t MAX_TOTAL_SIZE = 32 * 1024 * 1024;
static constexpr int MAX_IMAGE_DIMENSION = 2048;

struct Package {
	std::string id;
	std::string name;
	std::string author;
	std::string description;
	std::map<std::string, std::vector<uint8_t>> pngFiles;
};

inline bool IsSafeRelativePath(const std::string &path) {
	if (path.empty() || path[0] == '/' || path[0] == '\\' || path.find('\\') != std::string::npos)
		return false;
	if (path.size() >= 2 && std::isalpha((unsigned char)path[0]) && path[1] == ':')
		return false;
	size_t start = 0;
	while (start <= path.size()) {
		size_t end = path.find('/', start);
		if (end == std::string::npos)
			end = path.size();
		std::string part = path.substr(start, end - start);
		if (part.empty() || part == "." || part == "..")
			return false;
		if (end == path.size())
			break;
		start = end + 1;
	}
	return true;
}

inline bool ReadEntry(zip_t *archive, zip_uint64_t index, size_t expectedSize, std::vector<uint8_t> *out) {
	zip_file_t *file = zip_fopen_index(archive, index, ZIP_FL_UNCHANGED);
	if (!file)
		return false;
	out->assign(expectedSize, 0);
	size_t offset = 0;
	while (offset < expectedSize) {
		zip_int64_t n = zip_fread(file, out->data() + offset, expectedSize - offset);
		if (n <= 0) {
			zip_fclose(file);
			out->clear();
			return false;
		}
		offset += (size_t)n;
	}
	char extra;
	zip_int64_t extraBytes = zip_fread(file, &extra, 1);
	bool ok = extraBytes == 0;
	zip_fclose(file);
	if (!ok)
		out->clear();
	return ok;
}

inline bool ValidSkinId(const std::string &id) {
	if (id.empty() || id.size() > 64)
		return false;
	for (unsigned char c : id) {
		if (!(std::isalnum(c) || c == '-' || c == '_' || c == '.'))
			return false;
	}
	return id != "." && id != "..";
}

inline bool LoadPackageFromData(const uint8_t *zipData, size_t zipSize, Package *package, std::string *error) {
	auto fail = [&](const char *message) {
		if (error)
			*error = message;
		return false;
	};
	if (error)
		error->clear();
	if (!package)
		return fail("Invalid package output.");

	if (!zipData || zipSize == 0 || zipSize > MAX_TOTAL_SIZE)
		return fail("Skin ZIP is empty or exceeds the compressed package limit.");

	zip_error_t zipError;
	zip_error_init(&zipError);
	zip_source_t *source = zip_source_buffer_create(zipData, (zip_uint64_t)zipSize, 0, &zipError);
	if (!source) {
		zip_error_fini(&zipError);
		return fail("Cannot create an in-memory ZIP source.");
	}
	zip_t *archive = zip_open_from_source(source, ZIP_RDONLY | ZIP_CHECKCONS, &zipError);
	if (!archive) {
		zip_source_free(source);
		zip_error_fini(&zipError);
		return fail("Cannot open skin ZIP.");
	}
	zip_error_fini(&zipError);

	Package parsed;
	bool ok = false;
	do {
		zip_int64_t count = zip_get_num_entries(archive, ZIP_FL_UNCHANGED);
		if (count < 1 || count > (zip_int64_t)MAX_ENTRIES) {
			if (error) *error = "ZIP entry count is outside the allowed limit.";
			break;
		}

		std::map<std::string, zip_uint64_t> entries;
		size_t totalSize = 0;
		for (zip_uint64_t i = 0; i < (zip_uint64_t)count; ++i) {
			zip_stat_t st{};
			zip_stat_init(&st);
			if (zip_stat_index(archive, i, ZIP_FL_UNCHANGED, &st) != 0 ||
				!(st.valid & ZIP_STAT_NAME) || !(st.valid & ZIP_STAT_SIZE) ||
				!(st.valid & ZIP_STAT_ENCRYPTION_METHOD) || st.encryption_method != 0) {
				if (error) *error = "ZIP contains an unreadable or encrypted entry.";
				break;
			}
			std::string name = st.name ? st.name : "";
			// ZIPs commonly contain explicit directory records with a trailing slash.
			bool directory = !name.empty() && name.back() == '/';
			if (directory)
				name.pop_back();
			if (!IsSafeRelativePath(name)) {
				if (error) *error = "ZIP contains an unsafe file path.";
				break;
			}
			std::string entryKey = directory ? name + "/" : name;
			if (!entries.emplace(entryKey, i).second) {
				if (error) *error = "ZIP contains duplicate file paths.";
				break;
			}
			if (st.size > MAX_TOTAL_SIZE || totalSize > MAX_TOTAL_SIZE - (size_t)st.size) {
				if (error) *error = "ZIP uncompressed data exceeds the package limit.";
				break;
			}
			totalSize += (size_t)st.size;
		}
		if (entries.size() != (size_t)count)
			break;

		auto manifestIt = entries.find("skin.json");
		if (manifestIt == entries.end()) {
			if (error) *error = "skin.json must be located at the ZIP root.";
			break;
		}
		zip_stat_t manifestStat{};
		zip_stat_init(&manifestStat);
		if (zip_stat_index(archive, manifestIt->second, ZIP_FL_UNCHANGED, &manifestStat) != 0 ||
			manifestStat.size == 0 || manifestStat.size > MAX_MANIFEST_SIZE) {
			if (error) *error = "skin.json is empty or too large.";
			break;
		}
		std::vector<uint8_t> manifestData;
		if (!ReadEntry(archive, manifestIt->second, (size_t)manifestStat.size, &manifestData)) {
			if (error) *error = "Cannot read skin.json.";
			break;
		}
		json::JsonReader reader((const char *)manifestData.data(), manifestData.size());
		if (!reader.ok()) {
			if (error) *error = "skin.json is not valid JSON.";
			break;
		}
		json::JsonGet root = reader.root();
		if (root.getInt("format", 0) != 1 ||
			!root.getString("id", &parsed.id) ||
			!root.getString("name", &parsed.name) ||
			!ValidSkinId(parsed.id) || parsed.name.empty() || parsed.name.size() > 96) {
			if (error) *error = "skin.json has an unsupported format or invalid ID/name.";
			break;
		}
		root.getString("author", &parsed.author);
		root.getString("description", &parsed.description);
		if (root.hasChild("images", JSON_OBJECT)) {
			json::JsonGet images = root.getDict("images");
			static const char *keys[] = {
				"triangle", "circle", "cross", "square", "start", "select", "pause", "fast_forward", "l", "r",
				"dpad", "dpad_line", "dpad_arrow", "analog_base", "analog_base_line", "analog_stick", "analog_stick_line",
				"custom_1", "custom_2", "custom_3", "custom_4", "custom_5", "custom_6",
				"custom_a", "custom_b", "custom_c", "custom_d", "custom_e", "custom_f",
				"custom_gear", "custom_rotate_left", "custom_rotate_right",
				"custom_arrow_left", "custom_arrow_right", "custom_arrow_up", "custom_arrow_down",
				"custom_more"
			};
			for (const char *key : keys) {
				std::string file;
				if (!images.getString(key, &file))
					continue;
				if (!IsSafeRelativePath(file) || file.size() < 5 ||
					file.compare(file.size() - 4, 4, ".png") != 0) {
					if (error) *error = "Manifest contains an invalid PNG path.";
					break;
				}
				auto it = entries.find(file);
				if (it == entries.end()) {
					if (error) *error = "Manifest references a PNG that is missing from the ZIP.";
					break;
				}
				zip_stat_t pngStat{};
				zip_stat_init(&pngStat);
				if (zip_stat_index(archive, it->second, ZIP_FL_UNCHANGED, &pngStat) != 0 ||
					pngStat.size == 0 || pngStat.size > MAX_PNG_SIZE) {
					if (error) *error = "PNG file is empty or exceeds the size limit.";
					break;
				}
				std::vector<uint8_t> png;
				if (!ReadEntry(archive, it->second, (size_t)pngStat.size, &png)) {
					if (error) *error = "Cannot read a referenced PNG file.";
					break;
				}
				if (png.size() < sizeof(PNGHeaderPeek)) {
					if (error) *error = "Referenced PNG is too small.";
					break;
				}
				const PNGHeaderPeek *header = (const PNGHeaderPeek *)png.data();
				int width = header->Width();
				int height = header->Height();
				if (!header->IsValidPNGHeader() || width < 1 || height < 1 ||
					width > MAX_IMAGE_DIMENSION || height > MAX_IMAGE_DIMENSION) {
					if (error) *error = "PNG dimensions or header are invalid.";
					break;
				}
				int decodedWidth = 0, decodedHeight = 0;
				unsigned char *decoded = nullptr;
				int decodedOk = pngLoadPtr(png.data(), png.size(), &decodedWidth, &decodedHeight, &decoded);
				if (decoded)
					free(decoded);
				if (!decodedOk || decodedWidth != width || decodedHeight != height) {
					if (error) *error = "PNG image data is invalid.";
					break;
				}
				parsed.pngFiles.emplace(key, std::move(png));
			}
			if (error && !error->empty())
				break;
		}
		*package = std::move(parsed);
		ok = true;
	} while (false);

	zip_discard(archive);
	if (!ok && error && error->empty())
		*error = "Skin package validation failed.";
	return ok;
}

// Reads through PPSSPP's Path abstraction, including Android Content URIs,
// then validates the archive from memory without extracting untrusted paths.
inline bool LoadPackageFromZip(const Path &zipPath, Package *package, std::string *error) {
	auto fail = [&](const char *message) {
		if (error)
			*error = message;
		return false;
	};
	if (error)
		error->clear();
	uint64_t fileSize = File::GetFileSize(zipPath);
	if (fileSize == 0 || fileSize > MAX_TOTAL_SIZE)
		return fail("Skin ZIP is empty or exceeds the compressed package limit.");
	size_t dataSize = 0;
	uint8_t *data = File::ReadLocalFile(zipPath, &dataSize);
	if (!data)
		return fail("Cannot read the selected skin ZIP.");
	bool ok = dataSize == fileSize && LoadPackageFromData(data, dataSize, package, error);
	delete[] data;
	return ok;
}

}  // namespace TouchSkin
