// aup_game32.cpp - x86 adapter of the audio port for bsp_ultra.dll (port_audio_1211, 11/12/2026). CHUA GHEP, CHUA THU GAME.
//
// One entry per exe function with the exe calling convention: thiscall -> __fastcall(ecx = self, edx = junk, stack
// args), so MSVC emits exactly `ret 4*nstack` (decorated @entry@(8+4*nstack)); test/run_aup.py --abi reads the
// decorations from aup_game32.obj and checks them against the exe `ret N` (capstone) and the harness case `pop`.
// Precision (coordinator rule 11/12): every entry reads the caller's x87 control word (fnstcw) and runs the port under
// PcScope(PC24 | PC53). The port is SSE2 (template R = float | double); children / FMOD stay in the exe at the caller CW.
// Replace only (no shadow): every function has side effects through FMOD imports or vcalls.
// native-logic: [audio_port] replace=0 (default) -> install nothing; replace=1 -> for each aup32_sites[] row whose bit
// is set in aup_enable_mask (default all rows), memcmp(addr, prolog, n) then HookJmp(addr, entry). See HOOK_NOTES.md.
#if defined(_M_IX86)
#include <intrin.h>
#include "aup_sound2.h"
#include "aup_sound3.h"
#include "aup_sound5.h"
#include "../../../shared/ipc/lift_counter.h"   // plain call counters (BSP_LIFT_PLAIN_COUNTER), L 13/12
using namespace aup;

extern "C" {
volatile unsigned long long aup_enable_mask = ~0ull;   // bit fn (aup_call id 0..63): 1 = row may be installed
volatile unsigned long long aup_enable_mask_hi = ~0ull; // bit fn - 64 (ids 64..127, turn 3)
volatile long aup32_calls[128];                        // entries per fn (report)
volatile long aup32_pc53[128];                         // ... of which from a PC53 thread
}

namespace {
inline int EnterPc(int fn) {
    const unsigned b = pc_bits_now();
    ::lift_bridge::Count(&aup32_calls[fn]);
    if (b) ::lift_bridge::Count(&aup32_pc53[fn]);
    return b ? PC53 : PC24;
}
}  // namespace

#define AUP_ENTER(fn) PcScope pcs_(EnterPc(fn))

