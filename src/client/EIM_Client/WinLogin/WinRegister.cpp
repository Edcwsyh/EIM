#include "WinRegister.h"
#include "ui_WinRegister.h"
#include "Mgr/WindowsMgr.h"
#include "Mgr/StringTools.h"
#include "cs_login.pb.h"
#include "cs_enum.pb.h"
#include "Mgr/MessageMgr.h"
#include "Mgr/RulesMgr.h"
#include <QMessageBox>
#include <QMouseEvent>
#include <QCryptographicHash>

WinRegister::WinRegister(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::WinRegister)
{
    ui->setupUi(this);
    ui->InPwd->setEchoMode(QLineEdit::Password);
    ui->InConfirmPwd->setEchoMode(QLineEdit::Password);
    ui->InBirthday->setCalendarPopup(true);
}

WinRegister::~WinRegister()
{
    delete ui;
}

void WinRegister::clear_register_info()
{
    ui->InUsername->clear();
    ui->InName->clear();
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
    std::string sUsername = ui->InUsername->text().toStdString();
    std::string sPwd = QCryptographicHash::hash(ui->InPwd->text().toLocal8Bit(),QCryptographicHash::Md5).toHex().toStdString(); //用户密码须加密为MD5
    std::string sName = ui->InName->text().toStdString();
    uint8_t uGender = baseproto::UserInfo::USER_GENDER_UNKNOW;
    if ( "男" == ui->InGender->currentText() ) {
        uGender = baseproto::UserInfo::USER_GENDER_BOY;
    } else if ( "女" == ui->InGender->currentText() ) {
        uGender = baseproto::UserInfo::USER_GENDER_GIRL;
    }
    if ( !RulesMgr::Instance().check_username( sUsername.c_str() ) ) {
        qDebug("register : The user name is invalid :%s ", sUsername.c_str() );
        QMessageBox::information(this, tr("注册失败"),tr("用户名只能包含字母、数字或下划线，长度在4到16，首字母必须大写"), QMessageBox::Ok, QMessageBox::Ok);
        return;
    }
    if ( sName.empty() ) {
        qDebug( "name is empty!" );
        QMessageBox::information(this, tr("注册失败"),tr("昵称不能为空!"), QMessageBox::Ok, QMessageBox::Ok);
    }
    if ( !RulesMgr::Instance().check_password( ui->InPwd->text().toStdString().c_str() ) ) {
        qDebug("register : The password is invalid :%s ", sPwd.c_str() );
        QMessageBox::information(this, tr("注册失败"),tr("密码只能包含字母、数字或下划线，且长度在6至20之间"), QMessageBox::Ok, QMessageBox::Ok);
        return;
    }
    if (ui->InPwd->text() != ui->InConfirmPwd->text()) {
        qDebug("The passwords are inconsistent, pwd : %s, confirm pwd : %s", ui->InPwd->text().toStdString().c_str(),ui->InConfirmPwd->text().toStdString().c_str());
        QMessageBox::information(this, tr("注册失败"),tr("确认密码同密码不一致!"), QMessageBox::Ok, QMessageBox::Ok);
        return;
    }
    cs::CSRegisterReq oReq;
    auto pPBUser = oReq.mutable_userinfo();
    if ( !pPBUser ) {
        qDebug("Protobuf exception");
    }
    pPBUser->set_account(std::move(sUsername)); //设置账号名
    pPBUser->set_passowrd(std::move(sPwd)); //设置密码
    pPBUser->set_username(std::move(sName)); //设置密码
    pPBUser->set_birthday( (uint64_t)ui->InBirthday->dateTime().toSecsSinceEpoch() ); //生日时间戳
    pPBUser->set_gender( uGender );
    qDebug("register info : %s", oReq.ShortDebugString().c_str() );
    Edc::Singleton<MessageMgr>::Instance().send_request_to_global(cs::CS_REGISTER_REQ, oReq);
}

