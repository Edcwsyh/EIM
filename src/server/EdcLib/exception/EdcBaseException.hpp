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
    int m_illErrorCode; //错误码
    
//Static Member Variables
private:
    
//Member Function
public:
    BaseException() = default;
    BaseException( int errorCode, std::string_view error ) : m_error( error ) {  };
    BaseException( int errorCode, std::string&& error ) : m_error( std::move( error ) ) {  };
    virtual ~BaseException() = default;
    
    //执行异常处理
    virtual void exec() = 0;
    virtual const char* what() const noexcept { return m_error.c_str(); };
    int get_error_code() const noexcept { return m_illErrorCode; };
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
public:
    TerminationException() = delete;
    virtual ~TerminationException() = default;
    explicit TerminationException( int errorCode, std::string_view error ) : BaseException( errorCode, error ) {  };
    explicit TerminationException( int errorCode, std::string&& error ) : BaseException( errorCode, std::move( error ) ) {  };

    virtual void exec() { 
        std::cerr << m_error << std::endl;
        exit(EXIT_FAILURE);
    };

};

#define EdcException( _exception, _errorCode, _error, args... ) \
    Edc::_exception( _errorCode, Edc::BaseException::build_error( "%s::%s:%u : " _error, __FILE__, __func__, __LINE__, ##args ) ) 

#define EdcTerminationException( _errorCode, _error, args... ) EdcException( TerminationException, _errorCode, _error, ##args )

}
#endif
