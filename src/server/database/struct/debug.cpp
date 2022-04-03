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

//DBUser
std::string DBUser::debug_info() const {
    char buffer[BUFSIZ];
    //TODO 处理格式化问题
    uint8_t gender = gender;
    snprintf( buffer, BUFSIZ, " { User ID : %lu, account : %s, name : %s, password : %s, gender : %u, birthday : %s }", 
        ID, account.c_str(), name.c_str(), password.c_str(), gender, 
        Edc::TimeTools::instance().strfmttime( birthday, "[%Y-%m-%d]" ).c_str() 
    );
    return buffer;
}

}
