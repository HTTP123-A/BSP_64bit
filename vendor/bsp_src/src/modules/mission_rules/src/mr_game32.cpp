// mr_game32.cpp - x86 adapter of the mission_rules port for bsp_ultra.dll (port_mission_rules_1211, 11/12/2026).
// CHUA GHEP, CHUA THU GAME.  Same scheme as scene_lod/src/slod_game32.cpp:
//   thiscall -> __fastcall(ecx = self, edx = junk, stack args) so MSVC emits `ret 4*nstack` (decoration @name@(8+pop));
//   the one real fastcall (00803D40, ecx = side, edx = unit) keeps both register args.
//   Every entry opens with MR_ENTER(fn) = PcScope from the caller's x87 control word (fnstcw): CW 007F -> PC24 (device
//   thread), 027F -> PC53 (workers). The port computes in SSE2 (template R), children run in the exe at the caller CW.
// Replace only: every function has side effects through exe children. native-logic: [mission_rules] replace=0 (default)
// installs nothing; replace=1 -> for each mr32_sites[] row whose bit is set in mr_enable_mask: memcmp(addr, prolog, n)
// then HookJmp(addr, entry). See HOOK_NOTES.md.
#if defined(_M_IX86)
#include "../../../shared/ipc/lift_counter.h"   // plain call counters (BSP_LIFT_PLAIN_COUNTER), L 13/12
#include <intrin.h>
#include "mr_rules.h"
#ifdef MR_PART_H
#include MR_PART_H
#endif
using namespace mr;

extern "C" {
// luot 3 (HOW_TO_SUBMIT 11/12: fn > 63 ghi tran [64]): mask 128 bit (word fn >> 5, bit fn & 31) nhu game_world luot 3.
// fn >= 128 -> static_assert trong MR_ENTER: noi mang va bao L.  (Truoc luot 3: mr_enable_mask la 1 u64.)
// luot 5 (11/12): 59 ham CHUA (fn 83..172) -> noi bang len 256 (8 tu u32). Host/ini ghi 8 tu.
#define MR_MAX_FN 256
volatile unsigned mr_enable_mask[MR_MAX_FN / 32] = {~0u, ~0u, ~0u, ~0u, ~0u, ~0u, ~0u, ~0u};   // bit fn: 1 = row may be installed
volatile long mr32_calls[MR_MAX_FN];                                    // entries per fn (report)
volatile long mr32_pc53[MR_MAX_FN];                                     // ... of which from a PC53 thread
}

namespace {
inline int EnterPc(int fn) {
    const unsigned b = pc_bits_now();
    ::lift_bridge::Count(&mr32_calls[fn]);
    if (b) ::lift_bridge::Count(&mr32_pc53[fn]);
    return b ? PC53 : PC24;
}
}  // namespace

#define MR_ENTER(fn) static_assert((fn) > 0 && (fn) < MR_MAX_FN, "mission_rules fn >= 256: grow mr32_calls/mr_enable_mask"); \
    PcScope pcs_(EnterPc(fn))

