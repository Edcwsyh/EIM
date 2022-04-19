/*
    > File Name: GlobalDispener.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年01月25日 星期二 17时15分48秒
*/

#include "GlobalDispener.hpp"
#include "GlobalMsgMgr.hpp"
#include "ConfigMgr.hpp"
#include "base/Singleton.hpp"
#include "log/LogMgr.hpp"
#include "network/Socket.hpp"
#include "login/LoginActuator.hpp"
#include "server/ServerActuator.hpp"
#include "framework/GlobalServerMgr.hpp"
#include "GlobalMsgMgr.hpp"
#include "user/GlobalUserMgr.hpp"

namespace EIM {

void GlobalDispener::system_manager_init() {
    GlobalServerMgr::instance().init();
}

void GlobalDispener::actuator_init() {
    LoginActuator::instance().init(); //登录模块初始化
    ServerActuator::instance().init(); //服务器管理初始化
}

void GlobalDispener::disconnect( Edc::Socket& oSocket ) {
    LOG_DBG( "Disconnects actively : socket info : %s", oSocket.debug_info().c_str() );
    // 先找到该连接对应的用户, 进行登出处理
    uint64_t ullSocketID = GlobalMsgMgr::instance().get_socket_id( oSocket );
    auto pUser = GlobalUserMgr::instance().get_user_by_socketid( ullSocketID );
    if ( pUser ) {
        // 用户存在, 更新用户的SocketID为0
        GlobalUserMgr::instance().update_socket_id( *pUser, 0 );
        LOG_ERR( "%s | Set user socket id to zero", pUser->debug_info().c_str() );
    }
    m_oEPollMgr.delete_event( oSocket  );
    
    //从消息管理器中移除
    GlobalMsgMgr::instance().disconnect_socket( oSocket );
}

}
