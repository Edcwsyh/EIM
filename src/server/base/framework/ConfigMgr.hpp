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
    ConfigMgr() = delete;
    ConfigMgr( const char* file );
    ~ConfigMgr() = default;

    void build();
    //获取对应键的值
    const std::string& get_value( const char* key ) const;
    int get_ivalue( const char* key ) const { return std::stoi( get_value( key ) ); };
    long get_lvalue( const char* key ) const { return std::stol( get_value( key ) ); };
    uint32_t get_uvalue( const char* key ) const { return std::stoul( get_value( key ) ); };
    uint64_t get_ullvalue( const char* key ) const { return std::stoull( get_value( key ) ); };
    
private:
    /**
     * @description get_quotes_value 提取引号中的文本，例如"str" 得到str
     *
     * @param str
     *
     * @return 
     */
    std::string get_quotes_value( std::string& str ) const;
    std::vector<std::string> split( std::string& str, char word ) const noexcept ;
    
//Static Member Function
public:
    
};

}
#endif
