/*
    > File Name: TimedTask.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年03月18日 星期五 15时13分52秒
*/

#include "TimedTask.hpp"
#include "log/LogMgr.hpp"
#include <cstdio>
#include <mutex>
#include <shared_mutex>
#include <thread>

namespace Edc {

std::string TimeSingleTask::debug_info() const noexcept {
    char oBuffer[BUFSIZ];
    snprintf( oBuffer, BUFSIZ, "Task ID : %lu, name : '%s', time : %u, countdown : %u", 
        m_ullTaskID, m_oTaskName.c_str(), m_uTime, m_uCountdown );
    return oBuffer;
}

TimedTask::~TimedTask() {
    stop_task();
}

void TimedTask::start_task() {
    if ( m_pThread ) {
        LOG_ERR( "The task is already running" );
        //TODO 异常处理
        return;
    }
    m_bReady = true;
    m_pThread = new std::thread( &TimedTask::work, this );
}

void TimedTask::stop_task() {
    if ( !m_pThread ) {
        LOG_ERR( "Task not running" );
        //TODO 异常处理
        return;
    }
    m_bReady = false;
    if ( !m_pThread->joinable() )  {
        LOG_ERR( "The thead exception! thread id  : %u", m_pThread->get_id() );
        return;
    }
    m_pThread->join();
    delete m_pThread;
    m_pThread = nullptr;
}

void TimedTask::work() {
    while ( m_bReady ) {
        // 锁的作用域
        {
            std::shared_lock<std::shared_mutex> oLock( m_TaskMutex );
            for ( auto& [ullTaskID, pTask] : m_oTaskList ) {
                if ( pTask->m_uCountdown < m_uListenIntervalTime ) {
                    //倒计时小于系统执行间隔便执行任务并重置倒计时
                    LOG_INFO( "Performing scheduled Tasks : %s", pTask->debug_info().c_str() );
                    pTask->m_oTaskFunc();
                    pTask->reset_countdown();
                } else {
                    //倒计时大于系统执行间隔扣除倒计时时间
                    LOG_INFO( "Waiting for a scheduled task to be executed : %s", pTask->debug_info().c_str() );
                    pTask->m_uCountdown -= m_uListenIntervalTime;
                }
            }
        }
        //线程休眠
        std::this_thread::sleep_for( std::chrono::seconds( m_uListenIntervalTime ) );
    }
}

int TimedTask::register_task( TimeSingleTask&& oTask ) {
    if ( oTask.m_uTime < m_uListenIntervalTime ) {
        LOG_ERR( "The task execution interval is too short, task time : %u, system time : %u", oTask.m_uTime, m_uListenIntervalTime );
        return -1;
    }
    //插入哈希表的结果
    std::pair<std::unordered_map<uint64_t, std::unique_ptr<TimeSingleTask>>::iterator, bool> oInsertRes;
    {
        std::unique_lock<std::shared_mutex> oLock( m_TaskMutex );
        oInsertRes = m_oTaskList.insert( 
            std::make_pair( oTask.m_ullTaskID, std::make_unique<TimeSingleTask>( std::move( oTask ) ) ) 
        );
    }
    if ( !oInsertRes.second ) {
        LOG_ERR( "The task ID has been duplicated, id : %lu", oInsertRes.first->second->m_ullTaskID );
        return -1;
    }
    LOG_INFO( "Register timed task success : { %s }", oInsertRes.first->second->debug_info().c_str() );
    return 0;
}

}
