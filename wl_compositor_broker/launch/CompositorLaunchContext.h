#pragma once

namespace wl_compositor_broker::core { class WaylandSocket; }

namespace wl_compositor_broker::launch
{
    enum class WaylandSocketPassMode
    {
        KDE,
        ENV
    };

    struct CompositorLaunchContext
    {
        const WaylandSocketPassMode PassMode;
        const core::WaylandSocket& Socket;
    };
}