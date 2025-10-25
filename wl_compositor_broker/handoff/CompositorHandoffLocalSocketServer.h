#pragma once

#include <QObject>
#include <QLocalServer>

#include "launch/CompositorLaunchOptions.h"
#include "launch/CompositorLaunchContext.h"

namespace wl_compositor_broker::handoff
{
    class CompositorHandoffLocalSocketServer : public QObject
    {
        Q_OBJECT

    public:
        explicit CompositorHandoffLocalSocketServer(QObject* parent = nullptr);
        ~CompositorHandoffLocalSocketServer() override = default;

    signals:
        void compositorHandoffRequested(wl_compositor_broker::launch::CompositorLaunchOptions,
                                        launch::WaylandSocketPassMode mode = launch::WaylandSocketPassMode::KDE);

    private:
        QLocalServer m_server;
    };
}