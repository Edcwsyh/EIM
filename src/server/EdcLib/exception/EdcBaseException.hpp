/*
    > File Name: EdcBaseException.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2021年11月27日 星期六 18时28分15秒
*/

#ifndef __EXCEPTION_EDC__
#define __EXCEPTION_EDC__

#include <exception>
#include <string>
#include <string_view>

namespace Edc{

class BaseException : public std::exception{
//Member Variables
private:
    std::string m_error;
    std::string m_file;
    std::string m_func;
    uint32_t m_line;
    
//Static Member Variables
private:
    
//Member Function
public:
    BaseException();
    BaseException( std::string_view errorInfo, std::string_view fileName, std::string_view func, uint32_t line );
    virtual ~BaseException();
    
    virtual void exec() = 0;
//Static Member Function
public:
    
};


/**
 * @description 终止异常，抛出此异常时终止进程
 */
class TerminationException : public BaseException {
public:
    TerminationException() = delete;
    explicit TerminationException( std::string_view fileName, 
            std::string_view func, uint32_t line, const char* error, ... );

    virtual void exec();
};

/**
 * @description 日志异常，抛出此异常通过日志输出信息
 */
class LogException : public BaseException {
public:
    LogException() = delete;
    explicit LogException( std::string_view fileName, 
            std::string_view func, uint32_t line, const char* error, ... );

    virtual void exec();
};

#define EdcException( _exception, _error, args... ) Edc::_exception( __FILE__, __func__, __LINE__, _error, ##args )
#define EdcTerminationException( _error, args... ) EdcException( TerminationException, _error, ##args )
#define EdcLogException( _error, args... ) EdcException( LogException, _error, ##args )


}
#endif
