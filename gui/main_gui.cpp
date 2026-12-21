#include "MainWindow.h"
#include <QApplication>

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    app.setApplicationName("The Missing Piton Cup");

    MainWindow window;
    window.show();
    return app.exec();
}
