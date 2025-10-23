#pragma once

// TODO: Bumps CXX_STANDART to 23. Make #ifdef with compatible fallback for older compiler versions.
#include <expected>

#include <QProcess>
#include <QSharedPointer>

namespace wl_compositor_broker::launch
{
    struct CompositorLaunchOptions;
    struct CompositorLaunchContext;

    enum class CompositorLaunchError
    {
        EXEC_FAILED,
        // UNSUPPORTED_COMPOSITOR,
        // BAD_LAUNCH_OPTIONS,
    };

    using CompositorHandle = QSharedPointer<QProcess>;
    using CompositorLaunchResult = std::expected<CompositorHandle, CompositorLaunchError>;

    CompositorLaunchResult Launch(const CompositorLaunchOptions& options,
                                  const CompositorLaunchContext& context);
}
