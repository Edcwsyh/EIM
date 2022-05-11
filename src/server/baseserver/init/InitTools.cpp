/*
    > File Name: InitTools.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: Fri Mar 25 17:36:43 2022
*/

#include "InitTools.hpp"
#include "BaseDispenser.hpp"
#include "BaseMsgMgr.hpp"
#include "exception/EdcBaseException.hpp"
#include "exception/LogException.hpp"
#include "log/LogMgr.hpp"
#include "log/Logger.hpp"
#include "ConfigMgr.hpp"
#include "FrameworkMgr.hpp"
#include <array>
#include <cstdlib>
#include <exception>
#include <iostream>
#include <memory>

namespace Edc {

void InitTools::system_init( BaseDispenser& oDispenser, BaseMsgMgr& oMsgMgr ) const noexcept {
    try {
        config_init();      // 第一步, 初始化配置器
        log_module_init();  // 第二步, 初始化日志模块
        system_init_plus(); // 第二步, 自定义系统模块初始化
        FrameworkMgr::instance().init( oDispenser, oMsgMgr );
        oDispenser.init(); //最后分发器初始化
    } catch ( Edc::BaseException& e ) {
        e.exec();
        exit( EXIT_FAILURE ); //初始化出现异常直接退出进程
    } catch ( std::exception& e ) {
        std::cout << "System error : " << e.what() << std::endl;
        exit( EXIT_FAILURE );
    }
}

//配置器初始化
void InitTools::config_init() const {
    ConfigMgr::instance().read_file( m_oConfigFilePath, true );
}

// begin: 日志模块初始化
#define make_shared_logger( logLevel, bThread ) std::make_shared<Logger>( oFiles[logLevel], logLevel, bThread )

void InitTools::log_module_init() const  {
    const std::string& oProcessName = ConfigMgr::instance().get_value( "process_name" ); //进程名
    const std::string& oProgramName = ConfigMgr::instance().get_value( "program_name" ); //程序名
    const std::string& oPortStr = ConfigMgr::instance().get_value( "port" );
    std::array<std::string, Logger::__ENM_LOG_LEVEL_NUM> oFiles = {
        "", //none日志没有文件
        "/tmp/" + oProgramName + "_" + oProcessName + '_' + oPortStr + "_info.log", 
        "/tmp/" + oProgramName + "_" + oProcessName + '_' + oPortStr + "_info.log", 
        "/tmp/" + oProgramName + "_" + oProcessName + '_' + oPortStr + "_info.log", 
        "/tmp/" + oProgramName + "_" + oProcessName + '_' + oPortStr + "_info.log", 
    };
    std::shared_ptr<Logger> pInfo = make_shared_logger( Logger::ENM_LOG_LEVEL_INFO, true );
    //std::shared_ptr<Logger> pWarning = make_shared_logger( Logger::ENM_LOG_LEVEL_WARNING, true );
    //std::shared_ptr<Logger> pError = make_shared_logger( Logger::ENM_LOG_LEVEL_ERROR, true );
    LogMgr::instance().register_level( Logger::ENM_LOG_LEVEL_INFO, pInfo );
    LogMgr::instance().register_level( Logger::ENM_LOG_LEVEL_DEBUG, pInfo ); //debug日志与info共用
    LogMgr::instance().register_level( Logger::ENM_LOG_LEVEL_WARNING, pInfo );
    LogMgr::instance().register_level( Logger::ENM_LOG_LEVEL_ERROR, pInfo );
    const std::string& sLogLevel = ConfigMgr::instance().get_value( "log_level" ); //根据配置文件设置日志等级
    LogMgr::instance().set_log_level( Logger::get_log_level( sLogLevel.c_str() ) );
}

//end : 日志模块初始化

}
