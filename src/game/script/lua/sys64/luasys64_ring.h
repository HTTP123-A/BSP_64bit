// luasys64_ring.h - LUASYS64 on the LOGIC64 ring (lua-cpp B4, 09/12/2026). CHƯA THỬ trong game.
// The luasys64 messages (luasys64.h) between the 32-bit DLL (Server<A> on the game's lua_State) and the 64-bit worker
// (Mirror + the C++ port, in a fiber: win\luasys64_ops.cpp). Ops 0x380..0x38F (free block of lg_ipc.h, 0x390.. = VFS64):
//   OP_LS_START  0x380 adapter -> worker  LsHdr + START blob (Server::Begin: globals, args, learned globals, tables)
//   OP_LS_RESUME 0x381 adapter -> worker  LsHdr + reply to the last NEED
//   OP_LS_NEED   0x382 worker -> adapter  LsHdr + request (FETCH / INDEX / NEXT / CALL, write log in front)
//   OP_LS_DONE   0x383 worker -> adapter  LsHdr + the DONE request (write log + results); flags LSF_BAD_SYS
// One session at a time per channel (the adapter holds a lock); every message is its own lg tick (sync round trip).
// Rules of lg_ipc.h: fixed-width types, no pointers (Lua objects are session ids).
#pragma once
#include <type_traits>
#include <utility>
#include <cstdint>
#include <cstring>
#include <vector>
#include "lg_ipc.h"
#include "luasys64.h"

