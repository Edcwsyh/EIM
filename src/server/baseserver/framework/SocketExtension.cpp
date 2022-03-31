/*
    > File Name: SocketExtension.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年02月10日 星期四 15时13分08秒
*/

#include "SocketExtension.hpp"
#include "exception/LogException.hpp"
#include "log/LogMgr.hpp"
#include <cstddef>
#include <cstdio>

namespace Edc {

Socket& operator>>( Socket& socket, baseproto::DataPkg& csPkg ) {
    ssize_t dataSize = 0;
    char buffer[NETWORK_MAX_SOCKET_BUFFER];
    ssize_t readSize = socket.read( &dataSize, sizeof( ssize_t ) );
    //前4字节记录该消息的总长度
    //读取消息结构
    if ( dataSize > NETWORK_MAX_SOCKET_BUFFER ) {
        throw EdcLogException( -1, "The received data exceeded the system limit, max data : %u, current data : %u", 
                NETWORK_MAX_SOCKET_BUFFER, dataSize );
    }
    readSize = socket.read( buffer, dataSize );
    if ( readSize != dataSize ) {
        LOG_WAR( "The data read does not match what is expected, need : %u, actual : %u", dataSize, readSize );
    }
    csPkg.ParseFromArray( buffer, readSize ); //反序列化
    LOG_INFO( "read size : %u", readSize +sizeof( ssize_t ) );
    return socket;
}

Socket& operator<<( Socket& socket, const baseproto::DataPkg& csPkg ) {
    char buffer[NETWORK_MAX_SOCKET_BUFFER + sizeof(ssize_t)];
    char* bufferBody = buffer + sizeof(ssize_t);
    ssize_t *dataSize = (ssize_t*)buffer;
    *dataSize = csPkg.ByteSizeLong();
    if ( *dataSize > NETWORK_MAX_SOCKET_BUFFER ) {
        throw EdcLogException( 
                -1, "Too much data needs to be written, max : %u, write data : %u, message info : %s, ip : %s", 
                NETWORK_MAX_SOCKET_BUFFER, dataSize, csPkg.ShortDebugString().c_str(), 
                socket.get_ipaddress().c_str() );
    }
    csPkg.SerializeToArray( bufferBody, *dataSize ); //序列化
    ssize_t writeSize = socket.write( buffer, *dataSize + sizeof(ssize_t) ); //发送数据
    if ( writeSize != *dataSize + sizeof(ssize_t) ) {
        LOG_WAR( "Write data is not the desired size!, need : %u, actual : %u", *dataSize, writeSize );
    }
    LOG_INFO( "write size : %u", writeSize);
    return socket;
}

}
