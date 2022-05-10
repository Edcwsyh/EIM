#include "UpdatePassword.h"
#include "ui_UpdatePassword.h"
#include "cs_enum.pb.h"
#include "cs_friend.pb.h"
#include "Mgr/RulesMgr.h"
#include "Mgr/MessageMgr.h"
#include <QMessageBox>
#include <QCryptographicHash>

UpdatePassword::UpdatePassword(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::UpdatePassword)
{
    ui->setupUi(this);
    ui->InConfirmPwd->setEchoMode(QLineEdit::Password);
    ui->InNewPwd->setEchoMode(QLineEdit::Password);
    ui->InOldPwd->setEchoMode(QLineEdit::Password);
}

UpdatePassword::~UpdatePassword()
{
    delete ui;
}

void UpdatePassword::closeEvent(QCloseEvent *)
{
    delete this;
}

void UpdatePassword::on_BtnModify_clicked()
{
    std::string sOldPwd = QCryptographicHash::hash(ui->InOldPwd->text().toLocal8Bit(),QCryptographicHash::Md5).toHex().toStdString(); //用户密码须加密为MD5
    std::string sNewPwd = QCryptographicHash::hash(ui->InNewPwd->text().toLocal8Bit(),QCryptographicHash::Md5).toHex().toStdString(); //用户密码须加密为MD5
    std::string sConfirmPwd = ui->InConfirmPwd->text().toStdString();
    if ( !RulesMgr::Instance().check_password( ui->InNewPwd->text().toStdString().c_str() ) ) {
        qDebug("register : The password is invalid :%s ", sNewPwd.c_str() );
        QMessageBox::information(this, QMessageBox::tr("注册失败"),QMessageBox::tr("密码只能包含字母、数字或下划线，且长度在6至20之间"), QMessageBox::Ok, QMessageBox::Ok);
        return;
    }
    if (ui->InNewPwd->text() != ui->InConfirmPwd->text() ) {
        qDebug("The passwords are inconsistent, pwd : %s, confirm pwd : %s", sNewPwd.c_str(),sConfirmPwd.c_str());
        QMessageBox::information(this, tr("注册失败"),tr("确认密码同密码不一致!"), QMessageBox::Ok, QMessageBox::Ok);
        return;
    }
    cs::CSModifyUserInfoReq oReq;
    oReq.set_modifytype( cs::CSModifyUserInfoReq::MODIFY_USER_PASSWORD );
    oReq.set_oldpassword( std::move(sOldPwd) );
    auto pUser = oReq.mutable_userinfo();
    if ( !pUser ) {
        qDebug( "protobuf exception" );
        return;
    }
    pUser->set_passowrd( sNewPwd );
    Edc::Singleton<MessageMgr>::Instance().send_request_to_service( cs::CS_MODIFY_USER_INFO_REQ, oReq );
    ui->BtnModify->setEnabled(false);
}

