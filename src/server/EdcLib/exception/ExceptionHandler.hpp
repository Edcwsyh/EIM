/*
    > File Name: ExceptionHandler.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年01月24日 星期一 17时33分09秒
*/

#ifndef __EXCEPTIONHANDLER_EDC__
#define __EXCEPTIONHANDLER_EDC__

#include <vector>
#include <functional>
#include "base/Singleton.hpp"
#include "EdcBaseException.hpp"

namespace Edc {

class ExceptionHandler : public Singleton<ExceptionHandler> {
//Type
public:
    
//Constant
public:
protected:
    
//Member Variables
protected:
    std::vector<std::function<void()>> m_oHandleFuncList;
    
//Static Member Variables
protected:
    
//Member Function
private:
    ExceptionHandler() = default;
public:
    ~ExceptionHandler() = default;
    ExceptionHandler& operator=( ExceptionHandler& ) = default;

    void associate( BaseException& )
//Static Member Function
public:
    
};

}
#endif
