#include "LoginMessageHandler.h"
#include "Mgr/WindowsMgr.h"
#include "Mgr/ErrorInfoMgr.h"
#include "WinLogin/WinRegister.h"

LoginMessageHandler::LoginMessageHandler()
{

}

void LoginMessageHandler::handle_global_login(const cs::CSLoginRes &oRes)
{
    if ( oRes.error() ) {
        ErrorInfoMgr::Instance().displayer_error(WindowsMgr::instance().get_window(WindowsMgr::ENM_WIN_LOGIN), oRes.error() );
        return;
    }
    //TODO 处理连接至Service，并发送初始化请求
}

void LoginMessageHandler::handle_register_result(const cs::CSRegisterRes &oRes)
{
    WinRegister* pWinRegister = dynamic_cast<WinRegister*>( WindowsMgr::instance().get_window(WindowsMgr::ENM_WIN_REGISTER) );
    if ( oRes.error() ) {
        ErrorInfoMgr::Instance().displayer_error(pWinRegister, oRes.error() );
        return;
    }
    if ( !pWinRegister ) {
        qDebug("Failed to get the registration window");
        ErrorInfoMgr::Instance().displayer_error(nullptr, -100);
        return;
    }
    QMessageBox:: StandardButton result = QMessageBox::information(WindowsMgr::instance().get_window(WindowsMgr::ENM_WIN_REGISTER), QMessageBox::tr("注册成功"),QMessageBox::tr("注册成功！是否返回登录页面？"), QMessageBox::Yes|QMessageBox::No);
    switch(result) {
        case QMessageBox::Yes:
            pWinRegister->hide();
            WindowsMgr::Instance().show_window(WindowsMgr::ENM_WIN_LOGIN);
            qDebug("return login pag");
            break;
        case QMessageBox::No:
            return;
        default :
            qDebug("Processing of the result is not supported, result : %u", result);
            return;
    }
    // 清空用户输入的注册信息
    pWinRegister->clear_register_info();
}
