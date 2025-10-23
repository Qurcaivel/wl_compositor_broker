#pragma once

#include <QThread>

#include "core/WaylandSocket.h"
#include "launch/CompositorLaunch.h"
#include "launch/CompositorLaunchContext.h"

namespace wl_compositor_broker::runtime
{
    class CompositorRuntimeBroker
    {
    public:
        void Launch(const launch::CompositorLaunchOptions&,
                    launch::WaylandSocketPassMode mode = launch::WaylandSocketPassMode::KDE,
                    std::int64_t restarts = -1);

        void Terminate() const;

    private:
        void terminate() const;
        void launch(const launch::CompositorLaunchOptions&);
        void restart();
        void setupRestart();

        const core::WaylandSocket m_socket;
        QSharedPointer<QProcess> m_compositor; // TODO: get rid of QSharedPointer data pass interface

        std::int64_t m_restartCount = -1;
        launch::WaylandSocketPassMode m_passMode = launch::WaylandSocketPassMode::KDE;
    };
}
