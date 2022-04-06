/*
    > File Name: DBConfMgr.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2021年11月27日 星期六 14时41分27秒
*/

#ifndef __DBCONFMGR_EDC__
#define __DBCONFMGR_EDC__

#include <array>
#include <string>
#include <string_view>

namespace DB{

class DBConfMgr{
//Constant
public :
    constexpr static int DEFAULT_PORT = 3306;
    constexpr static std::string_view DEFAULT_HOST = "127.0.0.1";
private :
    enum InfoIndex{
        POS_DATABASE = 0, 
        POS_HOST, 
        POS_USERNAME, 
        POS_PASSWORD, 
        __INFO_INDEX_NUM_MEMBER
    };
//Member Variables
private:
    
//Static Member Variables
private:
    std::array<std::string, __INFO_INDEX_NUM_MEMBER> m_info;
    uint32_t    m_port;
//Member Function
public:
    DBConfMgr();
    ~DBConfMgr() = default;
    DBConfMgr& operator=( const DBConfMgr& ) = delete;
    DBConfMgr& operator=( DBConfMgr&& ) = delete;
    DBConfMgr( DBConfMgr& ) = delete;

    void read( std::string_view config );

    const char* get_database() const noexcept { return m_info[POS_DATABASE].c_str(); }
    const char* get_host() const noexcept { return m_info[POS_HOST].c_str(); }
    const char* get_username() const noexcept { return m_info[POS_USERNAME].c_str(); }
    const char* get_password() const noexcept { return m_info[POS_PASSWORD].c_str(); }
    uint32_t get_port() const noexcept { return m_port; }
    std::string debug_info() const noexcept;

//Static Member Function
public:
    
};

}
#endif
