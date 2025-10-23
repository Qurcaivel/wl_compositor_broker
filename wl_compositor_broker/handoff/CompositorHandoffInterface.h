#pragma once

#include "launch/CompositorLaunchOptions.h"

namespace wl_compositor_broker::Switch
{
    // TODO: use instead of Q_OBJECT's signal on Server
    // Logical interface between Handoff broker and Switch server
    struct CompositorSwitchInterfaceV0
    {
        virtual ~CompositorSwitchInterfaceV0() = default;
        virtual bool RequestCompositorHandoff(launch::CompositorLaunchOptions&) = 0;
    };
}