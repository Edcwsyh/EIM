#ifndef MESSAGEMGR_H
#define MESSAGEMGR_H

#include "Base/Singleton.hpp"
#include "base_message.pb.h"
#include <google/protobuf/message.h>
#include <QTcpSocket>
#include <memory>
#include<QCoreApplication>

class MessageMgr : public QObject
{
    Q_OBJECT
public:
    typedef ::google::protobuf::Message Message;
private:
    QTcpSocket m_oGlobalSocket;
    QTcpSocket m_oServiceSocket;
    std::unordered_map<uint32_t, std::unique_ptr<Message>> m_oMessageMap;
public:
    MessageMgr(QObject* parenet) : QObject( parenet ) {  }
    MessageMgr();
    virtual ~MessageMgr() override = default;
    // 初始化化
    void init();

    //注册可接收消息
    void register_message(uint32_t uMessageID, std::unique_ptr<Message> pMessage);

    void register_all_message();

    void handle_message(baseproto::DataPkg& oPkg);

    void read_global_message();

    void read_service_message();

    void read_message(QTcpSocket& oSocket);

    void send_request( uint32_t uMessageID, const Message& oMsg );

    Message* get_message_by_id(uint32_t uMessageID) const ;

};

#endif // MESSAGEMGR_H
