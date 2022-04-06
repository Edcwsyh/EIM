/*
    > File Name: ServerActuator.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年04月06日 星期三 15时22分52秒
*/

#include "ServerActuator.hpp"
#include "log/LogMgr.hpp"
#include "ss_enum.pb.h"
#include "GlobalConnect.hpp"
#include "ss_server.pb.h"

namespace Service {

void ServerActuator::handle_server_result( uint32_t uSeqID, uint32_t uMessageID, const BaseProtocol& oCSReq, uint64_t ullSocketID )
{
    switch ( uMessageID ) {
        case ss::SS_REGIST_SERVER_RES :
            GlobalConnect::instance().hanle_register_server( ( const ss::SSRegisterServerRes& )oCSReq );
            break;
        default : 
            LOG_ERR( "[%s] : Message ids are not supported, message id : %u", m_strName.c_str(), uMessageID );
            break;
    }
}

}
