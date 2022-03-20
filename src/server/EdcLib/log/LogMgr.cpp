/*
    > File Name: LogMgr.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2021年12月23日 星期四 11时52分14秒
*/

#include "LogMgr.hpp"
#include "Logger.hpp"
#include "LogErrorCode.h"
#include <iostream>
#include <string_view>
#include <cstdarg>
#include <utility>

namespace Edc {

void LogMgr::write( Edc::Logger::LogLevel logLevel, const char* fmt, ... ) noexcept {
    if ( logLevel > m_uLogLevel ) {
        return;
    }
//若定义日志安全宏，则进行判断
#ifdef __EDC_LOG_SECURITY__
    if ( !m_oLoggerList[logLevel].get() ) {
        std::cerr << "Unregistered log level,  level : " << logLevel << std::endl;
        return;
    }
#endif
    char buffer[Edc::Logger::SIZE_FMT_BUF];
    va_list param;
    //格式化字符串
    va_start( param, fmt );
    vsnprintf( buffer, sizeof(char) * Edc::Logger::SIZE_FMT_BUF, fmt, param );
    va_end( param );
    m_oLoggerList[logLevel]->write( buffer, logLevel );
}

}

