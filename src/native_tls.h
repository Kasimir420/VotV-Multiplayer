#pragma once

#include "session_admission.h"

#define WIN32_LEAN_AND_MEAN
#include <winsock2.h>
#include <windows.h>
#include <wincrypt.h>
#define SECURITY_WIN32
#include <security.h>
#include <schannel.h>

#include <span>
#include <vector>

namespace voidrelay::session {

// The caller owns the connected socket and both local certificate contexts.
class NativeTls {
public:
    explicit NativeTls(SOCKET socket) noexcept;
    ~NativeTls();
    NativeTls(const NativeTls&) = delete;
    NativeTls& operator=(const NativeTls&) = delete;

    [[nodiscard]] bool Authenticate(bool host, PCCERT_CONTEXT local, PCCERT_CONTEXT root,
        const SessionId& expected, const wchar_t* expectedName);
    [[nodiscard]] bool Write(std::span<const std::uint8_t> bytes);
    [[nodiscard]] bool Read(std::span<std::uint8_t> bytes);
    [[nodiscard]] const SessionId& Peer() const noexcept { return peer_; }

private:
    [[nodiscard]] bool Receive();
    [[nodiscard]] bool Send(std::span<const std::uint8_t> bytes);
    [[nodiscard]] bool SetDeadline(int option) const noexcept;

    SOCKET socket_;
    CredHandle credentials_{};
    CtxtHandle context_{};
    SecPkgContext_StreamSizes sizes_{};
    ULONGLONG deadline_ = 0;
    SessionId peer_{};
    std::vector<std::uint8_t> incoming_;
    std::vector<std::uint8_t> plaintext_;
};

}  // namespace voidrelay::session
