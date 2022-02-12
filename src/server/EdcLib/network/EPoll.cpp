/*
    > File Name: EPoll.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2021年12月01日 星期三 14时31分51秒
*/

#include "EPoll.hpp"
#include "exception/EdcBaseException.hpp"
#include "exception/LogException.hpp"
#include "exception/NetworkException.hpp"
#include "Socket.hpp"
#include <sys/epoll.h>
#include <unistd.h>
#include <utility>
#include <vector>

namespace Edc {

std::array<epoll_event, EPoll::DEFAULT_EVENT_SIZE> EPoll::s_eventList;

EPoll::EPoll() :m_fdEpoll(-1) {
    int fd = ::epoll_create( DEFAULT_EPOLL_SIZE );
    if ( -1 == fd ) {
        throw EdcTerminationException( NetworkErrorCode::ERROR_BASE_NETWORK, 
                "Epoll init fail, init size : %u", DEFAULT_EPOLL_SIZE );
    }
    m_fdEpoll = fd;
}

EPoll::~EPoll() {
    ::close( m_fdEpoll );
}

void EPoll::register_event( int events, Socket& socket ) {
    epoll_event event;
    event.events = events;
    event.data.ptr = &socket;
    int iRet = 0;
    if ( ( iRet = ::epoll_ctl( m_fdEpoll, EPOLL_CTL_ADD, socket.get_fd(), &event ) ) ) {
        throw EdcLogException( NetworkErrorCode::ERROR_BASE_NETWORK, 
            "Registration Event Exception, socket fd : %u, errno : %d", socket.get_fd(), errno );
    }
}

void EPoll::delete_event( Socket& socket ) {
    epoll_event event;
    event.data.ptr = &socket;
    if ( ::epoll_ctl( m_fdEpoll, EPOLL_CTL_DEL, socket.get_fd(), &event ) ) {
        throw EdcLogException( NetworkErrorCode::ERROR_BASE_NETWORK, 
            "Registration Event Exception, socket fd : %u, errno : %d", socket.get_fd(), errno );
    }
}

void EPoll::update_event( int events, Socket& socket ) {
    epoll_event event;
    event.events = events;
    event.data.ptr = &socket;
    if ( ::epoll_ctl( m_fdEpoll, EPOLL_CTL_MOD, socket.get_fd(), &event ) ) {
        throw EdcLogException( NetworkErrorCode::ERROR_BASE_NETWORK, 
            "Registration Event Exception, socket fd : %u, errno : %d", socket.get_fd(), errno );
    }
}

std::vector<std::pair<int, Socket*>> EPoll::wait( int timeout ) {
    int num = ::epoll_wait( m_fdEpoll, s_eventList.data(), DEFAULT_EVENT_SIZE, timeout );
    std::vector<std::pair<int, Socket*>> result;
    for ( uint32_t i = 0; i < num; ++i ) {
        result.push_back( std::make_pair( (int)s_eventList[i].events, (Socket*)s_eventList[i].data.ptr ) );
    }
    //RVO
    return result;
}

std::pair<int, epoll_event*> EPoll::wait_fast( int timeout ) {
    int num = ::epoll_wait( m_fdEpoll, s_eventList.data(), DEFAULT_EVENT_SIZE, timeout );
    return { num, s_eventList.data() };
}

}
