#pragma once

#include "native_tls.h"
#include "session_wire.h"

#ifdef main_EXPORTS
#define VOIDRELAY_P1_API __declspec(dllexport)
#else
#define VOIDRELAY_P1_API __declspec(dllimport)
#endif

// P1-01 admission adapter, called explicitly by a host or join controller.
// The caller owns sockets and certificates and closes the socket on refusal.
// Host operations for one handle must be serialized off the game thread.
// Returned links own their TLS contexts, not their sockets.
extern "C" {
VOIDRELAY_P1_API voidrelay::session::HostSession* vr_p1_create(unsigned limit,
    voidrelay::session::SessionId* session, voidrelay::session::SessionId* lobby) noexcept;
VOIDRELAY_P1_API void vr_p1_destroy(voidrelay::session::HostSession* host) noexcept;
VOIDRELAY_P1_API void vr_p1_close_link(voidrelay::session::NativeTls* link) noexcept;
VOIDRELAY_P1_API void vr_p1_disconnect(voidrelay::session::HostSession* host, voidrelay::session::Channel channel,
    int deliberate) noexcept;

// Configure the expected pins separately from the directory and from Join.
// Superseded is the previous handle the controller must retire after success.
VOIDRELAY_P1_API voidrelay::session::NativeTls* vr_p1_accept(voidrelay::session::HostSession* host, SOCKET socket,
    voidrelay::session::Channel channel, int approved, PCCERT_CONTEXT local, PCCERT_CONTEXT root,
    const voidrelay::session::SessionId* expectedClient, voidrelay::session::Channel* superseded) noexcept;
VOIDRELAY_P1_API voidrelay::session::NativeTls* vr_p1_accept_direct(voidrelay::session::HostSession* host, SOCKET socket,
    voidrelay::session::Channel channel, int approved, PCCERT_CONTEXT local, PCCERT_CONTEXT root,
    const voidrelay::session::SessionId* expectedClient, voidrelay::session::Channel* superseded) noexcept;
VOIDRELAY_P1_API voidrelay::session::NativeTls* vr_p1_connect(SOCKET socket, PCCERT_CONTEXT local, PCCERT_CONTEXT root,
    const voidrelay::session::SessionId* expectedHost, const wchar_t* name,
    const voidrelay::session::wire::JoinFrame* join, voidrelay::session::wire::OfferFrame* response) noexcept;
VOIDRELAY_P1_API voidrelay::session::NativeTls* vr_p1_connect_route(SOCKET socket, PCCERT_CONTEXT local,
    PCCERT_CONTEXT root, const voidrelay::session::SessionId* expectedHost, const wchar_t* name,
    int lobby, const voidrelay::session::SessionId* reconnect,
    voidrelay::session::wire::OfferFrame* response) noexcept;
}

#undef VOIDRELAY_P1_API
