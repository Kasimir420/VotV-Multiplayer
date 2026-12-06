#pragma once

#include <array>
#include <cstdint>
#include <optional>
#include <string_view>

namespace voidrelay::session {

inline constexpr std::uint32_t protocolVersion = 1;
inline constexpr std::string_view targetGame = "0.10.0_2";
inline constexpr unsigned maximumPlayers = 8;

using SessionId = std::array<std::uint8_t, 32>;
[[nodiscard]] std::optional<SessionId> GenerateIdentity() noexcept;

struct JoinRequest {
    std::uint32_t protocol;
    std::string_view game;
    SessionId session;
};

enum class Refusal : std::uint8_t {
    None = 0,
    UnsupportedProtocol = 1,
    UnsupportedGame = 2,
    WrongSession = 3,
    HostRefused = 4,
    Full = 5,
    InvalidReconnect = 6,
    ChannelInUse = 7,
    DeliveryFailed = 8,
    HostUnavailable = 9,
    WrongLobby = 10,
    Unauthenticated = 11,
    PeerAlreadySeated = 12,
};

// Each transport supplies the same host state. The local host occupies one slot.
class AdmissionPolicy {
public:
    static std::optional<AdmissionPolicy> Create(unsigned playerLimit) noexcept;

    [[nodiscard]] const SessionId& Id() const noexcept { return session_; }
    [[nodiscard]] Refusal Check(const JoinRequest& request, bool hostApproved,
                                unsigned seatedGuests) const noexcept;

private:
    AdmissionPolicy(SessionId session, unsigned playerLimit) noexcept
        : session_(session), playerLimit_(playerLimit) {}

    SessionId session_;
    unsigned playerLimit_;
};

}  // namespace voidrelay::session
