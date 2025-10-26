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

    // Setup interface between <server> and <broker>
    std::unique_ptr<CompositorHandoffInterfaceV0> iface = [&broker]()
    {
        struct CompositorHandoffBridge : public CompositorHandoffInterfaceV0
        {
            CompositorHandoffBridge(CompositorRuntimeBroker& broker) : m_broker(broker){}

            void CompositorHandoffRequested(wl_compositor_broker::launch::CompositorLaunchOptions &options,
                                            wl_compositor_broker::launch::WaylandSocketPassMode mode) override
            {
                m_broker.Launch(options, mode);
            }

        private:
            CompositorRuntimeBroker& m_broker;
        };

        return std::make_unique<CompositorHandoffBridge>(broker);
    }();

    // Handoff requests server
    wl_compositor_broker::handoff::CompositorHandoffLocalSocketServer server(std::move(iface));

    return app.exec();
}
