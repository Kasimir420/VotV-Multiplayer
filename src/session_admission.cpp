#include "session_admission.h"

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <bcrypt.h>

namespace voidrelay::session {

std::optional<SessionId> GenerateIdentity() noexcept {
    SessionId session{};
    const auto status = BCryptGenRandom(nullptr, session.data(),
        static_cast<ULONG>(session.size()), BCRYPT_USE_SYSTEM_PREFERRED_RNG);
    if (status < 0 || session == SessionId{}) return std::nullopt;
    return session;
}

std::optional<AdmissionPolicy> AdmissionPolicy::Create(unsigned playerLimit) noexcept {
    if (playerLimit == 0 || playerLimit > maximumPlayers) return std::nullopt;
    const auto session = GenerateIdentity();
    if (!session) return std::nullopt;
    return AdmissionPolicy(*session, playerLimit);
}

Refusal AdmissionPolicy::Check(const JoinRequest& request, bool hostApproved,
                               unsigned seatedGuests) const noexcept {
    if (request.protocol != protocolVersion) return Refusal::UnsupportedProtocol;
    if (request.game != targetGame) return Refusal::UnsupportedGame;
    if (request.session != session_) return Refusal::WrongSession;
    if (!hostApproved) return Refusal::HostRefused;
    if (seatedGuests >= playerLimit_ - 1) return Refusal::Full;
    return Refusal::None;
}

}  // namespace voidrelay::session
