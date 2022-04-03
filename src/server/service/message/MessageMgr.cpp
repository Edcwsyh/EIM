/*
    > File Name: MessageMgr.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: Sun Apr  3 18:08:28 2022
*/

#include "MessageMgr.hpp"
#include "log/LogMgr.hpp"
#include "base_user_message.pb.h"

namespace Service {

void MessageMgr::init() {

}

void MessageMgr::register_func( uint32_t uMessageType, Func&& oFunc ) {
    auto oInsertRes = m_oFuncMap.emplace( uMessageType, std::move( oFunc ) );
    if ( !oInsertRes.second ) {
        LOG_ERR( "A registered message handler has collided, message type : %u", uMessageType );
    }
}

void MessageMgr::handle_message( User& oUser, const baseproto::UserMessage& oMsg ) {
    auto oTarget = m_oFuncMap.find( oMsg.messagetype() );
    if ( oTarget == m_oFuncMap.end() ) {
        LOG_ERR( "No message handler found, message type : %u", oMsg.messagetype() );
        return;
    }
    oTarget->second( oUser, oMsg );
}

}
