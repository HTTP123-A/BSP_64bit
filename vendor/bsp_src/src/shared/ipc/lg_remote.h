// lg_remote.h - LOGIC64 REMOTE64 (logic-64, 09/12/2026): run an Env-template port (guns-cpp B5 today) in the 64-bit
// worker against the live 32-bit game, the "(c) host 64-bit" path of migrate\guns\include\guns_env.h.
// The worker runs the bit-exact template with RemoteEnv (inside a fiber). Its memory view is a cache of 64-byte blocks
// of the game's 32-bit address space:
//   read of a block it does not have  -> NEED READ  (adapter answers with the block, valid mask per dword)
//   e.call(...)                       -> NEED CALL  (pending writes first, in order; the adapter applies them, makes the
//                                        call in the game thread, answers eax / st0 and the fresh contents of every
//                                        block the worker had: the callee may have written them)
//   end of the function               -> DONE       (pending writes + return value + the blocks it used: the adapter
//                                        prefetches those with the next START of the same (fn, self))
// e.local() memory is a real 32-bit scratch area of the calling game thread (localBase/localSize in START), so out-params
// passed to exe calls work. A dword the adapter could not read (would crash the exe as well) reads as 0 and sets
// RXF_FAULT in DONE. Rules of lg_ipc.h: fixed-width types, no pointers (32-bit addresses are values).
// Ops 0x2A0..0x2BF (reserved in lg_ipc.h for REMOTE64):
//   OP_RX_START  0x2A0 adapter -> worker  RxStartHdr + nblk x RxBlock
//   OP_RX_RESUME 0x2A1 adapter -> worker  RxResumeHdr + nblk x RxBlock
//   OP_RX_NEED   0x2A2 worker -> adapter  RxNeedHdr + nwr x RxWrite + nblk x u32 (blocks to refresh after a CALL)
//   OP_RX_DONE   0x2A3 worker -> adapter  RxDoneHdr + nwr x RxWrite + nblk x u32 (blocks used)
// One session at a time per channel (the adapter holds a lock); every message is its own lg tick (sync round trip).
#pragma once
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <vector>

