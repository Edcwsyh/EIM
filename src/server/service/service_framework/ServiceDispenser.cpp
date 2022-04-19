/*
    > File Name: ServiceDispenser.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: Sun Apr  3 16:09:00 2022
*/
#include "ServiceDispenser.hpp"
#include "ServerActuator.hpp"
#include "LoginActuator.hpp"
#include "FriendActuator.hpp"
#include "ChatActuator.hpp"
#include "ServiceMsgMgr.h"
#include "UserMgr.hpp"
#include "LoginMgr.hpp"
#include "log/LogMgr.hpp"
#include "ss_login.pb.h"
#include "GlobalConnect.hpp"

namespace Service {

void ServiceDispenser::actuator_init() {
    //最后再初始化服务器连接模块
    ServerActuator::instance().init();
    LoginActuator::instance().init();
    FriendActuator::instance().init();
    ChatActuator::instance().init();
}

void ServiceDispenser::disconnect( Edc::Socket& oSocket ) {
    LOG_DBG( "Disconnects actively : socket info : %s", oSocket.debug_info().c_str() );
    // 先找到该连接对应的用户, 进行登出处理
    uint64_t ullSocketID = oMsgMgr.get_socket_id( oSocket );
    auto pUser = UserMgr::instance().get_user_by_socketid( ullSocketID );
    if ( pUser ) {
        // 用户存在, 表明这是一个客户端套接字, 执行登出处理
        LOG_INFO( "%s | Execute the user logout event", pUser->debug_info().c_str() );
        LoginMgr::instance().proc_user_logout( *pUser );
    }
    m_oEPollMgr.delete_event( oSocket  );
    
    //从消息管理器中移除
    oMsgMgr.disconnect_socket( oSocket );
}

}
