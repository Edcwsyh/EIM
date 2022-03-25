/*
    > File Name: ConfigMgr.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2021年12月23日 星期四 17时11分22秒
*/

#ifndef __BASECONFIGMGR_EDC__
#define __BASECONFIGMGR_EDC__

#include <cstdint>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>
#include "base/Singleton.hpp"
#include "FrameworkErrorCode.h"

namespace FrameError {

enum ConfigError {
    ERROR_OPEN_FILE = ErrorCode::ENM_BASE_CONFIG_START, //打开文件失败 902000
    ERROR_FORMAT_CONFIG_FILE,       // 配置文件格式错误, 902001
    ERROR_NOT_CONFIG_KEY,           // 未配置该配置项,902002
};

}

namespace Edc{

class ConfigMgr : public Singleton<ConfigMgr> {
//Type
public:
    
//Constant
public:
protected:
    
//Member Variables
protected:
    std::string m_configFile;
    std::unordered_map<std::string, std::string> m_configMap;
    
//Static Member Variables
protected:
    
//Member Function
public:
    ConfigMgr() = default;
    ConfigMgr( const char* file );
    ~ConfigMgr() = default;

    void build();
    //获取对应键的值
    const std::string& get_value( const char* key ) const;
    int get_ivalue( const char* key ) const { return std::stoi( get_value( key ) ); };
    long get_lvalue( const char* key ) const { return std::stol( get_value( key ) ); };
    uint32_t get_uvalue( const char* key ) const { return std::stoul( get_value( key ) ); };
    uint64_t get_ullvalue( const char* key ) const { return std::stoull( get_value( key ) ); };
    //清空保存的信息
    void clear() noexcept { m_configMap.clear(); };
    //读取某个文件的配置信息
    //bClear : 是否清空旧的信息集合？
    //该函数会调用build()函数
    void read_file( std::string_view file, bool bClear = false );
    //获取配置集合
    const std::unordered_map<std::string, std::string>& get_config_map() const noexcept { return m_configMap; }
    
//Static Member Function
public:
    
};

inline void ConfigMgr::read_file( std::string_view file, bool bClear ) {
    if ( bClear ) {
        clear();
    }
    m_configFile = file;
    build();
}

}
#endif
