/*
    > File Name: BaseMsgMgr.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年02月10日 星期四 10时10分52秒
*/

#include "BaseMsgMgr.hpp"
#include "exception/LogException.hpp"
#include "network/Socket.hpp"
#include "base_message.pb.h"
#include "SocketExtension.hpp"
#include <cstdint>
#include <cstring>
#include <utility>

namespace Edc {

uint64_t BaseMsgMgr::get_socket_id( const Socket& socket ) {
    auto [ iIp, iPort ] = socket.get_address_data();
    return ( ( uint64_t )iIp << 32 ) | iPort;
}

void BaseMsgMgr::send_message( uint64_t ullSocketID, uint32_t uMessageID, uint32_t uSeqID, 
        ::google::protobuf::Message& oData )
{
    //先找到对应套接字
    auto pTarget = m_oSocketMap.find( ullSocketID );
    if ( m_oSocketMap.end() == pTarget ) {
        throw EdcTerminationException( 
                FrameError::ERROR_SOCKET_NOT_EXITS, 
            "This socket does not exist!, socket id : %llu", ullSocketID );
    }
    Socket& oSocket = pTarget->second;
    baseproto::DataPkg oDataPkg;
    baseproto::DataHead* pDataHead = oDataPkg.mutable_head();
    if ( !pDataHead ) {
        throw EdcTerminationException( 
            FrameError::ERROR_PROTO, 
            "Failed to obtain the data header" );
    }
    //填充数据包头
    pDataHead->set_megid( uMessageID );
    pDataHead->set_seqid( uSeqID );
    //填充包体数据
    std::string oBinData;
    oData.SerializeToString( &oBinData );
    oDataPkg.set_data( std::move( oBinData ) );
    //发送数据
    oSocket << oDataPkg;
}

}
