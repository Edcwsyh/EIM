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

void WinChat::on_pushButton_clicked()
{
    cs::CSLogoutReq oReq;
    Edc::Singleton<MessageMgr>::Instance().send_request_to_service( cs::CS_LOGOUT_REQ, oReq );
}

