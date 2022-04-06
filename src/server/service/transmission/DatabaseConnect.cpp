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
#include "network/Socket.hpp"
#include "ss_server.pb.h"

namespace Service {

void DatabaseConnect::connect_to_database() {
    Edc::Socket oDatabaseSocket( m_uPortData, m_uIpData );
    std::cout << "Request a connection to Database..." << std::endl;
    uint64_t ullSocketID = Edc::Singleton<Edc::BaseMsgMgr>::instance().get_socket_id( oDatabaseSocket );
    oDatabaseSocket.connect();
    ServiceDispenser::instance().register_new_socket( std::move( oDatabaseSocket ) );
}

}
