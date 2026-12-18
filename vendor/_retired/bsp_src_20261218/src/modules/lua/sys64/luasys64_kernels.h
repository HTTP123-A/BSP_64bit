// luasys64_kernels.h - the 10 luasys ports on the Mirror adapter (worker side; also the offline loopback test).
// Ids = order of adapter32\lua_sys_feature.cpp g_stat (and of the stage shim systems).
#pragma once
#include "luasys64.h"
#include "lua_sys_ch.h"
#include "lua_sys_sw.h"
#include "lua_sys_auto.h"
#include "lua_sys_tick.h"

namespace luasys64 {
constexpr int kSystems = 10;
inline const char* const kNames[kSystems] = {"SmokeV2Think", "ReloadCueThink", "LibertyBreakThink", "CIWSControl", "SmartAutoControl",
                                             "TubeDoorTick", "SubControl", "StandardControl", "MslObserveTick", "JetAiTick"};
// Ar = arithmetic of the game's Lua (x87 PC24 on the device thread: luasys::ArithPC24)
template <class Ar = luasys::ArithPC24> int RunPort(int id, Mirror* m) {
    using MA = MirrorAT<Ar>;
    switch (id) {
    case 0: return luasys::SmokeV2Think<MA>(m);
    case 1: return luasys::ReloadCueThink<MA>(m);
    case 2: return luasys::LibertyBreakThink<MA>(m);
    case 3: return luasys::CIWSControl<MA>(m);
    case 4: return luasys::SmartAutoControl<MA>(m);
    case 5: return luasys::TubeDoorTick<MA>(m);
    case 6: return luasys::SubControl<MA>(m);
    case 7: return luasys::StandardControl<MA>(m);
    case 8: return luasys::MslObserveTick<MA>(m);
    case 9: return luasys::JetAiTick<MA>(m);
    default: return 0;
    }
}
inline bool Known(int id) { return id >= 0 && id < kSystems; }

// one whole session in one process (offline loopback; the DLL uses the ring instead): runs system `id` with the args on
// the real stack 1..nargs of `L`, leaves the results on top, returns their count
template <class A> int Loopback(typename A::S* L, int id, Stats* stats = nullptr, size_t bfsBytes = 32768) {
    static Learn learn[kSystems];
    const int nargs = A::gettop(L);
    Server<A> srv(L, &learn[id]);
    srv.bfsBytes = bfsBytes;
    std::vector<uint8_t> begin;
    srv.Begin(nargs, begin);
    const int sessTop = A::gettop(L);
    int nres = 0;
    bool done = false;
    Mirror m([&](const std::vector<uint8_t>& q) { return srv.Handle(q, done, nres); });
    m.trace = std::getenv("LUASYS64_TRACE") != nullptr;
    m.st.bytesIn += begin.size();
    m.Run(begin, [id](Mirror* mm) { return RunPort<typename A::Arith>(id, mm); });
    if (stats) {
        stats->sessions += m.st.sessions; stats->trips += m.st.trips; stats->fetches += m.st.fetches;
        stats->indexes += m.st.indexes; stats->nexts += m.st.nexts; stats->calls += m.st.calls; stats->writes += m.st.writes;
        stats->bytesOut += m.st.bytesOut; stats->bytesIn += m.st.bytesIn; stats->tablesIn += m.st.tablesIn;
    }
    return Finish<A>(L, nargs, sessTop, nres);
}
}  // namespace luasys64
