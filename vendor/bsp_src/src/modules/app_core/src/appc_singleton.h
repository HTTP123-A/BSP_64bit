// appc_singleton.h - app_core: lazily created singletons (lock guard on the SingletonLifetime manager).
// port_app_core_1211 (claude3, 11/12/2026). CHUA THU trong game.
// The 10 getters in kSingletons are the SAME instruction sequence as 004C1130 BSP_FrameJobPool_GetSingleton up to
// (global slot, operator new size, constructor, SEH handler): proven by the job script singleton_scan.py (capstone,
// normalized compare, jump targets as instruction index) -> singleton_table.txt. Translation of that sequence:
//   v = [G]; if v: return v
//   mgr = SingletonLifetime_GetManager(); cs = mgr->+10; guard (local vtable CE37FC, not observable)
//   if cs: EnterCriticalSection(cs); cs->+18 += 1
//   if [G] == 0: p = operator new(size) (cdecl 0xBF681B); [G] = p ? ctor(p) : 0;
//                SingletonLifetime_Register(GetManager(), [G]) (0xBD0C30)
//   if cs: cs->+18 -= 1; LeaveCriticalSection(cs)
//   return [G]
// The SEH frame only deletes p if the ctor throws (handler h): not rebuilt (no C++ exception crosses these in the game).
#pragma once
#include "appc_env.h"

namespace appc {

constexpr u32 kIatEnterCriticalSection = 0xCE2218;
constexpr u32 kIatLeaveCriticalSection = 0xCE2210;
constexpr u32 kOperatorNew = 0xBF681B;
constexpr u32 kSingletonLifetimeMgr = 0x1090AA0;

// 00415350 BSP_SingletonLifetime_GetManager (ret 0)
template <class E>
u32 singleton_lifetime_mgr_415350(E& e) {
    const u32 v = e.r32(kSingletonLifetimeMgr);
    if (v) return v;
    const u32 p = call_i(e, kOperatorNew, 0, {0x14});
    if (!p) {
        e.w32(kSingletonLifetimeMgr, 0);
        return 0;
    }
    const u32 r = call_i(e, 0xBD0960, p, {});
    e.w32(kSingletonLifetimeMgr, r);
    return r;
}

struct SingletonDef {
    u32 fn_addr, global, size, ctor;
};

template <class E>
u32 singleton_get(E& e, const SingletonDef& d) {
    const u32 v = e.r32(d.global);
    if (v) return v;
    const u32 cs = e.r32(singleton_lifetime_mgr_415350(e) + 0x10);
    if (cs) {
        imp_v(e, kIatEnterCriticalSection, {cs});
        e.w32(cs + 0x18, e.r32(cs + 0x18) + 1);
    }
    if (e.r32(d.global) == 0) {
        const u32 p = call_i(e, kOperatorNew, 0, {d.size});
        const u32 o = p ? call_i(e, d.ctor, p, {}) : 0u;
        e.w32(d.global, o);
        const u32 mgr = singleton_lifetime_mgr_415350(e);
        call_v(e, 0xBD0C30, mgr, {e.r32(d.global)});
    }
    if (cs) {
        e.w32(cs + 0x18, e.r32(cs + 0x18) - 1);
        imp_v(e, kIatLeaveCriticalSection, {cs});
    }
    return e.r32(d.global);
}

// fn id = 20 + index (HOOK_NOTES / appc_game32.cpp sites)
constexpr SingletonDef kSingletons[] = {
    {0x419CC0, 0x1090AA8, 0x8AD4A0, 0xBD1480},   // SizedStoragePool_GetSingleton
    {0x4C1130, 0x109CF08, 0x138A8, 0x4BFA40},    // FrameJobPool_GetSingleton
    {0x4E1CA0, 0xE198D0, 0xA0, 0x4E18E0},        // AwardTracker_GetSingleton
    {0x424C40, 0xF8753C, 0x76C, 0x424A10},       // GameSettings_GetSingleton
    {0x4C1E90, 0xE17664, 0x50, 0x426250},        // ProfileHintsOwner_GetSingleton
    {0x437F50, 0xF8A0B8, 0x401C, 0x437E10},      // VehicleClassRegistry_GetSingleton
    {0x4A9890, 0xE187BC, 0x10, 0x4A9790},        // GameClassRegistry_GetSingleton
    {0x4DC200, 0xF8998C, 0x34, 0x4D9D10},        // GameSingleton_00f8998c_GetOrCreate
    {0x42E740, 0xF87440, 0x6D0, 0x7E2A20},       // GameTuning_GetSingleton
    {0x4C1C50, 0xF8AAFC, 0xFD8, 0xA37130},       // GameSingleton_00f8aafc_GetOrCreate
};
constexpr int kNumSingletons = (int)(sizeof(kSingletons) / sizeof(kSingletons[0]));

}  // namespace appc
