#include "native_session.h"

#include <algorithm>
#include <memory>

namespace {
using namespace voidrelay::session;
constexpr std::array<std::uint8_t, 1> committed{1};
constexpr std::array<std::uint8_t, 4> directoryQuery{'V', 'R', 'Q', '1'};

bool JoinFrameOnWire(NativeTls& tls, const wire::JoinFrame& frame, wire::OfferFrame& response) {
    wire::OfferFrame received{};
    if (!tls.Write(frame) || !tls.Read(received)) return false;
    const auto offer = wire::DecodeOffer(received);
    if (!offer) return false;
    if (offer->refusal != Refusal::None) {
        response = received;
        return false;
    }
    std::array<std::uint8_t, 1> confirmation{};
    if (!tls.Write(offer->reconnect) || !tls.Read(confirmation) || confirmation != committed) return false;
    response = received;
    return true;
}

bool ReadJoin(NativeTls& tls, const HostSession& host, wire::JoinFrame& frame, bool allowLobby) {
    std::array<std::uint8_t, 4> prefix{};
    if (!tls.Read(prefix)) return false;
    if (prefix == directoryQuery) {
        // This lookup is available only inside the same pinned TLS channel as Join.
        const auto lobby = allowLobby ? host.LobbyId() : SessionId{};
        return tls.Write(host.Id()) && tls.Write(lobby) && tls.Read(frame);
    }
    std::ranges::copy(prefix, frame.begin());
    return tls.Read(std::span(frame).subspan(prefix.size()));
}
}

// The network adapter is opt-in. The bootstrap never creates a socket.
// Callers provide blocking connected sockets, trusted certificate contexts and
// the expected peer pin from local configuration, outside the Join frame.
extern "C" __declspec(dllexport) HostSession* vr_p1_create(unsigned limit,
    SessionId* session, SessionId* lobby) noexcept {
    try {
        if (!session || !lobby) return nullptr;
        auto host = HostSession::Create(limit);
        if (!host) return nullptr;
        auto result = std::make_unique<HostSession>(std::move(*host));
        *session = result->Id();
        *lobby = result->LobbyId();
        return result.release();
    } catch (...) {
        return nullptr;
    }
}

extern "C" __declspec(dllexport) void vr_p1_destroy(HostSession* host) noexcept {
    delete host;
}

extern "C" __declspec(dllexport) void vr_p1_close_link(NativeTls* link) noexcept {
    delete link;
}

extern "C" __declspec(dllexport) void vr_p1_disconnect(HostSession* host, Channel channel,
    int deliberate) noexcept {
    if (!host) return;
    if (deliberate) host->Leave(channel);
    else host->Disconnect(channel, Clock::now());
}

namespace {
NativeTls* AcceptRoute(HostSession* host, SOCKET socket,
    Channel channel, int approved, PCCERT_CONTEXT local, PCCERT_CONTEXT root,
    const SessionId* expectedClient, Channel* superseded, bool allowLobby) noexcept {
    try {
        if (!host || !expectedClient || !superseded || channel == 0) return nullptr;
        *superseded = 0;
        auto tls = std::make_unique<NativeTls>(socket);
        if (!tls->Authenticate(true, local, root, *expectedClient, nullptr)) return nullptr;
        wire::JoinFrame frame{};
        if (!ReadJoin(*tls, *host, frame, allowLobby)) return nullptr;
        const auto join = wire::DecodeJoin(frame);
        if (!join) return nullptr;
        if (!allowLobby && join->lobby != SessionId{}) {
            static_cast<void>(tls->Write(wire::EncodeOffer({Refusal::WrongLobby})));
            return nullptr;
        }
        const auto result = host->Join(join->request, {channel, tls->Peer()}, approved != 0,
            join->reconnect, Clock::now(), join->lobby, [&](const Offer& offer) {
                SessionId receipt{};
                return tls->Write(wire::EncodeOffer(offer)) && tls->Read(receipt)
                    && receipt == offer.reconnect && tls->Write(committed);
            });
        if (result.offer.refusal != Refusal::None) {
            if (result.offer.refusal != Refusal::DeliveryFailed) {
                static_cast<void>(tls->Write(wire::EncodeOffer(result.offer)));
            }
            return nullptr;
        }
        *superseded = result.superseded;
        return tls.release();
    } catch (...) {
        return nullptr;
    }
}
}  // namespace

extern "C" __declspec(dllexport) NativeTls* vr_p1_accept(HostSession* host, SOCKET socket,
    Channel channel, int approved, PCCERT_CONTEXT local, PCCERT_CONTEXT root,
    const SessionId* expectedClient, Channel* superseded) noexcept {
    return AcceptRoute(host, socket, channel, approved, local, root, expectedClient, superseded, true);
}

extern "C" __declspec(dllexport) NativeTls* vr_p1_accept_direct(HostSession* host, SOCKET socket,
    Channel channel, int approved, PCCERT_CONTEXT local, PCCERT_CONTEXT root,
    const SessionId* expectedClient, Channel* superseded) noexcept {
    return AcceptRoute(host, socket, channel, approved, local, root, expectedClient, superseded, false);
}

extern "C" __declspec(dllexport) NativeTls* vr_p1_connect(SOCKET socket, PCCERT_CONTEXT local,
    PCCERT_CONTEXT root, const SessionId* expectedHost, const wchar_t* name,
    const wire::JoinFrame* join, wire::OfferFrame* response) noexcept {
    try {
        if (!join || !response || !expectedHost) return nullptr;
        response->fill(0);
        if (!wire::DecodeJoin(*join)) return nullptr;
        auto tls = std::make_unique<NativeTls>(socket);
        if (!tls->Authenticate(false, local, root, *expectedHost, name)
            || !JoinFrameOnWire(*tls, *join, *response)) return nullptr;
        return tls.release();
    } catch (...) {
        return nullptr;
    }
}

extern "C" __declspec(dllexport) NativeTls* vr_p1_connect_route(SOCKET socket, PCCERT_CONTEXT local,
    PCCERT_CONTEXT root, const SessionId* expectedHost, const wchar_t* name, int lobby,
    const SessionId* reconnect, wire::OfferFrame* response) noexcept {
    try {
        if (!expectedHost || !reconnect || !response) return nullptr;
        response->fill(0);
        auto tls = std::make_unique<NativeTls>(socket);
        SessionId session{};
        SessionId selectedLobby{};
        if (!tls->Authenticate(false, local, root, *expectedHost, name) || !tls->Write(directoryQuery)
            || !tls->Read(session) || !tls->Read(selectedLobby)
            || session == SessionId{} || (lobby && selectedLobby == SessionId{})) return nullptr;
        const auto frame = wire::EncodeJoin({{protocolVersion, targetGame, session},
            lobby ? selectedLobby : SessionId{}, *reconnect});
        if (!frame || !JoinFrameOnWire(*tls, *frame, *response)) return nullptr;
        return tls.release();
    } catch (...) {
        return nullptr;
    }
}
