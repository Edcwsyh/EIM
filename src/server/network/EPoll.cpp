/*
    > File Name: EPoll.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2021年12月01日 星期三 14时31分51秒
*/

#include "EPoll.hpp"
#include "NetworkException.hpp"
#include "Socket.hpp"
#include <sys/epoll.h>
#include <utility>
#include <vector>

namespace Edc {

EPoll::EPoll() :m_fdEpoll(-1) {
    int fd = epoll_create( DEFAULT_EPOLL_SIZE );
    if ( -1 == fd ) {
        throw EDC_NetworkException( "Epoll init fail, init size : %u", DEFAULT_EPOLL_SIZE );
    }
    m_fdEpoll = fd;
}

void EPoll::register_event( int events, Socket& socket ) {
    epoll_event event;
    event.events = events;
    event.data.ptr = &socket;
    epoll_ctl( m_fdEpoll, EPOLL_CTL_ADD, socket.get_fd(), &event );
}

std::vector<std::pair<int, Socket*>> EPoll::wait( int timeout ) {
    int num = epoll_wait( m_fdEpoll, s_eventList.data(), DEFAULT_EVENT_SIZE, timeout );
    std::vector<std::pair<int, Socket*>> result;
    for ( uint32_t i = 0; i < num; ++i ) {
        result.push_back( std::make_pair( s_eventList[i].events, (Socket*)s_eventList[i].data.ptr ) );
    }
    //RVO
    return result;
}

std::pair<int, epoll_event*> EPoll::wait_fast( int timeout ) {
    int num = epoll_wait( m_fdEpoll, s_eventList.data(), DEFAULT_EVENT_SIZE, timeout );
    return { num, s_eventList.data() };
}

}
