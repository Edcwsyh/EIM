/*
    > File Name: NetworkErrorCode.h
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年02月12日 星期六 15时47分30秒
*/

#ifndef __NETWORKERRORCODE_EDC__
#define __NETWORKERRORCODE_EDC__

#include "base/EdcLibErrorCode.hpp"

namespace NetworkErrorCode {

enum NetworkError {
    //1000
    ERROR_BASE_NETWORK = ErrorCode::ENM_ERROR_NETWORK_START, //系统接口错误 1000
    ERROR_SOCKET_NO_INIT,                         //套接字未初始化 1001
    ERROR_INVALID_IP,                             //无效的IP地址 1002
    ERROR_UNKNOW_SOCKET_FAMILY,                   //未知的套接字类型 1003

};

}

#endif
