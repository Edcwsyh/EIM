/*
    > File Name: GlobalErrorCode.h
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年02月14日 星期一 15时23分25秒
*/

#ifndef __GLOBALERRORCODE_EDC__
#define __GLOBALERRORCODE_EDC__

namespace ErrorCode {

enum GlobalErrorClass {
    ENM_GLOBAL_DISPENSER_BEGIN = 800000, //Global分发器错误码
    ENM_GLOBAL_ACTUATOR_BEGIN = 801000, //Global执行器错误码
    ENM_GLOBAL_MEGMGR_BEGIN = 802000,   //Global消息管理器错误码
    ENM_GLOBAL_SERVER_MGR_BEGIN = 803000,   //Global服务器管理器错误码
    ENM_GLOBAL_LOGIN_MOUDLE_BEGIN = 804000, //Global登录模块错误码
    ENM_GLOBAL_USER_MOUDLE_BEGIN = 805000, //Global用户模块错误码
};

}

#endif
