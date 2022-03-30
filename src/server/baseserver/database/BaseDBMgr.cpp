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

void BaseDBMgr::register_database( uint64_t ullSocketID ) {
    m_ullSocketID = ullSocketID;
    init_data_from_database();
}

}
