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
#include <memory>
#include <string_view>
#include <unordered_set>

namespace Edc {

class LogMgr : public Edc::Singleton<LogMgr> {
//Type
public:
    
//Constant
public:
protected:
    
//Member Variables
protected:
    //日志对象集合
    std::array<std::shared_ptr<Logger>, Logger::__ENM_LOG_LEVEL_NUM> m_oLoggerList;
    // 开启的日志等级
    uint16_t m_uLogLevel;
    //地址验证器，辅助验证某个日志对象是否重复注册
    //定义日志安全宏时生效
//#ifdef __EDC_LOG_SECURITY__
//    std::unordered_set<Logger*> m_oValidator;
//#endif
    
//Static Member Variables
protected:
    
//Member Function
public:
    LogMgr() = default;
    virtual ~LogMgr() = default;
    /**
     * @description register_level 注册一个日志等级
     *
     * @param logLevel 日志等级，应取Logger::LogLevel的值
     * @param pLogger 日志对象
     * @param bManage 是否将日志对象的所有权交给LogMgr( 析构时会析构日志对象 )
     */
    void register_level( Logger::LogLevel logLevel, std::shared_ptr<Logger> pLogger);

    void write( Edc::Logger::LogLevel logLevel, const char* fmt, ... ) noexcept;
    void set_log_level( Edc::Logger::LogLevel uLogLevel ) noexcept { m_uLogLevel = uLogLevel; };
    uint16_t get_log_level() const noexcept{ return m_uLogLevel; };
//Static Member Function
public:
    
};

inline void LogMgr::register_level( Logger::LogLevel logLevel, std::shared_ptr<Logger> pLogger) {
    if ( !pLogger ) {
        throw EdcTerminationException( -1, "The registered log object cannot be empty! log level : %u", logLevel );
    }
    m_oLoggerList[logLevel] = std::move( pLogger );
}

}

#define __BASE_LOG( _level, _fmt, _args... ) {                      \
    if ( Edc::LogMgr::instance().get_log_level() >= _level ) {      \
        Edc::LogMgr::instance().write( _level, _fmt,  ##_args  );   \
    }                                                               \
}

#define LOG_ERR( _fmt, _args... ) __LOG_ERR( _fmt, __FILE__, __func__, __LINE__, ##_args )
#define LOG_WAR( _fmt, _args... ) __LOG_WAR( _fmt, __FILE__, __func__, __LINE__, ##_args )
#define LOG_DBG( _fmt, _args... ) __LOG_DBG( _fmt, __FILE__, __func__, __LINE__, ##_args )
#define LOG_INFO( _fmt, _args... ) __LOG_INFO( _fmt, __FILE__, __func__, __LINE__, ##_args )

#define __LOG_ERR( _fmt, _file, _func, _line, _args... ) __BASE_LOG( Edc::Logger::ENM_LOG_LEVEL_ERROR, "%s::%s:%u : " _fmt, _file, _func, _line, ##_args )
#define __LOG_WAR( _fmt, _file, _func, _line, _args... ) __BASE_LOG( Edc::Logger::ENM_LOG_LEVEL_WARNING, "%s::%s:%u : " _fmt, _file, _func, _line, ##_args )
#define __LOG_DBG( _fmt, _file, _func, _line, _args... ) __BASE_LOG( Edc::Logger::ENM_LOG_LEVEL_DEBUG, "%s::%s:%u : " _fmt, _file, _func, _line, ##_args )
#define __LOG_INFO( _fmt, _file, _func, _line, _args... ) __BASE_LOG( Edc::Logger::ENM_LOG_LEVEL_INFO, "%s::%s:%u : " _fmt, _file, _func, _line, ##_args )

// 以下接口不带文件名等信息
#define BASE_LOG_ERR( _fmt, _args... ) __BASE_LOG( Edc::Logger::ENM_LOG_LEVEL_ERROR,  _fmt, ##_args )
#define BASE_LOG_WAR( _fmt, _args... ) __BASE_LOG( Edc::Logger::ENM_LOG_LEVEL_WARNING,  _fmt, ##_args )
#define BASE_LOG_DBG( _fmt, _args... ) __BASE_LOG( Edc::Logger::ENM_LOG_LEVEL_DEBUG,  _fmt, ##_args )
#define BASE_LOG_INFO( _fmt, _args... ) __BASE_LOG( Edc::Logger::ENM_LOG_LEVEL_INFO,  _fmt, ##_args )

#endif
