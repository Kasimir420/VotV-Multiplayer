#include "session_admission.h"

#include <iostream>
#include <limits>

int main() {
    using namespace voidrelay::session;
    const auto host = AdmissionPolicy::Create(maximumPlayers);
    const auto other = AdmissionPolicy::Create(maximumPlayers);
    const auto small = AdmissionPolicy::Create(3);
    const auto solo = AdmissionPolicy::Create(1);
    if (!host || !other || !small || !solo || host->Id() == other->Id()
        || AdmissionPolicy::Create(0) || AdmissionPolicy::Create(maximumPlayers + 1)) {
        std::cerr << "Session identity or capacity configuration failed\n";
        return 1;
    }

    const JoinRequest correct{protocolVersion, targetGame, host->Id()};
    const JoinRequest wrongProtocol{347, targetGame, host->Id()};
    const JoinRequest wrongGame{protocolVersion, "0.9.0n", host->Id()};
    const JoinRequest wrongSession{protocolVersion, targetGame, other->Id()};
    if (host->Check(correct, true, 0) != Refusal::None
        || host->Check(wrongProtocol, true, 0) != Refusal::UnsupportedProtocol
        || host->Check(wrongGame, true, 0) != Refusal::UnsupportedGame
        || host->Check(wrongSession, true, 0) != Refusal::WrongSession
        || host->Check(correct, false, 0) != Refusal::HostRefused
        || host->Check(correct, true, 6) != Refusal::None
        || host->Check(correct, true, 7) != Refusal::Full
        || host->Check(correct, true, std::numeric_limits<unsigned>::max()) != Refusal::Full
        || small->Check({protocolVersion, targetGame, small->Id()}, true, 1) != Refusal::None
        || small->Check({protocolVersion, targetGame, small->Id()}, true, 2) != Refusal::Full
        || solo->Check({protocolVersion, targetGame, solo->Id()}, true, 0) != Refusal::Full) {
        std::cerr << "P1-01 admission policy returned an unexpected decision\n";
        return 1;
    }

    std::cout << "Protocol, target, host approval, stale identity and host-inclusive capacity passed.\n";
}
