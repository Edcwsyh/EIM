#include "MessageMgr.h"
#include "SeqIDMgr.h"
#include "base_message.pb.h"
#include "cs_enum.pb.h"
#include "cs_login.pb.h"
#include "cs_friend.pb.h"
#include "WinLogin/WinLogin.h"
#include "WinLogin/LoginMessageHandler.h"
#include "WinChat/ChatMessageMgr.h"
#include "WinUser/FriendMessageMgr.h"
#include <QMessageBox>

MessageMgr::MessageMgr()
{


}

void MessageMgr::init()
{
    auto& oSocketInfo = m_oSocketInfo[SOCKET_GLOBAL];
    oSocketInfo.uIpAddRess = QHostAddress("42.194.184.43");
    oSocketInfo.uPort = 50671;
    if( !QObject::connect(&m_oSocketList[SOCKET_GLOBAL], &QTcpSocket::readyRead, this, &MessageMgr::read_global_message ) ) {
        qDebug("The signal slot fails to be connected, readyRead to read_message()");
    }
    if( !QObject::connect(&m_oSocketList[SOCKET_SERVICE], &QTcpSocket::readyRead, this, &MessageMgr::read_service_message ) ) {
        qDebug("The signal slot fails to be connected, readyRead to read_message()");
    }
    register_all_message(); //注册所有消息
}

void MessageMgr::update_service_info(uint32_t uIp, uint32_t uPort)
{
    auto& oSocketInfo = m_oSocketInfo[SOCKET_SERVICE];
    oSocketInfo.uIpAddRess = QHostAddress(uIp);
    oSocketInfo.uPort = uPort;
}

void MessageMgr::disconnect_service()
{
    m_oSocketList[SOCKET_SERVICE].disconnectFromHost();
    //m_oSocketList[SOCKET_SERVICE].waitForDisconnected();
}

void MessageMgr::disconnect_global()
{
    m_oSocketList[SOCKET_GLOBAL].disconnectFromHost();
    //m_oSocketList[SOCKET_GLOBAL].waitForDisconnected();
}

void MessageMgr::register_message(uint32_t uMessageID, std::unique_ptr<Message> pMessage)
{
    auto oRes = m_oMessageMap.insert( std::make_pair( uMessageID, std::move(pMessage) ) );
    if ( !oRes.second ) {
        qDebug( "Message registered, message id : %u", uMessageID );
    }
    qDebug("Register message : %u", uMessageID );
}

void MessageMgr::register_all_message()
{
    register_message(cs::CS_REGISTER_RES, std::make_unique<cs::CSRegisterRes>() ); //注册协议
    register_message(cs::CS_LOGIN_RES, std::make_unique<cs::CSLoginRes>()); //登录-验证协议
    register_message(cs::CS_USER_INIT_RES, std::make_unique<cs::CSUserInitRes>()); //登录-初始化协议
    register_message(cs::CS_LOGOUT_RES, std::make_unique<cs::CSLogoutRes>()); //登录-初始化协议
    register_message(cs::CS_QUERY_FRIEND_LIST_RES, std::make_unique<cs::CSQueryFriendListRes>()); //查询好友列表协议
    register_message(cs::CS_QUERY_USER_NAME_RES, std::make_unique<cs::CSQueryUserNameRes>()); //查询好友列表协议
    register_message(cs::CS_ADD_FRIREND_RES, std::make_unique<cs::CSAddFriendRes>()); //添加好友请求结果
    register_message(cs::CS_ADD_FRIEND_NODIFY, std::make_unique<cs::CSAddFriendNodify>()); //添加好友请求结果
    register_message(cs::CS_RESPOND_ADD_RES, std::make_unique<cs::CSResponAddRes>()); //同意添加好友结果
    register_message(cs::CS_ADD_FRIEND_RESULT_NOTIFY, std::make_unique<cs::CSAddFriendResultNotify>()); //好友请求结果
    register_message(cs::CS_DEL_FRIEND_RES, std::make_unique<cs::CSDelFriendRes>()); //删除好友请求结果
    register_message(cs::CS_UPDATE_FRIEND_LIST_NOTIFY, std::make_unique<cs::CSUpdateFriendListNotify>()); //好友列表变动通知
    register_message(cs::CS_REPEAT_LOGIN_NOTIFY, std::make_unique<cs::CSRepeatLoginNotify>()); //重复登录通知
    register_message(cs::CS_MODIFY_USER_INFO_RES, std::make_unique<cs::CSModifyUserInfoRes>()); //修改用户信息结果
    register_message(cs::CS_CHAT_INFO_NODIFY, std::make_unique<cs::CSChatInfoNodify>()); //聊天消息通知
    register_message(cs::CS_SEND_CHAT_INFO_RES, std::make_unique<cs::CSSendChatInfoRes>()); //聊天消息发送结果
}

