/*
    > File Name: BaseActuator.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2021年12月31日 星期五 10时02分18秒
*/

#include "BaseActuator.hpp"
#include "BaseDispenser.hpp"
#include "exception/LogException.hpp"
#include "log/LogMgr.hpp"
#include <google/protobuf/message.h>
#include <tuple>
#include <utility>

namespace Edc {

BaseActuator::~BaseActuator() {
    for ( auto& [_, oEntry] : m_oEntryMap ) {
        auto [ pReq, pRes, bDel ] = oEntry;
        if ( bDel ) {
            delete pReq;
            delete pRes;
            pReq = nullptr;
            pRes = nullptr;
        }
    }
}

void BaseActuator::register_message( uint32_t uMessageID, ::google::protobuf::Message* pReq, 
        ::google::protobuf::Message* pRes, bool bManage ) 
{ 
    if ( auto target = m_oEntryMap.find( uMessageID ); m_oEntryMap.end() == target ) {
        auto result = m_oEntryMap.insert( 
            std::make_pair( 
                uMessageID, 
                std::make_tuple( pReq, pRes, bManage ) 
            ) 
        );
        if ( !result.second ) {
            throw EdcTerminationException( 
                    "Failed to register the protocol, message id : %u", uMessageID );
        }
        //将ID注册到分发器
        m_pDispenser->register_actuator( uMessageID, *this );
    } else {
            throw EdcTerminationException(  
                    "Failed to register the protocol, the protocol already exists : %u", uMessageID );
    }
    LOG_INFO( "Registering the protocol succeeded. protocol id : %u, need manage : %s", 
            uMessageID, bManage ? "yes" : "no" );
}

//获取消息实体
BaseActuator::Entry& BaseActuator::get_message_entry( uint32_t uMessageID ) {
    if ( auto target = m_oEntryMap.find( uMessageID ); m_oEntryMap.end() == target ) {
        throw EdcLogException( "The protocol is not registered, message id : %u", uMessageID );
    } else {
        return target->second;
    }
}

}
