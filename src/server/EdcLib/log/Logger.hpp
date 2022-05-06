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
#include "tools/TimeTools/TimeTools.hpp"

namespace Edc{

class Logger{
//Type
public:
    //日志等级
    enum LogLevel {
        ENM_LOG_LEVEL_NONE = 0, //空日志(不输出日志信息)
        ENM_LOG_LEVEL_ERROR,    //错误信息
        ENM_LOG_LEVEL_WARNING,  //警告信息
        ENM_LOG_LEVEL_DEBUG,    //调试信息
        ENM_LOG_LEVEL_INFO,     //常规信息
        __ENM_LOG_LEVEL_NUM, 
    };

//Static Member Variables
public :
    static constexpr size_t SIZE_BUF = 64;
    static constexpr size_t SIZE_FMT_BUF = 1024;
    static constexpr const char* TIME_FMT = "[%Y-%m-%d %H:%M:%S] : ";

//Member Variables
private:
    std::ofstream m_writer; //输出文件
    std::string m_logPath;   //文件路径
    //std::array<char, SIZE_BUF> m_buf;  //缓冲区

    std::mutex *m_bufferLock; //缓冲锁
    std::mutex *m_writerLock; //文件锁
    LogLevel m_logLevel;    //日志等级

    constexpr static std::array<std::string_view, __ENM_LOG_LEVEL_NUM> m_logLevelMap = {
        "[NONE]    : ", 
        "[ERROR]   : ", 
        "[WARNING] : ", 
        "[DEBUG]   : ", 
        "[INFO]    : ", 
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
    Logger( std::string_view logPath, LogLevel logLevel = Logger::ENM_LOG_LEVEL_INFO, bool multithreading = false );
    explicit Logger ( const Logger& ) = delete;
    explicit Logger ( Logger&& ) = delete;
    Logger& operator=( const Logger& ) = delete;

    ~Logger();
    /**
     * @descript 清空日志文件
     */
    void clear() noexcept;
    /**
     * @descript 向文件写入日志信息
     */
    void write( std::initializer_list<std::string_view> info, LogLevel logLevel = Logger::ENM_LOG_LEVEL_INFO );
    void write( std::string_view info, LogLevel logLevel = Logger::ENM_LOG_LEVEL_INFO );
    /**
     * @descript 按格式写入日志文件
     */
    void write_fmt( LogLevel logLevel, const char* fmt, ... ) ;
    /**
     * @descripe 格式化当前时间, 并把结果保存为字符串s_buf
     */
    std::string fmt_current_time() noexcept;
    
    /**
     * @description 启用或禁用某个锁, 
     * @param enable : true表示启用，false表示禁用
     */
    void set_buffer_lock( bool enable = true );
    void set_writer_lock( bool enable = true );


    //获取日志文件路径
    const std::string& get_file_path() const noexcept { return m_logPath; }
private :
     //@descripe 格式化当前时间, 并把结果保存为字符串s_buf
    //const char* _fmt_current_time() noexcept;
//Static Member Function
public:
    static LogLevel get_log_level( const char* level ) noexcept;
};

inline void Logger::clear() noexcept {
    m_writer.close();
    m_writer.open( m_logPath, std::ios::out | std::ios::trunc );
}

inline std::string Logger::fmt_current_time() noexcept {
    return TimeTools::instance().strfmttime_safe( ::time(0), TIME_FMT );
}

}
#endif
