/*
    > File Name: LogMgr.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2021年12月23日 星期四 11时52分14秒
*/


#include "LogMgr.hpp"
#include "log/Logger.hpp"
#include <string_view>
#include <cstdarg>

namespace EIM {

void LogMgr::write( Edc::Logger::LogLevel logLevel, const wchar_t* fmt, ... ) {
    wchar_t buffer[Edc::Logger::SIZE_FMT_BUF];
    va_list param;
    //格式化字符串
    va_start( param, fmt );
    vswprintf( buffer, sizeof(wchar_t) * Edc::Logger::SIZE_FMT_BUF, fmt, param );
    va_end( param );
    m_logger.write( buffer, logLevel );
}

}

