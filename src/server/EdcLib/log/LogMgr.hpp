/*
    > File Name: LogMgr.hpp 日志管理类
    > 可选编译 : 定义宏 __EDC_LOG_SECURITY__ 开启安全日志
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2021年12月23日 星期四 11时39分49秒
*/

#ifndef __LOGMGR_EDC__
#define __LOGMGR_EDC__

#include "exception/EdcBaseException.hpp"
#include "log/Logger.hpp"
#include "base/Singleton.hpp"
#include <array>
#include <string_view>
#include <unordered_set>

namespace Edc {

class LogMgr : public Edc::Singleton<LogMgr> {
//Type
public:
    typedef std::pair<Logger*, bool> package_Logger;
    
//Constant
public:
protected:
    
//Member Variables
protected:
    //日志对象集合
    std::array<package_Logger, Logger::__ENM_LOG_LEVEL_NUM> m_oLoggerList;
    // 开启的日志等级
    uint16_t m_uLogLevel;
    //地址验证器，辅助验证某个日志对象是否重复注册
    //重复注册时，LogMgr视之后注册的对象bManage为false
    //定义日志安全宏时生效
#ifdef __EDC_LOG_SECURITY__
    std::unordered_set<Logger*> m_oValidator;
#endif
    
//Static Member Variables
protected:
    
//Member Function
public:
    LogMgr() = default;
    virtual ~LogMgr();
    /**
     * @description register_level 注册一个日志等级
     *
     * @param logLevel 日志等级，应取Logger::LogLevel的值
     * @param pLogger 日志对象
     * @param bManage 是否将日志对象的所有权交给LogMgr( 析构时会析构日志对象 )
     */
    void register_level( Logger::LogLevel logLevel, Logger* pLogger, bool bManage = true );

    void write( Edc::Logger::LogLevel logLevel, const char* fmt, ... );
    void set_log_level( Edc::Logger::LogLevel uLogLevel ) { m_uLogLevel = uLogLevel; };
//Static Member Function
public:
    
};

inline void LogMgr::register_level( Logger::LogLevel logLevel, Logger* pLogger, bool bManage ) {
    if ( !pLogger ) {
        throw EdcTerminationException( "The registered log object cannot be empty! log level : %u", logLevel );
    }
#ifdef __EDC_LOG_SECURITY__
    if ( m_oValidator.count( pLogger ) ) {
        bManage = false;
    }
#endif
    m_oLoggerList[logLevel] = std::make_pair( pLogger, bManage );
}

}

#define LOG_ERR( _fmt, _args... ) Edc::LogMgr::instance().write( Edc::Logger::ENM_LOG_LEVEL_ERROR, "%s::%s:%u : " _fmt, __FILE__, __func__, __LINE__, ##_args )
#define LOG_WAR( _fmt, _args... ) Edc::LogMgr::instance().write( Edc::Logger::ENM_LOG_LEVEL_WARNING,"%s::%s:%u : " _fmt, __FILE__, __func__, __LINE__, ##_args )
#define LOG_DBG( _fmt, _args... ) Edc::LogMgr::instance().write( Edc::Logger::ENM_LOG_LEVEL_DEBUG, "%s::%s:%u : " _fmt, __FILE__, __func__, __LINE__, ##_args )
#define LOG_INFO( _fmt, _args... ) Edc::LogMgr::instance().write( Edc::Logger::ENM_LOG_LEVEL_INFO, "%s::%s:%u : " _fmt, __FILE__, __func__, __LINE__, ##_args )

#endif
