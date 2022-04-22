#include "WinChat.h"
#include "ui_WinChat.h"
#include "User/LocalUser.h"
#include "Mgr/StringTools.h"
#include "cs_login.pb.h"
#include "cs_enum.pb.h"
#include "Mgr/MessageMgr.h"
#include "Mgr/WindowsMgr.h"
#include "WinLogin/WinLogin.h"
#include "WinLogin/WinRegister.h"
#include "WinChat/WinSearch.h"

WinChat::WinChat(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::WinChat)
{
    ui->setupUi(this);
}

WinChat::~WinChat()
{
    delete ui;
}

void WinChat::init_windows()
{
    // 初始化窗口数据
    QString sAccount(LocalUser::Instance().get_account().c_str());
    QString sName(LocalUser::Instance().get_name().c_str());

    if ( !sAccount.isEmpty() ) {
        ui->TxtAccountDisplay->setText(sAccount);
    }
    if ( !sName.isEmpty()) {
        ui->TxtNameDisplay->setText(sName);
    }
}

void WinChat::on_BtnLogout_clicked()
{
    cs::CSLogoutReq oReq;
    Edc::Singleton<MessageMgr>::Instance().send_request_to_service( cs::CS_LOGOUT_REQ, oReq );
}


void WinChat::on_BtnAddFriend_clicked()
{
    WindowsMgr::Instance().open_window( WindowsMgr::ENM_WIN_SEARCH, std::make_unique<WinSearch>() );
    this->hide();
    WindowsMgr::Instance().show_window( WindowsMgr::ENM_WIN_SEARCH );
}

