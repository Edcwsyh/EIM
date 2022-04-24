#include "LocalUser.h"
#include "WinChat/WinChat.h"
#include "Mgr/WindowsMgr.h"
#include <memory>
#include <QDebug>

LocalUser::LocalUser()
{

}

BaseUser *LocalUser::get_friend_by_id(uint64_t ullUserID)
{
    if ( auto oTarget = m_oFriendList.find(ullUserID); m_oFriendList.end() == oTarget ) {
        return nullptr;
    } else {
        return &oTarget->second;
    }
}

bool LocalUser::base_add_friend(BaseUser &&oFriend)
{
    auto oRes = m_oFriendList.insert( std::make_pair( oFriend.get_user_id(), std::forward<BaseUser>(oFriend) ) );
    if ( !oRes.second ) {
        qDebug("insert friend list fail, user id : %lu", oFriend.get_user_id() );
    }
    return oRes.second;
}

void LocalUser::base_del_friend(uint64_t ullUserID)
{
    m_oFriendList.erase(ullUserID);
}

void LocalUser::add_firend(BaseUser &&oFriend)
{
    auto oRes = m_oFriendList.insert( std::make_pair( oFriend.get_user_id(), std::forward<BaseUser>(oFriend) ) );
    if ( !oRes.second ) {
        qDebug("insert friend list fail, user id : %lu", oFriend.get_user_id() );
        return;
    }
    // 同步刷新聊天窗口
    WinChat* pWinChat = dynamic_cast<WinChat*>( WindowsMgr::Instance().get_window(WindowsMgr::ENM_WIN_CHAT) );
    if ( !pWinChat) {
        qDebug( "get chat windows fail" );
        return;
    }
    pWinChat->add_friends( oRes.first->second );
}

void LocalUser::del_friend(uint64_t ullUserID)
{
    m_oFriendList.erase(ullUserID);
    // 同步刷新聊天窗口
    WinChat* pWinChat = dynamic_cast<WinChat*>( WindowsMgr::Instance().get_window(WindowsMgr::ENM_WIN_CHAT) );
    if ( !pWinChat) {
        qDebug( "get chat windows fail" );
        return;
    }
    pWinChat->update_friends();
}