// ------------------------------------------------------------------ channel (2D) / instance
extern "C" u32 __fastcall aup32_channel_is_completed_a799b0(u32 s, u32) { AUP_ENTER(1); Game32Env e; return channel_is_completed_a799b0(e, s); }
extern "C" u32 __fastcall aup32_channel_is_nonvirtual_a7a630(u32 s, u32) { AUP_ENTER(2); Game32Env e; return channel_is_nonvirtual_a7a630(e, s); }
extern "C" u32 __fastcall aup32_channel_refresh_ended_a7a660(u32 s, u32) { AUP_ENTER(3); Game32Env e; return channel_refresh_ended_a7a660(e, s); }
extern "C" void __fastcall aup32_scale_volume_a79880(u32 s, u32, u32 f) { AUP_ENTER(4); Game32Env e; scale_volume_a79880(e, s, f); }
extern "C" float __fastcall aup32_mixed_volume_a7aaa0(u32 s, u32) { AUP_ENTER(5); Game32Env e; return mixed_volume_a7aaa0(e, s); }
extern "C" void __fastcall aup32_advance_fade_a7a2e0(u32 s, u32, u32 dt) { AUP_ENTER(6); Game32Env e; advance_fade_a7a2e0(e, s, dt); }
extern "C" u32 __fastcall aup32_select_distance_band_a79a40(u32 s, u32, u32 d) { AUP_ENTER(7); Game32Env e; return select_distance_band_a79a40(e, s, d); }
extern "C" u32 __fastcall aup32_type_listener_group_a7ba40(u32 s, u32, u32 t) { AUP_ENTER(8); Game32Env e; return type_listener_group_a7ba40(e, s, t); }
extern "C" u32 __fastcall aup32_listener_find_index_a7ae00(u32 s, u32, u32 nm) { AUP_ENTER(9); Game32Env e; return listener_find_index_a7ae00(e, s, nm); }
extern "C" void __fastcall aup32_set_listener_environment_a7b710(u32 s, u32, u32 nm) { AUP_ENTER(10); Game32Env e; set_listener_environment_a7b710(e, s, nm); }
extern "C" void __fastcall aup32_channel_create_paused_a7a4c0(u32 s, u32) { AUP_ENTER(11); Game32Env e; channel_create_paused_a7a4c0(e, s); }
extern "C" void __fastcall aup32_channel_request_stop_a7a570(u32 s, u32, u32 now) { AUP_ENTER(12); Game32Env e; channel_request_stop_a7a570(e, s, now); }
extern "C" void __fastcall aup32_channel_update_a7af10(u32 s, u32, u32 dt, u32 lis) { AUP_ENTER(13); Game32Env e; channel_update_a7af10(e, s, dt, lis); }
extern "C" void __fastcall aup32_retained_update_ramp_a7b520(u32 s, u32, u32 dt, u32 lis) { AUP_ENTER(14); Game32Env e; retained_update_ramp_a7b520(e, s, dt, lis); }
extern "C" void __fastcall aup32_retained_update_scaled_ramp_a7b5d0(u32 s, u32, u32 dt, u32 lis) { AUP_ENTER(15); Game32Env e; retained_update_scaled_ramp_a7b5d0(e, s, dt, lis); }
extern "C" void __fastcall aup32_retained_update_nonpositive_a7b690(u32 s, u32, u32 dt, u32 lis) { AUP_ENTER(16); Game32Env e; retained_update_nonpositive_a7b690(e, s, dt, lis); }
// ------------------------------------------------------------------ spatial channel / event
extern "C" void __fastcall aup32_spatial_channel_set_attributes_a8a290(u32 s, u32, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) { AUP_ENTER(17); Game32Env e; const u32 a[6] = {a0, a1, a2, a3, a4, a5}; spatial_channel_set_attributes_a8a290(e, s, a); }
extern "C" void __fastcall aup32_spatial_event_set_attributes_a89120(u32 s, u32, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5) { AUP_ENTER(18); Game32Env e; const u32 a[6] = {a0, a1, a2, a3, a4, a5}; spatial_event_set_attributes_a89120(e, s, a); }
extern "C" void __fastcall aup32_spatial_channel_update_a8a480(u32 s, u32, u32 dt, u32 lis) { AUP_ENTER(19); Game32Env e; spatial_channel_update_a8a480(e, s, dt, lis); }
extern "C" u32 __fastcall aup32_spatial_event_is_complete_a88ba0(u32 s, u32) { AUP_ENTER(20); Game32Env e; return spatial_event_is_complete_a88ba0(e, s); }
extern "C" u32 __fastcall aup32_spatial_event_refresh_ended_a89340(u32 s, u32) { AUP_ENTER(21); Game32Env e; return spatial_event_refresh_ended_a89340(e, s); }
extern "C" u32 __fastcall aup32_normalize_velocity_a88ff0(u32 s, u32, u32 out) { AUP_ENTER(22); Game32Env e; return normalize_velocity_a88ff0(e, s, out); }
extern "C" u32 __fastcall aup32_event_find_parameter_a896e0(u32 s, u32, u32 out, u32 nm) { AUP_ENTER(23); Game32Env e; return event_find_parameter_a896e0(e, s, out, nm); }
extern "C" void __fastcall aup32_event_set_parameter_a89b80(u32 s, u32, u32 i, u32 v) { AUP_ENTER(24); Game32Env e; event_set_parameter_a89b80(e, s, i, v); }
extern "C" void __fastcall aup32_event_update_parameters_a89560(u32 s, u32) { AUP_ENTER(25); Game32Env e; event_update_parameters_a89560(e, s); }
extern "C" void __fastcall aup32_event_stop_a89170(u32 s, u32, u32 now) { AUP_ENTER(26); Game32Env e; event_stop_a89170(e, s, now); }
extern "C" void __fastcall aup32_spatial_event_update_a89770(u32 s, u32, u32 dt, u32 lis) { AUP_ENTER(27); Game32Env e; spatial_event_update_a89770(e, s, dt, lis); }
// ------------------------------------------------------------------ system / manager
extern "C" void __fastcall aup32_sound_system_update_a87bf0(u32 s, u32, u32 a0, u32 f0, u32 f1, u32 f2) { AUP_ENTER(28); Game32Env e; sound_system_update_a87bf0(e, s, a0, f0, f1, f2); }
extern "C" void __fastcall aup32_set_class_paused_a7f890(u32 s, u32, u32 i, u32 p) { AUP_ENTER(29); Game32Env e; set_class_paused_a7f890(e, s, i, p); }
// ------------------------------------------------------------------ turn 2: frame update / life cycle
extern "C" void __fastcall aup32_update_base_a7e630(u32 s, u32, u32 a0, u32 f0, u32 f1, u32 f2) { AUP_ENTER(30); Game32Env e; update_base_a7e630(e, s, a0, f0, f1, f2); }
extern "C" void __fastcall aup32_run_job_4bbd00(u32 s, u32, u32 j) { AUP_ENTER(31); Game32Env e; run_job_4bbd00(e, s, j); }
extern "C" void __fastcall aup32_get_sound_listener_68a670(u32 s, u32, u32 m, u32 v) { AUP_ENTER(32); Game32Env e; get_sound_listener_68a670(e, s, m, v); }
extern "C" u32 __fastcall aup32_default_get_vector_a7bed0(u32 s, u32, u32 o) { AUP_ENTER(33); Game32Env e; return default_get_vector_a7bed0(e, s, o); }
extern "C" void __fastcall aup32_event_create_and_start_a894e0(u32 s, u32) { AUP_ENTER(34); Game32Env e; event_create_and_start_a894e0(e, s); }
extern "C" void __fastcall aup32_event_destruct_a89c80(u32 s, u32) { AUP_ENTER(35); Game32Env e; event_destruct_a89c80(e, s); }
extern "C" u32 __fastcall aup32_spatial_event_sdd_a89ee0(u32 s, u32, u32 f) { AUP_ENTER(36); Game32Env e; return spatial_event_sdd_a89ee0(e, s, f); }
extern "C" void __fastcall aup32_instance_destruct_a7bd90(u32 s, u32) { AUP_ENTER(37); Game32Env e; instance_destruct_a7bd90(e, s); }
extern "C" u32 __fastcall aup32_retained_sdd_a7dc70(u32 s, u32, u32 f) { AUP_ENTER(38); Game32Env e; return retained_sdd_a7dc70(e, s, f); }
extern "C" u32 __fastcall aup32_create_tracked_sound_a7e490(u32 s, u32, u32 o, u32 smp, u32 a, u32 b, u32 c) { AUP_ENTER(39); Game32Env e; return create_tracked_sound_a7e490(e, s, o, smp, a, b, c); }
extern "C" u32 __fastcall aup32_instance_construct_a7c480(u32 s, u32, u32 smp, u32 pc, u32 t, u32 r) { AUP_ENTER(40); Game32Env e; return instance_construct_a7c480(e, s, smp, pc, t, r); }

