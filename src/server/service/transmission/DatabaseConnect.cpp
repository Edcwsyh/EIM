/*
    > File Name: DatabaseConnect.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年04月06日 星期三 14时55分04秒
*/

#include "DatabaseConnect.hpp"
#include "BaseMsgMgr.hpp"
#include "ServiceDispenser.hpp"
#include "base/Singleton.hpp"
#include "log/LogMgr.hpp"
#include "network/Socket.hpp"
#include "ss_server.pb.h"

namespace Service {

void DatabaseConnect::connect_to_database() {
    Edc::Socket oDatabaseSocket( m_uPortData, m_uIpData );
    oDatabaseSocket.set_tcp_keep_alive(); // 开启tcp keep alive
    LOG_INFO( "start Connect to database, connect info : { %s }", 
        oDatabaseSocket.debug_info().c_str() );
    uint64_t ullSocketID = Edc::Singleton<Edc::BaseMsgMgr>::instance().get_socket_id( oDatabaseSocket );
    oDatabaseSocket.connect();
    LOG_WAR( "connect to database success, connect info : { %s }", 
        oDatabaseSocket.debug_info().c_str() );
    ServiceDispenser::instance().register_new_socket( std::move( oDatabaseSocket ) );
}

}
