/*
    > File Name: BaseActuator.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2021年12月31日 星期五 10时02分18秒
*/

#include "BaseActuator.hpp"
#include "BaseDispenser.hpp"
#include "log/LogMgr.hpp"
#include "ss_enum.pb.h"
#include <google/protobuf/message.h>
#include <memory>
#include <tuple>
#include <utility>

namespace Edc {

void BaseActuator::register_message( uint32_t uMessageID, ::google::protobuf::Message* pReq ) 
{ 
    if ( auto target = m_oEntryMap.find( uMessageID ); m_oEntryMap.end() == target ) {
        auto result = m_oEntryMap.insert( 
            std::make_pair( 
                uMessageID, 
                std::move( std::unique_ptr<::google::protobuf::Message>( pReq ) )
            ) 
        );
        if ( !result.second ) {
            throw EdcTerminationException( FrameError::ERROR_MSG_REGISTER_FAIL, 
                "Failed to register the protocol, message id : %u", uMessageID );
        }
        //将ID注册到分发器
        m_pDispenser->register_actuator( uMessageID, *this );
    } else {
            throw EdcTerminationException( FrameError::ERROR_MSG_REGISTER_FAIL, 
                "Failed to register the protocol, the protocol already exists : %u", 
                uMessageID );
    }
    LOG_INFO( "Registering the protocol succeeded. protocol id : %u", uMessageID );
}

BaseActuator::ProtocolType BaseActuator::get_protocol_type( uint32_t uMessageID ) const noexcept {
    if ( uMessageID >= cs::CS_ENUM_CLIENT_REQUEST_BEGIN && uMessageID <= cs::CS_ENUM_CLIENT_REQUEST_END ) {
        return ENM_TYPE_CLIENT_REQUEST;
    } else if ( uMessageID >= cs::CS_ENUM_CLIENT_RESULT_BEGIN && uMessageID <= cs::CS_ENUM_CLIENT_RESULT_END ) {
        return ENM_TYPE_CLIENT_RESULT;
    } else if ( uMessageID >= cs::CS_ENUM_CLIENT_NOTIFY_BEGIN && uMessageID <= cs::CS_ENUM_CLIENT_NOTIFY_END ) {
        return ENM_TYPE_CLIENT_NOTIFY;
    } else if ( uMessageID >= ss::SS_ENUM_SERVER_REQUEST_BEGIN && 
        uMessageID <= ss::SS_ENUM_SERVER_REQUEST_END ) 
    {
        return ENM_TYPE_SERVER_REQUEST;
    } else if ( uMessageID >= ss::SS_ENUM_SERVER_RESULT_BEGIN && uMessageID <= ss::SS_ENUM_SERVER_RESULT_END ) {
        return ENM_TYPE_SERVER_RESULT;
    } else if ( uMessageID >= ss::SS_ENUM_SERVER_NOTIFY_BEGIN && uMessageID <= ss::SS_ENUM_SERVER_NOTIFY_END ) {
        return ENM_TYPE_SERVER_NOTIFY;
    }
    return ENM_TYPE_UNKNOW;
}


//获取消息实体
//BaseActuator::Entry& BaseActuator::get_message_entry( uint32_t uMessageID ) {
//    if ( auto target = m_oEntryMap.find( uMessageID ); m_oEntryMap.end() == target ) {
//        throw EdcLogException( "The protocol is not registered, message id : %u", uMessageID );
//    } else {
//        return target->second;
//    }
//}

}
