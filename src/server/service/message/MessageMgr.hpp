/*
    > File Name: MessageMgr.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: Sun Apr  3 17:14:49 2022
*/

#ifndef __MESSAGEMGR_EDC__
#define __MESSAGEMGR_EDC__

#include <unordered_map>
#include <functional>
#include "base/Singleton.hpp"

namespace baseproto {
    class UserMessage;
}

namespace Service {

class User;

class MessageMgr : public Edc::Singleton<MessageMgr> {
//Type
public:
    typedef std::function<void( User& oUser, const baseproto::UserMessage& oMsg, bool bSend )> Func;
    
//Constant
public:
protected:
    
//Member Variables
protected:
    std::unordered_map<uint32_t, Func> m_oFuncMap;
    
//Static Member Variables
protected:
    
//Member Function
public:
    MessageMgr() = default;
    ~MessageMgr() = default;
    void init() ;

    void register_func( uint32_t uMessageType, Func&& oFunc );
    void handle_message( const baseproto::UserMessage& oMsg, bool bSend = true );
    void handle_user_message( User& oUser, const baseproto::UserMessage& oMsg, bool bSend = true );
private :
//Static Member Function
public:
    
};

}
#endif
