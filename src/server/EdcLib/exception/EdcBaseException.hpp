/*
    > File Name: EdcBaseException.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2021年11月27日 星期六 18时28分15秒
*/

#ifndef __EXCEPTION_EDC__
#define __EXCEPTION_EDC__

#include <cstdarg>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <exception>
#include <sstream>
#include <string>
#include <string_view>
#include <cstring>
#include <functional>
#include <iostream>
#include <utility>

namespace Edc{

class BaseException : public std::exception{
//Constant
public:
    static constexpr size_t BUF_SIZE = 512;
//Member Variables
protected:
    std::string m_error; //错误消息
    
//Static Member Variables
private:
    
//Member Function
public:
    BaseException() = default;
    BaseException( std::string_view error ) : m_error( error ) {  };
    BaseException( std::string&& error ) : m_error( std::move( error ) ) {  };
    virtual ~BaseException() = default;
    
    //执行异常处理
    virtual void exec() = 0;
    virtual const char* what() { return m_error.c_str(); };
//Static Member Function
public:
    static std::string build_error( const char* fmt, ... ); 
};

inline std::string BaseException::build_error( const char* fmt, ... ) {
    char buffer[BUF_SIZE];
    va_list vaList;
    va_start( vaList, fmt );
    vsnprintf( buffer, BUF_SIZE, fmt, vaList );
    va_end( vaList );
    return buffer;
}



/**
 * @description 终止异常，抛出此异常时终止进程
 */
class TerminationException : public BaseException {
private:
    static std::function<void()> s_oProcFunc; //进程终止处理函数
public:
    TerminationException() = delete;
    explicit TerminationException( std::string_view error ) : BaseException( error ) {  };
    explicit TerminationException( std::string&& error ) : BaseException( std::move( error ) ) {  };

    virtual void exec() { 
        if ( s_oProcFunc ) {
            s_oProcFunc();
        }
        std::cerr << m_error << std::endl;
        exit(EXIT_FAILURE);
    };

    static void set_proc_func( std::function<void()>&& oProcFunc ) noexcept {
        s_oProcFunc = std::forward<std::function<void()>>( oProcFunc );
    };
};

#define EdcException( _exception, _error, args... ) \
    Edc::_exception( Edc::BaseException::build_error( "[ %s : %s : %u ]:" _error, __FILE__, __func__, __LINE__, ##args ) ) 

#define EdcTerminationException( _error, args... ) EdcException( TerminationException, _error, ##args )

}
#endif