// ------------------------------------------------------------------ turn 2 part 3: DSP / channel group / sample helpers
extern "C" void __fastcall aup32_dsps_resize_a7a980(u32 s, u32, u32 n) { AUP_ENTER(41); Game32Env e; dsps_resize_a7a980(e, s, n); }
extern "C" void __fastcall aup32_group_destroy_storage_a7bfe0(u32 s, u32) { AUP_ENTER(42); Game32Env e; group_destroy_storage_a7bfe0(e, s); }
extern "C" void __fastcall aup32_configure_system_dsps_a7e0d0(u32 s, u32, u32 t) { AUP_ENTER(43); Game32Env e; configure_system_dsps_a7e0d0(e, s, t); }
extern "C" void __fastcall aup32_configure_channel_group_a7de10(u32 s, u32, u32 g, u32 n, u32 t) { AUP_ENTER(44); Game32Env e; configure_channel_group_a7de10(e, s, g, n, t); }
extern "C" u32 __fastcall aup32_allocate_sample_a85440(u32 s, u32, u32 a) { AUP_ENTER(45); Game32Env e; return allocate_sample_a85440(e, s, a); }
extern "C" u32 __fastcall aup32_tree_allocate_nodes_a81d10(u32 n, u32) { AUP_ENTER(46); Game32Env e; return tree_allocate_nodes_a81d10(e, n); }
extern "C" u32 __fastcall aup32_tree_rotate_right_a819c0(u32 s, u32, u32 node) { AUP_ENTER(47); Game32Env e; return tree_rotate_right_a819c0(e, s, node); }
extern "C" u32 __fastcall aup32_tree_predecrement_a823c0(u32 s, u32) { AUP_ENTER(48); Game32Env e; return tree_predecrement_a823c0(e, s); }
extern "C" u32 __fastcall aup32_tree_construct_node_a83700(u32 s, u32, u32 l, u32 p, u32 r, u32 k, u32 c) { AUP_ENTER(49); Game32Env e; return tree_construct_node_a83700(e, s, l, p, r, k, c); }
extern "C" void __fastcall aup32_event_params_reserve_a893d0(u32 s, u32, u32 n) { AUP_ENTER(50); Game32Env e; event_params_reserve_a893d0(e, s, n); }
extern "C" void __fastcall aup32_class_table_reserve_a7bbe0(u32 s, u32, u32 n) { AUP_ENTER(51); Game32Env e; class_table_reserve_a7bbe0(e, s, n); }
extern "C" void __fastcall aup32_read_event_parameters_a828b0(u32 s, u32) { AUP_ENTER(52); Game32Env e; read_event_parameters_a828b0(e, s); }
extern "C" void __fastcall aup32_sample_params_resize_93f950(u32 s, u32, u32 n) { AUP_ENTER(53); Game32Env e; sample_params_resize_93f950(e, s, n); }
extern "C" void __fastcall aup32_load_event_group_a83850(u32 s, u32) { AUP_ENTER(54); Game32Env e; load_event_group_a83850(e, s); }

