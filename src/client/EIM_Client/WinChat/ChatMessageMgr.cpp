#include "ChatMessageMgr.h"
#include "WinChat/WinSearch.h"
#include "WinChat/WinChat.h"
#include "Mgr/WindowsMgr.h"
#include "ui_WinSearch.h"
#include "QString"
#include "UI/UserItem.h"
#include "ui_UserItem.h"
#include "User/LocalUser.h"
#include "Mgr/ErrorInfoMgr.h"
#include <QMessageBox>

ChatMessageMgr::ChatMessageMgr()
{

}

void ChatMessageMgr::handle_query_username(const cs::CSQueryUserNameRes &oRes)
{
    //QMessageBox::information(nullptr, QMessageBox::tr("查询用户结果"),QMessageBox::tr(oRes.DebugString().c_str()), QMessageBox::Ok, QMessageBox::Ok);
    if ( !oRes.userlist_size() ) {
        QMessageBox::information(nullptr, QMessageBox::tr("查找失败"),QMessageBox::tr("没有这样的用户!"), QMessageBox::Ok, QMessageBox::Ok);
        return;
    }
    WinSearch* pWinSearch = dynamic_cast<WinSearch*>(WindowsMgr::Instance().get_window(WindowsMgr::ENM_WIN_SEARCH));
    if (!pWinSearch) {
        QMessageBox::information(nullptr, QMessageBox::tr("系统异常"),QMessageBox::tr("获取查询用户窗口失败"), QMessageBox::Ok, QMessageBox::Ok);
        return;
    }
    // 先清空原列表
    pWinSearch->clear_userlist();
    // 将查询到的信息添加到用户列表中
    for ( auto oUser : oRes.userlist() ) {
        if ( oUser.userid() == LocalUser::Instance().get_user_id() ) {
            // 过滤自己
            continue;
        }
        UserItem* newItem = new UserItem;
        newItem->set_data( oUser.userid(),QString( oUser.account().c_str() ), QString(oUser.username().c_str()) );
        pWinSearch->add_item_to_userlist( newItem );
    }
}

void ChatMessageMgr::handle_chat_notify(const cs::CSChatInfoNodify &oRes)
{
   auto oMsg = oRes.messagebody();
   BaseUser* pUser = LocalUser::Instance().get_friend_by_id( oMsg.source() );
   if ( !pUser ) {
       qDebug("Not found user, user id : %lu", oMsg.source());
       return;
   }
   ChatInfo oChatInfo( oMsg.sendtime(), oMsg.content(), pUser->get_name() );
   pUser->add_chat_history( oChatInfo );
   WinChat* pWinChat = dynamic_cast<WinChat*>(WindowsMgr::Instance().get_window( WindowsMgr::ENM_WIN_CHAT ) );
   if ( !pWinChat ) {
       qDebug( "get chat windows fail" );
       return;
   }
   pWinChat->refersh_chat_history();
}

void ChatMessageMgr::handle_chat_result(const cs::CSSendChatInfoRes &oRes)
{
    if ( oRes.error() ) {
        ErrorInfoMgr::Instance().displayer_error(nullptr, oRes.error());
        return;
    }
}
