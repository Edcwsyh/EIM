#include "WinLogin/WinLogin.h"
#include "Mgr/WindowsMgr.h"
#include "Mgr/MessageMgr.h"
#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    WindowsMgr::instance().init();
    Edc::Singleton<MessageMgr>::instance().init();
    return a.exec();
}
