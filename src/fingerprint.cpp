#include "fingerprint.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <bcrypt.h>

#include <array>
#include <fstream>
#include <vector>

namespace voidrelay {
namespace {

struct Sha256Algorithm {
    BCRYPT_ALG_HANDLE handle = nullptr;

    ~Sha256Algorithm() {
        if (handle) BCryptCloseAlgorithmProvider(handle, 0);
    }
};

struct Hash {
    BCRYPT_HASH_HANDLE handle = nullptr;

    ~Hash() {
        if (handle) BCryptDestroyHash(handle);
    }
};

}  // namespace

std::optional<std::string> FileSha256(const std::filesystem::path& path) {
    std::ifstream input(path, std::ios::binary);
    if (!input) return std::nullopt;

    Sha256Algorithm algorithm;
    if (BCryptOpenAlgorithmProvider(&algorithm.handle, BCRYPT_SHA256_ALGORITHM, nullptr, 0) < 0) {
        return std::nullopt;
    }
    Hash hash;
    if (BCryptCreateHash(algorithm.handle, &hash.handle, nullptr, 0, nullptr, 0, 0) < 0) {
        return std::nullopt;
    }

    std::vector<unsigned char> buffer(1024 * 1024);
    while (input.read(reinterpret_cast<char*>(buffer.data()), buffer.size()) || input.gcount() != 0) {
        if (BCryptHashData(hash.handle, buffer.data(), static_cast<ULONG>(input.gcount()), 0) < 0) {
            return std::nullopt;
        }
    }
    if (input.bad() || !input.eof()) return std::nullopt;

    std::array<unsigned char, 32> digest{};
    if (BCryptFinishHash(hash.handle, digest.data(), static_cast<ULONG>(digest.size()), 0) < 0) {
        return std::nullopt;
    }
    constexpr char hex[] = "0123456789abcdef";
    std::string result;
    result.reserve(digest.size() * 2);
    for (const auto byte : digest) {
        result.push_back(hex[byte >> 4]);
        result.push_back(hex[byte & 15]);
    }
    return result;
}

}  // namespace voidrelay
