#include "FriendMessageMgr.h"
#include "Mgr/ErrorInfoMgr.h"
#include "User/FriendRequestListMgr.h"
#include "User/LocalUser.h"
#include "WinChat/WinChat.h"
#include "Mgr/WindowsMgr.h"
#include <QMessageBox>
#include "Mgr/MessageMgr.h"
#include "WinLogin/LoginMessageHandler.h"

FriendMessageMgr::FriendMessageMgr()
{

}

void FriendMessageMgr::handle_add_friend_result(const cs::CSAddFriendRes &oRes)
{
    if ( oRes.error() ) {
        ErrorInfoMgr::Instance().displayer_error(nullptr, oRes.error());
        return;
    }
    QMessageBox::information(nullptr, QMessageBox::tr("添加好友"),QMessageBox::tr("发送好友请求成功"), QMessageBox::Ok, QMessageBox::Ok);
}

void FriendMessageMgr::handle_add_friend_notify(const cs::CSAddFriendNodify &oRes)
{
    FriendRequest oRequest;
    oRequest.set_verifyInfo( oRes.verifyinfo() );
    oRequest.set_account( oRes.userinfo().account() );
    oRequest.set_name( oRes.userinfo().username() );
    oRequest.set_user_id( oRes.userinfo().userid() );
    oRequest.set_idx( oRes.msgidx() );
    FriendRequestListMgr::Instance().add_request( std::move(oRequest) );
}

void FriendMessageMgr::handle_respon_add_friend(const cs::CSResponAddRes &oRes)
{
    if ( oRes.error() ) {
        ErrorInfoMgr::Instance().displayer_error(nullptr, oRes.error());
        return;
    }
    QMessageBox::information(nullptr, QMessageBox::tr("添加好友"),QMessageBox::tr("已成功添加好友"), QMessageBox::Ok, QMessageBox::Ok);
}

void FriendMessageMgr::handle_query_friend_list(const cs::CSQueryFriendListRes &oRes)
{
    if ( oRes.error() ) {
        ErrorInfoMgr::Instance().displayer_error(nullptr, oRes.error());
        return;
    }
    for ( auto &oUser : oRes.userlist()) {
        BaseUser oFriend;
        oFriend.set_user_id( oUser.userid() );
        oFriend.set_account( oUser.account() );
        oFriend.set_name( oUser.username() );
        LocalUser::Instance().add_firend( std::move(oFriend) );
    }
    auto& oWinChat = dynamic_cast<WinChat&>( WindowsMgr::Instance().open_window(WindowsMgr::ENM_WIN_CHAT, std::make_unique<WinChat>() ) );
    oWinChat.init_windows(); //初始化聊天窗口
    //隐藏登录并打开聊天窗口
    WindowsMgr::Instance().hide_window(WindowsMgr::ENM_WIN_LOGIN);
    oWinChat.show();
    // 关闭登录与注册窗口
    WindowsMgr::Instance().close_window(WindowsMgr::ENM_WIN_LOGIN);
    WindowsMgr::Instance().close_window(WindowsMgr::ENM_WIN_REGISTER);
    // 处理临时消息
    {
        auto pMsg = LocalUser::Instance().get_tmp_msg();
        if ( pMsg ) {
            LoginMessageHandler::Instance().proc_tmp_msg(*pMsg);
            LocalUser::Instance().clear_tmp_msg(); //处理完后清除离线消息
        } else {
            qDebug( "No tmp msg");
        }
    }
    //关闭Global的连接
    Edc::Singleton<MessageMgr>::Instance().disconnect_global();
}

void FriendMessageMgr::handle_friend_reply(const cs::CSAddFriendResultNotify &oRes)
{
    if ( oRes.result() ) {
        BaseUser oFriend;
        oFriend.set_user_id( oRes.userinfo().userid() );
        oFriend.set_account( oRes.userinfo().account() );
        oFriend.set_name( oRes.userinfo().username() );
        LocalUser::Instance().add_firend( std::move(oFriend) );
        char buffer[BUFSIZ];
        snprintf( buffer, BUFSIZ, "成功添加好友 :%s", oRes.userinfo().username().c_str() );
        QMessageBox::information(WindowsMgr::Instance().get_window(WindowsMgr::ENM_WIN_CHAT), QMessageBox::tr("添加好友成功"),QMessageBox::tr(buffer), QMessageBox::Ok, QMessageBox::Ok);
    }
}

void FriendMessageMgr::handle_del_friend_result(const cs::CSDelFriendRes &oRes)
{
    if ( oRes.error() ) {
        ErrorInfoMgr::Instance().displayer_error(nullptr, oRes.error());
        return;
    }
    QMessageBox::information(nullptr, QMessageBox::tr("删除好友"),QMessageBox::tr("删除好友成功"), QMessageBox::Ok, QMessageBox::Ok);
}

void FriendMessageMgr::handle_friend_update_notify(const cs::CSUpdateFriendListNotify &oRes)
{
    switch ( oRes.operatetyep() ) {
        //新增好友
        case cs::CSUpdateFriendListNotify::FRIEND_LIST_ADD:
        {
            for( auto& oPBUser : oRes.userlist() ) {
                BaseUser oUser;
                oUser.set_user_id(oPBUser.userid());
                oUser.set_account(oPBUser.account());
                oUser.set_name(oPBUser.username());
                LocalUser::Instance().base_add_friend(std::move(oUser));
            }
            break;
        }
        //删除好友
        case cs::CSUpdateFriendListNotify::FRIEND_LIST_DELETE :
        {
            for( auto& oPBUser : oRes.userlist()) {
                LocalUser::Instance().base_del_friend(oPBUser.userid());
            }
            break;
        }
        // 覆盖整个列表
        case cs::CSUpdateFriendListNotify::FRIEND_LIST_OVERRIDE:
        {
            LocalUser::Instance().clear_friend_list();
            for( auto& oPBUser : oRes.userlist() ) {
                BaseUser oUser;
                oUser.set_user_id(oPBUser.userid());
                oUser.set_account(oPBUser.account());
                oUser.set_name(oPBUser.username());
                LocalUser::Instance().base_add_friend(std::move(oUser));
            }
            break;
        }
        default:
            qDebug("handle friend update notify fail, no operate type : %u", oRes.operatetyep());
            break;
    }
    // 若打开聊天窗口则同步刷新数据
    WinChat* pWinChat = dynamic_cast<WinChat*>(WindowsMgr::Instance().get_window(WindowsMgr::ENM_WIN_CHAT) );
    if ( !pWinChat ) {
        qDebug("get chat windows fail");
        return;
    }
    pWinChat->update_friends();
}

void FriendMessageMgr::handle_modify_user_result(const cs::CSModifyUserInfoRes &oRes)
{
    if ( oRes.error() ) {
        ErrorInfoMgr::Instance().displayer_error(nullptr, oRes.error());
        return;
    }
    QMessageBox::information(nullptr, QMessageBox::tr("修改信息"),QMessageBox::tr("修改成功!"), QMessageBox::Ok, QMessageBox::Ok);
}