extern "C" u32 __fastcall mr32_remap_kind_7018a0(u32 k, u32) { MR_ENTER(1); return remap_kind_7018a0(k); }
extern "C" u32 __fastcall mr32_participant_is_active_4b5530(u32 s, u32) { MR_ENTER(2); Game32Env e; return participant_is_active_4b5530(e, s); }
extern "C" u32 __fastcall mr32_powerup_slot_reset_8e3710(u32 s, u32) { MR_ENTER(3); Game32Env e; return powerup_slot_reset_8e3710(e, s); }
extern "C" void __fastcall mr32_mapping_reset_cooldown_8e25f0(u32, u32) { MR_ENTER(4); Game32Env e; mapping_reset_cooldown_8e25f0(e); }
extern "C" float __fastcall mr32_dialog_primary_gain_a77820(u32, u32) { MR_ENTER(5); Game32Env e; return dialog_gain_a77820(e, 0x218); }
extern "C" float __fastcall mr32_dialog_secondary_gain_a77830(u32, u32) { MR_ENTER(6); Game32Env e; return dialog_gain_a77820(e, 0x21C); }
extern "C" void __fastcall mr32_marker_tick_6d61f0(u32 s, u32, u32 /*dt unused*/) { MR_ENTER(7); Game32Env e; marker_tick_6d61f0(e, s); }
extern "C" void __fastcall mr32_spawn_tick_94c8f0(u32 s, u32, u32 /*dt unused*/) { MR_ENTER(8); Game32Env e; spawn_tick_94c8f0(e, s); }
extern "C" void __fastcall mr32_repairzone_slot_update_809c10(u32 s, u32, u32 dt) { MR_ENTER(9); Game32Env e; repairzone_slot_update_809c10(e, s, dt); }
extern "C" u32 __fastcall mr32_entity_unlink_928570(u32 s, u32) { MR_ENTER(10); Game32Env e; return entity_unlink_928570(e, s); }
extern "C" void __fastcall mr32_warn_update_deadlines_968550(u32 s, u32) { MR_ENTER(11); Game32Env e; warn_update_deadlines_968550(e, s); }
extern "C" void __fastcall mr32_warn_poll_prompt_96d540(u32 s, u32) { MR_ENTER(12); Game32Env e; warn_poll_prompt_96d540(e, s); }
extern "C" void __fastcall mr32_warn_update_987590(u32 s, u32, u32 dt) { MR_ENTER(13); Game32Env e; warn_update_987590(e, s, dt); }
extern "C" void __fastcall mr32_warn_clear_waiting_96bf70(u32 s, u32) { MR_ENTER(14); Game32Env e; warn_clear_waiting_96bf70(e, s); }
extern "C" void __fastcall mr32_dialog_update_a78820(u32 s, u32, u32 dt, u32 vol) { MR_ENTER(15); Game32Env e; dialog_update_a78820(e, s, dt, vol); }
extern "C" void __fastcall mr32_mapping_prune_8e2bf0(u32 s, u32) { MR_ENTER(16); Game32Env e; mapping_prune_8e2bf0(e, s); }
extern "C" u32 __fastcall mr32_recon_ensure_slot_8053c0(u32 side, u32) { MR_ENTER(17); Game32Env e; return recon_ensure_slot_8053c0(e, side); }
extern "C" u32 __fastcall mr32_recon_filter_undetected_803d40(u32 side, u32 unit) { MR_ENTER(18); Game32Env e; return recon_filter_undetected_803d40(e, side, unit); }
extern "C" void __fastcall mr32_recon_periodic_8079b0(u32, u32, u32 dt) {
    MR_ENTER(19); Game32Env e;
    recon_periodic_8079b0(e, dt);
}
extern "C" u32 __fastcall mr32_szurke_contains_8ddf90(u32 s, u32, u32 unit) { MR_ENTER(20); Game32Env e; return szurke_contains_8ddf90(e, s, unit); }
extern "C" void __fastcall mr32_proximity_check_750000(u32 s, u32, u32 /*unused*/) { MR_ENTER(21); Game32Env e; proximity_check_750000(e, s); }
extern "C" void __fastcall mr32_powerup_expire_8e8c30(u32 s, u32, u32 mod) { MR_ENTER(22); Game32Env e; powerup_expire_8e8c30(e, s, mod); }
extern "C" void __fastcall mr32_powerup_update_8eb110(u32 s, u32) { MR_ENTER(23); Game32Env e; powerup_update_8eb110(e, s); }
extern "C" void __fastcall mr32_marker_update_6dc1a0(u32 s, u32, u32 dt) { MR_ENTER(24); Game32Env e; marker_update_6dc1a0(e, s, dt); }

extern "C" void __fastcall mr32_warnlist_remove_96c280(u32 s, u32, u32 pv) { MR_ENTER(25); Game32Env e; warnlist_remove_96c280(e, s, pv); }
extern "C" void __fastcall mr32_warning_add_message_976b00(u32 s, u32, u32 name) { MR_ENTER(26); Game32Env e; warning_add_message_976b00(e, s, name); }
extern "C" void __fastcall mr32_powerup_on_released_8e9630(u32 s, u32, u32 obj) { MR_ENTER(27); Game32Env e; powerup_on_released_8e9630(e, s, obj); }
extern "C" u32 __fastcall mr32_powerup_local_has_usable_8ed9c0(u32 s, u32) { MR_ENTER(28); Game32Env e; return powerup_local_has_usable_8ed9c0(e, s); }
extern "C" u32 __fastcall mr32_powerup_class_accepts_8e3680(u32 unit, u32 cls) { MR_ENTER(29); Game32Env e; return powerup_class_accepts_8e3680(e, unit, cls); }
extern "C" void __fastcall mr32_powerup_warning_activate_97ff90(u32 s, u32) { MR_ENTER(30); Game32Env e; powerup_warning_activate_97ff90(e, s); }
extern "C" void __fastcall mr32_warning_activate_980070(u32 s, u32) { MR_ENTER(31); Game32Env e; powerup_warning_activate_97ff90(e, s); }
extern "C" u32 __fastcall mr32_powerup_applies_8e62a0(u32 s, u32, u32 unit) { MR_ENTER(32); Game32Env e; return powerup_applies_8e62a0(e, s, unit); }
extern "C" u32 __fastcall mr32_recon_reset_detection_805be0(u32 s, u32) { MR_ENTER(33); Game32Env e; return recon_reset_detection_805be0(e, s); }
extern "C" u32 __fastcall mr32_spawn_try_frame_949300(u32 s, u32, u32 frame, u32 owner) { MR_ENTER(34); Game32Env e; return spawn_try_frame_949300(e, s, frame, owner); }

