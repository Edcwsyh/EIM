/*
    > File Name: NetworkException.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2021年12月01日 星期三 10时14分23秒
*/

#ifndef __NETWORKEXCEPTION_EDC__
#define __NETWORKEXCEPTION_EDC__

#include <exception>
#include <string>
#include <string_view>
#include <array>

#if defined( __linux ) || defined ( __linux__ ) || defined( __gnu_linux__ )
#include <cerrno>
#elif defined( WIN32 )

#endif

namespace Edc{

class NetworkException : public std::exception {
//Contant
public:
    constexpr static uint32_t MAX_BUFFER_SIZE = 128;
//Member Variables
private:
    //错误消息
    std::string m_message;
    //文件名
    const char* m_fileName;
    //函数名
    const char* m_funcName;
    //行号
    uint32_t    m_line;
    //调用what()的缓冲区(保证线程安全)
    std::array<char, MAX_BUFFER_SIZE> m_buffer;
//Static Member Variables
private:
    
//Member Function
public:
    NetworkException() = delete;
    NetworkException( const char* fileName, const char* funcName, uint32_t line, const char* message, ... );
    explicit NetworkException( NetworkException& ) = default;
    ~NetworkException() = default;

    NetworkException& operator=( NetworkException& ) = default;
    NetworkException& operator=( NetworkException&& ) = default;

    virtual const char* what() noexcept;

    const char* get_message() const noexcept { return m_message.c_str(); };
    const char* get_file_name() const noexcept { return m_fileName; };
    const char* get_func_name() const noexcept { return m_funcName; };
    uint32_t    get_line() const noexcept { return m_line; };
    
//Static Member Function
public:
    
};

#define EDC_NetworkException( _message, _args... ) Edc::NetworkException( __FILE__, __func__, __LINE__, _message, ##_args );

}
#endif
