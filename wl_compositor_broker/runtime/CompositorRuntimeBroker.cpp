#include "CompositorRuntimeBroker.h"

#include <QDebug>

#include "launch/CompositorLaunchContext.h"

using namespace wl_compositor_broker::runtime;

void CompositorRuntimeBroker::Launch(const launch::CompositorLaunchOptions &command,
                                     const launch::WaylandSocketPassMode mode,
                                     const std::int64_t restarts)
{
    m_restartCount = restarts;
    m_passMode = mode;
    launch(command);
}

void CompositorRuntimeBroker::Terminate() const
{
    terminate();
}

void CompositorRuntimeBroker::terminate() const
{
    if(!(m_compositor && m_compositor->state() == QProcess::Running))
    {
        qWarning() << "Trying to terminate compositor while it's not running";
        return;
    }

    m_compositor->terminate();

    constexpr auto WAIT_ATTEMPTS = 10;
    constexpr auto WAIT_TIME_MS = 500;

    for(auto attempt = 0; attempt < WAIT_ATTEMPTS; ++attempt)
    {
        if(m_compositor->waitForFinished(WAIT_TIME_MS))
        {
            qDebug() << "Compositor has been successfully terminated";
            return;
        }

        qDebug().nospace() << "Compositor termination wait is timed out (" << WAIT_TIME_MS << "ms)"
                              "; try again (" << attempt << '/' << WAIT_ATTEMPTS << ')';
    }

    // TODO: terminate compositor using KILL, wait and do qFatal on fail.
    qFatal() << "Failed to terminate compositor gracefully";
}

void CompositorRuntimeBroker::launch(const launch::CompositorLaunchOptions& options)
{
    terminate();

    const launch::CompositorLaunchContext context {
        .PassMode = m_passMode,
        .Socket =  m_socket
    };

    if(auto result = launch::Launch(options, context); result)
    {
        qDebug() << "Compositor has been successfully started";

        m_compositor = result.value();
        setupRestart();
    }
    else
    {
        qFatal() << "Error occurred at compositor launch:" << static_cast<int>(result.error());
    }
}

 void CompositorRuntimeBroker::restart()
 {
     if(!(m_compositor && m_compositor->state() == QProcess::NotRunning))
     {
         qWarning() << "Trying to restart compositor that is already running";
         return;
     }

     m_compositor->start();
 }

void CompositorRuntimeBroker::setupRestart()
{
    QObject::connect(m_compositor.data(), &QProcess::finished, [this](int code, QProcess::ExitStatus status)
    {
        if(status == QProcess::ExitStatus::NormalExit)
        {
            return;
        }

        if(m_restartCount == 0)
        {
            return;
        }

        // NOTE: if m_restartCount is negative, we should not decrease counter,
        //       but we can do it because std::int64_t underflow border is too far.
        if(const auto counter = m_restartCount--; counter)
        {
            qDebug() << "Restart counter is" << counter << " -> restart compositor";
            restart();
        }
    });
}
