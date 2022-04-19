/*
    > File Name: SocketException.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年04月05日 星期二 15时01分21秒
*/

#include <cerrno>
#include "SocketException.hpp"
#include "BaseDispenser.hpp"
#include "log/LogMgr.hpp"
#include "FrameworkMgr.hpp"

namespace Edc {

void SocketException::exec() {
    if ( !( m_pExceptionSocket ) ) {
        LOG_ERR( "SocketException object creation incomplete!" );
    }
    switch ( get_error_code() ) {
        // 对端正常关闭套接字
        case ERR_OTHER_CLOSE_NORMAL : 
            LOG_INFO( "The peer closes the socket properly, socket : { %s }", 
                m_pExceptionSocket->debug_info().c_str() );
            break;
        case ERR_READ_EXCEPTION : 
            handle_read_errno();
            break;
        case ERR_UNKNOW : 
            LOG_ERR( "Unknow error, errno : %d, socket : { %s }", 
                errno, m_pExceptionSocket->debug_info().c_str() );
            break;
        default:
            LOG_ERR( "Unsupported exception handling, error code : %d", get_error_code() );
            break;
    }
    // 断开连接
    FrameworkMgr::instance().get_dispener().disconnect( *m_pExceptionSocket );
}

void SocketException::handle_read_errno() {
    switch ( errno ) {
        case EAGAIN : 
            LOG_ERR( "EAGAIN ERROR! socket : { %s }", m_pExceptionSocket->debug_info().c_str() );
            break;
        case EINTR :
            LOG_ERR( "EINTR ERROR! socket : { %s }", m_pExceptionSocket->debug_info().c_str() );
            break;
        default :
            LOG_WAR( "The peer end is abnormally shut down!, socket : { %s }", 
                m_pExceptionSocket->debug_info().c_str() );
            break;
    }
}

}