namespace lg {

enum : uint16_t { OP_LS_START = 0x380, OP_LS_RESUME = 0x381, OP_LS_NEED = 0x382, OP_LS_DONE = 0x383 };
enum : uint32_t { LSF_BAD_SYS = 1 };

#pragma pack(push, 4)
struct LsHdr {      // 16 B
    uint32_t sys;   // 0..9 = luasys64::kNames
    uint32_t seq;   // session number (adapter)
    uint32_t bytes; // payload after the header
    uint32_t flags;
};
#pragma pack(pop)
static_assert(sizeof(LsHdr) == 16, "LsHdr");

struct LsStats {
    uint64_t sessions = 0, remote = 0, notStarted = 0, broken = 0, trips = 0, bytesOut = 0, bytesIn = 0, serverErrors = 0;
    uint64_t lateAnswers = 0;   // RESUME answered after the budget (WaitLate), session kept
    uint64_t lateSlow = 0;      // WaitLate calls longer than 100 ms (the adapter logs each: tick, sys, us)
    uint32_t lastSlowTick = 0, lastSlowSys = 0;
    double lastSlowUs = 0;
    uint32_t testLateEvery = 0, testLateCount = 0;   // TEST ONLY ([luasys] test_late_every, default 0): every Nth RESUME waits
                                                     // with a 1 us budget, so the late-answer path (WaitLate) runs for real
};

// C++17 detection (the x64 worker includes this header with /std:c++17): lg::Client of the DLL has WaitLate + breaker
template <class C, class = void> struct LsHasWaitLate : std::false_type {};
template <class C> struct LsHasWaitLate<C, std::void_t<decltype(std::declval<C&>().WaitLate(0u, 1.0))>> : std::true_type {};
template <class C, class = void> struct LsHasBreaker : std::false_type {};
template <class C> struct LsHasBreaker<C, std::void_t<decltype(std::declval<C&>().breaker)>> : std::true_type {};

// adapter side: one session of system `sys` with the args on L's stack 1..nargs. Returns 0 = done remotely (results on
// top, *nres), 1 = not started (nothing happened in the game; stack back to 1..nargs: run it locally), 2 = broken mid-way
// (some Lua calls / writes already happened; stack back to 1..nargs; the channel is reset).
template <class A, class Client>
int LsRun(Client& cl, uint32_t& tick, LsStats& st, uint32_t sys, typename A::S* L, luasys64::Learn* learn, size_t bfsBytes,
          int* nres, double budgetFirstUs, double budgetUs) {
    const int nargs = A::gettop(L);
    luasys64::Server<A> srv(L, learn);
    srv.bfsBytes = bfsBytes;
    std::vector<uint8_t> msg;
    srv.Begin(nargs, msg);
    const int sessTop = A::gettop(L);
    std::vector<uint8_t> buf;
    LsHdr h{sys, static_cast<uint32_t>(st.sessions), 0, 0};
    bool posted = false;   // the last send reached the worker (so a late answer can still come)
    auto send = [&](uint16_t op, double budget) -> bool {
        h.bytes = static_cast<uint32_t>(msg.size());
        buf.resize(sizeof h + msg.size());
        std::memcpy(buf.data(), &h, sizeof h);
        if (!msg.empty()) std::memcpy(buf.data() + sizeof h, msg.data(), msg.size());
        cl.Drain([](const LgRec*) {});
        ++tick;
        ++st.trips;
        st.bytesOut += buf.size();
        posted = cl.BeginTick(tick, 0.0) && cl.Post(op, buf.data(), static_cast<uint32_t>(buf.size()), 1) && cl.EndTick();
        return posted && cl.WaitDone(tick, budget);
    };
    // 11/12 (LG campaign matrix IJN10 / USN15: "broken 1" = "channel timeouts 1", max wait 51-56 ms vs budget 50 ms):
    // after START is answered the session is committed (Lua calls / writes already happened on the game side), so a
    // RESUME answered late is waited for while the worker lives (WaitLate, cap below) instead of breaking the session,
    // and the circuit breaker must not refuse a RESUME (it only gates START, which can still fall back to local).
    constexpr double kLateCapUs = 3e5;   // DX11 review 11/12: a stuck-but-alive worker must not freeze the game thread long
    auto resume = [&]() -> bool {
        const bool forceLate = st.testLateEvery && ++st.testLateCount % st.testLateEvery == 0;
        if (send(OP_LS_RESUME, forceLate ? 1.0 : budgetUs)) return true;
        if constexpr (LsHasWaitLate<Client>::value) {
            if (posted) {
                const bool ok = cl.WaitLate(tick, kLateCapUs);
                if (cl.lastLateUs > 1e5) { ++st.lateSlow; st.lastSlowTick = tick; st.lastSlowSys = sys; st.lastSlowUs = cl.lastLateUs; }
                if (ok) { ++st.lateAnswers; return true; }
            }
        }
        return false;
    };
    struct BreakerHold {   // breaker off for the RESUME trips of this session, restored on every return
        Client& c; bool was = false;
        explicit BreakerHold(Client& cc) : c(cc) { if constexpr (LsHasBreaker<Client>::value) { was = cc.breaker; } }
        void Off() { if constexpr (LsHasBreaker<Client>::value) c.breaker = false; }
        ~BreakerHold() { if constexpr (LsHasBreaker<Client>::value) c.breaker = was; }
    } brHold(cl);
    ++st.sessions;
    bool first = true;
    if (!send(OP_LS_START, budgetFirstUs)) { ++st.notStarted; cl.RequestReset(); A::settop(L, nargs); return 1; }
    brHold.Off();
    for (;;) {
        std::vector<uint8_t> req;
        uint16_t op = 0;
        uint32_t flags = 0;
        cl.Drain([&](const LgRec* r) {
            if ((r->op == OP_LS_NEED || r->op == OP_LS_DONE) && r->tick == tick && r->count == 1 && r->size >= sizeof(LgRec) + sizeof(LsHdr)) {
                LsHdr a;
                std::memcpy(&a, r + 1, sizeof a);
                const uint8_t* p = reinterpret_cast<const uint8_t*>(r + 1) + sizeof a;
                if (sizeof(LgRec) + sizeof a + a.bytes > r->size) return;
                op = r->op;
                flags = a.flags;
                req.assign(p, p + a.bytes);
            }
        });
        if (!op || !cl.TickOk(tick) || (flags & LSF_BAD_SYS)) {
            cl.RequestReset();
            A::settop(L, nargs);
            if (first) { ++st.notStarted; return 1; }
            ++st.broken;
            return 2;
        }
        first = false;
        st.bytesIn += req.size();
        bool done = false;
        int n = 0;
        msg = srv.Handle(req, done, n);
        if (done) {
            st.serverErrors += srv.errors;
            ++st.remote;
            *nres = luasys64::Finish<A>(L, nargs, sessTop, n);
            return 0;
        }
        if (op == OP_LS_DONE) { cl.RequestReset(); A::settop(L, nargs); ++st.broken; return 2; }   // DONE without Q_DONE
        if (!resume()) { ++st.broken; cl.RequestReset(); A::settop(L, nargs); return 2; }
    }
}

struct Worker;
void RegisterLuaSys64(Worker& w);   // worker side: win\luasys64_ops.cpp (fiber)

}  // namespace lg
