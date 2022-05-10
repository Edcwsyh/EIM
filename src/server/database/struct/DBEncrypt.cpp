/*
    > File Name: DBEncrypt.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年05月10日 星期二 15时04分10秒
*/

#include "DBUser.h"
#include "log/LogMgr.hpp"
#include "tools/cryptopp/EncryptMgr.hpp"
#include <exception>

namespace DB {

void encrypt_user_v1( DBUser& oUser ) {
    // 编码账号名
    oUser.account = std::move( Edc::EncryptMgr::instance().base64_encrypt( oUser.account ) );
    // 编码昵称
    oUser.name = std::move( Edc::EncryptMgr::instance().base64_encrypt( oUser.name ) );
    // 编码密码
    oUser.password = std::move( Edc::EncryptMgr::instance().base64_encrypt( oUser.password ) );
}

void DBUser::encrypt_data() {
    //根据用户版本选择加密解密函数
    LOG_INFO( "[encrypt] Before the encryption : %s", debug_info().c_str() );
    try {
        switch ( version ) {
            case 0 : break;
            case 1 : encrypt_user_v1( *this ); break;
                default : 
                    LOG_ERR( "%s | The user version is not supported, user version : %lu", debug_info().c_str(), version );
                    break;
        }
        LOG_INFO( "[encrypt] Encrypted : %s", debug_info().c_str() );
    } catch ( std::exception& e ) {
        LOG_ERR( "%s | Encrypt fail : %s", debug_info().c_str(), e.what() );
    }
    return;
}

}
