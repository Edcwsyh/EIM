#include "WinLogin.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    WinLogin w;
    w.show();
    return a.exec();
}
