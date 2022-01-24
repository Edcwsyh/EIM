/*
    > File Name: test.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2021年12月02日 星期四 15时29分13秒
*/

#include "EPoll.hpp"
#include "NetworkException.hpp"
#include "Socket.hpp"
#include "ThreadPool.hpp"
#include <chrono>
#include <cstdlib>
#include <functional>
#include <google/protobuf/message.h>
#include <iostream>
#include <ostream>
#include <sys/epoll.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <thread>
#include <cstdint>

int data;

int handle( Edc::EPoll* epollMgr, int events, Edc::Socket* socket ) {
    if ( events & EPOLLIN ) {
        try {
            std::cout << "Receives data from the client, address : " << socket->get_ipaddress() << std::endl;
            data = 0;
            ssize_t readNum = socket->read( &data, sizeof(int32_t) );
            if ( !readNum ) {
                std::cout << "The client requested to disconnect" << std::endl;
                epollMgr->delete_event( *socket );
                std::cout << "Send data to client : " << data << " ip address : " << socket->get_ipaddress() << std::endl;
                delete socket;
                socket = nullptr;
            } else {
                socket->write( &data, sizeof( data ) );
                std::cout << "Read data : " << data << std::endl;
                ++data;
            }
            std::cout << "-----------------------" << std::endl;
        } catch ( Edc::NetworkException& e ) {
            std::cout << e.what() << std::endl;
        }
    }  else if ( events & EPOLLOUT ) {
        std::cout << "Processing sent data, ip address : " << socket->get_ipaddress() << std::endl;
        epollMgr->update_event( EPOLLET | EPOLLIN | EPOLLHUP | EPOLLERR, *socket );
        std::cout << "-----------------------" << std::endl;
    } else if ( events & EPOLLERR ) {
        std::cout << "Handling errors : ";
        switch ( socket->get_error() ) {
            case EPIPE :
            case ECONNRESET : 
                std::cout << "close socket : " << socket->get_ipaddress() << std::endl;
                epollMgr->delete_event( *socket );
                delete socket;
                socket = nullptr;
                break;
            default:
                std::cout << "no handle" << std::endl;
        }
        std::cout << "-----------------------" << std::endl;
    } else if ( events & EPOLLHUP ) {
        std::cout << "The client requested to disconnect" << std::endl;
        epollMgr->delete_event( *socket );
        delete socket;
        socket = nullptr;
        std::cout << "-----------------------" << std::endl;
    }
    std::this_thread::sleep_for(std::chrono::seconds(1));
    return 0;
}

class A {
    public:
        virtual int func( google::protobuf::Message& stReq );
};

class B : public A {
    public:
        virtual int func( int stReq );
};

int main() {
    try {
        Edc::EPoll epollMgr;
        Edc::Socket server( 50671 );
        Edc::ThreadPool threadPool( 3 );
        server.bind();
        epollMgr.register_event( EPOLLIN | EPOLLET, server );
        server.listen();
        std::cout << "Server start work...." << std::endl;
        int32_t data = 0;
        while ( true ) {
            auto msg = epollMgr.wait( 10 );
            for ( auto [events, socket] : msg ) {
                //父线程处理服务器连接，其余交给子线程处理
                if ( socket->get_fd() == server.get_fd() ) {
                    std::cout << "Handling new connections : " ;
                    Edc::Socket* client = new Edc::Socket( server.accept() );
                    std::cout << "connect to : " << client->get_ipaddress() << std::endl;
                    std::cout << "-----------------------" << std::endl;
                    epollMgr.register_event( EPOLLIN | EPOLLET | EPOLLHUP | EPOLLERR, *client );
                } else {
                    threadPool.submit( socket->get_fd(), handle, &epollMgr, events, socket );
                }
            }
        }
    } catch ( Edc::NetworkException& e ) {
        std::cout << e.what() << std::endl;
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
