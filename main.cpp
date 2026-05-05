#include "mainwindow.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    app.setStyleSheet(R"(
        QWidget {
            font-family: 'Microsoft YaHei', 'SimHei';
        }
    )");

    MainWindow window;
    window.resize(900, 680);
    window.show();

    return app.exec();
}
