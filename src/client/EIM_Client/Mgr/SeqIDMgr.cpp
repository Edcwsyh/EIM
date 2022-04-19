#include "SeqIDMgr.h"

SeqIDMgr::SeqIDMgr()
{

}

uint64_t SeqIDMgr::get_seqID() const noexcept
{
    while ( m_oSeqIDMap.count(m_ullCurID) ) {
        ++m_ullCurID;
        if ( m_ullCurID >= m_ullSeqIDEnd ) {
            m_ullCurID = m_ullSeqIDStart;
        }
    }
    SeqMap oSeqMap;
    oSeqMap.bVerifyRes = true;
    m_oSeqIDMap.insert( std::make_pair(m_ullCurID, std::move(oSeqMap) ) );
    return m_ullCurID++;
}

SeqIDMgr::SeqMap SeqIDMgr::verify_seq(uint64_t ullSeqID) noexcept
{
    auto pRes = m_oSeqIDMap.find(ullSeqID);
    SeqMap oResult;
    if ( pRes == m_oSeqIDMap.end() ) {
        oResult.bVerifyRes = false;
    } else {
        oResult = pRes->second;
        m_oSeqIDMap.erase(ullSeqID);
    }
    return oResult;
}
