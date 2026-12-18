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

constexpr u32 kIatEnterCriticalSection = ::game::exe::var::imports::enterCriticalSection;
constexpr u32 kIatLeaveCriticalSection = ::game::exe::var::imports::leaveCriticalSection;
constexpr u32 kOperatorNew = ::game::exe::fn::crt::newMemory;
constexpr u32 kSingletonLifetimeMgr = ::game::exe::var::shared::singletons;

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
    const u32 r = call_i(e, ::game::exe::fn::sound::SingletonLifetime_Construct, p, {});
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
        call_v(e, ::game::exe::fn::scene::endSingleton, mgr, {e.r32(d.global)});
    }
    if (cs) {
        e.w32(cs + 0x18, e.r32(cs + 0x18) - 1);
        imp_v(e, kIatLeaveCriticalSection, {cs});
    }
    return e.r32(d.global);
}

// fn id = 20 + index (HOOK_NOTES / appc_game32.cpp sites)
constexpr SingletonDef kSingletons[] = {
    {::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, ::game::exe::var::shared::pool, 0x8AD4A0, ::game::exe::fn::other::BSP_NativeStringPool_Construct},   // SizedStoragePool_GetSingleton
    {::game::exe::fn::app::BSP_FrameJobPool_GetSingleton, ::game::exe::var::data::data_109CF08, 0x138A8, ::game::exe::fn::mixed::FrameJobOwner_Construct},    // FrameJobPool_GetSingleton
    {::game::exe::fn::hud::awards, ::game::exe::var::data::presenceInstance, 0xA0, ::game::exe::fn::menu::AwardTracker_Construct},        // AwardTracker_GetSingleton
    {::game::exe::fn::settings::get, ::game::exe::var::data::shipGlobals, 0x76C, ::game::exe::fn::ai::GameplayTuningSettings_Construct},       // GameSettings_GetSingleton
    {::game::exe::fn::mission::hintsOwner, ::game::exe::var::data::data_E17664, 0x50, ::game::exe::fn::menu::ProfileHintsOwner_Construct},        // ProfileHintsOwner_GetSingleton
    {::game::exe::fn::mission::unitClasses, ::game::exe::var::data::data_F8A0B8, 0x401C, ::game::exe::fn::save::VehicleClassRegistry_Construct},      // VehicleClassRegistry_GetSingleton
    {::game::exe::fn::app::BSP_GameClassRegistry_GetSingleton, ::game::exe::var::data::data_E187BC, 0x10, ::game::exe::fn::planes::GameClassRegistry_Construct},        // GameClassRegistry_GetSingleton
    {::game::exe::fn::app::BSP_GameSingleton_00f8998c_GetOrCreate, ::game::exe::var::data::data_F8998C, 0x34, ::game::exe::fn::mission::GameRecord_00ce7aac_Construct},        // GameSingleton_00f8998c_GetOrCreate
    {::game::exe::fn::settings::tuning, ::game::exe::var::data::data_F87440, 0x6D0, ::game::exe::fn::planes::BSP_GameTuning_LoadFromPlaneGlobals},       // GameTuning_GetSingleton
    {::game::exe::fn::gameSingleton::classPairsGetOrCreate, ::game::exe::var::data::data_F8AAFC, 0xFD8, ::game::exe::fn::ai::Unknown_VtD232C4_Construct},       // GameSingleton_00f8aafc_GetOrCreate
};
constexpr int kNumSingletons = (int)(sizeof(kSingletons) / sizeof(kSingletons[0]));

}  // namespace appc
