#include "CompositorSwitcherWidget.h"
#include "ui_CompositorSwitcherWidget.h"

#include <wl_compositor_handoff_protocol_v0/CompositorHandoffProtocolV0.h>

using namespace wl_compositor_broker::protocols::handoff::v0;

CompositorSwitcherWidget::CompositorSwitcherWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::CompositorSwitcherWidget)
{
    ui->setupUi(this);

    const auto SERVER_NAME = QString::fromLatin1(wl_compositor_broker::protocols::handoff::v0::LOCAL_SOCKET_NAME);
    socket.connectToServer(SERVER_NAME);

    connect(ui->kwinPushButton, &QPushButton::clicked, this, [this](){
        sendCompositorSwitchRequest(CompositorOption::KWIN);
    });
    connect(ui->swayPushButton, &QPushButton::clicked, this, [this](){
        sendCompositorSwitchRequest(CompositorOption::SWAY);
    });
    connect(ui->hyprPushButton, &QPushButton::clicked, this, [this](){
        sendCompositorSwitchRequest(CompositorOption::HYPRLAND);
    });
}

CompositorSwitcherWidget::~CompositorSwitcherWidget() {
    delete ui;
}

void CompositorSwitcherWidget::sendCompositorSwitchRequest(CompositorOption option)
{
    const CompositorHandoffRequest request {
        .Option = option
    };

    socket.write(reinterpret_cast<const char*>(&request), sizeof(request));
}
