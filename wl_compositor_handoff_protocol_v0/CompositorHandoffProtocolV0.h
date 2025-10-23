#pragma once

#include <string_view>

#include "CompositorOptions.h"

namespace wl_compositor_broker::protocols::handoff::v0
{
    // Messaging is done over UNIX-domain socket
    constexpr std::string_view LOCAL_SOCKET_NAME = "wl_compositor_switch_server";

    // Request from client to server to perform handoff to known compositor
    struct CompositorHandoffRequest
    {
        CompositorOption Option;
    };
}