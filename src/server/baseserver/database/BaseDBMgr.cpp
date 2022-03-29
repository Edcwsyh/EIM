/*
    > File Name: BaseDBMgr.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年02月19日 星期六 23时10分53秒
*/

#include "BaseDBMgr.hpp"
#include "user/BaseUser.hpp"
#include "base_user.pb.h"
#include "exception/LogException.hpp"
#include "ss_database.pb.h"
#include "ss_enum.pb.h"
#include "log/LogMgr.hpp"
#include "base/Singleton.hpp"
#include "BaseMsgMgr.hpp"
#include <vector>

namespace Edc {

void BaseDBMgr::save_user( BaseUser& oUser ) {
    ss::SSSaveUserReq oReq;
    auto pPBUser = oReq.add_userlist();
    if ( !pPBUser ) {
        throw EdcLogException( -1, "Protobuf exception!" );
    }
    oUser.to_protocol_user( *pPBUser );
    Singleton<BaseMsgMgr>::instance().send_request( m_ullSocketID, ss::SS_SAVE_USER_REQ, 0, oReq );
}


void BaseDBMgr::register_database( uint64_t ullSocketID ) {
    m_ullSocketID = ullSocketID;
    init_data_from_database();
}

}
