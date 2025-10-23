#include <QDebug>
#include <QCoreApplication>

#include "runtime/CompositorRuntimeBroker.h"
#include "handoff/CompositorHandoffLocalSocketServer.h"

using namespace wl_compositor_broker::runtime;
using namespace wl_compositor_broker::handoff;

int main(int argc, char *argv[])
{
    QCoreApplication app(argc, argv);

    // Compositor broker
    CompositorRuntimeBroker broker;

    // Initial state
    broker.Launch({
        .Command = "kwin_wayland",
        .Arguments = {"konsole"}
    });

    // Handoff requests server
    wl_compositor_broker::handoff::CompositorHandoffLocalSocketServer server;

    // Setup interface between <server> and <broker>
    QObject::connect(&server, &CompositorHandoffLocalSocketServer::compositorHandoffRequested, [&](auto options, auto mode){
        broker.Launch(options, mode);
    });

    return app.exec();
}
