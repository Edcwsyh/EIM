/*
    > File Name: ServerActuator.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年03月23日 星期三 13时54分29秒
*/

#include "ServerActuator.hpp"
#include "BaseActuator.hpp"
#include "framework/GlobalDispener.hpp"
#include "framework/GlobalMsgMgr.hpp"
#include "log/LogMgr.hpp"
#include "ss_enum.pb.h"

#include "ServerMgr.hpp"

namespace EIM {

ServerActuator::ServerActuator() : Edc::BaseActuator( GlobalDispener::instance(), "ServerActuator" ) {  }

void ServerActuator::init() {
    ServerMgr::instance().init();
}

void ServerActuator::handle_message(const baseproto::DataHead& oCSHead, const BaseProtocol& oCSReq, Edc::Socket& socket )
{
    try {
        uint64_t ullSocketID = GlobalMsgMgr::instance().get_socket_id( socket );
        uint32_t uProtocolType = get_protocol_type( oCSHead.megid() );
        switch ( uProtocolType ) {
            case Edc::BaseActuator::ENM_TYPE_CLIENT_REQUEST : 
                handle_request( oCSHead.seqid(), oCSHead.megid(), oCSReq, ullSocketID );
                break;
            case Edc::BaseActuator::ENM_TYPE_SERVER_RESULT :
                handle_result( oCSHead.seqid(), oCSHead.megid(), oCSReq, ullSocketID);
            default : 
                //TODO 错误码
                throw EdcLogException(
                    -1, 
                    "Refuse to process this type of protocol, protocol type : %u, message id : %u", 
                    uProtocolType, oCSHead.megid()
                );
        }
    } catch ( Edc::BaseException& e ) {
        //此处的终止异常将被当作日志异常处理
        BASE_LOG_ERR( "Error code : %ld : %s", e.get_error_code(), e.what() );
    } catch ( std::exception& e ) {
        LOG_ERR( "System exception : %s", e.what() );
    }
}

void ServerActuator::handle_request( uint32_t uSeqID, uint32_t uMessageID, const BaseProtocol& oCSReq, uint64_t ullSocketID ) 
{
    switch( uMessageID ) {
        //注册服务器
        case ss::SS_REGIST_SERVER_REQ : 
            //TODO 注册逻辑代码
            break;
        default : 
            LOG_ERR( "The message does not belong to the client login module, message id : %u", uMessageID );
            break;
    }
}

void ServerActuator::handle_result( uint32_t uSeqID, uint32_t uMessageID, const BaseProtocol& oCSReq, uint64_t ullSocketID ) 
{
    switch( uMessageID ) {
        default : 
            LOG_ERR( "The message does not belong to the client login module, message id : %u", uMessageID );
            break;
    }
}


}
