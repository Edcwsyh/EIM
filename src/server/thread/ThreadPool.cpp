/*
    > File Name: ThreadPool.cpp
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2021年12月07日 星期二 11时18分16秒
*/

#include "ThreadPool.hpp"
#include "SecurityQueue.hpp"
#include <algorithm>
#include <cstdint>
#include <functional>
#include <memory>
#include <mutex>
#include <queue>
#include <thread>
#include <utility>
#include <iostream>

namespace Edc {

ThreadPool::ThreadPool(): m_coreNum(0), m_state(POOL_STATE_CLOSE) {  }

ThreadPool::ThreadPool( uint32_t coreNum ) { 
    start( coreNum );
}

ThreadPool::~ThreadPool() {
    m_state = POOL_STATE_WILL_CLOSE;
    m_conditionLock.notify_all();
    for ( auto& threadObj : m_threads )  {
        threadObj.join();
    }
    m_state = POOL_STATE_CLOSE;
}

void ThreadPool::start( uint32_t coreNum ) {
    while ( coreNum-- ) {
        m_threads.emplace_back( &ThreadPool::work, this );
    }
    m_coreNum = coreNum;
    m_state = POOL_STATE_OPEN;
}

void ThreadPool::work() {
    bool isEmpty = false;
    while ( m_state != POOL_STATE_CLOSE ) {
        if ( m_taskQueue.empty() )
        {
            //若处于预关闭状态直接退出线程
            if ( m_state == POOL_STATE_WILL_CLOSE )
            {
                return;
            }
            //休眠等待通知
            std::unique_lock<std::mutex> workLock( m_threadMutex );
            m_conditionLock.wait( workLock );
        }
        func_t func;
        key_t key = 0;
        std::unique_ptr<std::pair<key_t, func_t> > pTaskQueueNode = nullptr;
        //结束休眠开始执行任务
        {
            std::lock_guard<std::mutex> taskLock( m_taskMutex );
            //任务队列为空时跳过
            if ( m_taskQueue.empty() ) {
                continue;
            }
            pTaskQueueNode = m_taskQueue.pop_front();
        }
        //若获得的指针为空则跳过本次循环
        if ( nullptr == pTaskQueueNode ) {
            continue;
        }
        key = pTaskQueueNode->first;
        func = std::move( pTaskQueueNode->second );
        //执行对应任务
        func();
        //任务执行完成后从尝试从缓存队列取出新的任务
        {
            std::lock_guard<std::mutex> taskLock( m_taskMutex );
            // TODO 尝试从缓存队列取出新的任务，若没有任务，则将状态置为空闲
            if ( auto finder = m_taskCache.find( key ); m_taskCache.end() == finder ) {
                //不存在对应缓存队列
                //TODO 抛异常->缓存队列应该在一开始就被创建
            } else {
                auto& [state, taskCache] = finder->second;
                if ( taskCache.empty() ) {
                    state = TASK_STATE_FREE;
                } else {
                    func_t& newTask = taskCache.front();
                    m_taskQueue.push( std::make_pair( key, std::move( newTask ) ) );
                    taskCache.pop();
                    m_conditionLock.notify_one();
                }
            }
        }
    }
}

}
