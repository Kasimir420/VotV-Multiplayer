#include "host_session.h"

#include <iostream>

namespace {
using namespace voidrelay::session;

bool CheckSeats() {
    auto host = HostSession::Create(8);
    if (!host) return false;
    const JoinRequest correct{protocolVersion, targetGame, host->Id()};
    const JoinRequest wrongGame{protocolVersion, "0.9.0n", host->Id()};
    const auto now = Clock::time_point{};
    const auto ack = [](const Offer&) { return true; };
    const auto fail = [](const Offer&) { return false; };
    const auto add = [&](Channel channel, bool approved, const SessionId& reconnect = {}) {
        return host->Join(correct, channel, approved, reconnect, now, {}, ack);
    };
    if (host->Join(wrongGame, 10, true, {}, now, {}, ack).offer.refusal != Refusal::UnsupportedGame
        || add(10, false).offer.refusal != Refusal::HostRefused
        || host->Join(correct, 10, true, {}, now, {}, fail).offer.refusal != Refusal::DeliveryFailed) {
        return false;
    }

    const auto first = add(10, true);
    if (first.offer.refusal != Refusal::None || first.offer.slot != 1
        || first.offer.reconnect == SessionId{} || add(10, true).offer.refusal != Refusal::ChannelInUse) {
        return false;
    }
    for (unsigned slot = 2; slot < maximumPlayers; ++slot) {
        const auto joined = add(9 + slot, true);
        if (joined.offer.refusal != Refusal::None || joined.offer.slot != slot) return false;
    }
    if (add(30, true).offer.refusal != Refusal::Full
        || add(30, false, first.offer.reconnect).offer.refusal != Refusal::HostRefused
        || host->Join(correct, 30, true, first.offer.reconnect, now, {}, fail).offer.refusal != Refusal::DeliveryFailed) {
        return false;
    }
    const auto replaced = add(30, true, first.offer.reconnect);
    if (replaced.offer.refusal != Refusal::None || replaced.offer.slot != 1
        || replaced.superseded != 10 || replaced.offer.reconnect == first.offer.reconnect) {
        return false;
    }
    host->Leave(10);
    if (add(31, true).offer.refusal != Refusal::Full) return false;

    host->Disconnect(30, now);
    const auto resumed = add(32, true, replaced.offer.reconnect);
    if (resumed.offer.refusal != Refusal::None || resumed.offer.slot != 1 || resumed.superseded != 0) {
        return false;
    }
    host->Disconnect(32, now);
    const auto expired = host->Join(correct, 33, true, resumed.offer.reconnect, now + reconnectWindow, {}, ack);
    if (expired.offer.refusal != Refusal::InvalidReconnect
        || host->Join(correct, 33, true, first.offer.reconnect, now + reconnectWindow, {}, ack).offer.refusal
            != Refusal::InvalidReconnect) {
        return false;
    }
    const auto fresh = host->Join(correct, 33, true, {}, now + reconnectWindow, {}, ack);
    if (fresh.offer.refusal != Refusal::None || fresh.offer.slot != 1) return false;
    host->Leave(33);
    return host->Join(correct, 34, true, fresh.offer.reconnect, now + reconnectWindow, {}, ack).offer.refusal
        == Refusal::InvalidReconnect;
}
}  // namespace

int main() {
    if (!CheckSeats()) {
        std::cerr << "Seat allocation or reconnect regression\n";
        return 1;
    }
    std::cout << "Admission, failed delivery, eight-player cap, reconnect rotation and expiry passed.\n";
}
