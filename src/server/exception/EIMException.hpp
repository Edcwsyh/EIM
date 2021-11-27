/*
    > File Name: EIMException.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2021年11月27日 星期六 18时28分15秒
*/

#ifndef __EIMEXCEPTION_EDC__
#define __EIMEXCEPTION_EDC__

#include <exception>
#include <string>
#include <string_view>

namespace EIM{

class BaseException : public std::exception{
//Member Variables
private:
    std::string m_error;
    
//Static Member Variables
private:
    
//Member Function
public:
    BaseException();
    BaseException( std::string_view errorInfo );
    virtual ~BaseException();
    
    virtual void exec() = 0;
//Static Member Function
public:
    
};


/**
 * @description 终止异常，抛出此异常时终止进程
 */
class TerminationException : public BaseException {

};

/**
 * @description 日志异常，抛出此异常通过日志输出信息
 */
class LogException : public BaseException {

};


}
#endif
