/*
    > File Name: EncryptMgr.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年05月08日 星期日 15时18分36秒
*/

#include "EncryptMgr.hpp"
#include <array>


namespace Edc {

// MD5编码
std::string EncryptMgr::encrypt_MD5( const std::string& str ) {
    using namespace CryptoPP;

    Weak::MD5 md5;
    std::string buffer, result;
    buffer.resize( md5.DigestSize() );
    HexEncoder oHash( new StringSink( result ) );
    md5.Update( (const byte*)str.c_str(), str.size() );
    md5.Final( (byte*)buffer.data() );
    StringSource tmp( buffer, true, new Redirector( oHash ) );
    return result;
}

// base64编码
std::string EncryptMgr::base64_encrypt( const std::string& src ) {
    using namespace CryptoPP;

    std::string result;
    StringSource tmp( ( const byte* )src.c_str(), src.size(), 
        true, new Base64Encoder( new StringSink( result ) ) 
    );
    return result;
}

// 初始化AES 加密模块
void EncryptMgr::init_AES_module( const std::string& key ) {
    // m_oAESDecryptor.SetKey( (const byte*)key.c_str(), key.length() );
    // m_oAESEncryptor.SetKey( (const byte*)key.c_str(), key.length() );
}

// base64解码
std::string EncryptMgr::base64_decrypt( const std::string& src ) {
    using namespace CryptoPP;

    std::string result;
    StringSource tmp( ( const byte* )src.c_str(), src.size(), 
        true, new Base64Decoder( new StringSink( result ) ) 
    );
    return result;
}

// AES加密
std::string AES_encrypt( const std::string& src ) {
    return "";
}

// AES解密
std::string AES_decrypt( const std::string& src ) {
    return "";
}

}
