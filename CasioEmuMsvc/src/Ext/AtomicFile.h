#pragma once
#include <cstddef>
#include <filesystem>
#include <fstream>
#include <system_error>

namespace casioemu {
	// Write to a sibling temp file, then rename over the target, so a kill or a
	// full disk cannot leave a truncated file behind.
	inline bool WriteFileAtomic(const std::filesystem::path& path, const void* data, std::size_t size) {
		auto temp = path;
		temp += ".tmp";
		std::error_code error;
		{
			std::ofstream stream(temp, std::ios::binary | std::ios::trunc);
			stream.write(static_cast<const char*>(data), static_cast<std::streamsize>(size));
			stream.close();
			if (!stream) {
				std::filesystem::remove(temp, error);
				return false;
			}
		}
		std::filesystem::rename(temp, path, error);
		if (error) {
			std::filesystem::remove(temp, error);
			return false;
		}
		return true;
	}
}
