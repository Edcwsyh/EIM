#include "LoginMessageHandler.h"
#include "Mgr/WindowsMgr.h"
#include "Mgr/ErrorInfoMgr.h"
#include "WinLogin/WinRegister.h"
#include "WinLogin/WinLogin.h"
#include "Mgr/MessageMgr.h"
#include "cs_enum.pb.h"
#include "User/LocalUser.h"
#include "WinChat/WinChat.h"
#include "User/FriendRequest.h"
#include "User/FriendRequestListMgr.h"
#include "cs_friend.pb.h"

LoginMessageHandler::LoginMessageHandler()
{

}

void LoginMessageHandler::handle_global_login(const cs::CSLoginRes &oRes)
{
    if ( oRes.error() ) {
        ErrorInfoMgr::Instance().displayer_error(WindowsMgr::instance().get_window(WindowsMgr::ENM_WIN_LOGIN), oRes.error() );
        return;
    }
    //TODO 处理连接至Service，并发送初始化请求
    Edc::Singleton<MessageMgr>::Instance().update_service_info( oRes.address(), oRes.port() );
    cs::CSUserInitReq oReq;
    oReq.set_userid(oRes.userid());
    oReq.set_verifykey(oRes.verifykey());
    Edc::Singleton<MessageMgr>::Instance().send_request_to_service(cs::CS_USER_INIT_REQ, oReq);
}

void LoginMessageHandler::handle_register_result(const cs::CSRegisterRes &oRes)
{
    WinRegister* pWinRegister = dynamic_cast<WinRegister*>( WindowsMgr::instance().get_window(WindowsMgr::ENM_WIN_REGISTER) );
    if ( oRes.error() ) {
        ErrorInfoMgr::Instance().displayer_error(pWinRegister, oRes.error() );
        return;
    }
    if ( !pWinRegister ) {
        qDebug("Failed to get the registration window");
        ErrorInfoMgr::Instance().displayer_error(nullptr, -100);
        return;
    }
    QMessageBox:: StandardButton result = QMessageBox::information(WindowsMgr::instance().get_window(WindowsMgr::ENM_WIN_REGISTER), QMessageBox::tr("注册成功"),QMessageBox::tr("注册成功！是否返回登录页面？"), QMessageBox::Yes|QMessageBox::No);
    switch(result) {
        case QMessageBox::Yes:
            pWinRegister->hide();
            WindowsMgr::Instance().show_window(WindowsMgr::ENM_WIN_LOGIN);
            qDebug("return login pag");
            break;
        case QMessageBox::No:
            return;
        default :
            qDebug("Processing of the result is not supported, result : %u", result);
            return;
    }
    // 清空用户输入的注册信息
    pWinRegister->clear_register_info();
}

void LoginMessageHandler::handle_user_init_result(const cs::CSUserInitRes &oRes)
{
    // 填充用户信息
    LocalUser::Instance().from_protobuf(oRes.userinfo());
    if ( oRes.error()) {
        ErrorInfoMgr::Instance().displayer_error(WindowsMgr::Instance().get_window(WindowsMgr::ENM_WIN_LOGIN), oRes.error() );
        return;
    }
    //TODO 查询好友数据
    cs::CSQueryFriendListReq oReq;
    auto pUserList = oReq.mutable_useridlist();
    if (!pUserList) {
        ErrorInfoMgr::Instance().displayer_error(WindowsMgr::Instance().get_window(WindowsMgr::ENM_WIN_LOGIN), -100 );
        qDebug("Protobuf exception");
        return;
    }
    *pUserList = oRes.userinfo().bindata().friendlist();
    // 处理好友申请的消息
    for ( auto &oMsg : oRes.userinfo().bindata().persistentmsg() ) {
        FriendRequest oRequest;
        oRequest.set_idx(oMsg.msgidx());
        oRequest.set_verifyInfo( oMsg.content() ) ;
        baseproto::UserInfo oTmpUser;
        oTmpUser.ParseFromString( oMsg.extradata() );
        oRequest.set_user_id( oTmpUser.userid() );
        oRequest.set_account( oTmpUser.account() );
        oRequest.set_name( oTmpUser.username() );
        FriendRequestListMgr::Instance().add_request( std::move(oRequest) );
    }
    // 若好友列表为空则不发送请求直接打开聊天窗口
    if (pUserList->empty()) {
        auto& oWinChat = dynamic_cast<WinChat&>( WindowsMgr::Instance().open_window(WindowsMgr::ENM_WIN_CHAT, std::make_unique<WinChat>() ) );
        oWinChat.init_windows(); //初始化聊天窗口
        //隐藏登录并打开聊天窗口
        WindowsMgr::Instance().hide_window(WindowsMgr::ENM_WIN_LOGIN);
        oWinChat.show();
        // 关闭登录与注册窗口
        WindowsMgr::Instance().close_window(WindowsMgr::ENM_WIN_LOGIN);
        WindowsMgr::Instance().close_window(WindowsMgr::ENM_WIN_REGISTER);
        // 处理离线消息
        proc_tmp_msg( oRes.userinfo().msgbindata() );
        //关闭Global的连接
        Edc::Singleton<MessageMgr>::Instance().disconnect_global();
    } else {
        // 好友列表不为空时请求Global获取好友数据
        Edc::Singleton<MessageMgr>::Instance().send_request_to_global(cs::CS_QUERY_FRIEND_LIST_REQ, oReq);
        // 处理离线消息
        auto pTmpMsg = std::make_unique<baseproto::MsgBinData>();
        *pTmpMsg = oRes.userinfo().msgbindata();
        LocalUser::Instance().set_tmp_msg( std::move( pTmpMsg ) );
    }
}

