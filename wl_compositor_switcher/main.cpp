#include <QApplication>
#include "CompositorSwitcherWidget.h"

int main(int argc, char** argv)
{
    QApplication app(argc, argv);

    CompositorSwitcherWidget widget;
    widget.show();

    return QApplication::exec();
}