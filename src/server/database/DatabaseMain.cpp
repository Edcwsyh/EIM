/*
    > File Name: DatabaseMain.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年03月20日 星期日 18时18分41秒
*/

#include "BaseDispenser.hpp"
#include "tools/TimedTask/TimedTask.hpp"
#include "DBDispenser.hpp"
#include "init/InitTools.hpp"
#include "DBConvert.hpp"

class DataBaseInitTools : public Edc::InitTools {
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
    DataBaseInitTools( const char* config, Edc::BaseDispenser& oDispenser ) : InitTools( config, oDispenser ) {  };
    explicit DataBaseInitTools( DataBaseInitTools& ) = default;
    explicit DataBaseInitTools( DataBaseInitTools&& ) = default;
    ~DataBaseInitTools() = default;
    DataBaseInitTools& operator=( DataBaseInitTools& ) = default;
    DataBaseInitTools& operator=( DataBaseInitTools&& ) = default;

    virtual void system_init_plus() const override;
//Static Member Function
public:
    
};

void DataBaseInitTools::system_init_plus() const  {
    DB::DBConvert::instance().init(); //数据库连接器初始化
}

int main() {
    try {
        DataBaseInitTools oInitTools( "/home/edcwsyh/.EIMConf/Database.conf", DB::DBDispener::instance() );
        oInitTools.system_init();
    } catch ( Edc::BaseException& e ) {
        e.exec();
        return EXIT_FAILURE;
    } catch ( std::exception& e ) {
        std::cout << e.what() << std::endl;
        return EXIT_FAILURE;
    }
    DB::DBDispener::instance().run();
    return EXIT_SUCCESS;

}
