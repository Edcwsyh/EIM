/*
    > File Name: LoginActuator.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年01月25日 星期二 18时02分15秒
*/

#include "LoginActuator.hpp"
#include "exception/EdcBaseException.hpp"
#include "exception/LogException.hpp"
#include "framework/GlobalDispener.hpp"
#include <cstdint>
#include <exception>

namespace EIM {

LoginActuator::LoginActuator() : Edc::BaseActuator( GlobalDispener::instance(), "LoginActuator" ) { }

void LoginActuator::init() {
    //TODO Manager Init
}

void LoginActuator::handle_message(uint32_t uMessageID, BaseProtocol& oCSReq, BaseProtocol& oCSRes ) {
    auto target = m_oFuncMap.find(uMessageID);
    if ( m_oFuncMap.end() == target ) {
        throw EdcLogException( 
            "The corresponding execution function is not registered, messgae id : %u", uMessageID 
        );
    }
    try {
        target->second( oCSReq, oCSRes ); //调用注册的执行函数
    } catch ( Edc::BaseException& e ) {
        //此处的终止异常将被当作日志异常处理
        LOG_ERR( "EdcLib exception : %s", e.what() );
    } catch ( std::exception& e ) {
        LOG_ERR( "System exception : %s", e.what() );
    }
}

}
