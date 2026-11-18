#include <QApplication>
#include "UI.h"
#include <iostream>

int main(int argc, char *argv[])
{
    std::cout << "123" << std::endl;
    QApplication app(argc, argv);

    std::cout << "123" << std::endl;
    QWidget window;
    window.show();
    std::cout << "123" << std::endl;
    return app.exec();
}