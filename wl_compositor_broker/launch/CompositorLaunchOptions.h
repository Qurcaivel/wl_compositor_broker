#pragma once

#include <QList>

namespace wl_compositor_broker::launch
{
    struct CompositorLaunchOptions
    {
        QString Command;
        QList<QString> Arguments;
    };
}