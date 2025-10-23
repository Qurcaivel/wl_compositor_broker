#pragma once
#include <QLatin1StringView>

struct wl_socket;

namespace wl_compositor_broker::core
{
    // RAII wrapper for wl_socket
    class WaylandSocket
    {
    public:
        explicit WaylandSocket();
        ~WaylandSocket();

        [[nodiscard]] QLatin1StringView GetDisplayName() const;
        [[nodiscard]] int GetFileDescriptor() const;

    private:
        wl_socket* const m_socket;
    };
}
