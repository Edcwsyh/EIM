/*
    > File Name: main.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年01月26日 星期三 16时16分24秒
*/

#include "exception/EdcBaseException.hpp"
#include "framework/GlobalDispener.hpp"
#include "log/LogMgr.hpp"
#include "log/Logger.hpp"
#include <cstdlib>
#include <memory>
#include <stdexcept>

void init() {
    EIM::GlobalDispener::instance().init(); //初始化分发器
    //Begin : 初始化日志模块
    Edc::LogMgr& stLogMgr = Edc::LogMgr::instance(); 
    stLogMgr.set_log_level( Edc::Logger::ENM_LOG_LEVEL_DEBUG );
    std::shared_ptr<Edc::Logger> pInfoLog( new Edc::Logger( "/tmp/global.info.log" ) );
    std::shared_ptr<Edc::Logger> pErrorLog( new Edc::Logger( "/tmp/global.error.log" ) );
    stLogMgr.register_level( Edc::Logger::ENM_LOG_LEVEL_INFO, pInfoLog );
    stLogMgr.register_level( Edc::Logger::ENM_LOG_LEVEL_DEBUG, pInfoLog );
    stLogMgr.register_level( Edc::Logger::ENM_LOG_LEVEL_WARNING, pErrorLog );
    stLogMgr.register_level( Edc::Logger::ENM_LOG_LEVEL_ERROR, pErrorLog );
    //End 

}

int main( int argc, char** argv ) {
    try {
        init();
    } catch ( Edc::BaseException& e ) {
        e.exec();
        return EXIT_FAILURE;
    } catch ( std::exception& e ) {
        std::cout << e.what() << std::endl;
        return EXIT_FAILURE;
    }
    EIM::GlobalDispener::instance().run();
    return EXIT_SUCCESS;
}
