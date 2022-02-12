/*
    > File Name: LogErrorCode.h
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年02月12日 星期六 16时20分14秒
*/

#ifndef __LOGERRORCODE_EDC__
#define __LOGERRORCODE_EDC__

#include "base/EdcLibErrorCode.hpp"

namespace LogError {

enum LogErrorCode {
    ERROR_LOGGER_EMPTY = ErrorCode::ENM_ERROR_LOG_START, //日志对象为空，2000
    ERROR_LOGGER_NO_REGISTER,                            //日志对象未注册, 2001
    ERROR_OPEN_FILE,                                     //打开日志文件失败, 2002
    ERROR_UNKNOW_LEVEL,                                  //未知的日志等级, 2003
};

}

#endif
