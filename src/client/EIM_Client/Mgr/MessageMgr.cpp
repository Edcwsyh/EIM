#include "MessageMgr.h"
#include "SeqIDMgr.h"
#include "base_message.pb.h"


MessageMgr::MessageMgr()
{
    m_oSocket.connectToHost("42.194.184.43", 50671);
    bool bConnectRes = m_oSocket.waitForConnected();
    qDebug(bConnectRes ? "Connect success" : "Connect fail");
}

void MessageMgr::send_request(uint32_t uMessageID, const Message &oMsg)
{
    if (!m_oSocket.waitForConnected(1) ) {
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
    m_oSocket.write( buffer, oPkg.ByteSizeLong() + sizeof(int64_t) );
    m_oSocket.waitForBytesWritten();
}
