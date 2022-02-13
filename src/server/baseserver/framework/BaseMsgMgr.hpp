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
};

}

namespace Edc {

class BaseDispenser;

class BaseMsgMgr {
//Type
public:

//Constant
public:
    //单次发送最大数据
    constexpr static uint32_t MAX_SEND_DATA_SIZE = 4096;
protected:
    
//Member Variables
protected:
    std::unordered_map<uint64_t, Socket> m_oSocketMap;
    std::unordered_set<uint64_t> m_oSeqIDSet;
    
//Static Member Variables
protected:
    
//Member Function
public:
    BaseMsgMgr() = default;
    ~BaseMsgMgr() = default;

    //将Socket添加到消息管理器
    //插入成功后返回新的Socket位置
    Socket& add_socket( Socket&& socket );
    //删除某个Socket( 会导致该Socket被断开 )
    void delete_socket( uint64_t ullSocketID ) noexcept;
    void delete_socket( Socket& socket ) noexcept;
    // 获取套接字的唯一ID，默认为IP + 端口的组合键
    virtual uint64_t get_socket_id( const Socket& socket );
    /**
     * @description notify_message 发送一条通知消息
     *
     * @param ullSocketID 套接字ID
     * @param uMessageID 消息ID
     * @param oCSNotify 通知数据
     */
    void notify_message( uint64_t ullSocketID, uint32_t uMessageID, ::google::protobuf::Message& oNotify );
    /**
     * @description 发送一条消息
     *
     * @param ullSocketID 套接字ID
     * @param uMessageID 消息ID
     * @param uSeqID 请求ID
     * @param oCSRes 发送数据
     */
    void send_message( uint64_t ullSocketID, uint32_t uMessageID, uint32_t uSeqID, ::google::protobuf::Message& oData );
    /**
     * @description send_request 发送一个请求
     *              该接口是对send_message的一层封装
     *              区别是, 发送的时候会将sqlID保存起来, 以便收到回包时进行校验
     *
     * @param ullSocketID
     * @param uMessageID
     * @param uSeqID
     * @param oData
     */
    void send_request( uint64_t ullSocketID, uint32_t uMessageID, uint32_t uSeqID, ::google::protobuf::Message& oData );
    /**
     * @description verify_seqID 验证seqID，验证后seqID队列中的seqID将会被删除
     *
     * @param uSeqID
     *
     * @return 
     */
    bool verify_seqID( uint32_t uSeqID );
//Static Member Function
public:

//friend
public:
    friend class BaseDispenser;
    
};

inline Socket& BaseMsgMgr::add_socket( Socket&& socket ) {
    std::string strIp = socket.get_ipaddress();
    int iPort = socket.get_address_data().second;
    uint64_t ullSocketID = get_socket_id( socket );
    auto oInsertRet = m_oSocketMap.insert( std::make_pair( ullSocketID, std::move( socket ) ) );
    if ( !oInsertRet.second ) {
        throw EdcTerminationException( 
                FrameError::ERROR_SOCKET_ALREADY_EXITS, 
                "The socket already exists, ip : %s, port : %d", 
                strIp.c_str(), iPort );
    }
    return oInsertRet.first->second;
}

inline void BaseMsgMgr::delete_socket( Socket& socket ) noexcept {
    uint64_t ullSocketID = get_socket_id( socket );
    m_oSocketMap.erase( ullSocketID );
}

inline void BaseMsgMgr::delete_socket( uint64_t ullSocketID ) noexcept {
    m_oSocketMap.erase( ullSocketID );
}

inline void BaseMsgMgr::notify_message( uint64_t ullSocketID, uint32_t uMessageID, 
        ::google::protobuf::Message& oNotify )
{
    send_message( ullSocketID, uMessageID, 0, oNotify );
}

inline void BaseMsgMgr::send_request( uint64_t ullSocketID, uint32_t uMessageID, uint32_t uSeqID, 
        ::google::protobuf::Message& oData )
{
    m_oSeqIDSet.insert( uSeqID );
    send_message( ullSocketID, uMessageID, uSeqID, oData );
}

}
#endif
