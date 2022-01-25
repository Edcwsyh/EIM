/*
    > File Name: test.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年01月25日 星期二 15时18分40秒
*/

#include "ConfigMgr.hpp"
#include "exception/EdcBaseException.hpp"
#include <exception>
#include <iostream>

int main() {
    try{
        Edc::ConfigMgr::instance().read_file( "/home/Edcwsyh/src/program/EIM/src/server/demo/data.out" );
        auto configMap = Edc::ConfigMgr::instance().get_config_map();
        for ( auto& [key, value] : configMap ) {
            std::cout << key << ":"  << value << std::endl;
        }
        const std::string& str1 = Edc::ConfigMgr::instance().get_value( "ip" );
        std::cout << "key : ip : " << str1 << std::endl;
        auto num = Edc::ConfigMgr::instance().get_ullvalue( "port" );
        std::cout << "key : port : " << num << std::endl;
    } catch ( Edc::BaseException& e ) {
        std::cout << "edc error : " << e.what() << std::endl;
    } catch ( std::exception& e ) {
        std::cout << "error : " << e.what() << std::endl;
    }
    return 0;
}
