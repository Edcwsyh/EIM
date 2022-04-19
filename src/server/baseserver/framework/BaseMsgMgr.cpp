/*
    > File Name: BaseMsgMgr.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年02月10日 星期四 10时10分52秒
*/

#include "BaseMsgMgr.hpp"
#include "exception/LogException.hpp"
#include "log/LogMgr.hpp"
#include "log/Logger.hpp"
#include "network/NetworkErrorCode.h"
#include "network/Socket.hpp"
#include "base_message.pb.h"
#include "SocketExtension.hpp"
#include <arpa/inet.h>
#include <cstdio>
#include <netinet/in.h>
#include <sys/socket.h>
#include <utility>

namespace Edc {

uint64_t BaseMsgMgr::get_socket_id( const Socket& socket ) {
    auto [ iIp, iPort ] = socket.get_address_data();
    return ( ( uint64_t )iIp << 32 ) | iPort;
}

void BaseMsgMgr::send_message( uint64_t ullSocketID, uint32_t uMessageID, uint64_t ullSeqID, 
        const ::google::protobuf::Message& oData ) noexcept
{
    //先找到对应套接字
    auto pTarget = m_oSocketMap.find( ullSocketID );
    if ( m_oSocketMap.end() == pTarget ) {
        LOG_ERR( "This socket does no exist! socket id : %lu", ullSocketID );
        return;
    }
    Socket& oSocket = pTarget->second;
    baseproto::DataPkg oDataPkg;
    baseproto::DataHead* pDataHead = oDataPkg.mutable_head();
    if ( !pDataHead ) {
        LOG_ERR("Failed to obtain the data header" );
        return;
    }
    //填充数据包头
    pDataHead->set_megid( uMessageID );
    pDataHead->set_seqid( ullSeqID );
    //填充包体数据
    std::string oBinData;
    oData.SerializeToString( &oBinData );
    oDataPkg.set_data( std::move( oBinData ) );
    LOG_DBG( "Send message : { %s } to { %s }", oDataPkg.ShortDebugString().c_str(), oSocket.debug_info().c_str() );
    //发送数据
    oSocket << oDataPkg;
}

uint64_t BaseMsgMgr::get_seqID() noexcept {
    // 达到限制重置SeqID
    if ( m_ullSeqID > m_ullSeqIDEnd ) {
        m_ullSeqID = m_ullSeqIDBegin;
    }
    //找出一个可用的SeqID
    do {
        if ( !m_oSeqIDMap.count( m_ullSeqID ) ) {
            break;
        }
        ++m_ullSeqID;
    } while(true);
    return m_ullSeqID++;
}

void BaseMsgMgr::send_request( uint64_t ullCurSocketID, uint64_t ullTargetSocketID, 
        uint32_t uMessageID, uint64_t uSeqID, const ::google::protobuf::Message& oData ) noexcept
{
    uint64_t ullServerSeqID = get_seqID();
    LOG_INFO( "get seq id : %lu, save info : { seq id : %lu, socket id : %lu }", 
        ullServerSeqID, uSeqID, ullCurSocketID );
    auto oRes = m_oSeqIDMap.insert( std::make_pair( ullServerSeqID, SeqMap( uSeqID, ullCurSocketID ) ) );
    if ( !oRes.second ) {
        LOG_ERR( "Seqid conflict, server seqid : %lu, client seqid : %lu", ullServerSeqID, uSeqID );
        return ;
    }
    send_message( ullTargetSocketID, uMessageID, ullServerSeqID, oData );
}

std::string socketid_debug_info( uint64_t ullSocketID ) {
    in_addr ipInfo;
    ipInfo.s_addr = ullSocketID >> 32;
    uint32_t uPort = ullSocketID;
    char ip[INET6_ADDRSTRLEN];
    char buffer[BUFSIZ];
    if ( ::inet_ntop( AF_INET, &ipInfo, ip, INET_ADDRSTRLEN ) == nullptr ) {
        throw EdcLogException( NetworkErrorCode::ERROR_BASE_NETWORK, 
            "Failed to get the string IP address, errno : %d", errno );
    }
    snprintf( buffer, BUFSIZ, "ip : %s, port : %u", ip, uPort );
    return buffer;
}


}
