#include "ui/MainWindow.h"

#include <QApplication>
#include <QFont>
#include <SARibbonBar.h>

int main(int argc, char* argv[])
{
    SARibbonBar::initHighDpi();

    QApplication app(argc, argv);

    QFont font = app.font();
    font.setFamily("Microsoft YaHei");
    app.setFont(font);

    MainWindow w;
    w.showMaximized();

    return app.exec();
}
