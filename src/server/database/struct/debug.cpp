/*
    > File Name: debug.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年03月21日 星期一 14时30分26秒
*/

#include "DBUser.h"
#include <cstdio>
#include <string>

namespace DB {

std::string debug_info( User& oUser ) {
    char buffer[BUFSIZ];
    //TODO 处理格式化问题
    snprintf( buffer, BUFSIZ, " User ID : %lu, account : %s, name : %s, password : %s, gender : %u", 
        oUser.ID, oUser.account.c_str(), oUser.name.c_str(), oUser.password.c_str(), oUser.gender
    );
    return buffer;
}

}
