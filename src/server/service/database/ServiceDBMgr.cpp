/*
    > File Name: ServiceDBMgr.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年04月11日 星期一 14时40分26秒
*/

#include "ServiceDBMgr.hpp"
#include "log/LogMgr.hpp"
#include "ss_enum.pb.h"
#include "ss_database.pb.h"
#include "ServiceMsgMgr.h"
#include "DatabaseConnect.hpp"
#include "User.hpp"

namespace Service {

void ServiceDBMgr::save_user(const User& oUser) {
    ss::SSUpdateUserReq oReq;
    LOG_DBG( "%s | save user data", oUser.debug_info().c_str() );
    auto* pUser = oReq.add_userlist();
    oUser.to_protocol_user( *pUser );
    oMsgMgr.send_request( oUser.get_socketid(), DatabaseConnect::instance().get_socket_id(), ss::SS_UPDATE_USER_REQ, 0, oReq );
}

}
