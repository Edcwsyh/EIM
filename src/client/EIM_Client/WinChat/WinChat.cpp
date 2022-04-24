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
#include "WinChat/WinSearch.h"
#include "WinUser/WinUserInfo.h"
#include "WinChat/WinFriendRequestList.h"
#include "UI/UpdatePassword.h"

WinChat::WinChat(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::WinChat)
{
    ui->setupUi(this);
    ui->TxtCHatTips->setText("");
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
}


void WinChat::on_listFriend_itemDoubleClicked(QListWidgetItem *item)
{
    UserItem* pUserItem = dynamic_cast<UserItem*>( ui->listFriend->itemWidget( item ) );
    if ( !pUserItem ) {
        qDebug("There is no corresponding widget for this column");
        return;
    }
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

