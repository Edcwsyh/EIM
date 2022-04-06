/*
    > File Name: BufferTools.hpp 缓冲器工具
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: Sun Apr  3 14:32:44 2022
*/

#ifndef __BUFFERTOOLS_EDC__
#define __BUFFERTOOLS_EDC__

#include <array>
#include <cstddef>
#include <cstdio>

namespace Edc {

template<typename T>
class SingleBufferTools {
//Type
public:
    
//Constant
public:
protected:
    
//Member Variables
protected:
    T m_buffer;
    
//Static Member Variables
protected:
    
//Member Function
public:
    SingleBufferTools() = default;
    explicit SingleBufferTools( const SingleBufferTools& ) = default;
    explicit SingleBufferTools( SingleBufferTools&& ) = default;
    ~SingleBufferTools() = default;
    SingleBufferTools& operator=( const SingleBufferTools& ) = default;
    SingleBufferTools& operator=( SingleBufferTools&& ) = default;

    T& get_buffer() noexcept { return m_buffer; }
//Static Member Function
public:
    
};


template<typename T, std::size_t Num = BUFSIZ>
class ArrayBufferTools {
//Type
public:
    
//Constant
public:
protected:
    
//Member Variables
protected:
    std::array<T, Num> m_buffer;
    
//Static Member Variables
protected:
    
//Member Function
public:
    ArrayBufferTools() = default;
    explicit ArrayBufferTools( const ArrayBufferTools& ) = default;
    explicit ArrayBufferTools( ArrayBufferTools&& ) = default;
    ~ArrayBufferTools() = default;
    ArrayBufferTools& operator=( const ArrayBufferTools& ) = default;
    ArrayBufferTools& operator=( ArrayBufferTools&& ) = default;

    std::array<T, Num>& get_buffer() noexcept { return m_buffer; }
    T* get_buffer_base() noexcept { return m_buffer.data(); }
    constexpr std::size_t get_buffer_size() const noexcept { return Num; }
//Static Member Function
public:
    
};

}
#endif
