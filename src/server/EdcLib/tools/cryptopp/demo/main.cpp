/*
    > File Name: main.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年05月08日 星期日 15时57分24秒
*/

#include "../EncryptMgr.hpp"
#include <cstdlib>
#include <iostream>

int main() {
    std::string src;
    std::cout << "Input source : ";
    std::cin >> src;
    std::string result = Edc::EncryptMgr::instance().md5_encrypt( src );
    //std::string source = Edc::EncryptMgr::instance().base64_decrypt( result );
    std::cout << "Result : " << result << std::endl;
    //std::cout << "Source : " << source << std::endl;
    return EXIT_SUCCESS;
}
