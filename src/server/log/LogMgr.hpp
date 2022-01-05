/*
    > File Name: LogMgr.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2021年12月23日 星期四 11时39分49秒
*/

#ifndef __LOGMGR_EDC__
#define __LOGMGR_EDC__

#include "log/Logger.hpp"
#include "Singleton.hpp"
#include <string_view>

namespace EIM {

class LogMgr : public Edc::Singleton<LogMgr> {
//Type
public:
    
//Constant
public:
protected:
    
//Member Variables
protected:
    Edc::Logger m_logger;
    
//Static Member Variables
protected:
    
//Member Function
public:
    ~LogMgr() = default;

    void write( Edc::Logger::LogLevel logLevel, const wchar_t* fmt, ... );
//Static Member Function
public:
    
};

}

#define LOG_ERR( _fmt, _args... ) EIM::LogMgr::instance().write( Edc::Logger::ENM_LOG_LEVEL_ERROR, L##_fmt, ##_args )
#define LOG_WAR( _fmt, _args... ) EIM::LogMgr::instance().write( Edc::Logger::ENM_LOG_LEVEL_WARNING, L##_fmt, ##_args )
#define LOG_DBG( _fmt, _args... ) EIM::LogMgr::instance().write( Edc::Logger::ENM_LOG_LEVEL_DEBUG, L##_fmt, ##_args )
#define LOG_INFO( _fmt, _args... ) EIM::LogMgr::instance().write( Edc::Logger::ENM_LOG_LEVEL_INFO, L##_fmt, ##_args )

#endif
