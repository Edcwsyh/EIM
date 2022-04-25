#include "WinFriendRequestList.h"
#include "ui_WinFriendRequestList.h"
#include "User/FriendRequestListMgr.h"
#include "UI/UserItem.h"
#include "WinUser/WinFriendVerify.h"
#include "Mgr/WindowsMgr.h"

WinFriendRequestList::WinFriendRequestList(QWidget *parent) :
    QWidget(parent),
    ui(new Ui::WinFriendRequestList)
{
    ui->setupUi(this);
    update_request_list();
}

WinFriendRequestList::~WinFriendRequestList()
{
    delete ui;
}

void WinFriendRequestList::update_request_list()
{
    ui->listRequest->clear();
    auto& oRequestMap = FriendRequestListMgr::Instance().get_request_list();
    for ( auto&[_, oUserInfo] : oRequestMap ) {
        auto pUserItem = new UserItem();
        pUserItem->set_data( oUserInfo.get_user_id(), oUserInfo.get_account().c_str(), oUserInfo.get_name().c_str() );
        pUserItem->set_verify_info( oUserInfo.get_verifyInfo() );
        pUserItem->set_idx( oUserInfo.get_idx() );
        QListWidgetItem* pBaseItem = new QListWidgetItem;
        pBaseItem->setSizeHint( pUserItem->sizeHint() );
        ui->listRequest->addItem(pBaseItem);
        ui->listRequest->setItemWidget(pBaseItem, pUserItem);
    }
}

void WinFriendRequestList::closeEvent(QCloseEvent *e)
{
    WindowsMgr::Instance().close_window( WindowsMgr::ENM_WIN_FRIEND_REQUEST );
}

void WinFriendRequestList::on_listRequest_itemDoubleClicked(QListWidgetItem *item)
{
    UserItem* pUserItem = dynamic_cast<UserItem*>( ui->listRequest->itemWidget( item ) );
    if ( !pUserItem ) {
        qDebug("There is no corresponding widget for this column");
        return;
    }
    auto pWinFriendVerify = new WinFriendVerify;
    pWinFriendVerify->set_userinfo( *pUserItem );
    pWinFriendVerify->show();
}