// ---- turn 2 (luot 2, 11/12)
extern "C" void __fastcall mr32_warn_report_9763e0(u32 s, u32, u32 w) { MR_ENTER(35); Game32Env e; warn_report_9763e0(e, s, w); }
extern "C" void __fastcall mr32_warn_report_new_unit_977cd0(u32 s, u32, u32 side) { MR_ENTER(36); Game32Env e; warn_report_new_unit_977cd0(e, s, side); }
extern "C" void __fastcall mr32_warn_report_hit_feedback_96ef60(u32 s, u32, u32 a1, u32 a2) { MR_ENTER(37); Game32Env e; warn_report_hit_feedback_96ef60(e, s, a1, a2); }
extern "C" void __fastcall mr32_kill_warning_activate_97f970(u32 s, u32) { MR_ENTER(38); Game32Env e; warning_activate_ent_97f970(e, s, 0x6C, true); }
extern "C" void __fastcall mr32_exitzone_warning_activate_97fbb0(u32 s, u32) { MR_ENTER(39); Game32Env e; warning_activate_ent_97f970(e, s, 0x80, false); }
extern "C" u32 __fastcall mr32_message_warning_ctor_975ac0(u32 s, u32, u32 src) { MR_ENTER(40); Game32Env e; return message_warning_ctor_975ac0(e, s, src); }
extern "C" void __fastcall mr32_recon_sensor_pass_806840(u32 s, u32, u32 la, u32 lb) { MR_ENTER(41); Game32Env e; recon_sensor_pass_806840(e, s, la, lb); }
extern "C" void __fastcall mr32_recon_publish_slot_table_806b10(u32 s, u32, u32 L) { MR_ENTER(42); Game32Env e; recon_publish_slot_table_806b10(e, s, L); }
extern "C" void __fastcall mr32_powerup_names_table_8eab00(u32 s, u32, u32 a1, u32 L) { MR_ENTER(43); Game32Env e; powerup_names_table_8eab00(e, s, a1, L); }
extern "C" void __fastcall mr32_powerup_remove_bound_8e8a30(u32 s, u32, u32 key) { MR_ENTER(44); Game32Env e; powerup_remove_bound_8e8a30(e, s, key); }
extern "C" void __fastcall mr32_wm_disp_stock_984eb0(u32 s, u32, u32 a1, u32 a2, u32 a3) { MR_ENTER(45); Game32Env e; wm_disp_stock_984eb0(e, s, a1, a2, a3); }
extern "C" void __fastcall mr32_wm_disp_zone_983f50(u32 s, u32, u32 a1, u32 a2, u32 a3) { MR_ENTER(46); Game32Env e; wm_disp_zone_983f50(e, s, a1, a2, a3); }
extern "C" void __fastcall mr32_wm_disp_exit_zone_982120(u32 s, u32, u32 a1, u32 a2) { MR_ENTER(47); Game32Env e; wm_disp_exit_zone_982120(e, s, a1, a2); }
extern "C" void __fastcall mr32_wm_disp_fire_983780(u32 s, u32, u32 a1, u32 a2) { MR_ENTER(48); Game32Env e; wm_disp_fire_983780(e, s, a1, a2, ::game::exe::var::text::fire); }
extern "C" void __fastcall mr32_wm_disp_leak_9832f0(u32 s, u32, u32 a1, u32 a2) { MR_ENTER(49); Game32Env e; wm_disp_fire_983780(e, s, a1, a2, ::game::exe::var::text::leak); }
extern "C" void __fastcall mr32_spawn_drain_94c490(u32 s, u32) { MR_ENTER(50); Game32Env e; spawn_drain_94c490(e, s); }
extern "C" void __fastcall mr32_spawn_seed_bag_9420a0(u32 s, u32, u32 a1) { MR_ENTER(51); Game32Env e; spawn_seed_bag_9420a0(e, s, a1); }
extern "C" u32 __fastcall mr32_escape_section_ctor_97bbc0(u32 s, u32) { MR_ENTER(52); Game32Env e; return escape_section_ctor_97bbc0(e, s); }

