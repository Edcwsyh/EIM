#include "FriendRequestListMgr.h"
#include "Mgr/WindowsMgr.h"
#include "WinChat/WinFriendRequestList.h"

FriendRequestListMgr::FriendRequestListMgr()
{

}

void FriendRequestListMgr::add_request(FriendRequest &&oRequest) noexcept
{
    // 过滤重复请求
    if ( m_oRequestList.count( oRequest.get_user_id() ) ) {
        return;
    }
    m_oRequestList.insert( std::make_pair( oRequest.get_user_id(), std::move(oRequest) ) );
    // 尝试同步刷新申请队列
    auto pWinFriendList = dynamic_cast<WinFriendRequestList*>( WindowsMgr::Instance().get_window(WindowsMgr::ENM_WIN_FRIEND_REQUEST) );
    if ( pWinFriendList ) {
        pWinFriendList->update_request_list();
    }
}

void FriendRequestListMgr::remove_request(uint64_t ullUserID) noexcept
{
    m_oRequestList.erase(ullUserID);
    // 同步刷新申请队列
    auto pWinFriendList = dynamic_cast<WinFriendRequestList*>( WindowsMgr::Instance().get_window(WindowsMgr::ENM_WIN_FRIEND_REQUEST) );
    if ( pWinFriendList ) {
        pWinFriendList->update_request_list();
    }
}
