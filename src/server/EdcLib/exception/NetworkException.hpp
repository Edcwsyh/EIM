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
#include <iostream>
#include "EdcBaseException.hpp"


namespace Edc{

class NetworkException : public BaseException {
//Contant
public:
//Member Variables
private:
//Static Member Variables
private:
    
//Member Function
public:
    NetworkException() = delete;
    NetworkException( std::string&& error ) : BaseException( std::move( error ) ) {  };
    NetworkException( std::string_view error ) : BaseException( error ) {  };
    explicit NetworkException( NetworkException& ) = default;
    ~NetworkException() = default;

    NetworkException& operator=( NetworkException& ) = default;
    NetworkException& operator=( NetworkException&& ) = default;

    virtual void exec() { std::cout << what() << std::endl; };

    const char* get_message() const noexcept { return m_error.c_str(); };
    
//Static Member Function
public:
    
};

#define EDC_NetworkException( _message, _args... ) EdcException( NetworkException, _message, ##_args )

}
#endif