// ---- turn 3 (luot 3, 11/12)
extern "C" void __fastcall mr32_wm_disp_chat_985f30(u32 s, u32, u32 a1, u32 a2, u32 a3) { MR_ENTER(53); Game32Env e; wm_disp_chat_985f30(e, s, a1, a2, a3); }
extern "C" void __fastcall mr32_wm_disp_recon_980e50(u32 s, u32, u32 a1, u32 a2, u32 a3, u32 a4) { MR_ENTER(54); Game32Env e; wm_disp_recon_980e50(e, s, a1, a2, a3, a4); }
extern "C" void __fastcall mr32_wm_disp_hp_event_986b00(u32 s, u32, u32 a1, u32 a2, u32 a3, u32 a4) { MR_ENTER(55); Game32Env e; wm_disp_hp_event_986b00(e, s, a1, a2, a3, a4); }
extern "C" void __fastcall mr32_wm_fire_failure_982c50(u32 s, u32, u32 a1, u32 a2, u32 a3) { MR_ENTER(56); Game32Env e; wm_fire_failure_982c50(e, s, a1, a2, a3); }
extern "C" void __fastcall mr32_wm_report_loss_9813a0(u32 s, u32, u32 u) { MR_ENTER(57); Game32Env e; wm_report_loss_9813a0(e, s, u); }
extern "C" void __fastcall mr32_powerup_grant_item_8eddc0(u32 s, u32, u32 a1, u32 a2) { MR_ENTER(58); Game32Env e; powerup_grant_item_8eddc0(e, s, a1, a2); }
extern "C" void __fastcall mr32_powerup_use_item_8eada0(u32 s, u32, u32 a1, u32 a2, u32 a3) { MR_ENTER(59); Game32Env e; powerup_use_item_8eada0(e, s, a1, a2, a3); }
extern "C" void __fastcall mr32_powerup_collect_active_8e9af0(u32 s, u32, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7) { MR_ENTER(60); Game32Env e; powerup_collect_active_8e9af0(e, s, a1, a2, a3, a4, a5, a6, a7); }
extern "C" void __fastcall mr32_recon_on_unit_removed_806f00(u32 s, u32, u32 a1) { MR_ENTER(61); Game32Env e; recon_on_unit_removed_806f00(e, s, a1); }
extern "C" void __fastcall mr32_recon_rebuild_slot_lists_8073c0(u32 s, u32) { MR_ENTER(62); Game32Env e; recon_rebuild_slot_lists_8073c0(e, s); }
extern "C" u32 __fastcall mr32_spawn_placement_legal_941d30(u32 side, u32 pos, u32 a1, u32 a2, u32 /*a3 unused*/, u32 a4) { MR_ENTER(63); Game32Env e; return spawn_placement_legal_941d30(e, side, pos, a1, a2, a4); }
#ifdef MR_PART_G32
#include MR_PART_G32
#else
#include "mr_game32_4_hit.inc"
#include "mr_game32_4_solve.inc"
#include "mr_game32_4_handle.inc"
#include "mr_game32_4_msg.inc"
#include "mr_game32_4_spawn.inc"
#endif
#ifndef MR_PART_G32   // luot 5 parts
#include "mr_game32_5_marker.inc"
#include "mr_game32_5_warn_a.inc"
#include "mr_game32_5_warn_rep.inc"
#include "mr_game32_5_warn_load.inc"
#include "mr_game32_5_msgrecon.inc"
#include "mr_game32_5_ping.inc"
#include "mr_game32_5_misc_a.inc"
#include "mr_game32_5_misc_b.inc"
#endif
// @@NEXT_ENTRY@@

