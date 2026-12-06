#include "fingerprint.h"
#include "build_version.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include <bit>
#include <fstream>
#include <iostream>
#include <iterator>

int wmain(int argc, wchar_t** argv) {
    namespace fs = std::filesystem;
    if (argc != 2) return 1;

    const auto directory = fs::temp_directory_path()
        / (L"VoidRelay-ctest-" + std::to_wstring(GetCurrentProcessId()));
    if (!fs::create_directory(directory)) return 1;
    const auto fixture = directory / "sha-fixture";
    std::ofstream(fixture, std::ios::binary) << "abc";
    const auto hash = voidrelay::FileSha256(fixture);
    if (hash != "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad") {
        std::cerr << "SHA-256 fixture mismatch\n";
        return 1;
    }
    if (voidrelay::FileSha256(directory / "missing")) return 1;

    const auto dll = directory / "main.dll";
    fs::copy_file(argv[1], dll);
    const auto module = LoadLibraryW(dll.c_str());
    if (!module) return 1;
    const auto start = std::bit_cast<void* (*)()>(GetProcAddress(module, "start_mod"));
    const auto uninstall = std::bit_cast<void (*)(void*)>(GetProcAddress(module, "uninstall_mod"));
    const auto menuGate = std::bit_cast<int (*)(void*)>(GetProcAddress(module, VOIDRELAY_MENU_ENTRY_NAME));
    if (!start || !uninstall || !menuGate || menuGate(nullptr) != 0
        || start() != nullptr || menuGate(nullptr) != 0) {
        std::cerr << "Non-game process or its menu was not refused\n";
        return 1;
    }
    uninstall(nullptr);
    FreeLibrary(module);

    std::ifstream log(directory / "VoidRelay-bootstrap.log");
    const std::string content((std::istreambuf_iterator<char>(log)), {});
    if (content.find("version=" VOIDRELAY_BUILD_VERSION " status=\"" VOIDRELAY_BUILD_STATUS "\"") == std::string::npos
        || content.find("rejected reason=unsupported_executable") == std::string::npos
        || content.find("initialized game=") != std::string::npos) {
        std::cerr << "Expected refusal log without initialization\n";
        return 1;
    }
    std::cout << "SHA-256 fixture, absent file, DLL exports, native/menu refusal and version log passed.\n";
    return 0;
}
