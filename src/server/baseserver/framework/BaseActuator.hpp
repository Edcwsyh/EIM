/*
    > File Name: BaseActuator.hpp 基础执行器
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2021年12月31日 星期五 09时44分11秒
*/

#ifndef __BASEACTUATOR_EDC__
#define __BASEACTUATOR_EDC__

#include "base_message.pb.h"
#include "exception/EdcBaseException.hpp"
#include "log/LogMgr.hpp"
#include "network/Socket.hpp"
#include "exception/LogException.hpp"
#include "FrameworkErrorCode.h"
#include <cstddef>
#include <google/protobuf/message.h>
#include <memory>
#include <string>
#include <string_view>
#include <tuple>
#include <unordered_map>

namespace FrameError {

enum ActuatorError {
    ERROR_MSG_NOT_REGISTER = ErrorCode::ENM_BASE_ACTUATOR_START,  // 消息未注册 901000
    ERROR_MSG_REGISTER_FAIL,                                      // 消息注册失败 901001
    ERROR_MSG_NO_SUPPORT_MESSAGE,                                 // 不支持的消息 901002
};

}

namespace Edc {

class BaseDispenser;

class BaseActuator {
//Type
public:
    typedef ::google::protobuf::Message BaseProtocol;
    
//Constant
public:
protected:
    //enum EntryIndex {
    //    ENM_ENTRY_REQUEST = 0, 
    //    ENM_ENTRY_RESULT, 
    //    ENM_ENTRY_MANAGE, 
    //};

    enum ProtocolType {
        ENM_TYPE_UNKNOW = 0,  //未知类型
        // 客户端相关
        ENM_TYPE_CLIENT_REQUEST, 
        ENM_TYPE_CLIENT_RESULT, 
        ENM_TYPE_CLIENT_NOTIFY, 

        // 服务器相关
        ENM_TYPE_SERVER_REQUEST, 
        ENM_TYPE_SERVER_RESULT, 
        ENM_TYPE_SERVER_NOTIFY, 
    };
    
//Member Variables
protected:
    //执行器名称
    std::string m_strName;
    //消息实体结构 < 请求ID, < 请求实体，回包实体，是否将指针交由执行器管理> >
    std::unordered_map<uint32_t, std::unique_ptr<BaseProtocol>> m_oEntryMap;
    //对应的分发器
    BaseDispenser* m_pDispenser;
    
//Static Member Variables
protected:
    
//Member Function
private:
    /**
     * @description get_entry 获取消息实体
     *
     * @param uMessageID
     *
     * @return 
     */
    // Entry& get_message_entry( uint32_t uMessageID );

public:
    BaseActuator() = delete;
    BaseActuator( BaseDispenser& oDispenser, std::string_view strName = "Unknow" ) : 
        m_strName( strName ), m_pDispenser( &oDispenser ) {  }
    BaseActuator( const BaseActuator& ) = delete;
    explicit BaseActuator( BaseActuator&& ) = default;
    virtual ~BaseActuator() = default;
    BaseActuator& operator=( const BaseActuator& ) = default;
    BaseActuator& operator=( BaseActuator&& ) = default;

    virtual void init() = 0;

