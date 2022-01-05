/*
    > File Name: BaseActuator.hpp 基础执行器
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2021年12月31日 星期五 09时44分11秒
*/

#ifndef __BASEACTUATOR_EDC__
#define __BASEACTUATOR_EDC__

#include <google/protobuf/message.h>
#include <string>
#include <string_view>
#include <unordered_map>

namespace Edc {

class BaseActuator {
//Type
public:
    
//Constant
public:
protected:
    //执行器名称
    std::string m_strName;
    //消息实体结构
    std::unordered_map<uint32_t, std::pair<::google::protobuf::Message*, ::google::protobuf::Message*>> 
        m_oEntryMap;
    
//Member Variables
protected:
    
//Static Member Variables
protected:
    
//Member Function
public:
    BaseActuator() : m_strName( "Unknow" ) {  }
    BaseActuator( std::string_view strName ) : m_strName( strName ) {  }
    BaseActuator( BaseActuator& ) = default;
    BaseActuator( BaseActuator&& ) = default;
    virtual ~BaseActuator();
    BaseActuator& operator=( BaseActuator& ) = default;
    BaseActuator& operator=( BaseActuator&& ) = default;

    /**
     * @description register_message 注册协议消息
     *
     * @param uMessageID 协议ID
     */
    template <typename T>
    void register_message( uint32_t uMessageID );
    /**
     * @description get_message 获取协议体
     *
     * @param uMessageID 协议ID
     *
     * @return 
     */
    ::google::protobuf::Message& get_message( uint32_t uMessageID ) const ;
    /**
     * @description handle_message 处理消息
     *
     * @param oCSHead 消息头
     * @param oCSBody 消息尾
     */
    virtual void handle_message( ::google::protobuf::Message& oCSHead, ::google::protobuf::Message& oCSBody ) = 0;
    //获取执行器名称
    const std::string& get_name() const noexcept;
//Static Member Function
public:
    
};

inline const std::string& BaseActuator::get_name() const noexcept {
    return m_strName;
}

}
#endif
