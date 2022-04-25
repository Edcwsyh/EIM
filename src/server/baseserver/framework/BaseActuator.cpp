/*
    > File Name: BaseActuator.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2021年12月31日 星期五 10时02分18秒
*/

#include "BaseActuator.hpp"
#include "BaseDispenser.hpp"
#include "BaseMsgMgr.hpp"
#include "FrameworkMgr.hpp"
#include "base/Singleton.hpp"
#include "exception/EdcBaseException.hpp"
#include "exception/LogException.hpp"
#include "log/LogMgr.hpp"
#include "ss_enum.pb.h"
#include <exception>
#include <google/protobuf/message.h>
#include <memory>
#include <tuple>
#include <utility>

namespace Edc {

void BaseActuator::register_message( uint32_t uMessageID, std::unique_ptr<BaseProtocol> pReq ) 
{ 
    if ( auto target = m_oEntryMap.find( uMessageID ); m_oEntryMap.end() == target ) {
        auto result = m_oEntryMap.insert( std::make_pair( uMessageID, std::move( pReq ) ) );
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
    LOG_INFO( "Registering protocol : %u", uMessageID );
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

void BaseActuator::handle_message(const baseproto::DataHead& oPBHead, const BaseProtocol& oCSReq, Socket& socket ) 
{
    try {
        uint64_t ullSocketID = FrameworkMgr::instance().get_msg_mgr().get_socket_id( socket );
        uint32_t uProtocolType = get_protocol_type( oPBHead.megid() );
        LOG_INFO( "[%s] : handle message , SocketID : %lu,  head : { %s }, req : { %s }", 
                m_strName.c_str(), ullSocketID, oPBHead.ShortDebugString().c_str(), 
                oCSReq.ShortDebugString().c_str() );
        switch( uProtocolType ) {
            case ENM_TYPE_CLIENT_NOTIFY : 
                handle_client_notify( oPBHead.seqid(), oPBHead.megid(), oCSReq, ullSocketID );
                break;
            case ENM_TYPE_CLIENT_RESULT :
                handle_client_result( oPBHead.seqid(), oPBHead.megid(), oCSReq, ullSocketID );
                break;
            case ENM_TYPE_SERVER_NOTIFY :
                handle_server_notify( oPBHead.seqid(), oPBHead.megid(), oCSReq, ullSocketID );
                break;
            case ENM_TYPE_SERVER_RESULT :
                {
                    auto oOldInfo = FrameworkMgr::instance().get_msg_mgr().verify_seqID( oPBHead.seqid() );
                    if ( !oOldInfo.m_bEffective ) {
                        LOG_ERR( "Packet back authentication failed, seqid : %lu, socket id : %lu, head : %s, data : %s", 
                            oPBHead.seqid(), ullSocketID, oPBHead.ShortDebugString().c_str(), oCSReq.ShortDebugString().c_str() );
                        break;
                    }
                    LOG_INFO ( "Get seqid : %lu, data : { seqid %lu, socketid : %lu }", oPBHead.seqid(), oOldInfo.m_ullClientSeqID, oOldInfo.m_ullSocketID );
                    handle_server_result( oOldInfo.m_ullClientSeqID, oPBHead.megid(), oCSReq, oOldInfo.m_ullSocketID );
                    break;
                }
            case ENM_TYPE_CLIENT_REQUEST :
                handle_client_request( oPBHead.seqid(), oPBHead.megid(), oCSReq, ullSocketID );
                break;
            case ENM_TYPE_SERVER_REQUEST :
                handle_server_request( oPBHead.seqid(), oPBHead.megid(), oCSReq, ullSocketID );
                break;
            case ENM_TYPE_UNKNOW :
                LOG_ERR("Unknow message type, message id : %u", oPBHead.megid() )
                break;
            default : 
                LOG_ERR( "Unknow type!, message id : %u, message type : %u", oPBHead.megid(), uProtocolType );
                break;
        }
    } catch ( TerminationException& e ) {
        // TODO 此处特殊处理, 终止异常变为日志异常
        __LOG_ERR( "%s", e.get_file().c_str(), e.get_func().c_str(), e.get_line(), e.get_error().c_str() );
    } catch ( BaseException& e ) {
        e.exec();
    } catch ( std::exception& e ) {
        LOG_ERR( "System exception : %s", e.what() );
    }
}

}
