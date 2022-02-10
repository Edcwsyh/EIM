/*
    > File Name: SocketExtension.hpp 套接字扩展
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年02月10日 星期四 15时11分56秒
*/

#ifndef __SOCKETEXTENSION_EDC__
#define __SOCKETEXTENSION_EDC__

#include "network/Socket.hpp"
#include "base_message.pb.h"

//网络模块Socket最大缓冲大小( 单次传输数据最大大小 )
#define NETWORK_MAX_SOCKET_BUFFER 4096

namespace Edc {

//声明Socket传输函数
Socket& operator>>( Socket& socket, baseproto::DataPkg& csPkg );
Socket& operator<<( Socket& socket, const baseproto::DataPkg& csPkg );

}
#endif
