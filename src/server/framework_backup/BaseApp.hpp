/*
    > File Name: BaseApp.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2021年12月24日 星期五 11时45分26秒
*/

#ifndef __BASEAPP_EDC__
#define __BASEAPP_EDC__

#include <memory>
#include <string>
#include <google/protobuf/message.h>
#include <unordered_map>
#include "BaseFactory.hpp"

namespace cs {

class CSPkg;
class CSHead;

}

namespace Edc {

class BaseApp : public BaseFactory<::google::protobuf::Message> {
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
    BaseApp() = default;
    BaseApp( BaseApp& ) = default;
    BaseApp( BaseApp&& ) = default;
    ~BaseApp() = default;
    BaseApp& operator=( BaseApp& ) = default;
    BaseApp& operator=( BaseApp&& ) = default;

    //处理消息
    virtual void handle_message( const cs::CSHead& csHead, const google::protobuf::Message& csBody ) const = 0;
    
//Static Member Function
public:
    
};

}
#endif
