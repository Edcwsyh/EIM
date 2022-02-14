/*
    > File Name: GlobalMsgMgr.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年02月10日 星期四 16时14分23秒
*/

#ifndef __GLOBALMSGMGR_EDC__
#define __GLOBALMSGMGR_EDC__

#include "BaseMsgMgr.hpp"
#include "base/Singleton.hpp"

namespace EIM {

class GlobalMsgMgr : public Edc::BaseMsgMgr, public Edc::Singleton<GlobalMsgMgr> {
//Type
public:
    
//Constant
public:
protected:
    
//Member Variables
protected:
    
//Static Member Variables
protected:
    
//Member Function
public:
    GlobalMsgMgr() = default;
    ~GlobalMsgMgr() = default;
    GlobalMsgMgr& operator=( GlobalMsgMgr& ) = default;

//Static Member Function
public:
    
};

}
#endif