void MessageMgr::handle_message(baseproto::DataPkg &oPkg)
{
    qDebug("Receive a new message : %s", oPkg.ShortDebugString().c_str() );
    auto pMessage = get_message_by_id(oPkg.head().megid() );
    if ( !pMessage ) {
        qDebug( "Not register message : %u", oPkg.head().megid() );
        return;
    }
    pMessage->ParseFromString(oPkg.data());
    qDebug("Receive pkg : %s", pMessage->ShortDebugString().c_str() );
    switch ( oPkg.head().megid() ) {
        case cs::CS_LOGIN_RES :
            LoginMessageHandler::Instance().handle_global_login( (cs::CSLoginRes&)(*pMessage) );
            break;
        case cs::CS_LOGOUT_RES :
            LoginMessageHandler::Instance().handle_logout_result( (cs::CSLogoutRes&)(*pMessage) );
            break;
        case cs::CS_REGISTER_RES:
            LoginMessageHandler::Instance().handle_register_result( (cs::CSRegisterRes&)(*pMessage) );
            break;
        case cs::CS_USER_INIT_RES:
            LoginMessageHandler::Instance().handle_user_init_result( (cs::CSUserInitRes&)(*pMessage) );
            break;
        case cs::CS_QUERY_USER_NAME_RES :
            ChatMessageMgr::Instance().handle_query_username( (cs::CSQueryUserNameRes&)(*pMessage) );
            break;
        case cs::CS_ADD_FRIREND_RES :
            FriendMessageMgr::Instance().handle_add_friend_result( (cs::CSAddFriendRes&)(*pMessage) );
            break;
        case cs::CS_ADD_FRIEND_NODIFY :
            FriendMessageMgr::Instance().handle_add_friend_notify( (cs::CSAddFriendNodify&)(*pMessage));
            break;
        case cs::CS_RESPOND_ADD_RES :
            FriendMessageMgr::Instance().handle_respon_add_friend( (cs::CSResponAddRes&)(*pMessage));
            break;
        case cs::CS_QUERY_FRIEND_LIST_RES:
            FriendMessageMgr::Instance().handle_query_friend_list( (cs::CSQueryFriendListRes&)(*pMessage) );
            break;
        case cs::CS_ADD_FRIEND_RESULT_NOTIFY:
            FriendMessageMgr::Instance().handle_friend_reply( (cs::CSAddFriendResultNotify&)(*pMessage) );
            break;
        case cs::CS_DELETE_FRIEND_RES:
            FriendMessageMgr::Instance().handle_del_friend_result( (cs::CSDelFriendRes&)(*pMessage) );
            break;
        case cs::CS_UPDATE_FRIEND_LIST_NOTIFY:
            FriendMessageMgr::Instance().handle_friend_update_notify( (cs::CSUpdateFriendListNotify&)(*pMessage) );
            break;
        case cs::CS_REPEAT_LOGIN_NOTIFY:
            LoginMessageHandler::Instance().handle_repeat_login( (cs::CSRepeatLoginNotify&)(*pMessage) );
            break;
        case cs::CS_MODIFY_USER_INFO_RES:
            FriendMessageMgr::Instance().handle_modify_user_result( (cs::CSModifyUserInfoRes&)(*pMessage) );
            break;
        case cs::CS_SEND_CHAT_INFO_RES:
            ChatMessageMgr::Instance().handle_chat_result( (cs::CSSendChatInfoRes&)(*pMessage) );
            break;
        case cs::CS_CHAT_INFO_NODIFY:
            ChatMessageMgr::Instance().handle_chat_notify( (cs::CSChatInfoNodify&)(*pMessage) );
            break;
        default :
            qDebug("Unsupported message, message :%u", oPkg.head().megid() );
            break;
    }
}

