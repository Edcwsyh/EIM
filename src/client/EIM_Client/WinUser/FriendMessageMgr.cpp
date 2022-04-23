#include "FriendMessageMgr.h"
#include "Mgr/ErrorInfoMgr.h"
#include "User/FriendRequestListMgr.h"
#include <QMessageBox>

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
