/*
    > File Name: TimedTask.hpp 定时任务
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年03月12日 星期六 15时54分06秒
*/

#ifndef __TIMEDTASK_EDC__
#define __TIMEDTASK_EDC__

#include <cstdint>
#include <memory>
#include <mutex>
#include <shared_mutex>
#include <string_view>
#include <thread>
#include <functional>
#include <list>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include "log/LogMgr.hpp"

namespace Edc {

class TimedTask;

//单个任务对象
class TimeSingleTask {
//Type
public:
    
//Constant
public:
protected:
    
//Member Variables
protected:
    // 任务ID
    uint64_t m_ullTaskID;
    // 任务名称
    std::string m_oTaskName;
    // 任务执行间隔(单位:seconds 秒)
    uint32_t m_uTime;
    // 任务执行倒计时
    uint32_t m_uCountdown;
    // 函数对象
    std::function<void()> m_oTaskFunc;
    
//Static Member Variables
protected:
    
//Member Function
public:
    TimeSingleTask() = delete;
    TimeSingleTask( uint64_t ullTaskID, std::string_view oTaskName, uint32_t uTime, std::function<void()>&& oTaskFunc ) : 
        m_ullTaskID( ullTaskID ), m_oTaskName( oTaskName ), m_uTime( uTime ), 
        m_oTaskFunc( std::move( oTaskFunc ) ), m_uCountdown( uTime ) {  };
    explicit TimeSingleTask( const TimeSingleTask& ) = delete;
    explicit TimeSingleTask( TimeSingleTask&& ) = default;
    ~TimeSingleTask() = default;
    TimeSingleTask& operator=( const TimeSingleTask& ) = delete;
    TimeSingleTask& operator=( TimeSingleTask&& ) = default;

    inline void reset_countdown() noexcept { m_uCountdown = m_uTime; };
    std::string debug_info() const noexcept;

    friend class TimedTask;
//Static Member Function
public:
    
};

class TimedTask {
//Type
public:
    
//Constant
public:
protected:
    static constexpr uint32_t DEFAULT_LISTEN_INTERVAL_TIME = 60; //默认休眠间隔
    
//Member Variables
protected:
    std::thread* m_pThread;
    uint32_t m_uListenIntervalTime; //监听间隔( 秒 )
    std::unordered_map<uint64_t, std::unique_ptr<TimeSingleTask> > m_oTaskList;
    bool m_bReady; //就绪标志, 用来控制任务现在运行
    std::shared_mutex m_TaskMutex; // taskList锁
    
//Static Member Variables
protected:
    
//Member Function
public:
    TimedTask() : m_pThread( nullptr ), m_uListenIntervalTime( DEFAULT_LISTEN_INTERVAL_TIME ), 
                  m_bReady( false ) {};
    TimedTask( uint32_t uTime ) : m_pThread( nullptr ), m_uListenIntervalTime( uTime ), m_bReady( false ) {  }
    explicit TimedTask( const TimedTask& ) = delete;
    explicit TimedTask( TimedTask&& ) = delete;
    ~TimedTask();
    TimedTask& operator=( const TimedTask& ) = delete;
    TimedTask& operator=( TimedTask&& ) = delete;

    void set_listen_interval( uint32_t uTime ) noexcept { m_uListenIntervalTime = uTime; };
    uint32_t get_listen_interval() const noexcept { return m_uListenIntervalTime; };

    //注册一个定时任务
    int register_task( TimeSingleTask&& oTask );
    //注册一个定时任务
    int register_task( uint64_t ullTaskID, std::string_view oTaskName, uint32_t uTime, std::function<void()>&& oTaskFunc );
    // 开始执行任务
    void start_task();
    // 停止执行任务
    void stop_task();
private:
    // 轮询函数
    void work();

//Static Member Function
public:
    
};

inline int TimedTask::register_task( uint64_t ullTaskID, std::string_view oTaskName, uint32_t uTime, std::function<void()>&& oTaskFunc ) {
    return register_task( TimeSingleTask( ullTaskID, oTaskName, uTime, std::move( oTaskFunc ) ) );
}


}

#endif
