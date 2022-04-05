/*
    > File Name: FrameworkErrorCode.h
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年02月12日 星期六 16时34分07秒
*/

#ifndef __FRAMEWORKERRORCODE_EDC__
#define __FRAMEWORKERRORCODE_EDC__

namespace ErrorCode {

enum FrameErrorClass {
    ENM_BASE_DISPENSER_START = 900000,    //分发器错误码段
    ENM_BASE_ACTUATOR_START = 901000,     //执行器错误码段
    ENM_BASE_CONFIG_START = 902000,       //配置器错误码段
    ENM_BASE_MEGMGR_START = 903000,       //消息管理器错误码段
    ENM_BASE_SERVER_MGR_START = 904000,   //服务器管理器错误码段
    ENM_BASE_USER_MGR_START = 905000,   //服务器管理器错误码段
    ENM_BASE_NETWORK_START = 906000,    // 网络模块错误码段
};
    
}

#endif
