/*
    > File Name: LogException.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年01月13日 星期四 16时24分10秒
*/

#ifndef __LOGEXCEPTION_EDC__
#define __LOGEXCEPTION_EDC__

#include "EdcBaseException.hpp"
#include "log/LogMgr.hpp"
#include "log/Logger.hpp"

namespace Edc {

/**
 * @description 日志异常，抛出此异常通过日志输出信息
 */
class LogException : public BaseException {
private:

public:
    LogException() = delete;
    explicit LogException( int errorCode, std::string_view error, std::string_view file, 
        uint32_t line, std::string_view func ) : 
        BaseException( errorCode, error, file, line, func ) {  }

    virtual void exec() { 
        __LOG_ERR( "%s", m_file.c_str(), m_func.c_str(), m_line, m_error.c_str() );
    };
};

#define EdcLogException( _errorCode, _error, args... ) EdcException( LogException, _errorCode, _error, ##args )

}
#endif
