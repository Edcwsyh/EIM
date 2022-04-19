#ifndef MESSAGEMGR_H
#define MESSAGEMGR_H

#include "Base/Singleton.hpp"
#include <google/protobuf/message.h>
#include <QTcpSocket>

class MessageMgr : public Edc::Singleton<MessageMgr>
{
public:
    typedef ::google::protobuf::Message Message;
private:
    QTcpSocket m_oSocket;
public:
    MessageMgr();

    void send_request( uint32_t uMessageID, const Message& oMsg );

};

#endif // MESSAGEMGR_H
