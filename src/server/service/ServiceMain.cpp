/*
    > File Name: ServiceMain.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年04月20日 星期日 15时18分41秒
*/

#include "BaseDispenser.hpp"
#include "tools/TimedTask/TimedTask.hpp"
#include "ServiceDispenser.hpp"
#include "init/InitTools.hpp"
#include "MessageMgr.hpp"

class ServiceInitTools : public Edc::InitTools {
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
    ServiceInitTools( const char* config ) : InitTools( config ) {  };
    explicit ServiceInitTools( ServiceInitTools& ) = default;
    explicit ServiceInitTools( ServiceInitTools&& ) = default;
    ~ServiceInitTools() = default;
    ServiceInitTools& operator=( ServiceInitTools& ) = default;
    ServiceInitTools& operator=( ServiceInitTools&& ) = default;

    virtual void system_init_plus() const override;
//Static Member Function
public:
    
};

void ServiceInitTools::system_init_plus() const  {
    Service::MessageMgr::instance().init();
}

int main() {
    try {
        ServiceInitTools oInitTools( "/home/Edcwsyh/.EIMConf/Service.conf" );
        oInitTools.system_init( Service::ServiceDispenser::instance() );
    } catch ( Edc::BaseException& e ) {
        e.exec();
        return EXIT_FAILURE;
    } catch ( std::exception& e ) {
        std::cout << e.what() << std::endl;
        return EXIT_FAILURE;
    }
    Service::ServiceDispenser::instance().run();
    return EXIT_SUCCESS;

}
