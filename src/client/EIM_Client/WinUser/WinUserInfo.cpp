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
#include "WinChat/WinChat.h"
#include "Mgr/WindowsMgr.h"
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
    ui->TxtUsernameDisplay->setReadOnly(true);
    ui->TxtAccountDisplay->setReadOnly(true);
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

void WinUserInfo::set_friendInfo(const UserItem & oFriend)
{
    m_ullUserID = oFriend.get_userid();
    ui->TxtUsernameDisplay->setText( oFriend.get_username() );
    ui->TxtAccountDisplay->setText( oFriend.get_account() );
    ui->BtnAddFriend->setText("删除好友");
    QObject::connect( ui->BtnAddFriend, SIGNAL(clicked()), this, SLOT(BtnDelFriend_clicked()) );
}

void WinUserInfo::set_btn_name(const char *name)
{
    ui->BtnAddFriend->setText(name);
}

void WinUserInfo::send_del_friend_request()
{
    cs::CSDelFriendReq oReq;
    oReq.set_userid(m_ullUserID);
    Edc::Singleton<MessageMgr>::Instance().send_request_to_service( cs::CS_DEL_FRIEND_REQ, oReq );
    LocalUser::Instance().del_friend( m_ullUserID );
}

void WinUserInfo::BtnModifyUserInfo_clicked()
{
    ui->TxtUsernameDisplay->setReadOnly(false);
    ui->BtnAddFriend->setText("确认修改");
    QObject::connect( ui->BtnAddFriend, SIGNAL(clicked()), this, SLOT(BtnConfirmModify_clicked()) );
}

void WinUserInfo::BtnConfirmModify_clicked()
{
    cs::CSModifyUserInfoReq oReq;
    oReq.set_modifytype(cs::CSModifyUserInfoReq::MODIFY_USER_NAME);
    auto pUser = oReq.mutable_userinfo();
    if ( !pUser ) {
        qDebug("Protobuf exception");
        return;
    }
    LocalUser::Instance().set_name( ui->TxtUsernameDisplay->text().toStdString() );
    LocalUser::Instance().to_protobuf( *pUser );
    Edc::Singleton<MessageMgr>::Instance().send_request_to_service( cs::CS_MODIFY_USER_INFO_REQ,oReq );
    // 同步刷新聊天窗口
    WinChat* pWinChat = dynamic_cast<WinChat*>(WindowsMgr::Instance().get_window(WindowsMgr::ENM_WIN_CHAT) );
    if ( !pWinChat ) {
        qDebug("get chat windows fail");
        return;
    }
    pWinChat->update_username();
    close();
}

void WinUserInfo::BtnAddFriend_clicked()
{
    auto pWinRequest = new WinFriendRequest( m_ullUserID, ui->TxtUsernameDisplay->text() );
    pWinRequest->show();
}

void WinUserInfo::BtnDelFriend_clicked()
{
    char buffer[BUFSIZ];
    snprintf(buffer, BUFSIZ,"确认删除好友[%s]?", ui->TxtUsernameDisplay->text().toStdString().c_str());
    QMessageBox:: StandardButton result = QMessageBox::information(this, QMessageBox::tr("删除好友"),QMessageBox::tr(buffer), QMessageBox::Yes|QMessageBox::No);
    switch(result) {
        case QMessageBox::Yes:
            qDebug("delete friend %s", ui->TxtUsernameDisplay->text().toStdString().c_str() );
            send_del_friend_request();
            break;
        case QMessageBox::No:
            qDebug("cancel delete friend %s", ui->TxtUsernameDisplay->text().toStdString().c_str() );
            break;
        default :
            qDebug("Processing of the result is not supported, result : %u", result);
            return;
    }
}

