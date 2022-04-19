/*
    > File Name: SocketExtension.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年02月10日 星期四 15时13分08秒
*/

#include "SocketExtension.hpp"
#include "SocketException.hpp"
#include "exception/LogException.hpp"
#include "log/LogMgr.hpp"
#include <cstddef>
#include <cstdio>

namespace Edc {

void handle_read_fail( int64_t readSize, Socket& socket ) {
    int iError = 0;
    switch ( readSize ) {
        case 0 : iError = SocketException::ERR_OTHER_CLOSE_NORMAL;break;
        case -1 : iError = SocketException::ERR_READ_EXCEPTION;break;
        default : iError = SocketException::ERR_UNKNOW;break;
    }
    throw SocketException( iError, socket );
}

Socket& operator>>( Socket& socket, baseproto::DataPkg& csPkg ) {
    int64_t dataSize = 0;
    char buffer[NETWORK_MAX_SOCKET_BUFFER];
    int64_t readSize = socket.read( &dataSize, sizeof( int64_t ) );
    // TODO 此处代码待优化 判断读取是否发生异常
    if ( readSize != sizeof( int64_t ) ) {
        LOG_WAR( "The data read does not match what is expected, need : %u, actual : %u", readSize, sizeof(int64_t) );
        handle_read_fail( readSize, socket );
    }
    //前4字节记录该消息的总长度
    //读取消息结构
    if ( dataSize > NETWORK_MAX_SOCKET_BUFFER ) {
        throw EdcLogException( -1, "The received data exceeded the system limit, max data : %u, current data : %u", 
                NETWORK_MAX_SOCKET_BUFFER, dataSize );
    }
    readSize = socket.read( buffer, dataSize );
    //TODO 此处代码待优化, 判断读取是否发生异常
    if ( readSize != dataSize ) {
        LOG_WAR( "The data read does not match what is expected, need : %u, actual : %u", readSize, dataSize );
        handle_read_fail( readSize, socket );
    }
    csPkg.ParseFromArray( buffer, readSize ); //反序列化
    //LOG_INFO( "read size : %u", readSize +sizeof( int64_t ) );
    return socket;
}

Socket& operator<<( Socket& socket, const baseproto::DataPkg& csPkg ) {
    char buffer[NETWORK_MAX_SOCKET_BUFFER + sizeof(int64_t)];
    char* bufferBody = buffer + sizeof(int64_t);
    int64_t *dataSize = (int64_t*)buffer;
    *dataSize = csPkg.ByteSizeLong();
    if ( *dataSize > NETWORK_MAX_SOCKET_BUFFER ) {
        throw EdcLogException( 
                -1, "Too much data needs to be written, max : %u, write data : %u, message info : %s, ip : %s", 
                NETWORK_MAX_SOCKET_BUFFER, dataSize, csPkg.ShortDebugString().c_str(), 
                socket.get_ipaddress().c_str() );
    }
    csPkg.SerializeToArray( bufferBody, *dataSize ); //序列化
    int64_t writeSize = socket.write( buffer, *dataSize + sizeof(int64_t) ); //发送数据
    if ( writeSize != *dataSize + sizeof(int64_t) ) {
        LOG_WAR( "Write data is not the desired size!, need : %u, actual : %u", *dataSize, writeSize );
    }
    //LOG_INFO( "write size : %u", writeSize);
    return socket;
}

}
