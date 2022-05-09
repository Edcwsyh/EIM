#include "WinChat.h"
#include "ui_WinChat.h"
#include "User/LocalUser.h"
#include "Mgr/StringTools.h"
#include "cs_login.pb.h"
#include "cs_chat.pb.h"
#include "cs_enum.pb.h"
#include "Mgr/MessageMgr.h"
#include "Mgr/WindowsMgr.h"
#include "WinLogin/WinLogin.h"
#include "WinLogin/WinRegister.h"
#include "WinChat/WinSearch.h"
#include "WinUser/WinUserInfo.h"
#include "WinChat/WinFriendRequestList.h"
#include "UI/UpdatePassword.h"
#include <ctime>
#include <QDateTime>

WinChat::WinChat(QWidget *parent) :
    QWidget(parent),
    m_ullChatUserID(0),
    ui(new Ui::WinChat)
{
    ui->setupUi(this);
    ui->TxtCHatTips->setText("");
    ui->TxtChatHistory->setReadOnly(true);
    ui->BtnSend->setEnabled(false);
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
    for ( auto& [_, oUser] : LocalUser::Instance().get_user_list() ) {
        add_friends( oUser );
    }
}

void WinChat::add_friends( const BaseUser& oUser )
{
    auto pUserItem = new UserItem;
    pUserItem->set_data(oUser.get_user_id(), oUser.get_account().c_str(), oUser.get_name().c_str());
    pUserItem->set_birthday( oUser.get_birthday() );
    pUserItem->set_gender( oUser.get_gender() );
    qDebug("friend birthday : %lu", pUserItem->get_birthday() );
    QListWidgetItem* pBaseItem = new QListWidgetItem;
    pBaseItem->setSizeHint( pUserItem->sizeHint() );
    ui->listFriend->addItem(pBaseItem);
    ui->listFriend->setItemWidget(pBaseItem, pUserItem);
}

void WinChat::update_friends()
{
    ui->listFriend->clear();
    for ( auto& [_, oUser] : LocalUser::Instance().get_user_list() ) {
        add_friends( oUser );
    }
}

void WinChat::update_username()
{
    ui->TxtNameDisplay->setText( LocalUser::Instance().get_name().c_str() );
}

void WinChat::add_chat_history(const baseproto::UserMessage &oMsg)
{
    switch( oMsg.messagetype() ) {
        case baseproto::UserMessage::USER_MSG_PRIVATE_CHAT : //私聊
            add_private_chat_history(oMsg);
            break;
        case baseproto::UserMessage::USER_MSG_GROUP_CHAT : //群聊
            qDebug("Group chat is not supported");
            break;
        default:
            qDebug("The added chat message type is not supported, message type : %u", oMsg.messagetype());
            break;
    }
}

void WinChat::refersh_chat_history()
{
    // 切换聊天记录
    auto pUser = LocalUser::Instance().get_friend_by_id( m_ullChatUserID );
    if ( !pUser ) {
        qDebug( "Get friend fail, user id : %lu", m_ullChatUserID );
        return;
    }
    std::string oAllChat;
    for ( auto& oChatInfo : pUser->get_chat_history() ) {
        oAllChat += oChatInfo.to_string();
    }
    ui->TxtChatHistory->clear();
    ui->TxtChatHistory->setText( oAllChat.c_str() );
}

void WinChat::add_private_chat_history(const baseproto::UserMessage &oMsg)
{
    const std::string *pSenderName = nullptr;
    BaseUser* pUser = LocalUser::Instance().get_friend_by_id( m_ullChatUserID );
    if ( !pUser ) {
        qDebug("get friend fail :%lu", m_ullChatUserID);
        return;
    }
    if ( oMsg.source() == LocalUser::Instance().get_user_id() ) {
        pSenderName = &LocalUser::Instance().get_name();
    } else {
        pSenderName = &pUser->get_name();
    }
    ChatInfo oChatInfo( oMsg.sendtime(), oMsg.content(), *pSenderName );
    pUser->add_chat_history( oChatInfo );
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


void WinChat::on_BtnUserInfo_clicked()
{
    WinUserInfo* pUserInfo = new WinUserInfo;
    pUserInfo->set_userinfo( LocalUser::Instance() );
    pUserInfo->show();
}


void WinChat::on_BtnFriendRequest_clicked()
{
    WindowsMgr::Instance().open_window( WindowsMgr::ENM_WIN_FRIEND_REQUEST, std::make_unique<WinFriendRequestList>() );
    WindowsMgr::Instance().show_window(WindowsMgr::ENM_WIN_FRIEND_REQUEST);
}


void WinChat::on_listFriend_itemClicked(QListWidgetItem *item)
{
    UserItem* pUserItem = dynamic_cast<UserItem*>( ui->listFriend->itemWidget( item ) );
    if ( !pUserItem ) {
        qDebug("There is no corresponding widget for this column");
        return;
    }
    char buffer[BUFSIZ];
    snprintf(buffer,BUFSIZ, "正在与好友[%s]进行聊天", pUserItem->get_username().toStdString().c_str() );
    ui->TxtCHatTips->setText( buffer );
    m_ullChatUserID = pUserItem->get_userid();
    refersh_chat_history(); //刷新聊天历史
    ui->BtnSend->setEnabled(true); //开启按钮
}


void WinChat::on_listFriend_itemDoubleClicked(QListWidgetItem *item)
{
    UserItem* pUserItem = dynamic_cast<UserItem*>( ui->listFriend->itemWidget( item ) );
    if ( !pUserItem ) {
        qDebug("There is no corresponding widget for this column");
        return;
    }
    BaseUser* oFriend = LocalUser::Instance().get_friend_by_id( pUserItem->get_userid() );
    auto pWinUserInfo = new WinUserInfo;
    pWinUserInfo->set_friendInfo( *pUserItem );
    pWinUserInfo->show();
}


void WinChat::on_BtnUpdatePwd_clicked()
{
    auto pWinPwd = new UpdatePassword;
    if ( !pWinPwd ) {
        qDebug( "get modify pwd fail" );
        return;
    }
    pWinPwd->show();
}


void WinChat::on_BtnSend_clicked()
{
    cs::CSSendChatInfoReq oReq;
    auto pMsg = oReq.mutable_messagebody();
    if ( !pMsg ) {
        qDebug("protobuf exception, mutable msg fail");
        return;
    }
    pMsg->set_source(LocalUser::Instance().get_user_id());
    pMsg->set_sendtime( time(nullptr) );
    pMsg->set_messagetype( baseproto::UserMessage::USER_MSG_PRIVATE_CHAT );
    pMsg->set_target(m_ullChatUserID);
    pMsg->set_content( ui->InMessage->toPlainText().toStdString() );
    ui->InMessage->clear();
    // 添加到本地聊天记录
    add_chat_history(*pMsg);
    refersh_chat_history();
    Edc::Singleton<MessageMgr>::Instance().send_request_to_service( cs::CS_SEND_CHAT_INFO_REQ, oReq );
}

