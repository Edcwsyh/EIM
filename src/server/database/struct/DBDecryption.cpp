/*
    > File Name: DBDecryption.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年05月10日 星期二 15时18分40秒
*/

#include "DBUser.h"
#include "log/LogMgr.hpp"
#include "tools/cryptopp/EncryptMgr.hpp"
#include <exception>

namespace DB {

void decrypt_user_v1( DBUser& oUser ) {
    //解码账号名
    oUser.account = std::move( Edc::EncryptMgr::instance().base64_decrypt( oUser.account ) );
    //解码昵称
    oUser.name = std::move( Edc::EncryptMgr::instance().base64_decrypt( oUser.name ) );
    //解码密码
    oUser.password = std::move( Edc::EncryptMgr::instance().base64_decrypt( oUser.password ) );
}

void DBUser::decrypt_data() {
    LOG_INFO( "[encrypt] Before the decryption : %s", debug_info().c_str() );
    try {
        switch ( version ) {
            case 0 : break;
            case 1 : decrypt_user_v1( *this );break;
            default : 
                LOG_ERR( "%s | The user version is not supported, user version : %lu", debug_info().c_str(), version );
                break;
        }
        LOG_INFO( "[encrypt] Decrypted : %s", debug_info().c_str() );
    } catch ( std::exception& e ) {
        LOG_ERR( "%s | Decrypt fail : %s", debug_info().c_str(), e.what() );
    }
    // 将用户版本置为当前版本
    version = CURRENT_VERSION;
}


}
