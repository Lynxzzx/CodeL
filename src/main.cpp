#include "app/Application.h"

#include <QGuiApplication>

#include <exception>
#include <iostream>

int main(int argc, char* argv[])
{
    QGuiApplication::setHighDpiScaleFactorRoundingPolicy(
        Qt::HighDpiScaleFactorRoundingPolicy::PassThrough);

    try {
        Application app(argc, argv);
        return app.exec();
    } catch (const std::exception& ex) {
        std::cerr << "CodeL failed to start: " << ex.what() << std::endl;
        return 1;
    }
}
