#ifndef MESSAGEMGR_H
#define MESSAGEMGR_H

#include "Base/Singleton.hpp"
#include "base_message.pb.h"
#include <google/protobuf/message.h>
#include <QTcpSocket>
#include <memory>
#include <QCoreApplication>
#include <array>

class MessageMgr : public QObject
{
    Q_OBJECT
public:
    typedef ::google::protobuf::Message Message;

    enum SocketType {
        SOCKET_GLOBAL,
        SOCKET_SERVICE,
        _ENM_SOCKET_NUM
    };

    struct ServerInfo {
        QHostAddress uIpAddRess;
        uint32_t uPort;
    };

private:
    std::array<QTcpSocket, _ENM_SOCKET_NUM> m_oSocketList;
    std::array<ServerInfo, _ENM_SOCKET_NUM> m_oSocketInfo;
    std::unordered_map<uint32_t, std::unique_ptr<Message>> m_oMessageMap;
public:
    MessageMgr(QObject* parenet) : QObject( parenet ) {  }
    MessageMgr();
    virtual ~MessageMgr() override = default;
    // 初始化化
    void init();

    void update_service_info( uint32_t uIp, uint32_t uPort );

    void disconnect_service();

    void disconnect_global();

    //注册可接收消息
    void register_message(uint32_t uMessageID, std::unique_ptr<Message> pMessage);

    void register_all_message();

    void handle_message(baseproto::DataPkg& oPkg);

    void read_global_message();

    void read_service_message();

    void read_message(SocketType uSocketID);

    void send_request_to_global( uint32_t uMessageID, const Message& oMsg ) { send_request(SOCKET_GLOBAL, uMessageID, oMsg); }

    void send_request_to_service(uint32_t uMessageID, const Message& oMsg) { send_request(SOCKET_SERVICE, uMessageID, oMsg); }

    void send_request( SocketType uSocketID, uint32_t uMessage, const Message& oMsg );

    Message* get_message_by_id(uint32_t uMessageID) const ;

};

#endif // MESSAGEMGR_H
