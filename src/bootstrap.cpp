#include "fingerprint.h"
#include "build_version.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include <array>
#include <cstdio>
#include <cstring>

namespace {

constexpr char gameExeSha[] = "5e690d8f62fe6ce5b9d46815dd05ced45e52a4f110e91f0b6248bbacbe96f6cc";
constexpr char gamePakSha[] = "4ab1a550dabd65bd14111ab70140b0545c2633e3c68f6be19e6bb70cad88e53e";
constexpr char loaderSha[] = "3843d81a8280096b0de3c750eebf15507e374c250dc551cbf07e7be7acc1e2ba";

HMODULE selfModule = nullptr;
HANDLE logFile = INVALID_HANDLE_VALUE;
volatile LONG active = 0;

void WriteLog(const char* line, DWORD size) noexcept {
    if (logFile == INVALID_HANDLE_VALUE) return;
    DWORD written = 0;
    WriteFile(logFile, line, size, &written, nullptr);
}

void Log(const char* message) noexcept {
    char line[384]{};
    SYSTEMTIME time{};
    GetSystemTime(&time);
    const int size = std::snprintf(line, sizeof(line),
        "%04u-%02u-%02uT%02u:%02u:%02uZ pid=%lu %s\r\n",
        static_cast<unsigned>(time.wYear), static_cast<unsigned>(time.wMonth),
        static_cast<unsigned>(time.wDay), static_cast<unsigned>(time.wHour),
        static_cast<unsigned>(time.wMinute), static_cast<unsigned>(time.wSecond),
        GetCurrentProcessId(), message);
    if (size > 0 && size < static_cast<int>(sizeof(line))) {
        WriteLog(line, static_cast<DWORD>(size));
    }
}

std::filesystem::path ModulePath(HMODULE module) {
    std::array<wchar_t, 32768> path{};
    const auto size = GetModuleFileNameW(module, path.data(), static_cast<DWORD>(path.size()));
    if (size == 0 || size >= path.size()) return {};
    return path.data();
}

// Audited UE4SS v4.0.0 Windows-x64 legacy virtual surface. No gameplay or
// newer event callbacks are registered. See docs/P0-03-BUILD-BOOTSTRAP.md.
using Callback = void (*)(void*) noexcept;

void IgnoreCallback(void*) noexcept {}

void UnrealReady(void*) noexcept {
    if (InterlockedCompareExchange(&active, 1, 1) == 1) {
        Log("unreal_ready");
    }
}

constexpr auto MakeCallbacks() {
    std::array<Callback, 16> callbacks{};
    callbacks.fill(IgnoreCallback);
    callbacks[2] = UnrealReady;
    return callbacks;
}

constexpr auto callbacks = MakeCallbacks();
struct LoaderObject { const Callback* vptr; };
LoaderObject mod{callbacks.data()};

bool CheckFile(const std::filesystem::path& path, const char* sha,
               const char* unreadable, const char* mismatch) {
    const auto observed = voidrelay::FileSha256(path);
    if (!observed) {
        Log(unreadable);
        return false;
    }
    if (*observed != sha) {
        Log(mismatch);
        return false;
    }
    return true;
}

}  // namespace

extern "C" __declspec(dllexport) void* start_mod() noexcept {
    try {
        if (InterlockedCompareExchange(&active, 1, 1) == 1) return &mod;

        const auto directory = ModulePath(selfModule).parent_path();
        if (directory.empty()) return nullptr;
        if (logFile == INVALID_HANDLE_VALUE) {
            logFile = CreateFileW((directory / L"VoidRelay-bootstrap.log").c_str(),
                FILE_APPEND_DATA, FILE_SHARE_READ | FILE_SHARE_WRITE, nullptr,
                OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
        }
        if (logFile == INVALID_HANDLE_VALUE) {
            OutputDebugStringW(L"VoidRelay: could not open bootstrap log; refusing startup.\n");
            return nullptr;
        }

        Log("start_request build=" VOIDRELAY_BUILD_ID " version=" VOIDRELAY_BUILD_VERSION
            " status=\"" VOIDRELAY_BUILD_STATUS "\" target=0.10.0_2");
        const auto exe = ModulePath(nullptr);
        if (exe.empty() || _wcsicmp(exe.filename().c_str(), L"VotV-Win64-Shipping.exe") != 0) {
            Log("rejected reason=unsupported_executable expected=VotV-Win64-Shipping.exe");
            return nullptr;
        }
        if (!CheckFile(exe, gameExeSha, "rejected reason=unreadable_game_exe",
                       "rejected reason=unsupported_game_exe expected=0.10.0_2")) {
            return nullptr;
        }

        const HMODULE loader = GetModuleHandleW(L"UE4SS.dll");
        if (!loader) {
            Log("rejected reason=ue4ss_not_loaded expected=4.0.0");
            return nullptr;
        }
        if (!CheckFile(ModulePath(loader), loaderSha, "rejected reason=unreadable_ue4ss",
                       "rejected reason=unsupported_ue4ss expected=4.0.0")) {
            return nullptr;
        }

        Log("checking_base_pak_sha256");
        const auto pak = exe.parent_path().parent_path().parent_path()
            / L"Content" / L"Paks" / L"VotV-WindowsNoEditor.pak";
        if (!CheckFile(pak, gamePakSha, "rejected reason=unreadable_base_pak",
                       "rejected reason=unsupported_base_pak expected=0.10.0_2")) {
            return nullptr;
        }

        const auto menu = directory.parent_path().parent_path() / L"VoidRelayMenu";
        std::error_code fileError;
        if (!std::filesystem::is_regular_file(menu / L"scripts" / L"main.lua", fileError)
            || !std::filesystem::is_regular_file(menu / L"enabled.txt", fileError)) {
            Log("menu_unavailable reason=missing_menu_files install_both_artifact_mod_folders");
        }
        InterlockedExchange(&active, 1);
        Log("initialized game=0.10.0_2 loader=4.0.0");
        return &mod;
    } catch (...) {
        Log("rejected reason=bootstrap_error");
        return nullptr;
    }
}

extern "C" __declspec(dllexport) void uninstall_mod(void* instance) noexcept {
    if (instance == &mod && InterlockedExchange(&active, 0) == 1) {
        Log("deinitialized reason=loader_uninstall");
    }
}

// Lua calls this version-specific entry point with one true argument. Returning
// one value forwards that argument. Returning zero provides no result.
extern "C" __declspec(dllexport) int VOIDRELAY_MENU_ENTRY(void*) noexcept {
    return InterlockedCompareExchange(&active, 1, 1) == 1;
}

BOOL WINAPI DllMain(HINSTANCE instance, DWORD reason, LPVOID reserved) {
    if (reason == DLL_PROCESS_ATTACH) {
        selfModule = instance;
    } else if (reason == DLL_PROCESS_DETACH && logFile != INVALID_HANDLE_VALUE) {
        // Use only the already opened file and Win32 primitives during detach.
        if (InterlockedExchange(&active, 0) == 1) {
            constexpr char processExit[] = "deinitialized reason=process_exit\r\n";
            constexpr char libraryUnload[] = "deinitialized reason=library_unload\r\n";
            if (reserved) {
                WriteLog(processExit, sizeof(processExit) - 1);
            } else {
                WriteLog(libraryUnload, sizeof(libraryUnload) - 1);
            }
        }
        CloseHandle(logFile);
    }
    return TRUE;
}
