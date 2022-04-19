/*
    > File Name: SystemMgr.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年04月19日 星期二 13时01分54秒
*/

#ifndef __SYSTEMMGR_EDC__
#define __SYSTEMMGR_EDC__

#include "base/Singleton.hpp"
#include "struct/DBSystemInfo.h"

namespace DB {

class SystemMgr : public Edc::Singleton<SystemMgr> {
//Type
public:
    
//Constant
public:
protected:
    
//Member Variables
protected:
    mutable SystemInfo m_oSysInfo;
    
//Static Member Variables
protected:
    
//Member Function
public:
    SystemMgr() = default;
    ~SystemMgr() = default;
    SystemMgr& operator=( const SystemMgr& ) = default;
    
    // 初始化
    void init( uint64_t ullUserID, uint64_t ullGroupID ) { m_oSysInfo.cur_user_id = ullUserID, m_oSysInfo.cur_group_id = ullGroupID; }

    // 获取一个唯一的用户ID
    uint64_t get_unique_user_id() const noexcept { return m_oSysInfo.cur_user_id++; }
    // 获取一个唯一的群ID
    uint64_t get_unique_group_id() const noexcept { return m_oSysInfo.cur_group_id++; }
    // 获取SystemInfo对象
    const SystemInfo& get_system_object() const noexcept { return m_oSysInfo; };
//Static Member Function
public:
    
};
}

#endif
