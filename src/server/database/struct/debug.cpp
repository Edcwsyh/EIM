/*
    > File Name: debug.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年03月21日 星期一 14时30分26秒
*/

#include "DBUser.h"
#include "tools/TimeTools/TimeTools.hpp"
#include <cstdio>
#include <string>

namespace DB {

std::string debug_info( User& oUser ) {
    char buffer[BUFSIZ];
    //TODO 处理格式化问题
    uint8_t gender = oUser.gender;
    snprintf( buffer, BUFSIZ, " { User ID : %lu, account : %s, name : %s, password : %s, gender : %u, birthday : %s }", 
        oUser.ID, oUser.account.c_str(), oUser.name.c_str(), oUser.password.c_str(), gender, 
        Edc::TimeTools::instance().strfmttime( oUser.birthday, "[%Y-%m-%d]" ).c_str() 
    );
    return buffer;
}

}
