#include "WinLogin.h"
#include "ui_WinLogin.h"
#include "Mgr/WindowsMgr.h"
#include "cs_login.pb.h"
#include "base_message.pb.h"
#include "cs_enum.pb.h"
#include <QTcpSocket>
#include "Mgr/StringTools.h"
#include "Mgr/MessageMgr.h"
#include <QMessageBox>
#include <QCryptographicHash>

WinLogin::WinLogin(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::WinLogin)
{
    ui->setupUi(this);
    ui->InPwd->setEchoMode(QLineEdit::Password);
}

WinLogin::~WinLogin()
{
    delete ui;
}

void WinLogin::on_BtnRegister_clicked()
{
    //隐藏本界面,显示注册界面
    this->hide();
    WindowsMgr::instance().show_window(WindowsMgr::ENM_WIN_REGISTER);
}


void WinLogin::on_BtnLogin_clicked()
{
    if ( ui->InUsername->text().isEmpty() || ui->InPwd->text().isEmpty() ) {
        qDebug( "Username or password is empty!");
        QMessageBox::information(this, tr("登录失败"),tr("用户名和密码不能为空!"), QMessageBox::Ok, QMessageBox::Ok);
        return;
    }

    cs::CSLoginReq oReq;
    oReq.set_account( ui->InUsername->text().toStdString() );
    std::string sPwd = QCryptographicHash::hash(ui->InPwd->text().toLocal8Bit(),QCryptographicHash::Md5).toHex().toStdString(); //用户密码须加密为MD5
    oReq.set_password( sPwd );
    qDebug( "login : username : %s, password : %s",oReq.account().c_str(),oReq.password().c_str() );
    //TODO 发送请求
    Edc::Singleton<MessageMgr>::Instance().send_request_to_global(cs::CS_LOGIN_REQ, oReq );
}

