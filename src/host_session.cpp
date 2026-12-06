#include "host_session.h"

#include <algorithm>

namespace voidrelay::session {
namespace {

bool SameCredential(const SessionId& expected, const SessionId& offered) noexcept {
    unsigned difference = 0;
    for (std::size_t i = 0; i < expected.size(); ++i) {
        difference |= static_cast<unsigned>(expected[i] ^ offered[i]);
    }
    return difference == 0;
}

SeatResult Refuse(Refusal reason) noexcept {
    return {Offer{reason}, 0};
}

}  // namespace

std::optional<HostSession> HostSession::Create(unsigned playerLimit) noexcept {
    const auto policy = AdmissionPolicy::Create(playerLimit);
    if (!policy) return std::nullopt;
    const auto lobby = GenerateIdentity();
    if (!lobby) return std::nullopt;
    return HostSession(*policy, *lobby);
}

void HostSession::Expire(Clock::time_point now) noexcept {
    for (auto& seat : seats_) {
        if (seat.channel == 0 && seat.expires <= now) seat = {};
    }
}

SeatResult HostSession::Join(const JoinRequest& request, const AuthenticatedPeer& peer,
    bool hostApproved, const SessionId& reconnect, Clock::time_point now,
    const SessionId& lobby,
    const std::function<bool(const Offer&)>& acknowledge) {
    if (peer.channel == 0 || peer.identity == SessionId{}) return Refuse(Refusal::Unauthenticated);
    Expire(now);
    const auto active = [](const Seat& seat) { return seat.reconnect != SessionId{}; };
    const bool resuming = reconnect != SessionId{};
    const auto prior = resuming ? std::find_if(seats_.begin(), seats_.end(), [&](const Seat& seat) {
        return active(seat) && seat.identity == peer.identity && SameCredential(seat.reconnect, reconnect);
    }) : seats_.end();
    const auto occupied = static_cast<unsigned>(std::count_if(seats_.begin(), seats_.end(), active));
    const auto checked = policy_.Check(request, hostApproved, occupied - (prior != seats_.end()));
    if (checked != Refusal::None) return Refuse(checked);
    if (lobby != SessionId{} && lobby != lobby_) return Refuse(Refusal::WrongLobby);

    if (std::any_of(seats_.begin(), seats_.end(), [&](const Seat& seat) {
        return seat.channel == peer.channel;
    })) {
        return Refuse(Refusal::ChannelInUse);
    }
    if (resuming && prior == seats_.end()) return Refuse(Refusal::InvalidReconnect);
    if (!resuming && std::any_of(seats_.begin(), seats_.end(), [&](const Seat& seat) {
        return active(seat) && seat.identity == peer.identity;
    })) {
        return Refuse(Refusal::PeerAlreadySeated);
    }

    const auto seat = resuming ? prior : std::find_if_not(seats_.begin(), seats_.end(), active);
    if (seat == seats_.end()) return Refuse(Refusal::Full);
    const auto credential = GenerateIdentity();
    if (!credential) return Refuse(Refusal::HostUnavailable);

    Offer offer{Refusal::None, static_cast<unsigned>(seat - seats_.begin()) + 1, *credential};
    if (!acknowledge || !acknowledge(offer)) return Refuse(Refusal::DeliveryFailed);

    const auto superseded = seat->channel;
    *seat = Seat{peer.channel, peer.identity, *credential, {}};
    return {offer, superseded};
}

void HostSession::Disconnect(Channel channel, Clock::time_point now) noexcept {
    if (channel == 0) return;
    for (auto& seat : seats_) {
        if (seat.channel != channel) continue;
        seat.channel = 0;
        seat.expires = now + reconnectWindow;
        return;
    }
}

void HostSession::Leave(Channel channel) noexcept {
    if (channel == 0) return;
    for (auto& seat : seats_) {
        if (seat.channel != channel) continue;
        seat = {};
        return;
    }
}

}  // namespace voidrelay::session
