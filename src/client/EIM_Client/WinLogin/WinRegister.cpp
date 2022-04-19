#include "WinRegister.h"
#include "ui_WinRegister.h"
#include "Mgr/WindowsMgr.h"
#include "Mgr/StringTools.h"
#include "cs_login.pb.h"
#include "cs_enum.pb.h"
#include "Mgr/MessageMgr.h"
#include <QMessageBox>

WinRegister::WinRegister(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::WinRegister)
{
    ui->setupUi(this);
}

WinRegister::~WinRegister()
{
    delete ui;
}

void WinRegister::on_BtnLogin_clicked()
{
    //隐藏本界面,显示注册界面
    this->hide();
    WindowsMgr::instance().show_window(WindowsMgr::ENM_WIN_LOGIN);
}


void WinRegister::on_BtnRegister_clicked()
{
    // 第一步, 验证注册消息不能为空
    std::string sUsername = StringTools::Instance().to_string( ui->InUsername->displayText() );
    std::string sPwd = StringTools::Instance().to_string( ui->InPwd->displayText() );
    std::string sConfirmPwd = StringTools::Instance().to_string( ui->InConfirmPwd->displayText() );
    if ( sUsername.empty() || sPwd.empty() || sConfirmPwd.empty() ) {
        qDebug("register info is empty!");
        QMessageBox::information(this, tr("注册失败"),tr("注册信息不能为空!"), QMessageBox::Ok, QMessageBox::Ok);
        return;
    }
    if (sPwd != sConfirmPwd) {
        qDebug("The passwords are inconsistent, pwd : %s, confirm pwd : %s", sPwd.c_str(),sConfirmPwd.c_str());
        QMessageBox::information(this, tr("注册失败"),tr("确认密码同密码不一致!"), QMessageBox::Ok, QMessageBox::Ok);
        return;
    }
    cs::CSRegisterReq oReq;
    auto pPBUser = oReq.mutable_userinfo();
    if ( !pPBUser ) {
        qDebug("Protobuf exception");
    }
    pPBUser->set_account(std::move(sUsername));
    pPBUser->set_passowrd(std::move(sPwd));
    qDebug("register info : %s", oReq.ShortDebugString().c_str() );
    MessageMgr::Instance().send_request(cs::CS_REGISTER_REQ, oReq);
}

