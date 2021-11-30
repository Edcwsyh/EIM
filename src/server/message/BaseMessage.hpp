/*
    > File Name: BaseMessage.hpp 离线消息模块
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2021年11月30日 星期二 15时45分24秒
*/

#ifndef __BASEMESSAGE_EDC__
#define __BASEMESSAGE_EDC__

#include <cstdint>

namespace EIMStruct {

class User;

}

namespace message {

class BaseMessage{
//Member Variables
protected:
    //消息请求者的账号
    uint32_t m_account;
    
//Static Member Variables
private:
    
//Member Function
public:
    BaseMessage() = delete;
    BaseMessage( uint32_t account );
    explicit BaseMessage( BaseMessage& obj ) { m_account = obj.m_account; };
    virtual ~BaseMessage() = default;

    BaseMessage& operator=( BaseMessage& obj ) = default;

    /**
     * @description process_message 处理消息
     *
     * @param user 消息的目标用户
     */
    virtual void process_message( EIMStruct::User& user ) = 0;

//Static Member Function
public:
    
};

}
#endif
