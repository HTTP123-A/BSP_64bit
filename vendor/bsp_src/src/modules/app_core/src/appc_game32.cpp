// appc_game32.cpp - x86 adapter of the app_core port for bsp_ultra.dll (port_app_core_1211, claude3, 11/12/2026).
// CHUA GHEP, CHUA THU GAME. Same scheme as scene_lod/src/slod_game32.cpp:
// one entry per exe function with the exe calling convention (thiscall -> __fastcall(ecx = self, edx = junk, stack
// args)) so MSVC emits exactly `ret 4*nstack` (decorated name @entry@(8+4*nstack)); test/run_appc.py --abi checks the
// decoration against the exe `ret N` (capstone, vanilla + hybrid exe) and the harness `pop`, and the prolog bytes.
// Precision: every entry reads the caller's x87 control word (fnstcw) -> PcScope(PC24 | PC53) (APPC_ENTER), like
// guns::EnterPc. The port computes in SSE2 (template R = float | double); children stay in the exe at the caller CW.
// Replace only (no shadow): every function has side effects (children, atomics, QPC).
// native-logic: [app_core] replace=0 (DEFAULT, install nothing); replace=1 -> for each appc32_sites[] row with its bit set
// in appc_enable_mask: memcmp(addr, prolog, n) then HookJmp(addr, entry). See HOOK_NOTES.md.
#if defined(_M_IX86)
#include <intrin.h>
#include "appc_all.h"
#include "hitch_probe.h"   // hitch_1412 DRAFT_1 (CHUA THU): HITCH_STAGE(K_JOBWAIT)
#include "../../../shared/ipc/lift_counter.h"   // plain call counters (BSP_LIFT_PLAIN_COUNTER), L 13/12
using namespace appc;

extern "C" {
volatile unsigned long long appc_enable_mask[4] = {~0ull, ~0ull, ~0ull, ~0ull};   // bit fn: 1 = row may be installed
volatile long appc32_calls[256];                                                   // entries per fn (report)
volatile long appc32_pc53[256];                                                    // ... of which from a PC53 thread
}

namespace {
inline int EnterPc(int fn) {
    const unsigned b = pc_bits_now();
    ::lift_bridge::Count(&appc32_calls[fn]);
    if (b) ::lift_bridge::Count(&appc32_pc53[fn]);
    return b ? PC53 : PC24;
}
}  // namespace

#define APPC_ENTER(fn) PcScope pcs_(EnterPc(fn))
#define PCR(f, ...) (pc_mode() == PC53 ? f<double>(__VA_ARGS__) : f<float>(__VA_ARGS__))

