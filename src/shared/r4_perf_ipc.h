// r4_perf_ipc.h - perf overlay mailbox inside R4Header (claude3 perf_overlay, 10/12/2026). CHƯA THỬ trong game.
// Included by BOTH sides (same rules as r4_ipc.h: fixed-width types only, same size in x86 and x64):
//   32-bit bsp_ultra.dll (features\r4shadow.cpp FrameEnd): writes the game's numbers once per frame (only the DLL writes).
//   64-bit bsp_r4host.exe (bsp_r4host_perf.inl): reads them for the overlay; never writes.
// Place: R4Header.reserved[16..31] = byte offset 168..231. reserved[0..6] is the ocean mailbox (offset 104..131),
// reserved[37] (offset 252) the r7s caps word. An older host ignores the words, an older DLL leaves them 0 (magic 0 ->
// the host shows no game line).
// Seqlock (same as OceanExtMailbox): seq += 1 (odd), write the fields, seq += 1 (even). The reader takes s1 = seq,
// gives up when odd, copies, s2 = seq, uses the copy only when s1 == s2.
#pragma once
#include <cstdint>
#include <cstddef>

namespace r4perf {

constexpr uint32_t kOffset = 168;            // = offsetof(R4Header, reserved) + 16 * 4
constexpr uint32_t kMagic = 0x31465250;      // 'PRF1'

struct PerfMailbox {             // 64 bytes
    uint32_t magic;              // kMagic once the DLL has written it
    uint32_t seq;                // seqlock counter (odd = being written)
    uint32_t frame;              // r4 frame number of the DLL (g_frame after FrameEnd)
    uint32_t gameTid;            // thread id of the game's device thread (the "game thread" of the overlay)
    float frameMs;               // last frame: time between two FrameEnd of the game (after the pacing wait)
    float waitMs;                // last frame: R5 pacing wait for the host (max_lead) inside FrameEnd
    float spaceMs;               // last frame: time blocked on a full ring (WaitSpace), 0 when not measured
    uint32_t ringKB;             // ring bytes in use after Publish (KB)
    uint32_t vaUsedMB;           // 32-bit address space in use (GlobalMemoryStatusEx, refreshed every 60 frames)
    uint32_t vaTotalMB;          // address space size (2048, 3072 or 4096 with LAA)
    uint32_t draws;              // D3D9 draw calls recorded in the last frame
    uint32_t dropped;            // R4Header.framesDropped at that time
    uint32_t reserved[4];
};
static_assert(sizeof(PerfMailbox) == 64, "PerfMailbox");
static_assert(kOffset % 4 == 0 && kOffset >= 132 && kOffset + sizeof(PerfMailbox) <= 252, "PerfMailbox must stay inside R4Header.reserved, clear of the ocean mailbox and r7s caps");

inline volatile PerfMailbox* MailboxOf(volatile void* header) {
    return reinterpret_cast<volatile PerfMailbox*>(reinterpret_cast<volatile uint8_t*>(header) + kOffset);
}
inline const volatile PerfMailbox* MailboxOf(const volatile void* header) {
    return reinterpret_cast<const volatile PerfMailbox*>(reinterpret_cast<const volatile uint8_t*>(header) + kOffset);
}

// Writer (DLL). Plain stores through volatile; x86/x64 keep store order, the compiler barrier is the volatile itself.
inline void Write(volatile PerfMailbox* m, const PerfMailbox& v) {
    const uint32_t s = m->seq;
    m->seq = s | 1u;                                   // odd: being written (s is even unless a writer died mid-way)
    m->frame = v.frame; m->gameTid = v.gameTid; m->frameMs = v.frameMs; m->waitMs = v.waitMs; m->spaceMs = v.spaceMs;
    m->ringKB = v.ringKB; m->vaUsedMB = v.vaUsedMB; m->vaTotalMB = v.vaTotalMB; m->draws = v.draws; m->dropped = v.dropped;
    m->magic = kMagic;
    m->seq = (s | 1u) + 1u;                            // even: done
}

// Reader (host). false = no data yet, or the writer was busy (try again next frame).
inline bool Read(const volatile PerfMailbox* m, PerfMailbox& out) {
    const uint32_t s1 = m->seq;
    if ((s1 & 1u) || m->magic != kMagic) return false;
    out.magic = m->magic; out.seq = s1; out.frame = m->frame; out.gameTid = m->gameTid; out.frameMs = m->frameMs; out.waitMs = m->waitMs;
    out.spaceMs = m->spaceMs; out.ringKB = m->ringKB; out.vaUsedMB = m->vaUsedMB; out.vaTotalMB = m->vaTotalMB; out.draws = m->draws;
    out.dropped = m->dropped; for (int i = 0; i < 4; i++) out.reserved[i] = 0;
    return m->seq == s1;
}

}  // namespace r4perf
