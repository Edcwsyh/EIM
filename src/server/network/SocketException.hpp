/*
    > File Name: SocketException.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2021-05-06 22:55:48
*/

#ifndef __SOCKETEXCEPTION_EDC__
#define __SOCKETEXCEPTION_EDC__

#include <exception>
#include <string>
#include <cstring>

#if defined( __linux ) || defined ( __linux__ ) || defined( __gnu_linux__ )
#include <cerrno>
#elif defined( WIN32 )

#endif
namespace Edc {

class SocketException : public std::exception{
//Member Variables
protected:
    std::string _message;
    
//Static Member Variables
protected:
    
//Member Function
public:
    SocketException() {  };
    SocketException( std::string& message) : _message( "SocketException : " ) { _message += message; errno = 0; }
    SocketException( const char* message) : _message( "SocketException : " ) { _message += message; errno = 0; }
    SocketException( const char* fileName, unsigned line, const char* message) : _message( "SocketException : " ) { 
        _message += fileName;
        _message += " line ";
        _message += std::to_string( line );
        _message += " : ";
        _message += message;
        errno = 0;
    }
    ~SocketException() {};

    virtual const char* what() const noexcept { return _message.c_str(); }
//Static Member Function
public:
    inline static void throw_socket( const char* fileName, const unsigned line , const char* message = nullptr ) {
        #ifdef _DEBUG_
            throw SocketException( fileName, line, message ? message : strerror( errno ) );
        #else
            throw SocketException( message ? message : strerror( errno ) );
        #endif
   }
    
};

}
#endif
