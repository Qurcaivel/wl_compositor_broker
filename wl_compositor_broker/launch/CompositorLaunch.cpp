#include "CompositorLaunch.h"

#include "core/WaylandSocket.h"
#include "CompositorLaunchContext.h"
#include "CompositorLaunchOptions.h"

namespace wl_compositor_broker::launch
{

CompositorLaunchResult Launch(const CompositorLaunchOptions &options,
                              const CompositorLaunchContext &context)
    {
    auto process = QSharedPointer<QProcess>::create();
    process->setProgram(options.Command);

    // TODO: validate options

    QStringList args = options.Arguments;

    const QString SOCKET_DISPLAY_NAME = context.Socket.GetDisplayName();
    const QString SOCKET_FD = QString::number(context.Socket.GetFileDescriptor());

    switch(context.PassMode)
    {
        case WaylandSocketPassMode::KDE:
        {
            args << "--socket" << SOCKET_DISPLAY_NAME
                 << "--wayland-fd" << SOCKET_FD;
            break;
        }
        case WaylandSocketPassMode::ENV:
        {
            QProcessEnvironment env = QProcessEnvironment::systemEnvironment();
            env.insert("WAYLAND_SOCKET_NAME", SOCKET_DISPLAY_NAME);
            env.insert("WAYLAND_SOCKET_FD", SOCKET_FD);
            process->setProcessEnvironment(env);
            break;
        }
        default:
            Q_UNREACHABLE();
    }

    process->setArguments(args);
    process->start();
    if(process->waitForStarted(100) && process->state() == QProcess::Running) // TODO: Improve
    {
        return process;
    }

    return std::unexpected(CompositorLaunchError::EXEC_FAILED);
}

}

