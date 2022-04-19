/*
    > File Name: BaseMsgMgr.hpp 基础消息管理器
    > Author: Edcwsyh
    > Mail: const.nullPointer@gmail.com
    > Created Time: 2022年01月28日 星期五 11时28分50秒
*/

#ifndef __BASEMSGMGR_EDC__
#define __BASEMSGMGR_EDC__

#include "base_message.pb.h"
#include "base/Singleton.hpp"
#include "exception/EdcBaseException.hpp"
#include "network/Socket.hpp"
#include "FrameworkErrorCode.h"
#include <cstdint>
#include <google/protobuf/message.h>
#include <unordered_map>
#include <unordered_set>
#include <utility>

namespace FrameError {

enum MsgMgrError {
    //套接字已存在 903000
    ERROR_SOCKET_ALREADY_EXITS = ErrorCode::ENM_BASE_MEGMGR_START,
    ERROR_SOCKET_NOT_EXITS,  // 套接字不存在 903001
    ERROR_PROTO,             // protobuf 异常 903002
    ERROR_SEQID_ALREADY_EXITS, // SeqID已存在 903003
};

}

namespace Edc {

class BaseDispenser;

class BaseMsgMgr {
//Type
public:
    struct SeqMap {
        bool m_bEffective;
        uint64_t m_ullClientSeqID;
        uint64_t m_ullSocketID;

        SeqMap() : m_bEffective(false) {  }
        SeqMap( uint64_t ullClientSeqID, uint64_t ullSocketID ) : 
            m_bEffective(true), m_ullClientSeqID( ullClientSeqID ), m_ullSocketID( ullSocketID ) {  }
    };

//Constant
public:
    //单次发送最大数据
    constexpr static uint32_t MAX_SEND_DATA_SIZE = 4096;
    // 默认的SeqID初始值与最大值
    constexpr static uint64_t SEQID_BEGIN = 1;
    constexpr static uint64_t SEQID_END   = 1000000;
protected:
    
//Member Variables
protected:
    std::unordered_map<uint64_t, Socket> m_oSocketMap;
    std::unordered_map<uint64_t, SeqMap> m_oSeqIDMap;
    uint64_t m_ullSeqID;
    // SeqID初始值
    uint64_t m_ullSeqIDBegin;
    // SeqID最大值
    uint64_t m_ullSeqIDEnd;
    
//Static Member Variables
protected:
    
//Member Function
public:
    BaseMsgMgr() : m_ullSeqID( SEQID_BEGIN ), m_ullSeqIDBegin( SEQID_BEGIN ), m_ullSeqIDEnd( SEQID_END )  {  }
    ~BaseMsgMgr() = default;

    //将Socket添加到消息管理器
    //插入成功后返回新的Socket位置
    Socket* add_socket( Socket&& socket ) noexcept;
    //断开某个套接字
    void disconnect_socket( uint64_t ullSocketID ) noexcept;
    void disconnect_socket( Socket& socket ) noexcept;

    // 通过SocketID获取Socket对象
    Socket* get_socket_by_id( uint64_t ullSocket ) noexcept;
    // 获取ullSocketID的debug信息
    // 获取套接字的唯一ID，默认为IP + 端口的组合键
    virtual uint64_t get_socket_id( const Socket& socket );
    /**
     * @description send_noftify发送一条通知消息
     *
     * @param ullSocketID 套接字ID
     * @param uMessageID 消息ID
     * @param oCSNotify 通知数据
     */
    void send_notify( uint64_t ullSocketID, uint32_t uMessageID, const ::google::protobuf::Message& oNotify ) noexcept;
    /**
     * @description 发送一条消息
     *
     * @param ullSocketID 套接字ID
     * @param uMessageID 消息ID
     * @param uSeqID 请求ID
     * @param oCSRes 发送数据
     */
    void send_message( uint64_t ullSocketID, uint32_t uMessageID, uint64_t ullSeqID, const ::google::protobuf::Message& oData ) noexcept;
    /**
     * @description send_request 发送一个请求
     *              该接口是对send_message的一层封装
     *              区别是, 发送的时候会将sqlID保存起来, 以便收到回包时进行校验
     *
     * @param ullCurSocketID 当前SocketID
     * @param ullTargetSocketID 目标的SocketID
     * @param uMessageID
     * @param uSeqID
     * @param oData
     */
    void send_request( uint64_t ullCurSocketID, uint64_t ullTargetSocketID, uint32_t uMessageID, uint64_t ullSeqID, const ::google::protobuf::Message& oData ) noexcept;
    /**
     * @description verify_seqID 验证seqID，验证后seqID队列中的seqID将会被删除
     *
     * @param uSeqID
     *
     * @return 返回与客户端通信的SeqID, 若返回0，表示验证失败
     */
    SeqMap verify_seqID( uint64_t ullSeqID ) noexcept;
    /**
     * @description get_seqID 获取一个服务器间唯一的SeqID( 对于本进程而言 )
     *
     * @return 
     */
    uint64_t get_seqID() noexcept;
//Static Member Function
public:

//friend
public:
    friend class BaseDispenser;
    
};

inline Socket* BaseMsgMgr::add_socket( Socket&& socket ) noexcept {
    uint64_t ullSocketID = get_socket_id( socket );
    auto oInsertRet = m_oSocketMap.insert( std::make_pair( ullSocketID, std::move( socket ) ) );
    if ( !oInsertRet.second ) {
        return nullptr;
    }
    return &oInsertRet.first->second;
}

inline void BaseMsgMgr::disconnect_socket( Socket& socket ) noexcept {
    uint64_t ullSocketID = get_socket_id( socket );
    m_oSocketMap.erase( ullSocketID );
}

inline void BaseMsgMgr::disconnect_socket( uint64_t ullSocketID ) noexcept {
    m_oSocketMap.erase( ullSocketID );
}

inline void BaseMsgMgr::send_notify( uint64_t ullSocketID, uint32_t uMessageID, 
        const ::google::protobuf::Message& oNotify ) noexcept
{
    send_message( ullSocketID, uMessageID, 0, oNotify );
}

inline BaseMsgMgr::SeqMap BaseMsgMgr::verify_seqID( uint64_t ullSeqID ) noexcept {
    auto oTarget = m_oSeqIDMap.find( ullSeqID );
    SeqMap oSeqMap;
    if ( m_oSeqIDMap.end() != oTarget ) {
        oSeqMap = oTarget->second;
        m_oSeqIDMap.erase( ullSeqID );
    }
    return oSeqMap;
}

inline Socket* BaseMsgMgr::get_socket_by_id( uint64_t ullSocketID ) noexcept {
    auto oTarget = m_oSocketMap.find( ullSocketID ); 
    if ( m_oSocketMap.end() == oTarget ) {
        return nullptr;
    }
    return &oTarget->second;
}

std::string socketid_debug_info( uint64_t ullSocketID );

}
#endif