    /**
     * @description register_message 注册协议
     *
     * @param uMessageID 协议ID
     * @param stReq 协议请求体
     * @param stRes 协议响应体
     * @param bManage
     *  表示是否将stReq和stRes交由执行器进行管理(执行器析构时会析构对应对象),true为是，false为否
     */
    void register_message( uint32_t uMessageID, std::unique_ptr<BaseProtocol> pReq );
    /**
     * @description get_message 获取消息请求实体
     *
     * @param uMessageID 协议ID
     *
     * @return 
     */
    ::google::protobuf::Message& get_request_entry( uint32_t uMessageID ) ;
    /**
     * @description get_result_entry 获取对应请求的回包实体
     *
     * @param uMessageID 协议ID
     *
     * @return 
     */
    // ::google::protobuf::Message& get_result_entry( uint32_t uMessageID ) ;
    /**
     * @description get_all_entry 获取对应的消息实体
     *
     * @param uMessageID
     *
     * @return 
     */
    //std::pair<::google::protobuf::Message&, ::google::protobuf::Message&>
    //    get_all_entry( uint32_t uMessageID );
    /**
     * @description handle_message 
     *
     * @param uSeqID 通信ID
     * @param uMessageID 消息ID
     * @param oCSReq 请求体
     * @param oCSRes 请求回包
     * @param socket 套接字对象
     */
    virtual void handle_message(const baseproto::DataHead& oPBHead, const BaseProtocol& oCSReq, Socket& socket );
    //处理客户端请求类协/uint
    virtual void handle_client_request( uint32_t uSeqID, uint32_t uMessageID, const BaseProtocol& oCSReq, uint64_t ullSocketID ) { no_support_msg_error( uMessageID ); };
    //处理客户端请求结果类协议
    virtual void handle_client_result( uint32_t uSeqID, uint32_t uMessageID, const BaseProtocol& oCSReq, uint64_t ullSocketID ) { no_support_msg_error( uMessageID ); };
    //处理客户端通知类协议
    virtual void handle_client_notify( uint32_t uSeqID, uint32_t uMessageID, const BaseProtocol& oCSReq, uint64_t ullSocketID ) { no_support_msg_error( uMessageID ); };
    //处理服务器请求类协议
    virtual void handle_server_request( uint32_t uSeqID, uint32_t uMessageID, const BaseProtocol& oCSReq, uint64_t ullSocketID ) { no_support_msg_error( uMessageID ); };
    //处理服务器请求结果类协议
    virtual void handle_server_result( uint32_t uSeqID, uint32_t uMessageID, const BaseProtocol& oCSReq, uint64_t ullSocketID ){ no_support_msg_error( uMessageID ); };
    //处理服务器通知类协议
    virtual void handle_server_notify( uint32_t uSeqID, uint32_t uMessageID, const BaseProtocol& oCSReq, uint64_t ullSocketID ) { no_support_msg_error( uMessageID ); };
    //获取执行器名称
    const std::string& get_name() const noexcept;

    // 获取协议的类型
    ProtocolType get_protocol_type( uint32_t uMessageID ) const noexcept;
private :
    // 抛出不支持消息的异常
    void no_support_msg_error( uint32_t uMessageID ) const noexcept;
//Static Member Function
public:
    
};

inline const std::string& BaseActuator::get_name() const noexcept {
    return m_strName;
}

//获取消息ID对应的请求实体
inline ::google::protobuf::Message& BaseActuator::get_request_entry( uint32_t uMessageID ) {
    if ( auto oTarget = m_oEntryMap.find( uMessageID ); m_oEntryMap.end() == oTarget ) {
        throw EdcLogException( FrameError::ERROR_MSG_NOT_REGISTER, 
            "The protocol is not registered, message id : %u", uMessageID );
    } else {
        return *oTarget->second;
    }
    throw EdcTerminationException( -1, "System exception!" );
}

inline void BaseActuator::no_support_msg_error( uint32_t uMessageID ) const noexcept {
    LOG_ERR("The message is not supported, message id : %u, actuator name : %s", uMessageID, m_strName.c_str() );
}

////获取消息ID对应的回包实体
//inline ::google::protobuf::Message& BaseActuator::get_result_entry( uint32_t uMessageID ) {
//    Entry& stEntry = get_message_entry( uMessageID );
//    return *std::get<ENM_ENTRY_RESULT>( stEntry );
//}


//inline std::pair<::google::protobuf::Message&, ::google::protobuf::Message&>
//    BaseActuator::get_all_entry( uint32_t uMessageID )
//{
//    Entry& stEntry = get_message_entry( uMessageID );
//    return { *std::get<ENM_ENTRY_REQUEST>( stEntry ), *std::get<ENM_ENTRY_RESULT>( stEntry ) };
//}

}
#endif
