#pragma once

#include <QWidget>
#include <QLocalSocket>

#include <wl_compositor_handoff_protocol_v0/CompositorOptions.h>

namespace Ui { class CompositorSwitcherWidget; }

class CompositorSwitcherWidget : public QWidget
{
    Q_OBJECT

public:
    explicit CompositorSwitcherWidget(QWidget *parent = nullptr);
    ~CompositorSwitcherWidget() override;

private:
    void sendCompositorSwitchRequest(wl_compositor_broker::protocols::handoff::v0::CompositorOption);

    Ui::CompositorSwitcherWidget *ui;
    QLocalSocket socket;
};
