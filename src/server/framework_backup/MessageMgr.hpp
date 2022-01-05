/*
    > File Name: MessageMgr.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2021年12月21日 星期二 14时09分58秒
*/

#ifndef __MESSAGEMGR_EDC__
#define __MESSAGEMGR_EDC__

#include "BaseApp.hpp"
#include "EPoll.hpp"
#include "Singleton.hpp"
#include "Socket.hpp"
#include "ThreadPool.hpp"
#include <google/protobuf/message.h>
#include <unordered_map>
#include <utility>

namespace cs {
class CSPkg;
class CSHead;
}

namespace Edc {

class BaseMsgApp;

class MessageMgr : public Singleton<MessageMgr> {
//Type
public:
    
//Constant
public:
    static constexpr uint32_t MAX_MESSAGE_SIZE = 512;
protected:
    
//Member Variables
protected:
    EPoll m_epollMgr;
    Socket m_socket;
    ThreadPool m_threadPool;
    std::unordered_map<uint32_t, BaseApp*> m_appMap;
    
//Static Member Variables
protected:
    
//Member Function
public:
    MessageMgr() = default;
    ~MessageMgr() = default;

    void init();

    //注册消息
    template<typename T>
    void Register( uint32_t messageID, BaseMsgApp* messageApp );
    //运行消息管理器
    void run();
    //处理请求
    void handle_request( const cs::CSPkg& csPkg ) const noexcept;
    // 解包得到数据
    cs::CSPkg unpack( Socket& socket );

//Static Member Function
public:
    
};

//声明数据传输函数
Socket& operator>>( Socket& socket, cs::CSPkg& csPkg ) noexcept;
Socket& operator<<( Socket& socket, const cs::CSPkg& csPkg ) noexcept;

}
#endif
