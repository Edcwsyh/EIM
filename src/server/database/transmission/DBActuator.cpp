/* > File Name: DBActuator.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年02月23日 星期三 20时04分46秒
*/

#include "DBActuator.hpp"
#include "base/Singleton.hpp"
#include "base_message.pb.h"
#include "framework/BaseMsgMgr.hpp"
#include "ss_database.pb.h"
#include "ss_enum.pb.h"
#include "DBMgr.hpp"
#include <functional>

namespace DB {

void DBActuator::handle_message(const baseproto::DataHead& oPBHead, const BaseProtocol& oCSReq, Edc::Socket& socket ) {
    uint64_t ullSocketID = Edc::Singleton<Edc::BaseMsgMgr>::instance().get_socket_id( socket );
    switch ( oPBHead.megid() ) {
        //查询所有用户
        case ss::SS_QUERY_ALL_USER_REQ : 
            DBMgr::instance().handle_query_all_user_req( ullSocketID, oPBHead, 
                dynamic_cast<const ss::SSQueryAllUserReq&>( oCSReq ) );
            break;
        case ss::SS_ADD_USER_REQ :
            break;
        //保存用户
        case ss::SS_SAVE_USER_REQ :
            DBMgr::instance().handle_save_user_req( ullSocketID, oPBHead, 
                dynamic_cast<const ss::SSSaveUserReq&>( oCSReq ) );
            break;
        default:
            LOG_ERR( "Unknown request, message id : %u", oPBHead.megid() );
            break;
    }
}

}