// ------------------------------------------------------------------ entries
extern "C" void __fastcall appc32_jobpool_drain_be2fa0(u32 s, u32) { APPC_ENTER(1); HITCH_STAGE(K_JOBWAIT); Game32Env e; jobpool_drain_be2fa0(e, s); }
extern "C" u32 __fastcall appc32_jobpool_enqueue_be3020(u32 s, u32, u32 t, u32 a) { APPC_ENTER(2); Game32Env e; return jobpool_enqueue_be3020(e, s, t, a); }
extern "C" u32 __fastcall appc32_jobscope_enter_bf2ce0(u32, u32) { APPC_ENTER(3); Game32Env e; return jobscope_enter_bf2ce0(e); }
extern "C" u32 __fastcall appc32_jobscope_leave_bf2cf0(u32, u32) { APPC_ENTER(4); Game32Env e; return jobscope_leave_bf2cf0(e); }
extern "C" u32 __fastcall appc32_platform_runframe_bece70(u32 s, u32) { APPC_ENTER(5); Game32Env e; return platform_runframe_bece70(e, s); }
extern "C" u32 __fastcall appc32_flagcloth_process_8e2560(u32, u32, u32 dt) { APPC_ENTER(6); Game32Env e; return flagcloth_process_8e2560(e, dt); }
extern "C" u32 __fastcall appc32_frame_hook_cloth_737870(u32, u32, u32 dt) { APPC_ENTER(7); Game32Env e; return frame_hook_cloth_737870(e, dt); }
extern "C" u32 __fastcall appc32_timestamp_sub_530890(u32 s, u32, u32 o, u32 r) { APPC_ENTER(8); Game32Env e; return timestamp_sub_530890(e, s, o, r); }
extern "C" u32 __fastcall appc32_timestamp_add_bedb70(u32 s, u32, u32 r) { APPC_ENTER(9); Game32Env e; return timestamp_add_bedb70(e, s, r); }
extern "C" void __fastcall appc32_frameclock_update_bedc30(u32 s, u32) { APPC_ENTER(10); Game32Env e; frameclock_update_bedc30(e, s); }
extern "C" void __fastcall appc32_frameclock_resume_beddc0(u32 s, u32) { APPC_ENTER(11); Game32Env e; frameclock_resume_beddc0(e, s); }
extern "C" u32 __fastcall appc32_frameclock_sample_bee080(u32 s, u32, u32 o) { APPC_ENTER(12); Game32Env e; return frameclock_sample_bee080(e, s, o); }
extern "C" u32 __fastcall appc32_frameclock_init_bedbd0(u32 s, u32) { APPC_ENTER(13); Game32Env e; return frameclock_init_bedbd0(e, s); }
extern "C" u32 __fastcall appc32_frameclock_construct_bedfb0(u32 s, u32) { APPC_ENTER(14); Game32Env e; return frameclock_construct_bedfb0(e, s); }
extern "C" void __fastcall appc32_game_scale_dt_4c6e30(u32 s, u32, u32 dt) { APPC_ENTER(15); Game32Env e; if (pc_mode() == PC53) game_scale_dt_4c6e30<double>(e, s, dt); else game_scale_dt_4c6e30<float>(e, s, dt); }
extern "C" u32 __fastcall appc32_profiler_endframe_be34d0(u32 s, u32) { APPC_ENTER(16); Game32Env e; return PCR(profiler_endframe_be34d0, e, s); }
extern "C" u32 __fastcall appc32_framestats_accumulate_53c510(u32 s, u32) { APPC_ENTER(17); Game32Env e; return PCR(framestats_accumulate_53c510, e, s); }
extern "C" void __fastcall appc32_unit_update_timers_956600(u32 s, u32, u32 dt) { APPC_ENTER(18); Game32Env e; if (pc_mode() == PC53) unit_update_timers_956600<double>(e, s, dt); else unit_update_timers_956600<float>(e, s, dt); }
extern "C" void __fastcall appc32_dynamics_update_447b80(u32 s, u32, u32 dt) { APPC_ENTER(19); Game32Env e; if (pc_mode() == PC53) dynamics_update_447b80<double>(e, s, dt); else dynamics_update_447b80<float>(e, s, dt); }
extern "C" u32 __fastcall appc32_singleton_sizedstoragepool_419cc0(u32, u32) { APPC_ENTER(20); Game32Env e; return singleton_get(e, kSingletons[0]); }
extern "C" u32 __fastcall appc32_singleton_framejobpool_4c1130(u32, u32) { APPC_ENTER(21); Game32Env e; return singleton_get(e, kSingletons[1]); }
extern "C" u32 __fastcall appc32_singleton_awardtracker_4e1ca0(u32, u32) { APPC_ENTER(22); Game32Env e; return singleton_get(e, kSingletons[2]); }
extern "C" u32 __fastcall appc32_singleton_gamesettings_424c40(u32, u32) { APPC_ENTER(23); Game32Env e; return singleton_get(e, kSingletons[3]); }
extern "C" u32 __fastcall appc32_singleton_profilehints_4c1e90(u32, u32) { APPC_ENTER(24); Game32Env e; return singleton_get(e, kSingletons[4]); }
extern "C" u32 __fastcall appc32_singleton_vehicleclassreg_437f50(u32, u32) { APPC_ENTER(25); Game32Env e; return singleton_get(e, kSingletons[5]); }
extern "C" u32 __fastcall appc32_singleton_gameclassreg_4a9890(u32, u32) { APPC_ENTER(26); Game32Env e; return singleton_get(e, kSingletons[6]); }
extern "C" u32 __fastcall appc32_singleton_single_f8998c_4dc200(u32, u32) { APPC_ENTER(27); Game32Env e; return singleton_get(e, kSingletons[7]); }
extern "C" u32 __fastcall appc32_singleton_gametuning_42e740(u32, u32) { APPC_ENTER(28); Game32Env e; return singleton_get(e, kSingletons[8]); }
extern "C" u32 __fastcall appc32_singleton_single_f8aafc_4c1c50(u32, u32) { APPC_ENTER(29); Game32Env e; return singleton_get(e, kSingletons[9]); }
extern "C" u32 __fastcall appc32_singleton_lifetime_mgr_415350(u32, u32) { APPC_ENTER(30); Game32Env e; return singleton_lifetime_mgr_415350(e); }
extern "C" u32 __fastcall appc32_stl_555000(u32 c, u32 d, u32 a0, u32, u32, u32) { APPC_ENTER(31); Game32Env e; return uninit_copy_dw<1>(e, c, d, a0); }
extern "C" u32 __fastcall appc32_stl_715af0(u32 c, u32 d, u32 a0, u32, u32, u32) { APPC_ENTER(32); Game32Env e; return uninit_copy_dw<2>(e, c, d, a0); }
extern "C" u32 __fastcall appc32_stl_542200(u32 c, u32 d, u32 a0, u32, u32, u32) { APPC_ENTER(33); Game32Env e; return uninit_copy_intbool_542200(e, c, d, a0); }
extern "C" u32 __fastcall appc32_stl_716c10(u32 c, u32 d, u32 a0, u32, u32, u32) { APPC_ENTER(34); Game32Env e; return uninit_fill_n<0, 2, 8>(e, c, d, a0); }
extern "C" u32 __fastcall appc32_stl_84f3e0(u32 c, u32 d, u32 a0, u32, u32, u32) { APPC_ENTER(35); Game32Env e; return uninit_fill_n<0, 2, 8>(e, c, d, a0); }
extern "C" u32 __fastcall appc32_stl_724900(u32 c, u32 d, u32 a0, u32, u32, u32) { APPC_ENTER(36); Game32Env e; return uninit_fill_n<1, 0, 6>(e, c, d, a0); }
extern "C" u32 __fastcall appc32_stl_801340(u32 c, u32 d, u32 a0, u32, u32, u32) { APPC_ENTER(37); Game32Env e; return uninit_fill_n<2, 5, 20>(e, c, d, a0); }
extern "C" u32 __fastcall appc32_stl_486be0(u32 c, u32 d, u32 a0, u32, u32, u32) { APPC_ENTER(38); Game32Env e; return uninit_fill_n<2, 6, 24>(e, c, d, a0); }
extern "C" u32 __fastcall appc32_stl_446ae0(u32 c, u32 d, u32 a0, u32, u32, u32) { APPC_ENTER(39); Game32Env e; return uninit_fill_pod32_446ae0(e, c, d, a0); }
extern "C" u32 __fastcall appc32_stl_457f00(u32, u32, u32 a0, u32 a1, u32 a2) { APPC_ENTER(40); Game32Env e; return uninit_fill_float_457f00(e, a0, a1, a2); }
extern "C" u32 __fastcall appc32_movcam_interp_init_78e370(u32 s, u32, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4) { APPC_ENTER(41); Game32Env e; return movcam_interp_init_78e370(e, s, a0, a1, a2, a3, a4); }
extern "C" u32 __fastcall appc32_command_record_init_7f1000(u32 s, u32, u32 a0, u32 a1) { APPC_ENTER(42); Game32Env e; return command_record_init_7f1000(e, s, a0, a1); }
extern "C" u32 __fastcall appc32_allocator_init_bins_bd1000(u32 s, u32) { APPC_ENTER(43); Game32Env e; return allocator_init_bins_bd1000(e, s); }
extern "C" void __fastcall appc32_release_timer_tick_9fa3a0(u32 s, u32, u32 dt) { APPC_ENTER(44); Game32Env e; if (pc_mode() == PC53) release_timer_tick_9fa3a0<double>(e, s, dt); else release_timer_tick_9fa3a0<float>(e, s, dt); }
extern "C" u32 __fastcall appc32_spawnref_on_released_8f8700(u32 s, u32, u32 o) { APPC_ENTER(45); Game32Env e; return spawnref_on_released_8f8700(e, s, o); }
extern "C" u32 __fastcall appc32_singleton_e19b8c_delete_714ff0(u32 s, u32, u32 f) { APPC_ENTER(46); Game32Env e; return singleton_e19b8c_delete_714ff0(e, s, f); }
extern "C" u32 __fastcall appc32_device_init_health_43f7b0(u32 s, u32) { APPC_ENTER(47); Game32Env e; return device_init_health_43f7b0(e, s); }
extern "C" void __fastcall appc32_keyframe_set_function_79c000(u32 s, u32, u32 src) { APPC_ENTER(48); Game32Env e; keyframe_set_function_79c000(e, s, src); }
extern "C" u32 __fastcall appc32_award_find_hint_68e450(u32 s, u32, u32 o, u32 k) { APPC_ENTER(49); Game32Env e; return award_find_hint_68e450(e, s, o, k); }
extern "C" void __fastcall appc32_powerup_init_from_msg_8e7930(u32 s, u32, u32 m) { APPC_ENTER(50); Game32Env e; powerup_init_from_msg_8e7930(e, s, m); }
extern "C" u32 __cdecl appc32_copy_backward_ref16_7c3320(u32 f, u32 l, u32 d) { APPC_ENTER(51); Game32Env e; return copy_backward_ref16_7c3320(e, f, l, d); }
extern "C" u32 __cdecl appc32_uninit_copy_vec16_697fd0(u32 f, u32 l, u32 d) { APPC_ENTER(52); Game32Env e; return uninit_copy_vec16_697fd0(e, f, l, d); }
extern "C" u32 __fastcall appc32_uninit_fill_strings_44db60(u32, u32, u32 d, u32 n, u32 v) { APPC_ENTER(53); Game32Env e; return uninit_fill_strings_44db60(e, d, n, v); }
extern "C" u32 __fastcall appc32_tree_init_7f8800(u32 s, u32) { APPC_ENTER(54); Game32Env e; return tree_init_7f8800(e, s); }
extern "C" u32 __fastcall appc32_tree_init_84f990(u32 s, u32, u32, u32) { APPC_ENTER(55); Game32Env e; return tree_init_84f990(e, s); }
extern "C" u32 __fastcall appc32_tree_init_8ebbb0(u32 s, u32) { APPC_ENTER(56); Game32Env e; return tree_init_8ebbb0(e, s); }
extern "C" void __fastcall appc32_typeinfo_3dobject_b74f90(u32 s, u32) { APPC_ENTER(57); Game32Env e; typeinfo_3dobject_b74f90(e, s); }
extern "C" void __fastcall appc32_typeinfo_convex_ccec00(u32, u32) { APPC_ENTER(58); Game32Env e; typeinfo_convex_ccec00(e); }
extern "C" void __fastcall appc32_typeinfo_memfile_cd8fc0(u32, u32) { APPC_ENTER(59); Game32Env e; typeinfo_memfile_cd8fc0(e); }
extern "C" u32 __fastcall appc32_weakhandle_pool_init_cd8a60(u32, u32) { APPC_ENTER(60); Game32Env e; return weakhandle_pool_init_cd8a60(e); }
extern "C" u32 __fastcall appc32_localenode_pool_init_cc8d30(u32, u32) { APPC_ENTER(61); Game32Env e; return localenode_pool_init_cc8d30(e); }
extern "C" u32 __fastcall appc32_langcatalog_reg_shutdown_cd2da0(u32, u32) { APPC_ENTER(62); Game32Env e; return langcatalog_reg_shutdown_cd2da0(e); }
// ------------------------------------------------------------------ site table for native-logic
// prolog = first whole instructions (>= 5 bytes, no relative operand) of bsp_vanilla.exe == bsp_hybrid.exe
// (tools/sites.py --emit). pop = exe `ret N`.
struct Appc32Site {
    int fn;
    u32 addr;
    u8 n;
    u8 prolog[11];
    u8 pop;
    void* entry;
    const char* name;
};
#define S_(fn, addr, pop, entry, name, n, ...) {fn, addr, n, {__VA_ARGS__}, pop, (void*)entry, name}
extern "C" const Appc32Site appc32_sites[] = {
// SITES-BEGIN
    S_(1, 0xBE2FA0, 0, appc32_jobpool_drain_be2fa0, "FrameJobPool_DrainAndWait", 8, 0x53, 0x55, 0x8B, 0x2D, 0x20, 0x22, 0xCE, 0x00),
    S_(2, 0xBE3020, 8, appc32_jobpool_enqueue_be3020, "FrameJobPool_Enqueue", 6, 0x8B, 0x41, 0x20, 0x8B, 0x51, 0x20),
    S_(3, 0xBF2CE0, 0, appc32_jobscope_enter_bf2ce0, "FrameJobScope_Enter", 5, 0x68, 0xE4, 0xDB, 0x09, 0x01),
    S_(4, 0xBF2CF0, 0, appc32_jobscope_leave_bf2cf0, "FrameJobScope_Leave", 5, 0x68, 0xE4, 0xDB, 0x09, 0x01),
    S_(5, 0xBECE70, 0, appc32_platform_runframe_bece70, "Win32Platform_RunFrame", 6, 0x56, 0x8B, 0xF1, 0x8B, 0x4E, 0x48),
    S_(6, 0x8E2560, 4, appc32_flagcloth_process_8e2560, "FlagCloth_ProcessFrame", 5, 0xD9, 0x44, 0x24, 0x04, 0x51),
    S_(7, 0x737870, 4, appc32_frame_hook_cloth_737870, "frame_hook_process_cloth", 5, 0xD9, 0x44, 0x24, 0x04, 0x51),
    S_(8, 0x530890, 8, appc32_timestamp_sub_530890, "Timestamp_Subtract", 7, 0x83, 0xEC, 0x08, 0x8B, 0x44, 0x24, 0x10),
    S_(9, 0xBEDB70, 4, appc32_timestamp_add_bedb70, "Timestamp_AddInPlace", 5, 0x8B, 0x44, 0x24, 0x04, 0x53),
    S_(10, 0xBEDC30, 0, appc32_frameclock_update_bedc30, "FrameClock_Update", 6, 0x83, 0xEC, 0x28, 0x56, 0x8B, 0xF1),
    S_(11, 0xBEDDC0, 0, appc32_frameclock_resume_beddc0, "FrameClock_Resume", 6, 0x83, 0xEC, 0x20, 0x56, 0x8B, 0xF1),
    S_(12, 0xBEE080, 4, appc32_frameclock_sample_bee080, "FrameClock_SampleRawTimestamp", 6, 0x83, 0xEC, 0x08, 0x56, 0x8B, 0xF1),
    S_(13, 0xBEDBD0, 0, appc32_frameclock_init_bedbd0, "FrameClock_Initialize", 6, 0x83, 0xEC, 0x08, 0x56, 0x8B, 0xF1),
    S_(14, 0xBEDFB0, 0, appc32_frameclock_construct_bedfb0, "FrameClock_Construct", 7, 0x6A, 0xFF, 0x68, 0x48, 0x75, 0xCC, 0x00),
    S_(15, 0x4C6E30, 4, appc32_game_scale_dt_4c6e30, "Game_ScaleFrameDelta", 5, 0x55, 0x8B, 0x6C, 0x24, 0x08),
    S_(16, 0xBE34D0, 0, appc32_profiler_endframe_be34d0, "Profiler_EndFrame", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(17, 0x53C510, 0, appc32_framestats_accumulate_53c510, "FrameStats_Accumulate", 9, 0x51, 0x56, 0x8B, 0xF1, 0xB9, 0x80, 0x8E, 0xE1, 0x00),
    S_(18, 0x956600, 4, appc32_unit_update_timers_956600, "UnitInstance_UpdateTimers", 7, 0x6A, 0xFF, 0x68, 0xE0, 0x8E, 0xCA, 0x00),
    S_(19, 0x447B80, 4, appc32_dynamics_update_447b80, "GameDynamicsList_UpdateFrame", 8, 0x6A, 0xFF, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(20, 0x419CC0, 0, appc32_singleton_sizedstoragepool_419cc0, "SizedStoragePool_GetSingleton", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(21, 0x4C1130, 0, appc32_singleton_framejobpool_4c1130, "FrameJobPool_GetSingleton", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(22, 0x4E1CA0, 0, appc32_singleton_awardtracker_4e1ca0, "AwardTracker_GetSingleton", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(23, 0x424C40, 0, appc32_singleton_gamesettings_424c40, "GameSettings_GetSingleton", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(24, 0x4C1E90, 0, appc32_singleton_profilehints_4c1e90, "ProfileHintsOwner_GetSingleton", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(25, 0x437F50, 0, appc32_singleton_vehicleclassreg_437f50, "VehicleClassRegistry_GetSingleton", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(26, 0x4A9890, 0, appc32_singleton_gameclassreg_4a9890, "GameClassRegistry_GetSingleton", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(27, 0x4DC200, 0, appc32_singleton_single_f8998c_4dc200, "GameSingleton_00f8998c_GetOrCreate", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(28, 0x42E740, 0, appc32_singleton_gametuning_42e740, "GameTuning_GetSingleton", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(29, 0x4C1C50, 0, appc32_singleton_single_f8aafc_4c1c50, "GameSingleton_00f8aafc_GetOrCreate", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(30, 0x415350, 0, appc32_singleton_lifetime_mgr_415350, "SingletonLifetime_GetManager", 7, 0x6A, 0xFF, 0x68, 0xDB, 0xE0, 0xC5, 0x00),
    S_(31, 0x555000, 16, appc32_stl_555000, "STL_UninitCopy_00555000", 6, 0x3B, 0xCA, 0x8B, 0x44, 0x24, 0x04),
    S_(32, 0x715AF0, 16, appc32_stl_715af0, "STL_UninitCopy8_00715af0", 6, 0x3B, 0xCA, 0x8B, 0x44, 0x24, 0x04),
    S_(33, 0x542200, 16, appc32_stl_542200, "TMPL_IntBoolPair_UninitCopy_00542200", 5, 0x8B, 0x44, 0x24, 0x04, 0x56),
    S_(34, 0x716C10, 16, appc32_stl_716c10, "STL_UninitFillN8_00716c10", 8, 0x85, 0xD2, 0x76, 0x25, 0x8B, 0x44, 0x24, 0x04),
    S_(35, 0x84F3E0, 16, appc32_stl_84f3e0, "STL_UninitializedFillN8_0084F3E0", 8, 0x85, 0xD2, 0x76, 0x25, 0x8B, 0x44, 0x24, 0x04),
    S_(36, 0x724900, 16, appc32_stl_724900, "STL_UninitFillN6_00724900", 8, 0x85, 0xD2, 0x76, 0x27, 0x8B, 0x44, 0x24, 0x04),
    S_(37, 0x801340, 16, appc32_stl_801340, "STL_UninitializedFillN20_00801340", 8, 0x85, 0xD2, 0x76, 0x2E, 0x8B, 0x44, 0x24, 0x04),
    S_(38, 0x486BE0, 16, appc32_stl_486be0, "STL_Pod18Range_UninitializedFillN_00486be0", 5, 0x85, 0xD2, 0x76, 0x3F, 0x56),
    S_(39, 0x446AE0, 16, appc32_stl_446ae0, "STL_Pod32Range_UninitializedFillN_00446AE0", 6, 0x85, 0xD2, 0x8B, 0xC1, 0x76, 0x26),
    S_(40, 0x457F00, 12, appc32_stl_457f00, "STL_FloatRange_UninitializedFill_00457F00", 5, 0x56, 0x8B, 0x74, 0x24, 0x0C),
    S_(41, 0x78E370, 20, appc32_movcam_interp_init_78e370, "MovCamInterpolator_Init", 6, 0xF3, 0x0F, 0x10, 0x44, 0x24, 0x08),
    S_(42, 0x7F1000, 8, appc32_command_record_init_7f1000, "CommandRecord_InitWithEntity", 6, 0x8B, 0xC1, 0x8B, 0x4C, 0x24, 0x04),
    S_(43, 0xBD1000, 0, appc32_allocator_init_bins_bd1000, "GameAllocator_InitBins", 10, 0x55, 0x56, 0x8B, 0xC1, 0x8D, 0x88, 0x04, 0x02, 0x20, 0x00),
    S_(44, 0x9FA3A0, 4, appc32_release_timer_tick_9fa3a0, "ReleaseTimer_Tick", 7, 0x56, 0x8B, 0xF1, 0x80, 0x7E, 0x0C, 0x00),
    S_(45, 0x8F8700, 4, appc32_spawnref_on_released_8f8700, "SpawnRefFrame_OnObservedReleased", 7, 0x8B, 0x44, 0x24, 0x04, 0x3B, 0x41, 0x14),
    S_(46, 0x714FF0, 4, appc32_singleton_e19b8c_delete_714ff0, "SingletonE19B8C_ScalarDelete", 5, 0xF6, 0x44, 0x24, 0x04, 0x01),
    S_(47, 0x43F7B0, 0, appc32_device_init_health_43f7b0, "DeviceEntity_InitHealthAndParts", 8, 0x56, 0x8B, 0xF1, 0xE8, 0x08, 0xC5, 0x43, 0x00),
    S_(48, 0x79C000, 4, appc32_keyframe_set_function_79c000, "KeyframeEvent_SetFunction", 6, 0x56, 0x57, 0x8B, 0x7C, 0x24, 0x0C),
    S_(49, 0x68E450, 8, appc32_award_find_hint_68e450, "AwardTracker_FindHintDefinition", 8, 0x83, 0xEC, 0x10, 0x53, 0x8B, 0x5C, 0x24, 0x1C),
    S_(50, 0x8E7930, 4, appc32_powerup_init_from_msg_8e7930, "PowerupItem_InitFromMessage67", 6, 0x56, 0x57, 0x8B, 0x7C, 0x24, 0x0C),
    S_(51, 0x7C3320, 0, appc32_copy_backward_ref16_7c3320, "STL_UninitCopy_007c3320", 5, 0x57, 0x8B, 0x7C, 0x24, 0x0C),
    S_(52, 0x697FD0, 0, appc32_uninit_copy_vec16_697fd0, "STL_UninitializedCopyVector16_00697fd0", 5, 0x53, 0x8B, 0x5C, 0x24, 0x0C),
    S_(53, 0x44DB60, 12, appc32_uninit_fill_strings_44db60, "STL_NativeStringRange_UninitializedFillN", 5, 0x51, 0x8B, 0x54, 0x24, 0x10),
    S_(54, 0x7F8800, 0, appc32_tree_init_7f8800, "STL_Tree_InitHead_007f8800", 8, 0x56, 0x8B, 0xF1, 0xE8, 0x38, 0xFD, 0xFF, 0xFF),
    S_(55, 0x84F990, 8, appc32_tree_init_84f990, "STL_Tree_Init_0084F990", 8, 0x56, 0x8B, 0xF1, 0xE8, 0xB8, 0xF9, 0xFF, 0xFF),
    S_(56, 0x8EBBB0, 0, appc32_tree_init_8ebbb0, "STL_PowerupClassMap_InitHead_008EBBB0", 8, 0x56, 0x8B, 0xF1, 0xE8, 0x98, 0xA0, 0xFF, 0xFF),
    S_(57, 0xB74F90, 0, appc32_typeinfo_3dobject_b74f90, "TypeInfo_Initialize3dObject", 7, 0x80, 0x3D, 0x30, 0x00, 0x09, 0x01, 0x00),
    S_(58, 0xCCEC00, 0, appc32_typeinfo_convex_ccec00, "InitializeConvexObject_00ccec00", 7, 0x80, 0x3D, 0x94, 0x9A, 0xE1, 0x00, 0x00),
    S_(59, 0xCD8FC0, 0, appc32_typeinfo_memfile_cd8fc0, "MemoryFileType_InitializeStatic", 7, 0x80, 0x3D, 0x94, 0xDB, 0x09, 0x01, 0x00),
    S_(60, 0xCD8A60, 0, appc32_weakhandle_pool_init_cd8a60, "WeakHandlePool_InitializeStatic", 5, 0xB9, 0x94, 0xCE, 0x09, 0x01),
    S_(61, 0xCC8D30, 0, appc32_localenode_pool_init_cc8d30, "LocaleNodePool_InitializeAndRegisterExit", 5, 0xB9, 0x8C, 0x76, 0xE1, 0x00),
    S_(62, 0xCD2DA0, 0, appc32_langcatalog_reg_shutdown_cd2da0, "LanguageCatalog_RegisterShutdown", 5, 0x68, 0xA0, 0xEE, 0xCD, 0x00),
// SITES-END
};
#undef S_
extern "C" const int appc32_nsites = (int)(sizeof(appc32_sites) / sizeof(appc32_sites[0]));

// ---- dcall DC_ENTRY rows (claude2 direct_calls_1312, generated by tools/gen_entry_rows.py; CHUA THU) ----
// 62 rows: {exe VA, the HookJmp target (exe-convention C entry), stack dwords, ret N, F_ST0 1 | F_CDECL 16}.
// A row counts only when the VA's E9 really reaches the entry (dcall_build); [direct_calls] default 0 = unused.
#include "../../x32common/include/dcall.h"
#if DCALL_ENABLE   // bsp_ultra only (CMakeLists.txt): module harnesses link without dcall.cpp
static const dcall::EntryRow kappc32_dc_rows[] = {
    {0x00BE2FA0u, (const void*)&appc32_jobpool_drain_be2fa0, 0, 0, 0u},
    {0x00BE3020u, (const void*)&appc32_jobpool_enqueue_be3020, 2, 8, 0u},
    {0x00BF2CE0u, (const void*)&appc32_jobscope_enter_bf2ce0, 0, 0, 0u},
    {0x00BF2CF0u, (const void*)&appc32_jobscope_leave_bf2cf0, 0, 0, 0u},
    {0x00BECE70u, (const void*)&appc32_platform_runframe_bece70, 0, 0, 0u},
    {0x008E2560u, (const void*)&appc32_flagcloth_process_8e2560, 1, 4, 0u},
    {0x00737870u, (const void*)&appc32_frame_hook_cloth_737870, 1, 4, 0u},
    {0x00530890u, (const void*)&appc32_timestamp_sub_530890, 2, 8, 0u},
    {0x00BEDB70u, (const void*)&appc32_timestamp_add_bedb70, 1, 4, 0u},
    {0x00BEDC30u, (const void*)&appc32_frameclock_update_bedc30, 0, 0, 0u},
    {0x00BEDDC0u, (const void*)&appc32_frameclock_resume_beddc0, 0, 0, 0u},
    {0x00BEE080u, (const void*)&appc32_frameclock_sample_bee080, 1, 4, 0u},
    {0x00BEDBD0u, (const void*)&appc32_frameclock_init_bedbd0, 0, 0, 0u},
    {0x00BEDFB0u, (const void*)&appc32_frameclock_construct_bedfb0, 0, 0, 0u},
    {0x004C6E30u, (const void*)&appc32_game_scale_dt_4c6e30, 1, 4, 0u},
    {0x00BE34D0u, (const void*)&appc32_profiler_endframe_be34d0, 0, 0, 0u},
    {0x0053C510u, (const void*)&appc32_framestats_accumulate_53c510, 0, 0, 0u},
    {0x00956600u, (const void*)&appc32_unit_update_timers_956600, 1, 4, 0u},
    {0x00447B80u, (const void*)&appc32_dynamics_update_447b80, 1, 4, 0u},
    {0x00419CC0u, (const void*)&appc32_singleton_sizedstoragepool_419cc0, 0, 0, 0u},
    {0x004C1130u, (const void*)&appc32_singleton_framejobpool_4c1130, 0, 0, 0u},
    {0x004E1CA0u, (const void*)&appc32_singleton_awardtracker_4e1ca0, 0, 0, 0u},
    {0x00424C40u, (const void*)&appc32_singleton_gamesettings_424c40, 0, 0, 0u},
    {0x004C1E90u, (const void*)&appc32_singleton_profilehints_4c1e90, 0, 0, 0u},
    {0x00437F50u, (const void*)&appc32_singleton_vehicleclassreg_437f50, 0, 0, 0u},
    {0x004A9890u, (const void*)&appc32_singleton_gameclassreg_4a9890, 0, 0, 0u},
    {0x004DC200u, (const void*)&appc32_singleton_single_f8998c_4dc200, 0, 0, 0u},
    {0x0042E740u, (const void*)&appc32_singleton_gametuning_42e740, 0, 0, 0u},
    {0x004C1C50u, (const void*)&appc32_singleton_single_f8aafc_4c1c50, 0, 0, 0u},
    {0x00415350u, (const void*)&appc32_singleton_lifetime_mgr_415350, 0, 0, 0u},
    {0x00555000u, (const void*)&appc32_stl_555000, 4, 16, 0u},
    {0x00715AF0u, (const void*)&appc32_stl_715af0, 4, 16, 0u},
    {0x00542200u, (const void*)&appc32_stl_542200, 4, 16, 0u},
    {0x00716C10u, (const void*)&appc32_stl_716c10, 4, 16, 0u},
    {0x0084F3E0u, (const void*)&appc32_stl_84f3e0, 4, 16, 0u},
    {0x00724900u, (const void*)&appc32_stl_724900, 4, 16, 0u},
    {0x00801340u, (const void*)&appc32_stl_801340, 4, 16, 0u},
    {0x00486BE0u, (const void*)&appc32_stl_486be0, 4, 16, 0u},
    {0x00446AE0u, (const void*)&appc32_stl_446ae0, 4, 16, 0u},
    {0x00457F00u, (const void*)&appc32_stl_457f00, 3, 12, 0u},
    {0x0078E370u, (const void*)&appc32_movcam_interp_init_78e370, 5, 20, 0u},
    {0x007F1000u, (const void*)&appc32_command_record_init_7f1000, 2, 8, 0u},
    {0x00BD1000u, (const void*)&appc32_allocator_init_bins_bd1000, 0, 0, 0u},
    {0x009FA3A0u, (const void*)&appc32_release_timer_tick_9fa3a0, 1, 4, 0u},
    {0x008F8700u, (const void*)&appc32_spawnref_on_released_8f8700, 1, 4, 0u},
    {0x00714FF0u, (const void*)&appc32_singleton_e19b8c_delete_714ff0, 1, 4, 0u},
    {0x0043F7B0u, (const void*)&appc32_device_init_health_43f7b0, 0, 0, 0u},
    {0x0079C000u, (const void*)&appc32_keyframe_set_function_79c000, 1, 4, 0u},
    {0x0068E450u, (const void*)&appc32_award_find_hint_68e450, 2, 8, 0u},
    {0x008E7930u, (const void*)&appc32_powerup_init_from_msg_8e7930, 1, 4, 0u},
    {0x007C3320u, (const void*)&appc32_copy_backward_ref16_7c3320, 3, 0, dcall::F_CDECL},
    {0x00697FD0u, (const void*)&appc32_uninit_copy_vec16_697fd0, 3, 0, dcall::F_CDECL},
    {0x0044DB60u, (const void*)&appc32_uninit_fill_strings_44db60, 3, 12, 0u},
    {0x007F8800u, (const void*)&appc32_tree_init_7f8800, 0, 0, 0u},
    {0x0084F990u, (const void*)&appc32_tree_init_84f990, 2, 8, 0u},
    {0x008EBBB0u, (const void*)&appc32_tree_init_8ebbb0, 0, 0, 0u},
    {0x00B74F90u, (const void*)&appc32_typeinfo_3dobject_b74f90, 0, 0, 0u},
    {0x00CCEC00u, (const void*)&appc32_typeinfo_convex_ccec00, 0, 0, 0u},
    {0x00CD8FC0u, (const void*)&appc32_typeinfo_memfile_cd8fc0, 0, 0, 0u},
    {0x00CD8A60u, (const void*)&appc32_weakhandle_pool_init_cd8a60, 0, 0, 0u},
    {0x00CC8D30u, (const void*)&appc32_localenode_pool_init_cc8d30, 0, 0, 0u},
    {0x00CD2DA0u, (const void*)&appc32_langcatalog_reg_shutdown_cd2da0, 0, 0, 0u},
};
extern "C" void __cdecl appc32_dcall_register() {
    dcall_add_entry(dcall::M_APP_CORE, kappc32_dc_rows, (int)(sizeof(kappc32_dc_rows) / sizeof(kappc32_dc_rows[0])));
}
#endif  // DCALL_ENABLE
#endif
