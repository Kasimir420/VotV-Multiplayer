#pragma once

#include <filesystem>
#include <optional>
#include <string>

namespace voidrelay {

// Returns lowercase SHA-256, or no value if the file could not be verified.
std::optional<std::string> FileSha256(const std::filesystem::path& path);

}  // namespace voidrelay
