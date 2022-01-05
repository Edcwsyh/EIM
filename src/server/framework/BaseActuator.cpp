/*
    > File Name: BaseActuator.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2021年12月31日 星期五 10时02分18秒
*/

#include "BaseActuator.hpp"
#include "exception/EdcBaseException.hpp"
#include <utility>

namespace Edc {

BaseActuator::~BaseActuator() {
    for ( auto& [_, pEntry] : m_oEntryMap ) {
        if ( pEntry ) {
            delete pEntry;
        }
    }
}

//注册消息
template <typename T>
void BaseActuator::register_message( uint32_t uMessageID ) {
    if ( auto target = m_oEntryMap.find( uMessageID ); m_oEntryMap.end() == target ) {
        auto result = m_oEntryMap.insert( std::make_pair( uMessageID, new T ) );
        if ( !result.second ) {
            throw EdcTerminationException( "BaseActuator", 
                    "Failed to register the protocol, message id : %u", uMessageID );
        }
    } else {
            throw EdcTerminationException( "BaseActuator", 
                    "Failed to register the protocol, the protocol already exists : %u", uMessageID );
    }
}

//获取消息体
::google::protobuf::Message& BaseActuator::get_message( uint32_t uMessageID ) const {
    if ( auto target = m_oEntryMap.find( uMessageID ); m_oEntryMap.end() == target ) {
        throw EdcLogException( "BaseActuator", "The protocol is not registered, message id : %u", uMessageID );
    } else if ( !target->second ) {
        throw EdcLogException( "BaseActuator", 
                "The protocol is registered,  but no entity exists, message id : %u", uMessageID );
    } else {
        return *target->second;
    }
}

}
