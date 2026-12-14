#include <QApplication>
#include "MainWindow.h"
#include "Theme.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName("Process Management Simulator");
    app.setStyle("Fusion");                 // consistent look on every desktop
    app.setStyleSheet(Theme::styleSheet()); // light dashboard; the state diagram keeps its own dark canvas

    MainWindow window;
    window.show();
    return app.exec();
}
