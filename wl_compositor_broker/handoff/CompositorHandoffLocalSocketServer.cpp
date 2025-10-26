#include "CompositorHandoffLocalSocketServer.h"

#include <QDebug>
#include <QLocalSocket>

#include <wl_compositor_handoff_protocol_v0/CompositorHandoffProtocolV0.h>

using namespace wl_compositor_broker::handoff;
using namespace wl_compositor_broker::launch;
using namespace wl_compositor_broker::protocols::handoff::v0;


CompositorHandoffLocalSocketServer::CompositorHandoffLocalSocketServer(std::unique_ptr<CompositorHandoffInterfaceV0>&& iface)
    : m_iface(std::move(iface))
{
    const QString NAME = QString::fromLatin1(protocols::handoff::v0::LOCAL_SOCKET_NAME);

    if(!m_server.listen(NAME))
    {
        QLocalServer::removeServer(NAME);
        if(!m_server.listen(NAME))
        {
            qFatal() << "Failed to open local socket at" << NAME;
        }
    }

    QObject::connect(&m_server, &QLocalServer::newConnection, [this]()
    {
        // NOTE: expects no more than one connection
        QLocalSocket* connection = m_server.nextPendingConnection();

        QObject::connect(connection, &QLocalSocket::disconnected,
                         connection, &QLocalSocket::deleteLater);

        QObject::connect(connection, &QLocalSocket::readyRead, [this, connection]()
        {
            QByteArray data = connection->readAll();
            assert(data.size() >= sizeof(CompositorHandoffRequest));
            CompositorHandoffRequest& request = *reinterpret_cast<CompositorHandoffRequest*>(data.data());

            qDebug() << "CompositorHandoffRequest: .Option =" << static_cast<int>(request.Option);

            switch(request.Option)
            {
                case CompositorOption::KWIN:
                {
                    CompositorLaunchOptions options { .Command = "kwin_wayland" };
                    m_iface->CompositorHandoffRequested(options, WaylandSocketPassMode::KDE);
                    break;
                }
                case CompositorOption::SWAY:
                {
                    // sway built at feature-socket-handover branch
                    CompositorLaunchOptions options { .Command = "sway" };
                    m_iface->CompositorHandoffRequested(options, WaylandSocketPassMode::KDE);
                    break;
                }
                case CompositorOption::HYPRLAND:
                {
                    CompositorLaunchOptions options { .Command = "hyprland" };
                    m_iface->CompositorHandoffRequested(options, WaylandSocketPassMode::KDE);
                    break;
                };
                default:
                    break;
            }
        });
    });
}