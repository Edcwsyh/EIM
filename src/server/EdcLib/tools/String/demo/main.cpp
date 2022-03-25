/*
    > File Name: main.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: Fri Mar 25 16:38:24 2022
*/

#include "../StringTools.hpp"
#include "../../../base/Singleton.hpp"
#include <cstdlib>
#include <exception>
#include <iostream>

int main() {
    try {
        std::string str = "\"abc\"";
        std::string result = Edc::Singleton<Edc::StringTools>::instance().midstr( str, "\"", "\"" );
        std::cout << result << std::endl;

        std::string str2 = "This is a great dog";
        auto strs = Edc::Singleton<Edc::StringTools>::instance().split( str2, " " );
        std::cout << "\nOld string : " << str2 << "\n new strs : " << std::endl;
        for ( auto& s : strs ) {
            std::cout << s << std::endl;
        }
    } catch ( std::exception& e ) {
        std::cout << "exception : " << e.what() << std::endl;
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
