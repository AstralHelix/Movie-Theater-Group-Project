// Name: Zachary Martin
// Date: 12/12/2026
// E-mail: zamartin1@dmacc.edu
// Overview: Starts the Qt GUI version of the Movie Theater Ordering System.
//           The console version still starts from src/main.cpp.

#include <QApplication>

#include "MainWindow.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);
    QApplication::setApplicationName("GTG Theaters");

    MainWindow window;
    window.show();
    return app.exec();
}
