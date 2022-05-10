/*
    > File Name: EncryptMgr.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年05月08日 星期日 14时32分14秒
*/

#ifndef __ENCRYPTMGR_EDC__
#define __ENCRYPTMGR_EDC__

#include <base/Singleton.hpp>
#include <string>

#define CRYPTOPP_ENABLE_NAMESPACE_WEAK 1

#include <cryptopp/cryptlib.h>
#include <cryptopp/md5.h>
#include <cryptopp/hex.h>
#include <cryptopp/base64.h>
#include <cryptopp/aes.h>

namespace Edc {

class EncryptMgr : public Singleton<EncryptMgr> {
//Type
public:
    
//Constant
public:
protected:
    
//Member Variables
protected:
    // AES相关
    // CryptoPP::AESEncryption m_oAESEncryptor;
    // CryptoPP::AESDecryption m_oAESDecryptor;
    
//Static Member Variables
protected:
    
//Member Function
public:
    EncryptMgr() = default;
    explicit EncryptMgr( const EncryptMgr& ) = delete;
    explicit EncryptMgr( EncryptMgr&& ) = delete;
    ~EncryptMgr() = default;
    EncryptMgr& operator=( const EncryptMgr& ) = default;
    EncryptMgr& operator=( EncryptMgr&& ) = delete;

    // md5加密
    std::string encrypt_MD5( const std::string& str );
    // base64编码
    std::string base64_encrypt( const std::string& src );
    // base64解码
    std::string base64_decrypt( const std::string& src );
    // 初始化AES 加密模块
    void init_AES_module( const std::string& key );
    // AES加密
    std::string AES_encrypt( const std::string& src );
    // AES解密
    std::string AES_decrypt( const std::string& src );

//Static Member Function
public:
    
};

}

#endif
