#include "ChatMessageMgr.h"
#include "WinChat/WinSearch.h"
#include "Mgr/WindowsMgr.h"
#include "ui_WinSearch.h"
#include "QString"
#include "UI/UserItem.h"
#include "ui_UserItem.h"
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
        UserItem* newItem = new UserItem;
        newItem->set_data( oUser.userid(),QString( oUser.account().c_str() ), QString(oUser.username().c_str()) );
        pWinSearch->add_item_to_userlist( newItem );
    }
}
