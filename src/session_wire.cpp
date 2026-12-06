#include "session_wire.h"

#include <algorithm>

namespace voidrelay::session::wire {
namespace {

constexpr std::array<std::uint8_t, 4> joinMagic{'V', 'R', 'J', '1'};
constexpr std::array<std::uint8_t, 4> offerMagic{'V', 'R', 'O', '1'};
constexpr unsigned gameStart = 8;
constexpr unsigned gameEnd = 24;
constexpr unsigned sessionStart = 24;
constexpr unsigned lobbyStart = 56;
constexpr unsigned reconnectStart = 88;

bool IsVersionCharacter(std::uint8_t value) noexcept {
    return (value >= '0' && value <= '9') || (value >= 'a' && value <= 'z')
        || (value >= 'A' && value <= 'Z') || value == '.' || value == '_' || value == '-';
}

}  // namespace

std::optional<JoinFrame> EncodeJoin(const JoinFields& fields) noexcept {
    const auto game = fields.request.game;
    if (game.empty() || game.size() >= gameEnd - gameStart
        || !std::all_of(game.begin(), game.end(), IsVersionCharacter)) return std::nullopt;
    JoinFrame frame{};
    std::ranges::copy(joinMagic, frame.begin());
    const auto protocol = fields.request.protocol;
    for (unsigned byte = 0; byte < 4; ++byte) {
        frame[4 + byte] = static_cast<std::uint8_t>(protocol >> (24 - 8 * byte));
    }
    std::ranges::copy(game, frame.begin() + gameStart);
    std::ranges::copy(fields.request.session, frame.begin() + sessionStart);
    std::ranges::copy(fields.lobby, frame.begin() + lobbyStart);
    std::ranges::copy(fields.reconnect, frame.begin() + reconnectStart);
    return frame;
}

std::optional<JoinFields> DecodeJoin(const JoinFrame& frame) noexcept {
    if (!std::equal(joinMagic.begin(), joinMagic.end(), frame.begin())) return std::nullopt;
    const auto begin = frame.begin() + gameStart;
    const auto limit = frame.begin() + gameEnd;
    const auto end = std::find(begin, limit, 0);
    if (end == begin || end == limit || !std::all_of(begin, end, IsVersionCharacter)
        || !std::all_of(end, limit, [](auto byte) { return byte == 0; })) return std::nullopt;

    JoinFields fields{};
    for (unsigned byte = 4; byte < 8; ++byte) {
        fields.request.protocol = (fields.request.protocol << 8) | frame[byte];
    }
    fields.request.game = {reinterpret_cast<const char*>(frame.data() + gameStart),
                           static_cast<std::size_t>(end - begin)};
    std::copy_n(frame.begin() + sessionStart, fields.request.session.size(), fields.request.session.begin());
    std::copy_n(frame.begin() + lobbyStart, fields.lobby.size(), fields.lobby.begin());
    std::copy_n(frame.begin() + reconnectStart, fields.reconnect.size(), fields.reconnect.begin());
    return fields;
}

OfferFrame EncodeOffer(const Offer& offer) noexcept {
    OfferFrame frame{};
    std::ranges::copy(offerMagic, frame.begin());
    frame[4] = static_cast<std::uint8_t>(offer.refusal);
    frame[5] = static_cast<std::uint8_t>(offer.slot);
    std::ranges::copy(offer.reconnect, frame.begin() + 6);
    return frame;
}

std::optional<Offer> DecodeOffer(const OfferFrame& frame) noexcept {
    if (!std::equal(offerMagic.begin(), offerMagic.end(), frame.begin())
        || frame[4] > static_cast<std::uint8_t>(Refusal::PeerAlreadySeated)) return std::nullopt;
    Offer offer{static_cast<Refusal>(frame[4]), frame[5], {}};
    std::copy_n(frame.begin() + 6, offer.reconnect.size(), offer.reconnect.begin());
    if (offer.refusal == Refusal::None) {
        if (offer.slot == 0 || offer.slot >= maximumPlayers || offer.reconnect == SessionId{}) return std::nullopt;
    } else if (offer.slot != 0 || offer.reconnect != SessionId{}) {
        return std::nullopt;
    }
    return offer;
}

}  // namespace voidrelay::session::wire
