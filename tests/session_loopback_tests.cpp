#define WIN32_LEAN_AND_MEAN
#include <winsock2.h>

#include "session_wire.h"

#include <iostream>
#include <thread>

namespace {
using namespace voidrelay::session;

struct Winsock {
    Winsock() : result(WSAStartup(MAKEWORD(2, 2), &data)) {}
    ~Winsock() { if (result == 0) WSACleanup(); }
    WSADATA data{};
    int result;
};

struct Socket {
    explicit Socket(SOCKET handle) : value(handle) {}
    Socket(const Socket&) = delete;
    Socket& operator=(const Socket&) = delete;
    ~Socket() { if (value != INVALID_SOCKET) closesocket(value); }
    SOCKET value;
};

bool SetTimeouts(SOCKET socket) {
    constexpr DWORD timeoutMs = 2000;
    const auto* value = reinterpret_cast<const char*>(&timeoutMs);
    constexpr int size = sizeof(timeoutMs);
    return setsockopt(socket, SOL_SOCKET, SO_RCVTIMEO, value, size) == 0
        && setsockopt(socket, SOL_SOCKET, SO_SNDTIMEO, value, size) == 0;
}

template<typename Buffer>
bool Send(SOCKET socket, const Buffer& bytes) {
    const auto* data = reinterpret_cast<const char*>(bytes.data());
    int remaining = static_cast<int>(bytes.size());
    while (remaining > 0) {
        const auto count = send(socket, data, remaining, 0);
        if (count <= 0) return false;
        remaining -= count;
        data += count;
    }
    return true;
}

template<typename Buffer>
bool Read(SOCKET socket, Buffer& bytes) {
    auto* data = reinterpret_cast<char*>(bytes.data());
    int remaining = static_cast<int>(bytes.size());
    while (remaining > 0) {
        const auto count = recv(socket, data, remaining, 0);
        if (count <= 0) return false;
        remaining -= count;
        data += count;
    }
    return true;
}

struct Exchange {
    std::optional<Offer> received;
    SeatResult host;
    bool confirmed = false;
};

Exchange JoinOverLoopback(HostSession& host, SOCKET listener, const sockaddr_in& endpoint,
    const wire::JoinFrame& frame, const AuthenticatedPeer& peer, bool approved, bool acknowledge = true) {
    Exchange exchange;
    const Socket client(socket(AF_INET, SOCK_STREAM, IPPROTO_TCP));
    if (client.value == INVALID_SOCKET || !SetTimeouts(client.value)
        || connect(client.value, reinterpret_cast<const sockaddr*>(&endpoint), sizeof(endpoint)) != 0) {
        return exchange;
    }

    std::jthread worker([&] {
        const Socket accepted(accept(listener, nullptr, nullptr));
        if (accepted.value == INVALID_SOCKET || !SetTimeouts(accepted.value)) return;
        wire::JoinFrame incoming{};
        if (!Read(accepted.value, incoming)) return;
        const auto join = wire::DecodeJoin(incoming);
        if (!join) return;
        const auto now = Clock::now();
        exchange.host = host.Join(join->request, peer, approved, join->reconnect, now, join->lobby,
            [&](const Offer& offer) {
                SessionId receipt{};
                return Send(accepted.value, wire::EncodeOffer(offer))
                    && Read(accepted.value, receipt) && receipt == offer.reconnect;
            });
        if (exchange.host.offer.refusal == Refusal::None) {
            Send(accepted.value, std::array<std::uint8_t, 1>{1});
        } else if (exchange.host.offer.refusal != Refusal::DeliveryFailed) {
            Send(accepted.value, wire::EncodeOffer(exchange.host.offer));
        }
    });

    wire::OfferFrame response{};
    if (Send(client.value, frame) && Read(client.value, response)) {
        exchange.received = wire::DecodeOffer(response);
        if (acknowledge && exchange.received && exchange.received->refusal == Refusal::None) {
            std::array<std::uint8_t, 1> confirmed{};
            exchange.confirmed = Send(client.value, exchange.received->reconnect)
                && Read(client.value, confirmed) && confirmed[0] == 1;
        }
    }
    shutdown(client.value, SD_SEND);
    worker.join();
    return exchange;
}

bool TestRoutes() {
    const Winsock winsock;
    if (winsock.result != 0) return false;
    const Socket listener(socket(AF_INET, SOCK_STREAM, IPPROTO_TCP));
    if (listener.value == INVALID_SOCKET) return false;
    sockaddr_in endpoint{};
    endpoint.sin_family = AF_INET;
    endpoint.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    int size = sizeof(endpoint);
    if (bind(listener.value, reinterpret_cast<const sockaddr*>(&endpoint), size) != 0
        || listen(listener.value, 1) != 0
        || getsockname(listener.value, reinterpret_cast<sockaddr*>(&endpoint), &size) != 0) return false;

    auto host = HostSession::Create(maximumPlayers);
    if (!host) return false;
    const auto call = [&](Channel channel, bool approved, const SessionId& lobby = {},
                          const SessionId& credential = {}, bool ack = true,
                          std::uint32_t protocol = protocolVersion,
                          std::string_view game = targetGame) {
        const auto frame = wire::EncodeJoin({{protocol, game, host->Id()}, lobby, credential});
        if (!frame) return Exchange{};
        // This fixture supplies identity separately from the socket bytes. TLS
        // and certificate validation have a separate qualification test.
        SessionId identity{};
        identity.front() = credential == SessionId{} ? static_cast<std::uint8_t>(channel) : std::uint8_t{1};
        return JoinOverLoopback(*host, listener.value, endpoint, *frame, {channel, identity}, approved, ack);
    };
    const auto denied = [](const Exchange& response, Refusal expected) {
        return response.received && response.received->refusal == expected && !response.confirmed;
    };
    if (!denied(call(1, true, {}, {}, true, 347), Refusal::UnsupportedProtocol)
        || !denied(call(1, true, host->LobbyId(), {}, true, protocolVersion, "0.9.0n"), Refusal::UnsupportedGame)
        || !denied(call(1, true, host->Id()), Refusal::WrongLobby)
        || !denied(call(1, false, host->LobbyId()), Refusal::HostRefused)
        || call(1, true, host->LobbyId(), {}, false).host.offer.refusal != Refusal::DeliveryFailed) {
        return false;
    }

    const auto direct = call(1, true);
    if (!direct.confirmed || direct.host.offer.slot != 1) return false;
    for (unsigned slot = 2; slot < maximumPlayers; ++slot) {
        const auto lobby = call(slot, true, host->LobbyId());
        if (!lobby.confirmed || lobby.host.offer.slot != slot) return false;
    }
    if (!denied(call(8, true), Refusal::Full)
        || !denied(call(8, true, host->LobbyId()), Refusal::Full)) return false;
    const auto token = direct.host.offer.reconnect;
    if (call(8, true, host->LobbyId(), token, false).host.offer.refusal != Refusal::DeliveryFailed) return false;
    const auto reconnect = call(8, true, host->LobbyId(), token);
    if (!reconnect.confirmed || reconnect.host.superseded != 1 || reconnect.host.offer.slot != 1) return false;
    host->Leave(8);
    if (!denied(call(9, true, {}, token), Refusal::InvalidReconnect)) return false;
    const auto replacement = call(9, true);
    return replacement.confirmed && replacement.host.offer.slot == 1;
}

bool TestMalformedFrames() {
    const auto frame = wire::EncodeJoin({{protocolVersion, targetGame, {}}, {}, {}});
    if (!frame || !wire::DecodeJoin(*frame)) return false;
    auto malformed = *frame;
    malformed[0] = 0;
    if (wire::DecodeJoin(malformed)) return false;
    malformed = *frame;
    malformed[23] = 'x';
    if (wire::DecodeJoin(malformed)) return false;
    const auto invalid = wire::EncodeOffer({Refusal::None, maximumPlayers, {}});
    return !wire::DecodeOffer(invalid) && !wire::EncodeJoin({{protocolVersion, "bad game", {}}, {}, {}});
}
}  // namespace

int main() {
    if (!TestMalformedFrames() || !TestRoutes()) {
        std::cerr << "Loopback admission or frame validation failed\n";
        return 1;
    }
    std::cout << "IPv4 loopback direct and selected-lobby routes share admission and reconnect semantics.\n";
}