namespace lg {

enum : uint16_t { OP_RX_START = 0x2A0, OP_RX_RESUME = 0x2A1, OP_RX_NEED = 0x2A2, OP_RX_DONE = 0x2A3 };
enum : uint32_t { RXN_READ = 1, RXN_CALL = 2 };
enum : uint32_t { RXF_FAULT = 1, RXF_LOCAL_OVF = 2, RXF_BAD_FN = 4 };
constexpr uint32_t kRxBlock = 64;
constexpr uint32_t kRxMaxArgs = 12;

#pragma pack(push, 4)
struct RxBlock {           // 72 B
    uint32_t addr;         // 64-byte aligned
    uint32_t valid;        // bit i: dword i was readable
    uint8_t b[kRxBlock];
};
static_assert(offsetof(RxBlock, addr) == 0, "RxBlock.addr");
static_assert(offsetof(RxBlock, valid) == 4, "RxBlock.valid");
static_assert(offsetof(RxBlock, b) == 8, "RxBlock.b");
struct RxWrite {           // 12 B
    uint32_t addr, size, val;   // size 1 / 2 / 4
};
static_assert(offsetof(RxWrite, addr) == 0, "RxWrite.addr");
static_assert(offsetof(RxWrite, size) == 4, "RxWrite.size");
static_assert(offsetof(RxWrite, val) == 8, "RxWrite.val");
struct RxStartHdr {        // 72 B
    uint32_t fn, pc, self, nargs;
    uint32_t args[8];
    uint32_t localBase, localSize, nblk, seq;
    uint32_t _pad[2];
};
static_assert(offsetof(RxStartHdr, fn) == 0, "RxStartHdr.fn");
static_assert(offsetof(RxStartHdr, pc) == 4, "RxStartHdr.pc");
static_assert(offsetof(RxStartHdr, self) == 8, "RxStartHdr.self");
static_assert(offsetof(RxStartHdr, nargs) == 12, "RxStartHdr.nargs");
static_assert(offsetof(RxStartHdr, args) == 16, "RxStartHdr.args");
static_assert(offsetof(RxStartHdr, localBase) == 48, "RxStartHdr.localBase");
static_assert(offsetof(RxStartHdr, localSize) == 52, "RxStartHdr.localSize");
static_assert(offsetof(RxStartHdr, nblk) == 56, "RxStartHdr.nblk");
static_assert(offsetof(RxStartHdr, seq) == 60, "RxStartHdr.seq");
static_assert(offsetof(RxStartHdr, _pad) == 64, "RxStartHdr._pad");
struct RxResumeHdr {       // 32 B
    uint32_t kind, eax;
    double st0;
    uint32_t nblk, seq;
    uint32_t _pad[2];
};
static_assert(offsetof(RxResumeHdr, kind) == 0, "RxResumeHdr.kind");
static_assert(offsetof(RxResumeHdr, eax) == 4, "RxResumeHdr.eax");
static_assert(offsetof(RxResumeHdr, st0) == 8, "RxResumeHdr.st0");
static_assert(offsetof(RxResumeHdr, nblk) == 16, "RxResumeHdr.nblk");
static_assert(offsetof(RxResumeHdr, seq) == 20, "RxResumeHdr.seq");
static_assert(offsetof(RxResumeHdr, _pad) == 24, "RxResumeHdr._pad");
struct RxNeedHdr {         // 96 B
    uint32_t kind, addr;   // READ: block address
    uint32_t target, ecx, edx, retKind, nargs, nwr, nblk, seq;
    uint32_t args[kRxMaxArgs];
    uint32_t _pad[2];
};
static_assert(offsetof(RxNeedHdr, kind) == 0, "RxNeedHdr.kind");
static_assert(offsetof(RxNeedHdr, addr) == 4, "RxNeedHdr.addr");
static_assert(offsetof(RxNeedHdr, target) == 8, "RxNeedHdr.target");
static_assert(offsetof(RxNeedHdr, ecx) == 12, "RxNeedHdr.ecx");
static_assert(offsetof(RxNeedHdr, edx) == 16, "RxNeedHdr.edx");
static_assert(offsetof(RxNeedHdr, retKind) == 20, "RxNeedHdr.retKind");
static_assert(offsetof(RxNeedHdr, nargs) == 24, "RxNeedHdr.nargs");
static_assert(offsetof(RxNeedHdr, nwr) == 28, "RxNeedHdr.nwr");
static_assert(offsetof(RxNeedHdr, nblk) == 32, "RxNeedHdr.nblk");
static_assert(offsetof(RxNeedHdr, seq) == 36, "RxNeedHdr.seq");
static_assert(offsetof(RxNeedHdr, args) == 40, "RxNeedHdr.args");
static_assert(offsetof(RxNeedHdr, _pad) == 88, "RxNeedHdr._pad");
struct RxDoneHdr {         // 32 B
    uint32_t eax, flags;
    double st0;
    uint32_t nwr, nblk, seq, reads;   // reads: NEED READ round trips of the session
};
static_assert(offsetof(RxDoneHdr, eax) == 0, "RxDoneHdr.eax");
static_assert(offsetof(RxDoneHdr, flags) == 4, "RxDoneHdr.flags");
static_assert(offsetof(RxDoneHdr, st0) == 8, "RxDoneHdr.st0");
static_assert(offsetof(RxDoneHdr, nwr) == 16, "RxDoneHdr.nwr");
static_assert(offsetof(RxDoneHdr, nblk) == 20, "RxDoneHdr.nblk");
static_assert(offsetof(RxDoneHdr, seq) == 24, "RxDoneHdr.seq");
static_assert(offsetof(RxDoneHdr, reads) == 28, "RxDoneHdr.reads");
#pragma pack(pop)
static_assert(sizeof(RxBlock) == 72 && sizeof(RxWrite) == 12 && sizeof(RxStartHdr) == 72, "lg_remote records");
static_assert(sizeof(RxResumeHdr) == 32 && sizeof(RxNeedHdr) == 96 && sizeof(RxDoneHdr) == 32, "lg_remote records");

inline uint32_t RxBlk(uint32_t a) { return a & ~(kRxBlock - 1); }

// ------------------------------------------------------------------ adapter side (portable; Client = lg::Client or a test double)
// Host: bool ReadBlock(uint32_t addr, RxBlock&), void Write(const RxWrite&), void Call(const RxNeedHdr&, uint32_t& eax, double& st0)
struct RxStats {
    uint64_t sessions = 0, notStarted = 0, broken = 0, trips = 0, reads = 0, calls = 0, faults = 0, blocksSent = 0;
    double waitUs = 0, maxWaitUs = 0;
};
// 0 = done remotely (eax / st0 set), 1 = not started (nothing happened in the game: run it locally), 2 = broken mid-way
// (some writes / calls already happened: the rest of the function is lost; the channel is reset)
template <class Client, class Host>
int RxRun(Client& cl, Host& h, uint32_t& tick, RxStats& st, const RxStartHdr& start, const std::vector<uint32_t>& prefetch,
          uint32_t& eax, double& st0, std::vector<uint32_t>* used, double budgetFirstUs, double budgetUs) {
    std::vector<uint8_t> buf;
    std::vector<RxBlock> blocks;
    auto addBlocks = [&](const uint32_t* addrs, uint32_t n) {
        blocks.clear();
        for (uint32_t i = 0; i < n; ++i) {
            RxBlock b{};
            b.addr = RxBlk(addrs[i]);
            if (!h.ReadBlock(b.addr, b)) b.valid = 0;
            blocks.push_back(b);
        }
        st.blocksSent += n;
    };
    auto send = [&](uint16_t op, const void* hdr, uint32_t hb, double budget) -> bool {
        buf.assign(static_cast<const uint8_t*>(hdr), static_cast<const uint8_t*>(hdr) + hb);
        const uint8_t* pb = reinterpret_cast<const uint8_t*>(blocks.data());
        buf.insert(buf.end(), pb, pb + blocks.size() * sizeof(RxBlock));
        cl.Drain([](const LgRec*) {});
        ++tick;
        ++st.trips;
        const bool ok = cl.BeginTick(tick, 0.0) && cl.Post(op, buf.data(), uint32_t(buf.size()), 1) && cl.EndTick() && cl.WaitDone(tick, budget);
        return ok;
    };
    uint32_t seq = start.seq;
    RxStartHdr s = start;
    addBlocks(prefetch.data(), uint32_t(prefetch.size()));
    s.nblk = uint32_t(blocks.size());
    ++st.sessions;
    if (!send(OP_RX_START, &s, sizeof s, budgetFirstUs)) { ++st.notStarted; cl.RequestReset(); return 1; }
    bool first = true;
    for (;;) {
        std::vector<uint8_t> ans;
        uint16_t op = 0;
        cl.Drain([&](const LgRec* r) {
            if ((r->op == OP_RX_NEED || r->op == OP_RX_DONE) && r->tick == tick && r->count == 1) {
                op = r->op;
                const uint8_t* p = reinterpret_cast<const uint8_t*>(r + 1);
                ans.assign(p, p + (r->size - sizeof(LgRec)));
            }
        });
        if (!op || !cl.TickOk(tick)) {
            cl.RequestReset();
            if (first) { ++st.notStarted; return 1; }
            ++st.broken;
            return 2;
        }
        first = false;
        if (op == OP_RX_DONE) {
            RxDoneHdr d;
            std::memcpy(&d, ans.data(), sizeof d);
            const RxWrite* w = reinterpret_cast<const RxWrite*>(ans.data() + sizeof d);
            for (uint32_t i = 0; i < d.nwr; ++i) h.Write(w[i]);
            if (used) {
                const uint32_t* u = reinterpret_cast<const uint32_t*>(w + d.nwr);
                used->assign(u, u + d.nblk);
            }
            eax = d.eax;
            st0 = d.st0;
            st.reads += d.reads;
            if (d.flags & RXF_FAULT) ++st.faults;
            return 0;
        }
        RxNeedHdr nd;
        std::memcpy(&nd, ans.data(), sizeof nd);
        RxResumeHdr res{};
        res.kind = nd.kind;
        res.seq = ++seq;
        if (nd.kind == RXN_READ) {
            addBlocks(&nd.addr, 1);
        } else {
            const RxWrite* w = reinterpret_cast<const RxWrite*>(ans.data() + sizeof nd);
            for (uint32_t i = 0; i < nd.nwr; ++i) h.Write(w[i]);
            ++st.calls;
            h.Call(nd, res.eax, res.st0);
            addBlocks(reinterpret_cast<const uint32_t*>(w + nd.nwr), nd.nblk);
        }
        res.nblk = uint32_t(blocks.size());
        if (!send(OP_RX_RESUME, &res, sizeof res, budgetUs)) { ++st.broken; cl.RequestReset(); return 2; }
    }
}

struct Worker;
void RegisterRemoteGuns(Worker& w);   // worker side: win\lg_remote_ops.cpp (fibers)

}  // namespace lg