void LoginMessageHandler::handle_logout_result(const cs::CSLogoutRes &oRes)
{
    if ( oRes.error() ) {
        ErrorInfoMgr::Instance().displayer_error(WindowsMgr::instance().get_window(WindowsMgr::ENM_WIN_CHAT), oRes.error() );
        return;
    }
    // 退出成功, 清空本地用户数据
    LocalUser::Instance().clear_data();
    // 关闭聊天窗口, 打开登录、注册窗口
    WindowsMgr::Instance().open_window(WindowsMgr::ENM_WIN_LOGIN, std::make_unique<WinLogin>());
    WindowsMgr::Instance().open_window(WindowsMgr::ENM_WIN_REGISTER, std::make_unique<WinRegister>());
    WindowsMgr::Instance().hide_window(WindowsMgr::ENM_WIN_CHAT);
    WindowsMgr::Instance().close_window((WindowsMgr::ENM_WIN_CHAT));
    WindowsMgr::Instance().close_window((WindowsMgr::ENM_WIN_FRIEND_REQUEST));
    WindowsMgr::Instance().show_window(WindowsMgr::ENM_WIN_LOGIN);
}

void LoginMessageHandler::handle_repeat_login(const cs::CSRepeatLoginNotify &oRes)
{
    //弹出提示异地登录
    QHostAddress oIP(oRes.address());
    char buffer[BUFSIZ];
    snprintf(buffer, BUFSIZ, "用户在其他设备登录,请检查密码是否泄露\n登录IP : %s", oIP.toString().toStdString().c_str());
    QMessageBox::information(nullptr, QMessageBox::tr("用户在其他设备登录!"),QMessageBox::tr(buffer), QMessageBox::Ok, QMessageBox::Ok);
    LocalUser::Instance().clear_data();
    WindowsMgr::Instance().open_window(WindowsMgr::ENM_WIN_LOGIN, std::make_unique<WinLogin>());
    WindowsMgr::Instance().open_window(WindowsMgr::ENM_WIN_REGISTER, std::make_unique<WinRegister>());
    WindowsMgr::Instance().hide_window(WindowsMgr::ENM_WIN_CHAT);
    WindowsMgr::Instance().close_window((WindowsMgr::ENM_WIN_CHAT));
    WindowsMgr::Instance().close_window((WindowsMgr::ENM_WIN_FRIEND_REQUEST));
    WindowsMgr::Instance().show_window(WindowsMgr::ENM_WIN_LOGIN);
}

void LoginMessageHandler::proc_tmp_msg(const baseproto::MsgBinData& oMsgData)
{
    for ( auto& oMsg : oMsgData.messagelist() ) {
        switch ( oMsg.messagetype() ) {
            case baseproto::UserMessage::USER_MSG_PRIVATE_CHAT :
                proc_private_chat_msg( oMsg );
                break;
            case baseproto::UserMessage::USER_MSG_ADD_FRIEND_RES :
            {
                baseproto::UserInfo oUser;
                oUser.ParseFromString( oMsg.extradata() );
                BaseUser oFriend;
                oFriend.from_protobuf( oUser );
                LocalUser::Instance().add_firend( std::move(oFriend) );
                break;
            }
            case baseproto::UserMessage::USER_MSG_DEL_FRIEND :
                LocalUser::Instance().del_friend( oMsg.source() );
                break;
            default:
                qDebug( "This type of message is not currently supported, message id : %u", oMsg.messagetype() );
                break;
        }
    }
}

void LoginMessageHandler::proc_private_chat_msg(const baseproto::UserMessage &oMsg)
{
    auto pFriend = LocalUser::Instance().get_friend_by_id( oMsg.source() );
    if ( !pFriend ) {
        qDebug( "No Friend, user id : %lu", oMsg.source() );
        return;
    }
    ChatInfo oChatInfo( oMsg.sendtime(), oMsg.content(), pFriend->get_name() );
    pFriend->add_chat_history( oChatInfo );
}
