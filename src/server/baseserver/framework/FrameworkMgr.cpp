/*
    > File Name: FrameworkMgr.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年04月05日 星期二 16时12分21秒
*/

#include "FrameworkMgr.hpp"
#include "BaseDispenser.hpp"

namespace Edc {

void FrameworkMgr::init( BaseDispenser& oDispener, BaseMsgMgr& oMsgMgr ) {
    m_pDispenser = &oDispener;
    m_pMsgMgr = &oMsgMgr;
}

BaseDispenser& FrameworkMgr::get_dispener() const {
    if ( !m_pDispenser ) {
        throw EdcTerminationException( -1, "The global distributor is not set" );
    }
    return *m_pDispenser;
};

BaseMsgMgr& FrameworkMgr::get_msg_mgr() const {
    if ( !m_pMsgMgr ) {
        throw EdcTerminationException( -1, "The global message manager is not set" );
    }
    return *m_pMsgMgr;
};

}
