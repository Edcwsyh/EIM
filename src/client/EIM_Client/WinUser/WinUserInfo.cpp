#include "WinUserInfo.h"
#include "ui_WinUserInfo.h"
#include "UI/UserItem.h"
#include "User/BaseUser.h"
#include "User/LocalUser.h"
#include "WinFriendRequest.h"
#include "User/FriendRequestListMgr.h"
#include "cs_friend.pb.h"
#include "cs_enum.pb.h"
#include "Mgr/MessageMgr.h"
#include <QMessageBox>

WinUserInfo::WinUserInfo(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::WinUserInfo)
{
    ui->setupUi(this);
    ui->TxtPwdDisplay->hide();
    ui->TxtPwd->hide();
    ui->TxtPwdDisplay->hide();
    ui->TxtPwdDisplay->setEchoMode(QLineEdit::Password);
    ui->TxtUsernameDisplay->setEnabled(false);
    ui->TxtAccountDisplay->setEnabled(false);
}

WinUserInfo::~WinUserInfo()
{
    qDebug("destructor WinUserInfo");
    delete ui;
}

void WinUserInfo::closeEvent(QCloseEvent *e)
{
    // 关闭窗口时释放此窗口
    delete this;
}

void WinUserInfo::set_userinfo(const UserItem & oUserInfo)
{
    m_ullUserID = oUserInfo.get_userid();
    ui->TxtUsernameDisplay->setText( oUserInfo.get_username() );
    ui->TxtAccountDisplay->setText( oUserInfo.get_account() );
    ui->BtnAddFriend->setText("添加好友");
    QObject::connect( ui->BtnAddFriend, SIGNAL(clicked()), this, SLOT(BtnAddFriend_clicked()) );
}

void WinUserInfo::set_userinfo(const BaseUser& oUserInfo )
{
    m_ullUserID = oUserInfo.get_user_id();
    ui->TxtUsernameDisplay->setText( oUserInfo.get_name().c_str() );
    ui->TxtAccountDisplay->setText( oUserInfo.get_account().c_str() );
    ui->BtnAddFriend->setText("删除好友");
    QObject::connect( ui->BtnAddFriend, SIGNAL(clicked()), this, SLOT(BtnDelFriend_clicked()) );
}

void WinUserInfo::set_userinfo(const LocalUser& oUserInfo )
{
    m_ullUserID = oUserInfo.get_user_id();
    ui->TxtUsernameDisplay->setText( oUserInfo.get_name().c_str() );
    ui->TxtAccountDisplay->setText( oUserInfo.get_account().c_str() );
    //ui->TxtPwd->show();
    //ui->TxtPwdDisplay->show();
    ui->BtnAddFriend->setText("编辑个人信息");
    ui->BtnAddFriend->disconnect();
    QObject::connect( ui->BtnAddFriend, SIGNAL(clicked()), this, SLOT(BtnModifyUserInfo_clicked()) );
}

void WinUserInfo::BtnModifyUserInfo_clicked()
{
    ui->TxtUsernameDisplay->setEnabled(true);
    ui->TxtAccountDisplay->setEnabled(true);
    ui->BtnAddFriend->setText("确认修改");
    QObject::connect( ui->BtnAddFriend, SIGNAL(clicked()), this, SLOT(BtnConfirmModify_clicked()) );
}

void WinUserInfo::BtnConfirmModify_clicked()
{
    QMessageBox::information(this, QMessageBox::tr("Debug"),QMessageBox::tr("确认修改信息!"), QMessageBox::Ok, QMessageBox::Ok);
}

void WinUserInfo::BtnAddFriend_clicked()
{
    auto pWinRequest = new WinFriendRequest( m_ullUserID, ui->TxtUsernameDisplay->text() );
    pWinRequest->show();
    ui->BtnAddFriend->setEnabled(false);
}

void WinUserInfo::BtnDelFriend_clicked()
{
    QMessageBox::information(this, QMessageBox::tr("Debug"),QMessageBox::tr("删除好友"), QMessageBox::Ok, QMessageBox::Ok);
}

