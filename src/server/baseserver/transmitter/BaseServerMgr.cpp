/*
    > File Name: BaseServerMgr.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年02月12日 星期六 15时12分16秒
*/

#include "BaseServerMgr.hpp"
#include "BaseServer.hpp"

namespace Edc {

BaseServer& BaseServerMgr::get_server() {
    //TODO 当前策略 : 循环遍历链表返回服务器
    //     存在问题 :
    //     新加入的服务器无法与旧服务器实现负载均衡，待优化，现在能跑就行....
    if ( m_oServerList.empty() ) {
        throw 
    }
    if ( m_oServerList.end() == m_pIter ) {
        m_pIter = m_oServerList.begin();
    }
    return **m_pIter++;
}

}
