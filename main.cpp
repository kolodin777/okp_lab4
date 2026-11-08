#include <QApplication>
#include "formwindow.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    FormWindow w;
    w.show();
    return app.exec();
}