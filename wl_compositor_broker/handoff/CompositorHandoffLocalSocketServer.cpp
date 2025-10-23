#include "CompositorHandoffLocalSocketServer.h"

#include <QDebug>
#include <QLocalSocket>

#include <wl_compositor_handoff_protocol_v0/CompositorHandoffProtocolV0.h>

using namespace wl_compositor_broker::handoff;
using namespace wl_compositor_broker::launch;
using namespace wl_compositor_broker::protocols::handoff::v0;

CompositorHandoffLocalSocketServer::CompositorHandoffLocalSocketServer(QObject *parent)
    : QObject(parent)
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

    connect(&m_server, &QLocalServer::newConnection, this, [this]()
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
                    emit compositorHandoffRequested(options);
                    break;
                }
                case CompositorOption::SWAY:
                {
                    // sway built at feature-socket-handover branch
                    CompositorLaunchOptions options { .Command = "sway" };
                    emit compositorHandoffRequested(options);
                    break;
                }
                case CompositorOption::HYPRLAND:
                {
                    CompositorLaunchOptions options { .Command = "hyprland" };
                    emit compositorHandoffRequested(options);
                    break;
                };
                default:
                    break;
            }
        });
    });
}