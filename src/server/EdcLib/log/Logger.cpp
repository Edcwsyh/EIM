/*
    > File Name: Logger.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: Sun 28 Mar 2021 09:44:00 PM CST
*/

#include "Logger.hpp"
#include "LogErrorCode.h"
#include "base/Singleton.hpp"
#include "exception/EdcBaseException.hpp"
#include "tools/String/StringTools.hpp"
#include <algorithm>
#include <cstdio>
#include <cwchar>
#include <iostream>
#include <cstring>
#include <mutex>
#include <new>
#include <stdexcept>
#include <cstdarg>
#include <string_view>

namespace Edc{

Logger::Logger():m_bufferLock( nullptr ), m_writerLock( nullptr ), m_logLevel( Logger::ENM_LOG_LEVEL_INFO ) {  }

Logger::Logger( std::string_view logPath, Logger::LogLevel logLevel, bool multithreading ):
    m_logPath( logPath ), m_bufferLock( nullptr ), m_writerLock( nullptr ), m_logLevel( logLevel )
{
    m_writer.open( m_logPath, std::ios::app );
    if ( !m_writer ) {
        throw EdcTerminationException( LogError::ERROR_OPEN_FILE, 
            "File opening failure, file : %s ", m_logPath.c_str() );
    }
    //若指定线程安全，则初始化锁
    if ( multithreading ) {
        m_bufferLock = new std::mutex;
        m_writerLock = new std::mutex;
    }
}

Logger::LogLevel Logger::get_log_level( const char* level) noexcept {
    uint32_t logLevel = ENM_LOG_LEVEL_NONE;
    std::string tmp;
    for ( ;logLevel < __ENM_LOG_LEVEL_NUM; ++logLevel ) {
        tmp = m_logLevelMap[logLevel];
        tmp = Edc::Singleton<StringTools>::instance().midstr( tmp, "\\[", "]" );
        if ( tmp == level ) {
            break;
        }
    }
    return static_cast<LogLevel>( logLevel );
}

Logger::~Logger(){
    m_writer.close();
    if ( m_bufferLock ) {
        delete m_bufferLock;
    }
    if ( m_writerLock ) {
        delete m_writerLock;
    }
}

//const char* Logger::_fmt_current_time() noexcept {
//    time_t currentTime = time( nullptr );
//    currentTime += 28800;
//    struct tm* sysTime = gmtime( &currentTime );
//    snprintf( m_buf.data(), sizeof(char) * SIZE_BUF, "[%d-%02d-%02d %02d:%02d:%02d] : ", 
//                sysTime->tm_year + 1900, sysTime->tm_mon + 1, 
//                sysTime->tm_mday, sysTime->tm_hour, 
//                sysTime->tm_min, sysTime->tm_sec);
//    return m_buf.data();
//}

void Logger::write( std::initializer_list<std::string_view> infoList , LogLevel logLevel ) {
    //判断日志等级是否合法

    if ( logLevel >= __ENM_LOG_LEVEL_NUM ) {
        throw EdcTerminationException( 
                LogError::ERROR_UNKNOW_LEVEL, 
                "Unknown log level, level max : %u, level : %u", 
                __ENM_LOG_LEVEL_NUM - 1, logLevel );
    }
    //过滤日志
    if ( logLevel > m_logLevel ) {
        return;
    }
    //判断是否应该加锁
    if ( m_writerLock ) {
        std::lock_guard<std::mutex> output_lock( *m_writerLock );
        for ( auto& info : infoList ) {
            m_writer << m_logLevelMap[logLevel] << fmt_current_time() << info << std::endl;
        }
    } else {
        for ( auto& info : infoList ) {
            m_writer << m_logLevelMap[logLevel] << fmt_current_time() << info << std::endl;
        }
    }
}

void Logger::write( std::string_view info , Logger::LogLevel logLevel ) {
    //判断日志等级是否合法
    if ( logLevel >= __ENM_LOG_LEVEL_NUM ) {
        throw EdcTerminationException(
                LogError::ERROR_UNKNOW_LEVEL, 
                "Unknown log level, level max : %u, level : %u", 
                __ENM_LOG_LEVEL_NUM - 1, logLevel );
    }
    //过滤日志
    if ( logLevel > m_logLevel ) {
        return;
    }
    //判断是否应该加锁
    if ( m_writerLock ) {
        std::lock_guard<std::mutex> writerLock( *m_writerLock );
        m_writer << m_logLevelMap[logLevel] << fmt_current_time() << info << std::endl;
    } else {
        m_writer << m_logLevelMap[logLevel] << fmt_current_time() << info << std::endl;
    }
}

void Logger::write_fmt( Logger::LogLevel logLevel, const char* fmt, ... ) {
    //判断日志等级是否合法
    if ( logLevel >= __ENM_LOG_LEVEL_NUM ) {
        throw EdcTerminationException(
                LogError::ERROR_UNKNOW_LEVEL, 
                "Unknown log level, level max : %u, level : %u", 
                __ENM_LOG_LEVEL_NUM - 1, logLevel );
    }
    //过滤日志
    if ( logLevel > m_logLevel ) {
        return;
    }
    char buffer[SIZE_FMT_BUF];
    va_list param;
    //格式化字符串
    va_start( param, fmt );
    vsnprintf( buffer, sizeof(char) * SIZE_FMT_BUF, fmt, param );
    va_end( param );
    //调用接口进行输出
    write( buffer, logLevel );
}

void Logger::set_buffer_lock( bool enable ) {
    if ( enable ) {
        if ( !m_bufferLock ) {
            m_bufferLock = new std::mutex;
        }
    } else if ( m_bufferLock ) {
        delete m_bufferLock;
        m_bufferLock = nullptr;
    }
}

void Logger::set_writer_lock( bool enable ) {
    if ( enable ) {
        if ( !m_writerLock ) {
            m_writerLock = new std::mutex;
        }
    } else if ( m_writerLock ) {
        delete m_writerLock;
        m_writerLock = nullptr;
    }
}

}
