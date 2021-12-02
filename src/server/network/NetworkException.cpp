/*
    > File Name: NetworkException.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2021年12月01日 星期三 10时32分53秒
*/

#include "NetworkException.hpp"
#include <array>
#include <cstdio>
#include <string>
#include <cstring>
#include <cstdarg>
#include <iostream>

#if defined( __linux ) || defined ( __linux__ ) || defined( __gnu_linux__ )
#include <cerrno>
#elif defined( WIN32 )

#endif

namespace Edc {

NetworkException::NetworkException( const char* fileName, const char* funcName, 
        uint32_t line, const char* message, ... ) 
        : m_message(), m_fileName( fileName ), m_funcName( funcName ), m_line( line )
{ 
    va_list paramList;
    va_start( paramList, message );
    vsnprintf( m_buffer.data(), MAX_BUFFER_SIZE, message, paramList );
    m_message = m_buffer.data();
    va_end( paramList );
}

#ifdef errno

const char* NetworkException::what() noexcept {
    std::array<char, MAX_BUFFER_SIZE / 2> buffer;
    char* errorInfo = strerror_r( errno, buffer.data(), MAX_BUFFER_SIZE );
    snprintf( m_buffer.data(), MAX_BUFFER_SIZE, "%s::%s | %u : %s | system error : %s", 
              m_fileName, m_funcName, m_line, m_message.c_str(), errorInfo );
    return m_buffer.data();
}

#else

const char* NetworkException::what() noexcept {
    snprintf( m_buffer.data(), MAX_BUFFER_SIZE, "%s::%s | %u : %s", 
              m_fileName, m_funcName, m_line, m_message.c_str() );
    return m_buffer.data();
}

#endif

}
