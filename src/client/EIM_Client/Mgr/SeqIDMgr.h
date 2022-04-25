#ifndef SEQIDMGR_H
#define SEQIDMGR_H

#include "Base/Singleton.hpp"
#include <unordered_map>
#include <cstdint>

class SeqIDMgr : public Edc::Singleton<SeqIDMgr>
{
public:
    struct SeqMap {
        bool bVerifyRes;
    };
private:
    // Contant:
    constexpr static uint64_t SEQID_START = 1000;
    constexpr static uint64_t SEQID_END = 200000;
private:
    mutable std::unordered_map<uint64_t, SeqMap> m_oSeqIDMap;
    uint64_t m_ullSeqIDStart, m_ullSeqIDEnd;
    mutable uint64_t m_ullCurID;
public:
    SeqIDMgr();

    uint64_t get_seqID() const noexcept;
    SeqMap verify_seq(uint64_t ullSeqID) noexcept;
};

#endif // SEQIDMGR_H
