#pragma once

#include <QObject>
#include <QLocalServer>

#include "launch/CompositorLaunchOptions.h"
#include "launch/CompositorLaunchContext.h"
#include "CompositorHandoffInterface.h"

namespace wl_compositor_broker::handoff
{
    class CompositorHandoffLocalSocketServer
    {

    public:
        CompositorHandoffLocalSocketServer(std::unique_ptr<CompositorHandoffInterfaceV0>&& iface);

    private:
        QLocalServer m_server;
        const std::unique_ptr<CompositorHandoffInterfaceV0> m_iface;
    };
}