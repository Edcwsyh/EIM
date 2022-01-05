/*
    > File Name: Logger.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: Sun 28 Mar 2021 05:16:51 PM CST
*/

#ifndef __LOGGER_EDC__
#define __LOGGER_EDC__

#include <array>
#include <fstream>
#include <string>
#include <string_view>
#include <ctime>
#include <locale>
#include <mutex>
#include <initializer_list>

namespace Edc{

class Logger{
//Type
public:
    //日志等级
    enum LogLevel {
        ENM_LOG_LEVEL_ERROR = 0,    //错误信息
        ENM_LOG_LEVEL_WARNING,  //警告信息
        ENM_LOG_LEVEL_DEBUG,    //调试信息
        ENM_LOG_LEVEL_INFO,     //常规信息
        ENM_LOG_LEVEL_NONE, //空日志(不输出日志信息)
        __ENM_LOG_LEVEL_NUM, 
    };

//Static Member Variables
public :
    static constexpr size_t SIZE_BUF = 64;
    static constexpr size_t SIZE_FMT_BUF = 1024;

//Member Variables
private:
    std::wofstream m_writer; //输出文件
    std::string m_logPath;   //文件路径
    std::array<wchar_t, SIZE_BUF> m_buf;  //缓冲区

    std::mutex *m_bufferLock; //缓冲锁
    std::mutex *m_writerLock; //文件锁
    LogLevel m_logLevel;    //日志等级

    constexpr static std::array<std::wstring_view, __ENM_LOG_LEVEL_NUM> m_logLevelMap = {
        L"ERROR", 
        L"WARNING", 
        L"DEBUG", 
        L"INFO", 
        L"NONE"
    };
//Member Function
public:
    /**
     * @description Logger 构造一个日志对象
     *
     * @param logPath 文件路径
     * @param multithreading 是否使用线程安全
     */
    Logger();
    Logger( const char* logPath, LogLevel logLevel = ENM_LOG_LEVEL_INFO, bool multithreading = false );
    
    Logger ( Logger& ) = delete;
    Logger ( Logger&& ) = delete;
    Logger& operator=( Logger& ) = delete;

    ~Logger();
    /**
     * @descript 清空日志文件
     */
    void clear() noexcept;
    /**
     * @descript 向文件写入日志信息, success表示成功与否, 默认成功
     *           A log message is written to the file. Success indicates whether the log message is successfully written to the file
     */
    void write( std::initializer_list<std::wstring_view> info, LogLevel logLevel = ENM_LOG_LEVEL_INFO );
    void write( std::wstring_view info, LogLevel logLevel = ENM_LOG_LEVEL_INFO );
    /**
     * @descript 按格式写入日志文件，success表示成功与否
     */
    void write_fmt( LogLevel logLevel, const wchar_t* fmt, ... ) ;
    /**
     * @descripe 格式化当前时间, 并把结果保存为字符串s_buf, 本接口并非线程安全
     *           Gets the current system time and saves the result as the string s_buf
     */
    const wchar_t* fmt_current_time() noexcept;
    
    /**
     * @description 启用或禁用某个锁, 
     * @param enable : true表示启用，false表示禁用
     */
    void set_buffer_lock( bool enable = true );
    void set_writer_lock( bool enable = true );
private :
     //@descripe 格式化当前时间, 并把结果保存为字符串s_buf
    const wchar_t* _fmt_current_time() noexcept;
//Static Member Function
public:
};

inline void Logger::clear() noexcept {
    m_writer.close();
    m_writer.open( m_logPath, std::ios::out | std::ios::trunc );
}

inline const wchar_t* Logger::fmt_current_time() noexcept {
    if ( m_bufferLock ) {
        std::lock_guard<std::mutex> bufferLock( *m_bufferLock );
        return _fmt_current_time();
    }
    return _fmt_current_time();
}

}
#endif
