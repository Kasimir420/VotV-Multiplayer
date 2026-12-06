#pragma once

#include "session_admission.h"

#include <chrono>
#include <functional>

namespace voidrelay::session {

using Channel = std::uint64_t;
using Clock = std::chrono::steady_clock;
inline constexpr auto reconnectWindow = std::chrono::seconds(30);

struct Offer {
    Refusal refusal = Refusal::HostUnavailable;
    unsigned slot = 0;
    SessionId reconnect{};
};

struct SeatResult {
    Offer offer;
    Channel superseded = 0;
};

struct AuthenticatedPeer {
    Channel channel;
    SessionId identity;
};

// One host event loop owns this object. Acknowledgment must not dispatch another
// host operation. The transport supplies the handle and verified peer identity.
// A Join frame never supplies either.
class HostSession {
public:
    static std::optional<HostSession> Create(unsigned playerLimit) noexcept;
    HostSession(const HostSession&) = delete;
    HostSession& operator=(const HostSession&) = delete;
    HostSession(HostSession&&) = default;
    HostSession& operator=(HostSession&&) = delete;

    [[nodiscard]] const SessionId& Id() const noexcept { return policy_.Id(); }
    [[nodiscard]] const SessionId& LobbyId() const noexcept { return lobby_; }

    [[nodiscard]] SeatResult Join(const JoinRequest& request, const AuthenticatedPeer& peer,
        bool hostApproved, const SessionId& reconnect, Clock::time_point now,
        const SessionId& lobby,
        const std::function<bool(const Offer&)>& acknowledge);

    void Disconnect(Channel channel, Clock::time_point now) noexcept;
    void Leave(Channel channel) noexcept;

private:
    struct Seat {
        Channel channel = 0;
        SessionId identity{};
        SessionId reconnect{};
        Clock::time_point expires{};
    };

    HostSession(AdmissionPolicy policy, SessionId lobby) noexcept : policy_(policy), lobby_(lobby) {}
    void Expire(Clock::time_point now) noexcept;

    AdmissionPolicy policy_;
    SessionId lobby_;
    std::array<Seat, maximumPlayers - 1> seats_{};
};

}  // namespace voidrelay::session
