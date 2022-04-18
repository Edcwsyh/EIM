/* > File Name: DBActuator.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年02月23日 星期三 20时04分46秒
*/

#include "DBActuator.hpp"
#include "BaseActuator.hpp"
#include "base/Singleton.hpp"
#include "base_message.pb.h"
#include "base_user_message.pb.h"
#include "framework/BaseMsgMgr.hpp"
#include "dbframework/DBDispenser.hpp"
#include "ss_database.pb.h"
#include "ss_enum.pb.h"
#include "DBMgr.hpp"
#include "GlobalConnect.hpp"
#include "ss_server.pb.h"
#include <functional>

namespace DB {

DBActuator::DBActuator() : Edc::BaseActuator( DBDispener::instance(), "DBActuator" ) {  }

void DBActuator::init() {
    DBMgr::instance().init();
    GlobalConnect::instance().init();
}

void DBActuator::handle_server_request( uint32_t uSeqID, uint32_t uMessageID, const BaseProtocol& oCSReq, uint64_t ullSocketID ) 
{
    switch ( uMessageID ) {
        //查询所有用户
        case ss::SS_QUERY_ALL_USER_REQ : 
            DBMgr::instance().handle_query_all_user_req( ullSocketID, uSeqID, 
                dynamic_cast<const ss::SSQueryAllUserReq&>( oCSReq ) );
            break;
        case ss::SS_ADD_USER_REQ :
            //TODO 新增用户
            DBMgr::instance().handle_add_user_req( ullSocketID, uSeqID, 
                dynamic_cast<const ss::SSAddUserReq&>( oCSReq ) );
            break;
        //保存用户
        case ss::SS_UPDATE_USER_REQ:
            DBMgr::instance().handle_save_user_req( ullSocketID, uSeqID, 
                dynamic_cast<const ss::SSUpdateUserReq&>( oCSReq ) );
            break;
        case ss::SS_FORWARD_REQ:
            DBMgr::instance().handle_forward_req( (baseproto::UserMessage&)oCSReq );
            break;
        case ss::SS_QUERY_SYSTEM_INFO_REQ:
            DBMgr::instance().handle_query_system_info_req( ullSocketID, uSeqID, (ss::SSQuerySystemInfoReq&)oCSReq );
            break;
        default:
            LOG_ERR( "Unknown request, message id : %u", uMessageID );
            break;
    }
}

void DBActuator::handle_server_result( uint32_t uSeqID, uint32_t uMessageID, const BaseProtocol& oCSRes, uint64_t ullSocketID ) 
{
    switch ( uMessageID ) {
        //注册服务器请求回包
        case ss::SS_REGIST_SERVER_RES : 
            GlobalConnect::instance().hanlde_register_res( ( const ss::SSRegisterServerRes& )oCSRes );
            break;
        default:
            LOG_ERR( "Unknown request, message id : %u", uMessageID );
            break;
    }
}

}
