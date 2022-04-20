#include "MessageMgr.h"
#include "SeqIDMgr.h"
#include "base_message.pb.h"
#include "cs_enum.pb.h"
#include "cs_login.pb.h"
#include "WinLogin/WinLogin.h"
#include "WinLogin/LoginMessageHandler.h"

MessageMgr::MessageMgr()
{
    m_oGlobalSocket.connectToHost("42.194.184.43", 50671);
    bool bConnectRes = m_oGlobalSocket.waitForConnected();
    qDebug(bConnectRes ? "Connect success" : "Connect fail");
}

void MessageMgr::init()
{
    if( !QObject::connect(&m_oGlobalSocket, &QTcpSocket::readyRead, this, &MessageMgr::read_global_message ) ) {
        qDebug("The signal slot fails to be connected, readyRead to read_message()");
    }
    if( !QObject::connect(&m_oServiceSocket, &QTcpSocket::readyRead, this, &MessageMgr::read_service_message ) ) {
        qDebug("The signal slot fails to be connected, readyRead to read_message()");
    }
    register_all_message();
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
    register_message(cs::CS_REGISTER_RES, std::make_unique<cs::CSRegisterRes>() );
    register_message(cs::CS_LOGIN_RES, std::make_unique<cs::CSLoginRes>());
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
        case cs::CS_REGISTER_RES:
            LoginMessageHandler::Instance().handle_register_result( (cs::CSRegisterRes&)(*pMessage) );
            break;
        default :
            qDebug("Unsupported message, message :%u", oPkg.head().megid() );
            break;
    }
}

void MessageMgr::read_global_message()
{
    read_message(m_oGlobalSocket);
}

void MessageMgr::read_service_message()
{
    read_message(m_oServiceSocket);
}

void MessageMgr::read_message(QTcpSocket &oSocket)
{
    char buffer[BUFSIZ];
    int64_t readSize = oSocket.read( buffer, sizeof(int64_t) );
    if ( readSize != sizeof(int64_t) ) {
        qDebug("read exception, read size : %ld, except : %u", readSize, sizeof(int64_t));
        return;
    }
    int64_t illSize = *(int64_t*)buffer;
    readSize = oSocket.read( buffer, illSize );
    if ( readSize != illSize ) {
        qDebug("read exception read size : %ld, except : %ld", readSize, illSize);
        return;
    }
    baseproto::DataPkg oPkg;
    oPkg.ParseFromArray(buffer, illSize);
    handle_message(oPkg);
}

void MessageMgr::send_request(uint32_t uMessageID, const Message &oMsg)
{
    if (!m_oGlobalSocket.waitForConnected(1) ) {
        qDebug("Socket no connect");
        return;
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
    m_oGlobalSocket.write( buffer, oPkg.ByteSizeLong() + sizeof(int64_t) );
    m_oGlobalSocket.waitForBytesWritten();
    //read_message();
}

MessageMgr::Message *MessageMgr::get_message_by_id(uint32_t uMessageID) const
{
    if ( auto oTarget = m_oMessageMap.find(uMessageID); m_oMessageMap.end() != oTarget ) {
        return oTarget->second.get();
    }
    return nullptr;
}
