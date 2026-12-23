#include "mainwindow.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    //MyTimer timer;
    MainWindow w;
    //MyTimer timer;
    w.show();
    return a.exec();
}

