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
    ui->TxtUsernameDisplay->setReadOnly(true);
    ui->TxtAccountDisplay->setReadOnly(true);
    ui->TxtBirthdayDisplay->setReadOnly(true);
    ui->TxtGenderDisplay->setEditable(false);

    ui->TxtGenderDisplay->hide();
    ui->TxtBirthdayDisplay->hide();
    ui->TxtGender->hide();
    ui->TxtBirthday->hide();

    ui->TxtBirthdayDisplay->setCalendarPopup(true);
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
    QDateTime oDateTime;
    oDateTime.setSecsSinceEpoch( oUserInfo.get_birthday() );
    ui->TxtBirthdayDisplay->setDateTime( oDateTime );
    ui->TxtGenderDisplay->setCurrentIndex( oUserInfo.get_gender() );
    ui->BtnAddFriend->setText("删除好友");
    QObject::connect( ui->BtnAddFriend, SIGNAL(clicked()), this, SLOT(BtnDelFriend_clicked()) );
}

void WinUserInfo::set_userinfo(const LocalUser& oUserInfo )
{
    m_ullUserID = oUserInfo.get_user_id();
    ui->TxtUsernameDisplay->setText( oUserInfo.get_name().c_str() );
    ui->TxtAccountDisplay->setText( oUserInfo.get_account().c_str() );
    QDateTime oDateTime;
    oDateTime.setSecsSinceEpoch( oUserInfo.get_birthday() );
    ui->TxtBirthdayDisplay->setDateTime( oDateTime );
    ui->TxtGenderDisplay->setCurrentIndex( oUserInfo.get_gender() );
    ui->BtnAddFriend->setText("编辑个人信息");
    ui->BtnAddFriend->disconnect();
    ui->TxtGenderDisplay->show();
    ui->TxtGender->show();
    ui->TxtBirthday->show();
    ui->TxtBirthdayDisplay->show();
    QObject::connect( ui->BtnAddFriend, SIGNAL(clicked()), this, SLOT(BtnModifyUserInfo_clicked()) );
}

void WinUserInfo::set_friendInfo(const UserItem & oFriend)
{
    m_ullUserID = oFriend.get_userid();
    ui->TxtUsernameDisplay->setText( oFriend.get_username() );
    ui->TxtAccountDisplay->setText( oFriend.get_account() );
    QDateTime oDateTime;
    oDateTime.setSecsSinceEpoch( oFriend.get_birthday() );
    ui->TxtBirthdayDisplay->setDateTime( oDateTime );
    ui->TxtGenderDisplay->setCurrentIndex( oFriend.get_gender() );
    ui->BtnAddFriend->setText("删除好友");
    ui->TxtGenderDisplay->show();
    ui->TxtGender->show();
    ui->TxtBirthday->show();
    ui->TxtBirthdayDisplay->show();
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
    ui->TxtBirthdayDisplay->setReadOnly(false);
    ui->TxtGenderDisplay->setEditable(true);
    ui->BtnAddFriend->setText("确认修改");
    QObject::connect( ui->BtnAddFriend, SIGNAL(clicked()), this, SLOT(BtnConfirmModify_clicked()) );
}

void WinUserInfo::BtnConfirmModify_clicked()
{
    cs::CSModifyUserInfoReq oReq;
    oReq.set_modifytype(cs::CSModifyUserInfoReq::MODIFY_USER_NAME | cs::CSModifyUserInfoReq::MODIFY_USER_BIRTHDAY | cs::CSModifyUserInfoReq::MODIFY_USER_GENDER );
    auto pUser = oReq.mutable_userinfo();
    if ( !pUser ) {
        qDebug("Protobuf exception");
        return;
    }
    LocalUser::Instance().set_name( ui->TxtUsernameDisplay->text().toStdString() );
    LocalUser::Instance().set_birthday( ui->TxtBirthdayDisplay->dateTime().toSecsSinceEpoch() );
    uint8_t uGender = baseproto::UserInfo::USER_GENDER_UNKNOW;
    if ( "男" == ui->TxtGenderDisplay->currentText() ) {
        uGender = baseproto::UserInfo::USER_GENDER_BOY;
    } else if ( "女" == ui->TxtGenderDisplay->currentText() ) {
        uGender = baseproto::UserInfo::USER_GENDER_GIRL;
    }
    LocalUser::Instance().set_gender( uGender );
    LocalUser::Instance().to_protobuf( *pUser );
    Edc::Singleton<MessageMgr>::Instance().send_request_to_service( cs::CS_MODIFY_USER_INFO_REQ,oReq );
    // 同步刷新聊天窗口
    WinChat* pWinChat = dynamic_cast<WinChat*>(WindowsMgr::Instance().get_window(WindowsMgr::ENM_WIN_CHAT) );
    if ( !pWinChat ) {
        qDebug("get chat windows fail");
        return;
    }
    BtnModifyUserInfo_clicked();
    pWinChat->update_username();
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

