#include <QApplication>
#include "MainWindow.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    MainWindow window;
    window.resize(900, 600);
    window.setWindowTitle("Vole Machine Simulator");
    window.show();

    return app.exec();
}