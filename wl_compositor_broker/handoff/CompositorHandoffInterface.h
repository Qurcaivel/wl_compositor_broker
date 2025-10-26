#pragma once

#include "launch/CompositorLaunchOptions.h"
#include "launch/CompositorLaunchContext.h"

namespace wl_compositor_broker::handoff
{
    // Logical interface between Handoff broker and Handoff server
    struct CompositorHandoffInterfaceV0
    {
        virtual ~CompositorHandoffInterfaceV0() = default;
        virtual void CompositorHandoffRequested(launch::CompositorLaunchOptions&,
                                                launch::WaylandSocketPassMode) = 0;
    };
}