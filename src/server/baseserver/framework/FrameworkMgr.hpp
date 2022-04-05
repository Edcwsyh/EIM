/*
    > File Name: FrameworkMgr.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年04月05日 星期二 16时05分53秒
*/

#ifndef __FRAMEWORKMGR_EDC__
#define __FRAMEWORKMGR_EDC__

#include "base/Singleton.hpp"
#include "exception/EdcBaseException.hpp"

namespace Edc {

class BaseDispenser;
class BaseMsgMgr;

class FrameworkMgr : public Singleton<FrameworkMgr> {
//Type
public:
    
//Constant
public:
protected:
    
//Member Variables
protected:
    BaseDispenser* m_pDispenser;
    BaseMsgMgr*    m_pMsgMgr;
    
//Static Member Variables
protected:
    
//Member Function
public:
    FrameworkMgr() = default;
    ~FrameworkMgr() = default;

    void init( BaseDispenser& oDispener, BaseMsgMgr& BaseMsgMgr );

    BaseDispenser& get_dispener() const;
    BaseMsgMgr& get_msg_mgr() const;
//Static Member Function
public:
    
};

}

#endif
