/*
    > File Name: InitTools.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: Fri Mar 25 17:30:29 2022
*/

#ifndef __INITTOOLS_EDC__
#define __INITTOOLS_EDC__

#include <string>

namespace Edc {

class InitTools {
//Type
public:
    
//Constant
public:
protected:
    
//Member Variables
protected:
    std::string m_oProcessName;
    std::string m_oConfigFilePath;
    
//Static Member Variables
protected:
    
//Member Function
public:
    InitTools() = default;
    explicit InitTools( InitTools& ) = default;
    explicit InitTools( InitTools&& ) = default;
    ~InitTools() = default;
    InitTools& operator=( InitTools& ) = default;
    InitTools& operator=( InitTools&& ) = default;

    //系统初始化
    void system_init() const noexcept;

    //系统初始化扩展
    virtual void system_init_plus() const noexcept {  };

    // 配置器初始化
    void config_init() const;

    //日志模块初始化
    virtual void log_module_init() const;


//Static Member Function
public:
    
};

}
#endif
