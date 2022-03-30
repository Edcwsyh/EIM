/*
    > File Name: DBDispenser.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年02月23日 星期三 18时04分10秒
*/

#include "DBDispenser.hpp"
#include "base/Singleton.hpp"
#include "framework/ConfigMgr.hpp"
#include "tools/TimedTask/TimedTask.hpp"
#include "transmission/DBActuator.hpp"

namespace DB {

void DBDispener::actuator_init() {
    DBActuator::instance().init();
}

}
