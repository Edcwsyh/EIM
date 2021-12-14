/*
    > File Name: ThreadPool.hpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2021年12月03日 星期五 17时24分22秒
*/

#ifndef __THREADPOOL_EDC__
#define __THREADPOOL_EDC__

#include <condition_variable>
#include <functional>
#include <mutex>
#include <sys/types.h>
#include <thread>
#include <unordered_map>
#include <utility>
#include <vector>
#include <future>
#include <iostream>
#include "SecurityQueue.hpp"

namespace Edc{

class ThreadPool{
//Type
public :
    typedef int key_t;
    typedef std::function<int()> func_t;
private:
    enum PoolState {
        POOL_STATE_CLOSE = 0,       //关闭状态
        POOL_STATE_OPEN,            //开启状态
        POOL_STATE_WILL_CLOSE,      //预关闭状态
    };

    enum TaskState {
        TASK_STATE_FREE = 0, //空闲状态
        TASK_STATE_RUN,     //运行状态
    };
//Member Variables
protected:
    uint32_t                                m_coreNum;      //当前线程数
    PoolState                               m_state;        //线程池的状态
    std::vector<std::thread>                m_threads;      //线程池对象
    std::condition_variable                 m_conditionLock;//线程环境锁，控制线程的状态
    std::mutex                              m_threadMutex;  //线程锁
    std::mutex                              m_taskMutex;    //任务锁
    SecurityQueue<std::pair<key_t, func_t>> m_taskQueue;    //任务队列
    std::unordered_map<key_t, std::pair<TaskState, std::queue<func_t> > >
                                            m_taskCache; //任务缓存队列
    
//Static Member Variables
protected:
    
//Member Function
public:
    ThreadPool() = delete;
    ThreadPool( uint32_t coreNum );
    ThreadPool( const ThreadPool& ) = delete;
    ThreadPool( ThreadPool&& ) = delete;
    virtual ~ThreadPool();

    ThreadPool& operator=(const ThreadPool&) = delete;
    ThreadPool& operator=(ThreadPool&&) = delete;

    /**
     * @description submit 提交任务函数
     *
     * @param func 函数
     * @param ...args 参数列表
     */
    template<typename F, typename ... Args>
    void submit( key_t key, F&& func, Args&& ...args );
private:
    void work();
//Static Member Function
public:
    
};

template<typename F, typename ... Args>
void ThreadPool::submit( key_t key, F&& func, Args&& ...args ) {
    switch ( m_state ) {
        case POOL_STATE_WILL_CLOSE:
        case POOL_STATE_CLOSE : return;
        case POOL_STATE_OPEN : break;
    }
    func_t callFunc = std::bind( std::forward<F>(func), std::forward<Args>(args)... );
    //放入任务队列
    {
        std::lock_guard<std::mutex> taskLock( m_taskMutex );
        if ( auto finder = m_taskCache.find( key ); m_taskCache.end() == finder ) {
            m_taskCache.insert( std::make_pair( 
                        key, 
                        std::make_pair( TASK_STATE_RUN, std::queue<func_t>() ) ) 
            );
            m_taskQueue.push( std::make_pair( key, std::move( callFunc ) ) );
        } else {
            auto &[ state, cacheQueue ] = finder->second;
            switch ( state ) {
                case TASK_STATE_RUN : 
                    cacheQueue.push( std::move( callFunc ) );
                    break;
                case TASK_STATE_FREE :
                    m_taskQueue.push( std::make_pair( key, std::move(callFunc) ) );
                    break;
            }
        }
    }
    //通知某个线程开始工作
    m_conditionLock.notify_one();
}

}
#endif
