#pragma once

#include "host_session.h"

namespace voidrelay::session::wire {

using JoinFrame = std::array<std::uint8_t, 120>;
using OfferFrame = std::array<std::uint8_t, 38>;

struct JoinFields {
    JoinRequest request;
    SessionId lobby;
    SessionId reconnect;
};

[[nodiscard]] std::optional<JoinFrame> EncodeJoin(const JoinFields& fields) noexcept;
// The decoded game string references the frame.
[[nodiscard]] std::optional<JoinFields> DecodeJoin(const JoinFrame& frame) noexcept;
[[nodiscard]] OfferFrame EncodeOffer(const Offer& offer) noexcept;
[[nodiscard]] std::optional<Offer> DecodeOffer(const OfferFrame& frame) noexcept;

}  // namespace voidrelay::session::wire
