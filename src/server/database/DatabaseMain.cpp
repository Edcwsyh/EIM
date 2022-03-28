/*
    > File Name: DatabaseMain.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年03月20日 星期日 18时18分41秒
*/

#include "tools/TimedTask/TimedTask.hpp"
#include "DBDispenser.hpp"
#include "init/InitTools.hpp"

int main() {
    try {
        Edc::InitTools oInitTools( "/home/edcwsyh/.EIMConf/Database.conf", DB::DBDispener::instance() );
        oInitTools.system_init();
    } catch ( Edc::BaseException& e ) {
        e.exec();
        return EXIT_FAILURE;
    } catch ( std::exception& e ) {
        std::cout << e.what() << std::endl;
        return EXIT_FAILURE;
    }
    DB::DBDispener::instance().run();
    return EXIT_SUCCESS;

}