void MessageMgr::read_global_message()
{
    read_message(SOCKET_GLOBAL);
}

void MessageMgr::read_service_message()
{
    read_message(SOCKET_SERVICE);
}

void MessageMgr::read_message(MessageMgr::SocketType uSocketID)
{
    auto& oSocket = m_oSocketList[uSocketID];
    if ( !oSocket.waitForConnected() ) {
        qDebug("Sokcet is no connect, socket id : %u", uSocketID);
    }
    char buffer[BUFSIZ];
    int64_t readSize = oSocket.read( buffer, sizeof(int64_t) );
    if ( readSize != sizeof(int64_t) ) {
        qDebug("read exception, read size : %ld, except : %llu, socket id :%u", readSize, sizeof(int64_t), uSocketID);
        return;
    }
    int64_t illSize = *(int64_t*)buffer;
    readSize = oSocket.read( buffer, illSize );
    if ( readSize != illSize ) {
        qDebug("read exception read size : %ld, except : %ld, socket id : %u", readSize, illSize, uSocketID);
        return;
    }
    baseproto::DataPkg oPkg;
    oPkg.ParseFromArray(buffer, illSize);
    handle_message(oPkg);
}

void MessageMgr::send_request( MessageMgr::SocketType uSocketID, uint32_t uMessageID, const Message &oMsg)
{
    auto& oSocket = m_oSocketList[uSocketID];
    if (!oSocket.waitForConnected(0) ) {
        oSocket.close();
        qDebug("Socket no connect, will connect");
        auto& oServerInfo = m_oSocketInfo[uSocketID];
        oSocket.connectToHost(oServerInfo.uIpAddRess, oServerInfo.uPort);
        if ( !oSocket.waitForConnected() ) {
            qDebug("connect fail, socket id : %u, ipdata :%s, port : %u", uSocketID, oServerInfo.uIpAddRess.toString().toStdString().c_str(), oServerInfo.uPort);
            QMessageBox::information(nullptr, QMessageBox::tr("网络异常"),QMessageBox::tr("连接服务器失败, 请检查网络"), QMessageBox::Ok, QMessageBox::Ok);
            return;
        }
        qDebug("connect success, socket id : %u", uSocketID);
    }
    qDebug("Message ID : %u, send data : %s", uMessageID, oMsg.ShortDebugString().c_str());
    baseproto::DataPkg oPkg;
    auto pHead = oPkg.mutable_head();
    pHead->set_megid(uMessageID);
    pHead->set_seqid( SeqIDMgr::Instance().get_seqID() );
    oPkg.set_data(oMsg.SerializeAsString());
    char buffer[BUFSIZ + sizeof(int64_t)];
    int64_t* illSize = (int64_t*)buffer;
    *illSize = oPkg.ByteSizeLong();
    oPkg.SerializePartialToArray(buffer + sizeof(int64_t), BUFSIZ);
    qDebug("send data : %s", oPkg.ShortDebugString().c_str());
    oSocket.write( buffer, oPkg.ByteSizeLong() + sizeof(int64_t) );
    oSocket.waitForBytesWritten();
    //read_message();
}

MessageMgr::Message *MessageMgr::get_message_by_id(uint32_t uMessageID) const
{
    if ( auto oTarget = m_oMessageMap.find(uMessageID); m_oMessageMap.end() != oTarget ) {
        return oTarget->second.get();
    }
    return nullptr;
}
