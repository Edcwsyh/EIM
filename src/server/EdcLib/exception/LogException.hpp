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
    explicit LogException( std::string_view error ) : BaseException( error ) {  };
    explicit LogException( std::string&& error ) : BaseException ( std::move( error ) ) {  };

    virtual void exec() { 
        LogMgr::instance().write( Logger::ENM_LOG_LEVEL_ERROR, m_error.c_str() );
    };
};

#define EdcLogException( _error, args... ) EdcException( LogException, _error, ##args )

}
#endif