// ------------------------------------------------------------------ site table for native-logic
// prolog = first whole instructions (>= 5 bytes) of bsp_vanilla.exe == bsp_hybrid.exe (tools/sites.py, 11/12).
// pop = exe `ret N` (checked by run_mr.py --abi against the decorated entry name and the harness case).
struct Mr32Site {
    int fn;
    u32 addr;
    u8 n;
    u8 prolog[11];
    u8 pop;
    void* entry;
    const char* name;
};
#define S_(fn, addr, pop, entry, name, n, ...) {fn, addr, n, {__VA_ARGS__}, pop, (void*)entry, name}
extern "C" const Mr32Site mr32_sites[] = {
    S_(1, ::game::exe::fn::other::BSP_Warning_RemapKind_007018a0, 0, mr32_remap_kind_7018a0, "Warning_RemapKind", 9, 0x85, 0xC9, 0x75, 0x06, 0xB8, 0x01, 0x00, 0x00, 0x00),
    S_(2, ::game::exe::fn::other::BSP_ParticipantSlot_IsActive, 0, mr32_participant_is_active_4b5530, "ParticipantSlot_IsActive", 6, 0x80, 0x79, 0x08, 0x00, 0x74, 0x12),
    S_(3, ::game::exe::fn::other::BSP_PowerupSlotRecord_Reset, 0, mr32_powerup_slot_reset_8e3710, "PowerupSlotRecord_Reset", 5, 0x0F, 0x57, 0xC0, 0x8B, 0xC1),
    S_(4, ::game::exe::fn::other::BSP_MapPing_ResetCooldown, 0, mr32_mapping_reset_cooldown_8e25f0, "MapPing_ResetCooldown", 11, 0x0F, 0x57, 0xC0, 0xF3, 0x0F, 0x11, 0x05, 0x28, 0x8C, 0xF8, 0x00),
    S_(5, ::game::exe::fn::other::BSP_LogicalDialog_PrimaryGain, 0, mr32_dialog_primary_gain_a77820, "LogicalDialog_PrimaryGain", 5, 0xA1, 0xCC, 0xBB, 0xF8, 0x00),
    S_(6, ::game::exe::fn::other::BSP_LogicalDialog_SecondaryGain, 0, mr32_dialog_secondary_gain_a77830, "LogicalDialog_SecondaryGain", 5, 0xA1, 0xCC, 0xBB, 0xF8, 0x00),
    S_(7, ::game::exe::fn::other::BSP_MarkerInstance_Tick, 4, mr32_marker_tick_6d61f0, "MarkerInstance_Tick", 5, 0x8B, 0x01, 0x8B, 0x50, 0x08),
    S_(8, ::game::exe::fn::other::BSP_SpawnManager_TickThunk, 4, mr32_spawn_tick_94c8f0, "SpawnManager_TickThunk", 5, 0xE8, 0x9B, 0xFB, 0xFF, 0xFF),
    S_(9, ::game::exe::fn::base::stepDock, 4, mr32_repairzone_slot_update_809c10, "UnitRepairZoneSlot_Update", 5, 0x8B, 0x49, 0x08, 0x85, 0xC9),
    S_(10, ::game::exe::fn::entity::leaveWorld, 0, mr32_entity_unlink_928570, "entity_unlink_from_parent_list", 5, 0x8B, 0xD1, 0x8B, 0x4A, 0x30),
    S_(11, ::game::exe::fn::other::BSP_WarningManager_UpdateDeadlines, 0, mr32_warn_update_deadlines_968550, "WarningManager_UpdateDeadlines", 8, 0x33, 0xD2, 0x39, 0x91, 0x78, 0x01, 0x00, 0x00),
    S_(12, ::game::exe::fn::other::BSP_WarningManager_PollPrompt, 0, mr32_warn_poll_prompt_96d540, "WarningManager_PollPrompt", 7, 0x83, 0xB9, 0x9C, 0x01, 0x00, 0x00, 0x00),
    S_(13, ::game::exe::fn::other::BSP_WarningManager_Update, 4, mr32_warn_update_987590, "WarningManager_Update", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(14, ::game::exe::fn::warningManager::clearWaitingQueue, 0, mr32_warn_clear_waiting_96bf70, "WarningManager_ClearWaitingQueue", 7, 0x6A, 0xFF, 0x68, 0x68, 0xA2, 0xCA, 0x00),
    S_(15, ::game::exe::fn::other::BSP_LogicalDialog_Update, 8, mr32_dialog_update_a78820, "LogicalDialog_Update", 8, 0x51, 0x56, 0x8B, 0xF1, 0x80, 0x7E, 0x4D, 0x00),
    S_(16, ::game::exe::fn::other::BSP_MapPingList_PruneExpired, 0, mr32_mapping_prune_8e2bf0, "MapPingList_PruneExpired", 6, 0x8B, 0x41, 0x08, 0x53, 0x8B, 0x18),
    S_(17, ::game::exe::fn::entity::knowledgeOf, 0, mr32_recon_ensure_slot_8053c0, "Recon_EnsureSlot", 7, 0x6A, 0xFF, 0x68, 0xBB, 0x04, 0xC9, 0x00),
    S_(18, ::game::exe::fn::other::BSP_Recon_FilterUndetectedUnit, 0, mr32_recon_filter_undetected_803d40, "Recon_FilterUndetectedUnit", 6, 0x56, 0x57, 0x8B, 0xFA, 0x85, 0xFF),
    S_(19, ::game::exe::fn::ship::lookNow, 4, mr32_recon_periodic_8079b0, "Recon_ServicePeriodicRefresh", 6, 0xD9, 0x05, 0xB8, 0x74, 0xF8, 0x00),
    S_(20, ::game::exe::fn::hud::isTarget, 4, mr32_szurke_contains_8ddf90, "SzurkeNyil_ContainsUnit", 7, 0x57, 0x8B, 0xF9, 0x83, 0x7F, 0x20, 0x00),
    S_(21, ::game::exe::fn::other::BSP_ProximityTrigger_Check, 4, mr32_proximity_check_750000, "ProximityTrigger_Check", 5, 0x83, 0xEC, 0x28, 0x56, 0x57),
    S_(22, ::game::exe::fn::mission::expireModifier, 4, mr32_powerup_expire_8e8c30, "PowerUpManager_ExpireModifier", 7, 0x6A, 0xFF, 0x68, 0xF0, 0x3F, 0xCA, 0x00),
    S_(23, ::game::exe::fn::other::BSP_PowerUpManager_Update, 0, mr32_powerup_update_8eb110, "PowerUpManager_Update", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(24, ::game::exe::fn::other::BSP_MarkerManager_Update, 4, mr32_marker_update_6dc1a0, "MarkerManager_Update", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(25, ::game::exe::fn::mission::takeFromList, 4, mr32_warnlist_remove_96c280, "WarningList_RemoveByValue", 7, 0x83, 0xEC, 0x0C, 0x8B, 0x44, 0x24, 0x10),
    S_(26, ::game::exe::fn::mission::addClip, 4, mr32_warning_add_message_976b00, "Warning_AddMessage", 8, 0x83, 0xEC, 0x0C, 0xA1, 0xA8, 0x88, 0xE1, 0x00),
    S_(27, ::game::exe::fn::other::BSP_PowerUpManager_OnObservedReleased, 4, mr32_powerup_on_released_8e9630, "PowerUpManager_OnObservedReleased", 5, 0x56, 0x8B, 0x74, 0x24, 0x08),
    S_(28, ::game::exe::fn::other::BSP_PowerUpManager_LocalPlayerHasUsableItem, 0, mr32_powerup_local_has_usable_8ed9c0, "PowerUpManager_LocalPlayerHasUsableItem", 5, 0xA1, 0xA8, 0x88, 0xE1, 0x00),
    S_(29, ::game::exe::fn::other::BSP_PowerupClass_UnitKindMaskAccepts, 0, mr32_powerup_class_accepts_8e3680, "PowerupClass_UnitKindMaskAccepts", 5, 0x56, 0x8B, 0xF1, 0x85, 0xF6),
    S_(30, ::game::exe::fn::other::BSP_PowerupWarning_Activate, 0, mr32_powerup_warning_activate_97ff90, "PowerupWarning_Activate", 7, 0x6A, 0xFF, 0x68, 0xA8, 0xBC, 0xCA, 0x00),
    S_(31, ::game::exe::fn::other::warning_activate_00980070, 0, mr32_warning_activate_980070, "warning_activate_00980070", 7, 0x6A, 0xFF, 0x68, 0xC8, 0xBC, 0xCA, 0x00),
    S_(32, ::game::exe::fn::other::BSP_PowerUp_AppliesToUnit, 4, mr32_powerup_applies_8e62a0, "PowerUp_AppliesToUnit", 7, 0x53, 0x55, 0x56, 0x8B, 0x74, 0x24, 0x10),
    S_(33, ::game::exe::fn::other::BSP_Recon_ResetDetection, 0, mr32_recon_reset_detection_805be0, "Recon_ResetDetection", 8, 0x55, 0x56, 0x8B, 0xF1, 0x80, 0x7E, 0x10, 0x00),
    S_(34, ::game::exe::fn::app::BSP_SpawnRequest_TryFrame, 8, mr32_spawn_try_frame_949300, "SpawnRequest_TryFrame", 6, 0x81, 0xEC, 0x84, 0x00, 0x00, 0x00),
    S_(35, ::game::exe::fn::mission::reportWarning, 4, mr32_warn_report_9763e0, "WarningManager_Report", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(36, ::game::exe::fn::other::BSP_WarningManager_ReportNewUnit, 4, mr32_warn_report_new_unit_977cd0, "WarningManager_ReportNewUnit", 7, 0x6A, 0xFF, 0x68, 0xC3, 0xAC, 0xCA, 0x00),
    S_(37, ::game::exe::fn::other::BSP_WarningManager_ReportHitFeedback, 8, mr32_warn_report_hit_feedback_96ef60, "WarningManager_ReportHitFeedback", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(38, ::game::exe::fn::other::BSP_KillWarning_Activate, 0, mr32_kill_warning_activate_97f970, "KillWarning_Activate", 7, 0x6A, 0xFF, 0x68, 0xE8, 0xBB, 0xCA, 0x00),
    S_(39, ::game::exe::fn::other::BSP_ExitZoneWarning_Activate, 0, mr32_exitzone_warning_activate_97fbb0, "ExitZoneWarning_Activate", 7, 0x6A, 0xFF, 0x68, 0x28, 0xBC, 0xCA, 0x00),
    S_(40, ::game::exe::fn::mission::makeTextWarning, 4, mr32_message_warning_ctor_975ac0, "MessageWarning_ConstructWithId", 7, 0x6A, 0xFF, 0x68, 0x08, 0xAA, 0xCA, 0x00),
    S_(41, ::game::exe::fn::other::BSP_Recon_RunSensorPass, 8, mr32_recon_sensor_pass_806840, "Recon_RunSensorPass", 7, 0x83, 0xEC, 0x10, 0x8B, 0x44, 0x24, 0x14),
    S_(42, ::game::exe::fn::other::BSP_Recon_PublishSlotTable, 4, mr32_recon_publish_slot_table_806b10, "Recon_PublishSlotTable", 7, 0x6A, 0xFF, 0x68, 0x40, 0x06, 0xC9, 0x00),
    S_(43, ::game::exe::fn::powerUpManager::buildAvailableNamesTable, 8, mr32_powerup_names_table_8eab00, "PowerUpManager_BuildAvailableNamesTable", 7, 0x6A, 0xFF, 0x68, 0x90, 0x41, 0xCA, 0x00),
    S_(44, ::game::exe::fn::other::BSP_PowerUpManager_RemoveItemsBoundTo, 4, mr32_powerup_remove_bound_8e8a30, "PowerUpManager_RemoveItemsBoundTo", 7, 0x6A, 0xFF, 0x68, 0xD0, 0x3F, 0xCA, 0x00),
    S_(45, ::game::exe::fn::planes::warnOfStock, 12, mr32_wm_disp_stock_984eb0, "WarningManager_DispatchStockChannel", 7, 0x6A, 0xFF, 0x68, 0xF8, 0xC2, 0xCA, 0x00),
    S_(46, ::game::exe::fn::other::BSP_WarningManager_DispatchZoneChannel, 12, mr32_wm_disp_zone_983f50, "WarningManager_DispatchZoneChannel", 7, 0x6A, 0xFF, 0x68, 0x83, 0xC1, 0xCA, 0x00),
    S_(47, ::game::exe::fn::events::reportBorder, 8, mr32_wm_disp_exit_zone_982120, "WarningManager_DispatchExitZoneChannel", 7, 0x6A, 0xFF, 0x68, 0x2B, 0xBF, 0xCA, 0x00),
    S_(48, ::game::exe::fn::events::reportFire, 8, mr32_wm_disp_fire_983780, "WarningManager_DispatchFireChannel", 7, 0x6A, 0xFF, 0x68, 0xF4, 0xC0, 0xCA, 0x00),
    S_(49, ::game::exe::fn::events::reportWater, 8, mr32_wm_disp_leak_9832f0, "WarningManager_DispatchLeakChannel", 7, 0x6A, 0xFF, 0x68, 0x94, 0xC0, 0xCA, 0x00),
    S_(50, ::game::exe::fn::other::BSP_SpawnManager_DrainOneRequest, 0, mr32_spawn_drain_94c490, "SpawnManager_DrainOneRequest", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(51, ::game::exe::fn::other::BSP_SpawnMember_SeedPropertyBag, 4, mr32_spawn_seed_bag_9420a0, "SpawnMember_SeedPropertyBag", 6, 0x56, 0x57, 0x8B, 0x7C, 0x24, 0x0C),
    S_(52, ::game::exe::fn::other::BSP_WarningEscapeSection_Construct, 0, mr32_escape_section_ctor_97bbc0, "WarningEscapeSection_Construct", 7, 0x6A, 0xFF, 0x68, 0x78, 0xB4, 0xCA, 0x00),
    S_(53, ::game::exe::fn::other::BSP_WarningManager_DispatchChatChannel, 12, mr32_wm_disp_chat_985f30, "WarningManager_DispatchChatChannel", 7, 0x6A, 0xFF, 0x68, 0x83, 0xC4, 0xCA, 0x00),
    S_(54, ::game::exe::fn::other::BSP_WarningManager_DispatchReconChannel, 16, mr32_wm_disp_recon_980e50, "WarningManager_DispatchReconChannel", 7, 0x6A, 0xFF, 0x68, 0xFB, 0xBD, 0xCA, 0x00),
    S_(55, ::game::exe::fn::events::reportHealth, 16, mr32_wm_disp_hp_event_986b00, "WarningManager_DispatchHpEventChannel", 7, 0x6A, 0xFF, 0x68, 0x5B, 0xC5, 0xCA, 0x00),
    S_(56, ::game::exe::fn::other::BSP_WarningManager_FireFailure, 12, mr32_wm_fire_failure_982c50, "WarningManager_FireFailure", 7, 0x6A, 0xFF, 0x68, 0x2E, 0xC0, 0xCA, 0x00),
    S_(57, ::game::exe::fn::planes::warnOfLoss, 4, mr32_wm_report_loss_9813a0, "WarningManager_ReportLoss", 7, 0x6A, 0xFF, 0x68, 0xE1, 0xBE, 0xCA, 0x00),
    S_(58, ::game::exe::fn::powerUpManager::grantItem, 8, mr32_powerup_grant_item_8eddc0, "PowerUpManager_GrantItem", 8, 0x6A, 0xFF, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(59, ::game::exe::fn::powerups::use, 12, mr32_powerup_use_item_8eada0, "PowerUpManager_UseItem", 7, 0x6A, 0xFF, 0x68, 0xD8, 0x41, 0xCA, 0x00),
    S_(60, ::game::exe::fn::other::BSP_PowerUpManager_CollectActive, 28, mr32_powerup_collect_active_8e9af0, "PowerUpManager_CollectActive", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(61, ::game::exe::fn::other::BSP_ReconSlot_OnUnitRemoved, 4, mr32_recon_on_unit_removed_806f00, "ReconSlot_OnUnitRemoved", 6, 0x51, 0xA1, 0xA8, 0x88, 0xE1, 0x00),
    S_(62, ::game::exe::fn::planes::rebuildSightings, 0, mr32_recon_rebuild_slot_lists_8073c0, "Recon_RebuildSlotLists", 7, 0x51, 0xD9, 0x05, 0xA4, 0x76, 0xF8, 0x00),
    S_(63, ::game::exe::fn::spawnRequest::memberPlacementLegal, 16, mr32_spawn_placement_legal_941d30, "SpawnRequest_MemberPlacementLegal", 6, 0x83, 0xEC, 0x50, 0x57, 0x8B, 0xFA),
#ifdef MR_PART_SITES
#include MR_PART_SITES
#else
#include "mr_sites4_hit.inc"
#include "mr_sites4_solve.inc"
#include "mr_sites4_handle.inc"
#include "mr_sites4_msg.inc"
#include "mr_sites4_spawn.inc"
#endif
#ifndef MR_PART_SITES   // luot 5 parts
#include "mr_sites5_marker.inc"
#include "mr_sites5_warn_a.inc"
#include "mr_sites5_warn_rep.inc"
#include "mr_sites5_warn_load.inc"
#include "mr_sites5_msgrecon.inc"
#include "mr_sites5_ping.inc"
#include "mr_sites5_misc_a.inc"
#include "mr_sites5_misc_b.inc"
#endif
    // @@NEXT_SITE@@
};
#undef S_
extern "C" const int mr32_nsites = (int)(sizeof(mr32_sites) / sizeof(mr32_sites[0]));
#endif
