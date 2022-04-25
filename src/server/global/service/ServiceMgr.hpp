/*
    > File Name: ServiceMgr.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年04月09日 星期六 14时31分32秒
*/

#ifndef __SERVICEMGR_EDC__
#define __SERVICEMGR_EDC__

#include "base/Singleton.hpp"
#include "cs_friend.pb.h"

namespace ss {
    typedef cs::CSQueryUserNameReq SSQueryUserNameReq;
    typedef cs::CSQueryUserNameRes SSQueryUserNameRes;
}

namespace EIM {

class ServiceMgr : public Edc::Singleton<ServiceMgr> {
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
    ServiceMgr() = default;
    ~ServiceMgr() = default;

    void init();

    void handle_query_user_name( uint64_t ullSocketID, uint64_t uSeqID, const ss::SSQueryUserNameReq& oReq );
    int proc_query_user_name( const ss::SSQueryUserNameReq& oReq, ss::SSQueryUserNameRes& oRes );
//Static Member Function
public:
    
};

}

#endif
