#include "WinRegister.h"
#include "ui_WinRegister.h"
#include "Mgr/WindowsMgr.h"
#include "Mgr/StringTools.h"
#include "cs_login.pb.h"
#include "cs_enum.pb.h"
#include "Mgr/MessageMgr.h"
#include "Mgr/RulesMgr.h"
#include <QMessageBox>

WinRegister::WinRegister(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::WinRegister)
{
    ui->setupUi(this);
    ui->InPwd->setEchoMode(QLineEdit::Password);
    ui->InConfirmPwd->setEchoMode(QLineEdit::Password);
}

WinRegister::~WinRegister()
{
    delete ui;
}

void WinRegister::clear_register_info()
{
    ui->InUsername->clear();
    ui->InConfirmPwd->clear();
    ui->InPwd->clear();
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
    std::string sUsername = StringTools::Instance().to_string( ui->InUsername->text() );
    std::string sPwd = StringTools::Instance().to_string( ui->InPwd->text() );
    std::string sConfirmPwd = StringTools::Instance().to_string( ui->InConfirmPwd->text() );
    if ( !RulesMgr::Instance().check_username( sUsername.c_str() ) ) {
        qDebug("register : The user name is invalid :%s ", sUsername.c_str() );
        QMessageBox::information(this, tr("注册失败"),tr("用户名只能包含字母、数字或下划线，长度在4到16，首字母必须大写"), QMessageBox::Ok, QMessageBox::Ok);
        return;
    }
    if ( !RulesMgr::Instance().check_password( sPwd.c_str() ) ) {
        qDebug("register : The password is invalid :%s ", sPwd.c_str() );
        QMessageBox::information(this, tr("注册失败"),tr("密码只能包含字母、数字或下划线，且长度在6至20之间"), QMessageBox::Ok, QMessageBox::Ok);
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
    Edc::Singleton<MessageMgr>::Instance().send_request(cs::CS_REGISTER_REQ, oReq);
}