// ------------------------------------------------------------------ turn 3: SoundSystem / sample / small sound helpers (aup_sound4.h)
struct AupDesc48 { u32 w[18]; };   // SoundSample descriptor passed BY VALUE (0x48 bytes, ret 0x48): &d = caller's stack copy
extern "C" void __fastcall aup32_close_a7e240(u32 s, u32) { AUP_ENTER(55); Game32Env e; close_a7e240(e, s); }
extern "C" void __fastcall aup32_set_retained_channel_a7f2f0(u32 s, u32, u32 r, u32 k) { AUP_ENTER(56); Game32Env e; set_retained_channel_a7f2f0(e, s, r, k); }
extern "C" void __fastcall aup32_push_pop_speech_duck_a7d120(u32 s, u32, u32 p) { AUP_ENTER(57); Game32Env e; push_pop_speech_duck_a7d120(e, s, p); }
extern "C" void __fastcall aup32_apply_settings_a83120(u32 s, u32, AupDesc48 d) { AUP_ENTER(58); Game32Env e; apply_settings_a83120(e, s, (u32)(uintptr_t)&d); }
extern "C" u32 __fastcall aup32_acquire_by_name_a83fd0(u32 s, u32, u32 o, u32 n) { AUP_ENTER(59); Game32Env e; return acquire_by_name_a83fd0(e, s, o, n); }
extern "C" u32 __fastcall aup32_find_distance_type_a7ec60(u32 s, u32, u32 t, u32 b) { AUP_ENTER(60); Game32Env e; return find_distance_type_a7ec60(e, s, t, b); }
extern "C" u32 __fastcall aup32_sample_construct_a84d70(u32 s, u32, u32 n) { AUP_ENTER(61); Game32Env e; return sample_construct_a84d70(e, s, n); }
extern "C" u32 __fastcall aup32_create_configured_dsp_a7c740(u32 s, u32, u32 c) { AUP_ENTER(62); Game32Env e; return create_configured_dsp_a7c740(e, s, c); }
extern "C" void __fastcall aup32_retained_src_destruct_4c7fa0(u32 s, u32) { AUP_ENTER(63); Game32Env e; retained_src_destruct_4c7fa0(e, s); }
extern "C" void __fastcall aup32_record_set_destruct_4c9870(u32 s, u32) { AUP_ENTER(64); Game32Env e; record_set_destruct_4c9870(e, s); }
extern "C" u32 __fastcall aup32_request_queue_singleton_4c1b90(u32 s, u32) { AUP_ENTER(65); Game32Env e; return request_queue_singleton_4c1b90(e, s); }
extern "C" u32 __fastcall aup32_overlay_compare_93f4b0(u32, u32) { AUP_ENTER(66); const u32* a = (const u32*)_AddressOfReturnAddress() + 1; Game32Env e; return overlay_compare_93f4b0(e, a[0], a[1], a[2]); }
extern "C" u32 __fastcall aup32_ds_enum_first_98d360(u32, u32, u32 g, u32 d, u32 m, u32 c) { AUP_ENTER(67); Game32Env e; return ds_enum_first_98d360(e, g, d, m, c); }
extern "C" void __fastcall aup32_request_queue_apply_941140(u32 s, u32) { AUP_ENTER(68); Game32Env e; request_queue_apply_941140(e, s); }
// ------------------------------------------------------------------ turn 3: dialogue / options / warnings (aup_sound5.h)
extern "C" u32 __fastcall aup32_voice_slot_poll_7027b0(u32 s, u32) { AUP_ENTER(69); Game32Env e; return voice_slot_poll_7027b0(e, s); }
extern "C" void __fastcall aup32_voice_slot_destroy_5b7fc0(u32 s, u32) { AUP_ENTER(70); Game32Env e; voice_slot_destroy_5b7fc0(e, s); }
extern "C" u32 __fastcall aup32_voice_slot_construct_702cc0(u32 s, u32, u32 c, u32 x) { AUP_ENTER(71); Game32Env e; return voice_slot_construct_702cc0(e, s, c, x); }
extern "C" u32 __fastcall aup32_voice_poll_scheduled_5b9420(u32 s, u32) { AUP_ENTER(72); Game32Env e; return voice_poll_scheduled_5b9420(e, s); }
extern "C" void __fastcall aup32_voice_update_fade_5b8c30(u32 s, u32, u32 dt) { AUP_ENTER(73); Game32Env e; voice_update_fade_5b8c30(e, s, dt); }
extern "C" void __fastcall aup32_voice_play_line_5bbc10(u32 s, u32, u32 a, u32 b, u32 c) { AUP_ENTER(74); Game32Env e; voice_play_line_5bbc10(e, s, a, b, c); }
extern "C" u32 __fastcall aup32_voice_update_5bc640(u32 s, u32, u32 dt) { AUP_ENTER(75); Game32Env e; return voice_update_5bc640(e, s, dt); }
extern "C" u32 __fastcall aup32_voice_line_advance_5b91e0(u32 s, u32) { AUP_ENTER(76); Game32Env e; return voice_line_advance_5b91e0(e, s); }
extern "C" u32 __fastcall aup32_voice_timed_sequence_5bbf10(u32 s, u32, u32 dt) { AUP_ENTER(77); Game32Env e; return voice_timed_sequence_5bbf10(e, s, dt); }
extern "C" void __fastcall aup32_panel_request_voice_4483f0(u32 s, u32, u32 a, u32 b, u32 c) { AUP_ENTER(78); Game32Env e; panel_request_voice_4483f0(e, s, a, b, c); }
extern "C" void __fastcall aup32_voice_panel_hide_row_5b6910(u32 s, u32, u32 i, u32, u32, u32) { AUP_ENTER(79); Game32Env e; voice_panel_hide_row_5b6910(e, s, i); }
extern "C" void __fastcall aup32_options_refresh_audio_5f4fa0(u32 s, u32) { AUP_ENTER(80); Game32Env e; options_refresh_audio_5f4fa0(e, s); }
extern "C" void __fastcall aup32_options_build_audio_5f59f0(u32 s, u32) { AUP_ENTER(81); Game32Env e; options_build_audio_5f59f0(e, s); }
extern "C" void __fastcall aup32_support_close_sound_65faa0(u32 s, u32) { AUP_ENTER(82); Game32Env e; support_close_sound_65faa0(e, s); }
extern "C" void __fastcall aup32_settings_apply_audio_8d5430(u32 s, u32) { AUP_ENTER(83); Game32Env e; settings_apply_audio_8d5430(e, s); }
extern "C" void __fastcall aup32_warning_resolve_keys_97d650(u32 s, u32, u32 n, u32 u) { AUP_ENTER(84); Game32Env e; warning_resolve_keys_97d650(e, s, n, u); }
extern "C" u32 __fastcall aup32_pick_sound_key_97dc80(u32 s, u32, u32 o, u32 l, u32 u) { AUP_ENTER(85); Game32Env e; return pick_sound_key_97dc80(e, s, o, l, u); }
extern "C" void __fastcall aup32_warning_dispatch_music_985c50(u32 s, u32, u32 n) { AUP_ENTER(86); Game32Env e; warning_dispatch_music_985c50(e, s, n); }

