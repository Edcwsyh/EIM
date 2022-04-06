/*
    > File Name: SocketException.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年04月05日 星期二 14时58分48秒
*/

#ifndef __SOCKETCLOSEEXCEPTION_EDC__
#define __SOCKETCLOSEEXCEPTION_EDC__

#include "exception/EdcBaseException.hpp"
#include "FrameworkErrorCode.h"

namespace Edc {

class Socket;
class BaseDispenser;

class SocketException : public BaseException {
//Type
public:
    enum ErrorCode {
        ERR_OTHER_CLOSE_NORMAL = ::ErrorCode::ENM_BASE_NETWORK_START, //906000 对方正常关闭套接字
        ERR_READ_EXCEPTION, // 906001 套接字读取异常
        ERR_UNKNOW, // 906002 未知错误
    };
    
//Constant
public:
protected:
    
//Member Variables
protected:
    Socket* m_pExceptionSocket;
    
//Static Member Variables
protected:
    
//Member Function
public:
    SocketException() = delete;
    explicit SocketException( const SocketException& ) = default;
    explicit SocketException( SocketException&& ) = default;
    ~SocketException() = default;
    SocketException& operator=( const SocketException& ) = default;
    SocketException& operator=( SocketException&& ) = default;

    SocketException( int errorCode, Socket& oExceptionSocket ) : 
        BaseException( errorCode, "", "", 0, "" ), m_pExceptionSocket( &oExceptionSocket ) {  }

    virtual const char* what() const noexcept override { return "Socket exception!"; };
    // 处理异常
    virtual void exec() override;
    // 处理errno错误
    void handle_read_errno();

//Static Member Function
public:
    
};

}

#endif
