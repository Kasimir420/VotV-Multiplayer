#include "native_tls.h"
#include "session_wire.h"

#include <memory>

namespace {
using namespace voidrelay::session;
constexpr std::array<std::uint8_t, 1> committed{1};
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

extern "C" __declspec(dllexport) NativeTls* vr_p1_accept(HostSession* host, SOCKET socket,
    Channel channel, int approved, PCCERT_CONTEXT local, PCCERT_CONTEXT root,
    const SessionId* expectedClient, Channel* superseded) noexcept {
    try {
        if (!host || !expectedClient || !superseded || channel == 0) return nullptr;
        *superseded = 0;
        auto tls = std::make_unique<NativeTls>(socket);
        if (!tls->Authenticate(true, local, root, *expectedClient, nullptr)) return nullptr;
        wire::JoinFrame frame{};
        if (!tls->Read(frame)) return nullptr;
        const auto join = wire::DecodeJoin(frame);
        if (!join) return nullptr;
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

extern "C" __declspec(dllexport) NativeTls* vr_p1_connect(SOCKET socket, PCCERT_CONTEXT local,
    PCCERT_CONTEXT root, const SessionId* expectedHost, const wchar_t* name,
    const wire::JoinFrame* join, wire::OfferFrame* response) noexcept {
    try {
        if (!join || !response || !expectedHost) return nullptr;
        response->fill(0);
        if (!wire::DecodeJoin(*join)) return nullptr;
        auto tls = std::make_unique<NativeTls>(socket);
        wire::OfferFrame received{};
        if (!tls->Authenticate(false, local, root, *expectedHost, name)
            || !tls->Write(*join) || !tls->Read(received)) return nullptr;
        const auto offer = wire::DecodeOffer(received);
        if (!offer) return nullptr;
        if (offer->refusal != Refusal::None) {
            *response = received;
            return nullptr;
        }
        std::array<std::uint8_t, 1> confirmation{};
        if (!tls->Write(offer->reconnect) || !tls->Read(confirmation)
            || confirmation != committed) return nullptr;
        *response = received;
        return tls.release();
    } catch (...) {
        return nullptr;
    }
}