// ------------------------------------------------------------------ site table (prolog = whole insns >= 5 bytes from
// bsp_vanilla.exe, identical in bsp_hybrid.exe; tools/sites.py). S_(fn, addr, pop, entry, name, n, prolog bytes)
struct AupSite {
    int fn;
    u32 addr;
    int pop;
    void* entry;
    const char* name;
    int n;
    unsigned char prolog[12];
};
#define S_(fn, addr, pop, entry, name, n, ...) {fn, addr, pop, (void*)&entry, name, n, {__VA_ARGS__}}
extern "C" const AupSite aup32_sites[] = {
#include "aup_sites.inc"
};
extern "C" const int aup32_nsites = (int)(sizeof(aup32_sites) / sizeof(aup32_sites[0]));

// ---- dcall DC_ENTRY rows (claude2 direct_calls_1312, generated by tools/gen_entry_rows.py; CHUA THU) ----
// 83 rows: {exe VA, the HookJmp target (exe-convention C entry), stack dwords, ret N, F_ST0 1 | F_CDECL 16}.
// A row counts only when the VA's E9 really reaches the entry (dcall_build); [direct_calls] default 0 = unused.
#include "../../x32common/include/dcall.h"
#if DCALL_ENABLE   // bsp_ultra only (CMakeLists.txt): module harnesses link without dcall.cpp
static constexpr dcall::EntryRow kaup32_dc_rows[] = {
    {::game::exe::fn::sound::BSP_SoundChannel_IsCompleted, (const void*)&aup32_channel_is_completed_a799b0, 0, 0, 0u},
    {::game::exe::fn::sound::BSP_SpatialSoundEvent_IsComplete, (const void*)&aup32_spatial_event_is_complete_a88ba0, 0, 0, 0u},
    {::game::exe::fn::sound::BSP_SoundChannel_IsNonvirtual, (const void*)&aup32_channel_is_nonvirtual_a7a630, 0, 0, 0u},
    {::game::exe::fn::sound::BSP_SoundChannel_RefreshEnded, (const void*)&aup32_channel_refresh_ended_a7a660, 0, 0, 0u},
    {::game::exe::fn::sound::BSP_SpatialSoundEvent_RefreshEnded, (const void*)&aup32_spatial_event_refresh_ended_a89340, 0, 0, 0u},
    {::game::exe::fn::sound::BSP_SoundInstance_ScaleVolume, (const void*)&aup32_scale_volume_a79880, 1, 4, 0u},
    {::game::exe::fn::sound::BSP_SoundInstance_GetMixedVolume, (const void*)&aup32_mixed_volume_a7aaa0, 0, 0, dcall::F_ST0},
    {::game::exe::fn::sound::BSP_SoundInstance_AdvanceFade, (const void*)&aup32_advance_fade_a7a2e0, 1, 4, 0u},
    {::game::exe::fn::sound::BSP_SoundSystem_SelectDistanceBand, (const void*)&aup32_select_distance_band_a79a40, 1, 4, 0u},
    {::game::exe::fn::sound::BSP_SoundSystem_GetTypeListenerGroup, (const void*)&aup32_type_listener_group_a7ba40, 1, 4, 0u},
    {::game::exe::fn::sound::BSP_SoundListenerTable_FindIndexOrZero, (const void*)&aup32_listener_find_index_a7ae00, 1, 4, 0u},
    {::game::exe::fn::sound::BSP_SoundManager_SetListenerEnvironment, (const void*)&aup32_set_listener_environment_a7b710, 1, 4, 0u},
    {::game::exe::fn::sound::BSP_SoundChannel_CreatePaused, (const void*)&aup32_channel_create_paused_a7a4c0, 0, 0, 0u},
    {::game::exe::fn::sound::SoundChannel_RequestStop, (const void*)&aup32_channel_request_stop_a7a570, 1, 4, 0u},
    {::game::exe::fn::sound::BSP_SoundEvent_Stop, (const void*)&aup32_event_stop_a89170, 1, 4, 0u},
    {::game::exe::fn::sound::SoundChannel_Update, (const void*)&aup32_channel_update_a7af10, 2, 8, 0u},
    {::game::exe::fn::sound::BSP_RetainedSoundChannel_UpdateRamp, (const void*)&aup32_retained_update_ramp_a7b520, 2, 8, 0u},
    {::game::exe::fn::sound::BSP_RetainedSoundChannel_UpdateScaledRamp, (const void*)&aup32_retained_update_scaled_ramp_a7b5d0, 2, 8, 0u},
    {::game::exe::fn::sound::BSP_RetainedSoundChannel_UpdateNonpositive, (const void*)&aup32_retained_update_nonpositive_a7b690, 2, 8, 0u},
    {::game::exe::fn::sound::BSP_SpatialSoundChannel_SetAttributes, (const void*)&aup32_spatial_channel_set_attributes_a8a290, 6, 24, 0u},
    {::game::exe::fn::sound::BSP_SpatialSoundEvent_SetAttributes, (const void*)&aup32_spatial_event_set_attributes_a89120, 6, 24, 0u},
    {::game::exe::fn::sound::BSP_SpatialSoundChannel_Update, (const void*)&aup32_spatial_channel_update_a8a480, 2, 8, 0u},
    {::game::exe::fn::sound::BSP_SpatialSoundEvent_Update, (const void*)&aup32_spatial_event_update_a89770, 2, 8, 0u},
    {::game::exe::fn::sound::BSP_SoundVector_NormalizeVelocity, (const void*)&aup32_normalize_velocity_a88ff0, 1, 4, 0u},
    {::game::exe::fn::sound::BSP_SoundEvent_FindParameter, (const void*)&aup32_event_find_parameter_a896e0, 2, 8, 0u},
    {::game::exe::fn::sound::BSP_SoundEvent_SetParameter, (const void*)&aup32_event_set_parameter_a89b80, 2, 8, 0u},
    {::game::exe::fn::sound::BSP_SoundEvent_UpdateParameters, (const void*)&aup32_event_update_parameters_a89560, 0, 0, 0u},
    {::game::exe::fn::sound::BSP_SoundSystem_Update, (const void*)&aup32_sound_system_update_a87bf0, 4, 16, 0u},
    {::game::exe::fn::mission::pauseSoundClass, (const void*)&aup32_set_class_paused_a7f890, 2, 8, 0u},
    {::game::exe::fn::sound::BSP_SoundSystem_UpdateBase, (const void*)&aup32_update_base_a7e630, 4, 16, 0u},
    {::game::exe::fn::gameInterface::getSoundListener, (const void*)&aup32_get_sound_listener_68a670, 2, 8, 0u},
    {::game::exe::fn::sound::BSP_SoundFrame_RunJob, (const void*)&aup32_run_job_4bbd00, 1, 4, 0u},
    {::game::exe::fn::sound::BSP_SoundInstance_DefaultGetVector, (const void*)&aup32_default_get_vector_a7bed0, 1, 4, 0u},
    {::game::exe::fn::sound::BSP_SoundEvent_CreateAndStart, (const void*)&aup32_event_create_and_start_a894e0, 0, 0, 0u},
    {::game::exe::fn::sound::BSP_SoundInstance_Destruct, (const void*)&aup32_instance_destruct_a7bd90, 0, 0, 0u},
    {::game::exe::fn::sound::BSP_SoundEvent_Destruct, (const void*)&aup32_event_destruct_a89c80, 0, 0, 0u},
    {::game::exe::fn::sound::BSP_RetainedSoundChannel_ScalarDeleteScaledAir, (const void*)&aup32_retained_sdd_a7dc70, 1, 4, 0u},
    {::game::exe::fn::sound::BSP_SoundInstance_Construct, (const void*)&aup32_instance_construct_a7c480, 4, 16, 0u},
    {::game::exe::fn::sound::BSP_SoundManager_CreateTrackedSound, (const void*)&aup32_create_tracked_sound_a7e490, 5, 20, 0u},
    {::game::exe::fn::sound::BSP_SoundSystemDsps_Resize_Provisional, (const void*)&aup32_dsps_resize_a7a980, 1, 4, 0u},
    {::game::exe::fn::sound::BSP_SoundConfiguredGroup_DestroyStorage, (const void*)&aup32_group_destroy_storage_a7bfe0, 0, 0, 0u},
    {::game::exe::fn::sound::BSP_SoundSystem_ConfigureSystemDsps, (const void*)&aup32_configure_system_dsps_a7e0d0, 1, 4, 0u},
    {::game::exe::fn::sound::BSP_SoundSystem_ConfigureChannelGroup, (const void*)&aup32_configure_channel_group_a7de10, 3, 12, 0u},
    {::game::exe::fn::sound::BSP_SoundSampleCache_AllocateSample, (const void*)&aup32_allocate_sample_a85440, 1, 4, 0u},
    {::game::exe::fn::sound::STL_SoundSampleTree_AllocateNodes, (const void*)&aup32_tree_allocate_nodes_a81d10, 0, 0, 0u},
    {::game::exe::fn::sound::STL_SoundSampleTree_RotateRight, (const void*)&aup32_tree_rotate_right_a819c0, 1, 4, 0u},
    {::game::exe::fn::sound::STL_SoundSampleTree_ConstructNode, (const void*)&aup32_tree_construct_node_a83700, 5, 20, 0u},
    {::game::exe::fn::sound::BSP_SoundEventParameters_Reserve, (const void*)&aup32_event_params_reserve_a893d0, 1, 4, 0u},
    {::game::exe::fn::sound::BSP_SoundClassTable_Reserve, (const void*)&aup32_class_table_reserve_a7bbe0, 1, 4, 0u},
    {::game::exe::fn::sound::BSP_SoundSampleParameters_Resize, (const void*)&aup32_sample_params_resize_93f950, 1, 4, 0u},
    {::game::exe::fn::sound::SoundSample_ReadEventParameters, (const void*)&aup32_read_event_parameters_a828b0, 0, 0, 0u},
    {::game::exe::fn::sound::BSP_SoundSample_LoadEventGroup, (const void*)&aup32_load_event_group_a83850, 0, 0, 0u},
    {::game::exe::fn::sound::BSP_SoundSystem_Close, (const void*)&aup32_close_a7e240, 0, 0, 0u},
    {::game::exe::fn::sound::BSP_SoundSystem_SetRetainedChannel, (const void*)&aup32_set_retained_channel_a7f2f0, 2, 8, 0u},
    {::game::exe::fn::sound::BSP_SoundManager_PushPopSpeechDuck, (const void*)&aup32_push_pop_speech_duck_a7d120, 1, 4, 0u},
    {::game::exe::fn::sound::BSP_SoundSampleCache_AcquireByName, (const void*)&aup32_acquire_by_name_a83fd0, 2, 8, 0u},
    {::game::exe::fn::sound::BSP_SoundSystem_FindDistanceType, (const void*)&aup32_find_distance_type_a7ec60, 2, 8, 0u},
    {::game::exe::fn::sound::BSP_SoundSample_Construct, (const void*)&aup32_sample_construct_a84d70, 1, 4, 0u},
    {::game::exe::fn::sound::BSP_SoundSystem_CreateConfiguredDsp, (const void*)&aup32_create_configured_dsp_a7c740, 1, 4, 0u},
    {::game::exe::fn::sound::BSP_SoundRetainedSourceRecord_Destruct, (const void*)&aup32_retained_src_destruct_4c7fa0, 0, 0, 0u},
    {::game::exe::fn::sound::BSP_SoundRecordSet_Destruct, (const void*)&aup32_record_set_destruct_4c9870, 0, 0, 0u},
    {::game::exe::fn::sound::requests, (const void*)&aup32_request_queue_singleton_4c1b90, 0, 0, 0u},
    {::game::exe::fn::sound::BSP_SoundOverlay_CompareByVfunc1C, (const void*)&aup32_overlay_compare_93f4b0, 0, 0, 0u},
    {::game::exe::fn::sound::BSP_HardwareInfo_DirectSoundEnumFirst, (const void*)&aup32_ds_enum_first_98d360, 4, 16, 0u},
    {::game::exe::fn::sound::BSP_SoundRequestQueue_ApplyPending, (const void*)&aup32_request_queue_apply_941140, 0, 0, 0u},
    {::game::exe::fn::voice::state, (const void*)&aup32_voice_slot_poll_7027b0, 0, 0, 0u},
    {::game::exe::fn::sound::BSP_VoiceSlot_Destroy, (const void*)&aup32_voice_slot_destroy_5b7fc0, 0, 0, 0u},
    {::game::exe::fn::sound::BSP_VoiceSlot_ConstructAndStart, (const void*)&aup32_voice_slot_construct_702cc0, 2, 8, 0u},
    {::game::exe::fn::sound::BSP_VoiceManager_PollScheduledPlayback, (const void*)&aup32_voice_poll_scheduled_5b9420, 0, 0, 0u},
    {::game::exe::fn::sound::BSP_VoiceManager_UpdateSoundFade, (const void*)&aup32_voice_update_fade_5b8c30, 1, 4, 0u},
    {::game::exe::fn::mission::playVoice, (const void*)&aup32_voice_play_line_5bbc10, 3, 12, 0u},
    {::game::exe::fn::sound::BSP_VoiceManager_Update, (const void*)&aup32_voice_update_5bc640, 1, 4, 0u},
    {::game::exe::fn::sound::BSP_VoiceLine_AdvancePlayback, (const void*)&aup32_voice_line_advance_5b91e0, 0, 0, 0u},
    {::game::exe::fn::sound::BSP_VoiceManager_UpdateTimedSequence, (const void*)&aup32_voice_timed_sequence_5bbf10, 1, 4, 0u},
    {::game::exe::fn::sound::BSP_PanelSequence_RequestVoice, (const void*)&aup32_panel_request_voice_4483f0, 3, 12, 0u},
    {::game::exe::fn::sound::BSP_VoicePanel_HidePublishedRow, (const void*)&aup32_voice_panel_hide_row_5b6910, 4, 16, 0u},
    {::game::exe::fn::sound::BSP_OptionsScreen_RefreshAudioRows, (const void*)&aup32_options_refresh_audio_5f4fa0, 0, 0, 0u},
    {::game::exe::fn::sound::BSP_OptionsScreen_BuildAudioPage, (const void*)&aup32_options_build_audio_5f59f0, 0, 0, 0u},
    {::game::exe::fn::sound::BSP_SupportManager_PlayCloseSound, (const void*)&aup32_support_close_sound_65faa0, 0, 0, 0u},
    {::game::exe::fn::sound::BSP_Settings_ApplyAudio, (const void*)&aup32_settings_apply_audio_8d5430, 0, 0, 0u},
    {::game::exe::fn::mission::nameOfUnitVoice, (const void*)&aup32_warning_resolve_keys_97d650, 2, 8, 0u},
    {::game::exe::fn::sound::pick_sound_key_0097dc80, (const void*)&aup32_pick_sound_key_97dc80, 3, 12, 0u},
    {::game::exe::fn::sound::BSP_WarningManager_DispatchMusicOverChannel, (const void*)&aup32_warning_dispatch_music_985c50, 1, 4, 0u},
};
extern "C" void __cdecl aup32_dcall_register() {
    dcall_add_entry(dcall::M_AUDIO_PORT, kaup32_dc_rows, (int)(sizeof(kaup32_dc_rows) / sizeof(kaup32_dc_rows[0])));
}
#endif  // DCALL_ENABLE
#endif
