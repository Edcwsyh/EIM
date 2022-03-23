/*
    > File Name: GlobalServerMgr.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年02月14日 星期一 10时52分34秒
*/

#include "GlobalServerMgr.hpp"
#include "framework/GlobalServer.hpp"
#include "GlobalMsgMgr.hpp"

namespace EIM {

GlobalServer& GlobalServerMgr::get_server() {
    return dynamic_cast<GlobalServer&>( get_base_server() );
}

GlobalServer& GlobalServerMgr::get_server_by_id( uint64_t ullServerID ) const {
    return dynamic_cast<GlobalServer&>( get_base_server_by_id( ullServerID ) );
}

void GlobalServerMgr::close_server_socket( uint64_t ullSocketID ) {
    GlobalMsgMgr::instance().disconnect_socket( ullSocketID );
}

}
