/*
    > File Name: main.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年01月26日 星期三 16时16分24秒
*/

#include "exception/EdcBaseException.hpp"
#include "framework/GlobalDispener.hpp"
#include "InitTools.hpp"
#include "framework/GlobalMsgMgr.hpp"
#include <cstdlib>
#include <memory>
#include <stdexcept>
#include <iostream>

int main( int argc, char** argv ) {
    try {
        std::cout << "Start init GlobalServer" << std::endl;
        Edc::InitTools oInitTools( "/home/Edcwsyh/.EIMConf/Global.conf" );
        oInitTools.system_init( EIM::GlobalDispener::instance(), EIM::GlobalMsgMgr::instance() );
        std::cout << "init GlobalServer fini" << std::endl;
    } catch ( Edc::BaseException& e ) {
        e.exec();
        return EXIT_FAILURE;
    } catch ( std::exception& e ) {
        std::cout << e.what() << std::endl;
        return EXIT_FAILURE;
    }
    EIM::GlobalDispener::instance().run(); //运行分发器
    return EXIT_SUCCESS;
}
