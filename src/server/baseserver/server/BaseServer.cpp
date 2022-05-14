/*
    > File Name: BaseServer.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: Mon Apr  4 14:35:45 2022
*/

#include "BaseServer.hpp"
#include "BaseMsgMgr.hpp"
#include "base/Singleton.hpp"
#include "tools/Buffer/BufferTools.hpp"
#include <cstdio>

namespace Edc {

inline std::string BaseServer::debug_info() const {
    auto& buffer = Singleton<ArrayBufferTools<char>>::instance();
    snprintf( buffer.get_buffer_base(), buffer.get_buffer_size(), 
        "address info : { %s }, server type : %u, weight : %lu, index : %u", 
        socketid_debug_info( m_ullSocketID ).c_str(), m_uServerType , m_ullWeight, m_uIndex
    );
    return buffer.get_buffer_base();
}

}
