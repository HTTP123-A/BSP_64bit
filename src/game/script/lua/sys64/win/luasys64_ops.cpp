// luasys64_ops.cpp - worker side of LUASYS64 (luasys64_ring.h, lua-cpp B4 09/12/2026). CHƯA THỬ trong game.
// START runs the C++ port (luasys64_kernels.h, ArithPC24 = the game's Lua on the device thread) on a Mirror inside a
// fiber until it needs the game (NEED) or is done (DONE); RESUME continues it with the game's reply. OP_RESET (or a START
// while a session is still open: the adapter gave up on it) drops the fiber and makes a new one.
// Build: x64, with migrate\lua\include + migrate\lua\sys64 + migrate\logic64\include on the include path (logic-64 adds
// this file + RegisterLuaSys64(w) to win\bsp_logic64.cpp).
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <vector>
#include "lg_worker.h"
#include "luasys64_ring.h"
#include "luasys64_kernels.h"

namespace lg {
namespace {

struct LsCore {
    LsHdr job{};
    std::vector<uint8_t> start, req, reply;
    luasys64::Mirror* m = nullptr;
    bool done = false, busy = false;
    void* mainF = nullptr;
    void* kF = nullptr;
    uint32_t fault = 0;   // exception code of the fiber (DWORD)
    uint64_t sessions = 0, abandoned = 0;
    void Park() { SwitchToFiber(mainF); }
};

void FiberLoop(LsCore& c) {
    for (;;) {
        {
            luasys64::Mirror m([&c](const std::vector<uint8_t>& q) -> std::vector<uint8_t> {
                c.req = q;
                if (c.m && c.m->finishing) return {};
                c.Park();
                return c.reply;
            });
            c.m = &m;
            m.Run(c.start, [&c](luasys64::Mirror* mm) { return luasys64::RunPort<luasys::ArithPC24>(static_cast<int>(c.job.sys), mm); });
            c.m = nullptr;
        }
        c.done = true;
        c.Park();
    }
}

// S5 (x64_s5s6_1312): an exception in the fiber has no handler above it and used to end the process. It is taken to the thread's own stack
// and raised again there: lg_runworker.cpp loses the tick, the ring goes on.
void WINAPI FiberMain(void* p) {
    auto& c = *static_cast<LsCore*>(p);
    __try { FiberLoop(c); }
    __except (c.fault = GetExceptionCode(), EXCEPTION_EXECUTE_HANDLER) {}
    c.Park();   // never comes back: RunFiber deletes this fiber
}
void RunFiber(LsCore& c) {
    SwitchToFiber(c.kF);
    if (!c.fault) return;
    DeleteFiber(c.kF);
    c.kF = nullptr; c.busy = false; c.fault = 0;
    c.m = nullptr;
    RaiseException(0xE0004C47, 0, 0, nullptr);
}

void Emit(LsCore& c, uint32_t tick, RingW& out, uint32_t flags) {
    LsHdr h = c.job;
    h.flags = flags;
    h.bytes = static_cast<uint32_t>(c.req.size());
    const uint16_t op = c.done ? OP_LS_DONE : OP_LS_NEED;
    if (c.done) c.busy = false;
    if (LgRec* r = out.Reserve(op, static_cast<uint32_t>(sizeof h + c.req.size()), tick, 1)) {
        std::memcpy(r + 1, &h, sizeof h);
        if (!c.req.empty()) std::memcpy(reinterpret_cast<uint8_t*>(r + 1) + sizeof h, c.req.data(), c.req.size());
    }
}

void Fresh(LsCore& c) {
    if (!c.mainF) c.mainF = IsThreadAFiber() ? GetCurrentFiber() : ConvertThreadToFiber(nullptr);
    if (c.kF && c.busy) { DeleteFiber(c.kF); c.kF = nullptr; c.m = nullptr; ++c.abandoned; }   // Mirror leaks with it (rare)
    if (!c.kF) c.kF = CreateFiber(1024 * 1024, &FiberMain, &c);
    c.busy = false;
}

LsCore g_ls;

}  // namespace

void RegisterLuaSys64(Worker& w) {
    w.OnReset([](void* p) { LsCore& c = *static_cast<LsCore*>(p); if (c.busy) Fresh(c); }, &g_ls);
    w.RegisterOp(OP_LS_START, [](void* p, const LgRec* r, RingW& out) {
        LsCore& c = *static_cast<LsCore*>(p);
        const uint64_t have = r->size - sizeof(LgRec);
        if (have < sizeof(LsHdr)) return;
        const auto* s = Payload<LsHdr>(r);
        if (have < sizeof(LsHdr) + uint64_t(s->bytes)) return;
        Fresh(c);
        if (!c.kF || !c.mainF) return;
        c.job = *s;
        const uint8_t* b = reinterpret_cast<const uint8_t*>(s + 1);
        c.start.assign(b, b + s->bytes);
        c.req.clear();
        c.done = false;
        ++c.sessions;
        if (!luasys64::Known(static_cast<int>(s->sys))) { c.done = true; Emit(c, r->tick, out, LSF_BAD_SYS); return; }
        c.busy = true;
        RunFiber(c);
        Emit(c, r->tick, out, 0);
    }, &g_ls);
    w.RegisterOp(OP_LS_RESUME, [](void* p, const LgRec* r, RingW& out) {
        LsCore& c = *static_cast<LsCore*>(p);
        const uint64_t have = r->size - sizeof(LgRec);
        if (!c.busy || have < sizeof(LsHdr)) return;
        const auto* s = Payload<LsHdr>(r);
        if (have < sizeof(LsHdr) + uint64_t(s->bytes)) return;
        const uint8_t* b = reinterpret_cast<const uint8_t*>(s + 1);
        c.reply.assign(b, b + s->bytes);
        RunFiber(c);
        Emit(c, r->tick, out, 0);
    }, &g_ls);
}

}  // namespace lg
