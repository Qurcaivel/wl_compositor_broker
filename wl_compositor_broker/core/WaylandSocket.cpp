#include "WaylandSocket.h"
#include "core/wl-socket.h"

using namespace wl_compositor_broker::core;

WaylandSocket::WaylandSocket()
    : m_socket(wl_socket_create())
{}

WaylandSocket::~WaylandSocket()
{
    wl_socket_destroy(m_socket);
}

QLatin1StringView WaylandSocket::GetDisplayName() const
{
    return QLatin1StringView(wl_socket_get_display_name(m_socket));
}

int WaylandSocket::GetFileDescriptor() const
{
    return wl_socket_get_fd(m_socket);
}
