/*
    > File Name: SecurityQueue.hpp 一个简单的安全队列
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2021年12月03日 星期五 17时29分59秒
*/

#ifndef __SECURITYQUEUE_EDC__
#define __SECURITYQUEUE_EDC__

#include <algorithm>
#include <mutex>
#include <queue>
#include <shared_mutex>
#include <utility>
#include <memory>

namespace Edc{

template<typename T1>
/**
 * @description 一个简单的安全队列
 */
class SecurityQueue{
//Type
public:

//Member Variables
private:
    std::queue<T1> m_queue;
    std::shared_mutex m_mutex;
    
//Static Member Variables
private:
    
//Member Function
public:
    SecurityQueue() = default;
    ~SecurityQueue() { std::unique_lock<std::shared_mutex> lock( m_mutex ); };

    //禁用拷贝构造、移动构造、拷贝赋值、移动赋值
    SecurityQueue( const SecurityQueue<T1>& ) = delete;
    SecurityQueue( SecurityQueue<T1>&& ) = delete;
    SecurityQueue<T1>& operator=( const SecurityQueue<T1>& ) = delete;
    SecurityQueue<T1>& operator=( SecurityQueue<T1>&& ) = delete;

    bool empty() { std::shared_lock<std::shared_mutex> lock( m_mutex );return m_queue.empty(); };
    std::unique_ptr<T1> pop_front();
    void push( T1&& );

//Static Member Function
public:
    
};

template<typename T1>
inline std::unique_ptr<T1> SecurityQueue<T1>::pop_front() {
    //锁的作用域
    {
        std::unique_lock<std::shared_mutex> queueLock( m_mutex );
        if ( !m_queue.empty() ) {
            std::unique_ptr<T1> pResult ( new T1( std::move( m_queue.front() ) ) );
            m_queue.pop();
            return pResult;
        }
    }
    return nullptr;
}

template<typename T1>
inline void SecurityQueue<T1>::push( T1&& obj ) {
    std::unique_lock<std::shared_mutex> queueLock( m_mutex );
    m_queue.push( std::forward<T1>( obj ) );
}

}
#endif
