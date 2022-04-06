/*
    > File Name: EPoll.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2021年12月01日 星期三 14时09分52秒
*/

#ifndef __EPOLL_EDC__
#define __EPOLL_EDC__

#include <utility>
#include <vector>
#include <array>
#include <sys/epoll.h>

namespace Edc{

class Socket;

class EPoll{
//Contant
    constexpr static int DEFAULT_EPOLL_SIZE = 1024;
    constexpr static int DEFAULT_EVENT_SIZE = 1024;
//Member Variables
private:
   int m_fdEpoll; 
    
//Static Member Variables
private:
    
//Member Function
public:
    EPoll();
    explicit EPoll( EPoll& ) = delete;
    explicit EPoll( EPoll&& ) = delete;
    ~EPoll();

    EPoll& operator=( const EPoll& ) = delete;
    EPoll& operator=( EPoll&& ) = delete;

    //释放对epoll文件描述符的所有权
    int release_fd() noexcept;
    /**
     * @description register_event 注册一个事件
     *
     * @param events 需要监听的事件类型
     * @param socket socket对象
     */
    void register_event( int events, Socket& socket );

    /**
     * @description delete_event 删除某一个事件
     *
     * @param socket 要被删除Socket对象
     */
    void delete_event( Socket& socket );

    /**
     * @description update_event 更新某一事件
     *
     * @param events 事件的新参数
     * @param socket 
     */
    void update_event( int events, Socket& socket );

    /**
     * @description wait 等待事件发生
     *
     * @param timeout 超时时间
     *
     * @return 
     */
    std::vector<std::pair<int, Socket*>> wait( int timeout );
    std::pair<int, epoll_event*> wait_fast( int timeout );

//Static Member Function
private:
    static std::array<epoll_event, DEFAULT_EVENT_SIZE> s_eventList;
    
};

}
#endif
