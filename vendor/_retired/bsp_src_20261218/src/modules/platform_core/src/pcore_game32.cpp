// pcore_game32.cpp - x86 adapter of the platform_core port for bsp_ultra.dll (port_platform_core_1211, claude3, 11/12/2026).
// CHUA GHEP, CHUA THU GAME. Same scheme as app_core/src/appc_game32.cpp: one entry per exe function with the exe calling
// convention: thiscall/EDX -> __fastcall(ecx, edx, stack args) so MSVC emits `ret 4*nstack` (decoration @name@(8+4n));
// test/run_pcore.py --abi checks it against the exe `ret N` (capstone, vanilla + hybrid), the harness pop and the prolog.
// Precision: PCORE_ENTER reads the caller's x87 CW (fnstcw) -> PcScope (PC24 device thread / PC53 workers).
// native-logic: [platform_core] replace=0 (DEFAULT, install nothing); replace=1 -> for each pcore32_sites[] row with its
// bit set in pcore_enable_mask[fn >> 6] (bit fn & 63): memcmp(addr, prolog, n) then HookJmp(addr, entry). See HOOK_NOTES.md.
#if defined(_M_IX86)
#include <intrin.h>
#include "pcore_port.h"
#include "../../../shared/ipc/lift_counter.h"   // plain call counters (BSP_LIFT_PLAIN_COUNTER), L 13/12
using namespace pcore;

extern "C" {
// bit fn (fn < 128): word fn >> 6, bit fn & 63; 1 = row may be installed. Round 3: widened from one u64 / [64]
// (rule 11/12: game_world and vfs_asset overflowed at fn >= 64).
volatile unsigned long long pcore_enable_mask[2] = {~0ull, ~0ull};
volatile long pcore32_calls[128];
volatile long pcore32_pc53[128];
}

namespace {
inline int EnterPc(int fn) {
    const unsigned b = pc_bits_now();
    ::lift_bridge::Count(&pcore32_calls[fn]);
    if (b) ::lift_bridge::Count(&pcore32_pc53[fn]);
    return b ? PC53 : PC24;
}
}  // namespace

#define PCORE_ENTER(fn) static_assert((fn) > 0 && (fn) < 128, "pcore fn out of the counter/mask tables"); PcScope pcs_(EnterPc(fn))

// ------------------------------------------------------------------ entries (generated from the function table)
extern "C" void __fastcall pcore32_profiler_begin_record_be3260(u32 s, u32 d) { PCORE_ENTER(1); (void)s; (void)d; Game32Env e; profiler_begin_record_be3260(e, s); }
extern "C" void __fastcall pcore32_profiler_record_end_be32b0(u32 s, u32 d) { PCORE_ENTER(2); (void)s; (void)d; Game32Env e; profiler_record_end_be32b0(e, s); }
extern "C" void __fastcall pcore32_profiler_begin_counter_be3640(u32 s, u32 d, u32 a0) { PCORE_ENTER(3); (void)s; (void)d; Game32Env e; profiler_begin_counter_be3640(e, s, a0); }
extern "C" void __fastcall pcore32_profiler_end_counter_be3660(u32 s, u32 d, u32 a0) { PCORE_ENTER(4); (void)s; (void)d; Game32Env e; profiler_end_counter_be3660(e, s, a0); }
extern "C" double __fastcall pcore32_perfcounter_calibrate_be3310(u32 s, u32 d) { PCORE_ENTER(5); (void)s; (void)d; Game32Env e; return perfcounter_calibrate_be3310(e); }
extern "C" u32 __fastcall pcore32_profiler_get_instance_4c1dd0(u32 s, u32 d) { PCORE_ENTER(6); (void)s; (void)d; Game32Env e; return profiler_get_instance_4c1dd0(e); }
extern "C" u32 __fastcall pcore32_observer_static_publish_ccd6a0(u32 s, u32 d) { PCORE_ENTER(7); (void)s; (void)d; Game32Env e; return observer_static_publish_ccd6a0(e); }
extern "C" u32 __fastcall pcore32_static_destroy_provider_pool_ce10f0(u32 s, u32 d) { PCORE_ENTER(8); (void)s; (void)d; Game32Env e; return static_destroy_provider_pool_ce10f0(e); }
extern "C" void __fastcall pcore32_filemanager_set_cached_load_bd9f90(u32 s, u32 d, u32 a0) { PCORE_ENTER(9); (void)s; (void)d; Game32Env e; filemanager_set_cached_load_bd9f90(e, s, a0); }
extern "C" void __fastcall pcore32_entity_registry_destroy_pair_cdf500(u32 s, u32 d) { PCORE_ENTER(10); (void)s; (void)d; Game32Env e; entity_registry_destroy_pair_cdf500(e); }
extern "C" u32 __fastcall pcore32_declaration_acquire_b31d20(u32 s, u32 d, u32 a0) { PCORE_ENTER(11); (void)s; (void)d; Game32Env e; return declaration_acquire_b31d20(e, a0); }
extern "C" void __fastcall pcore32_declaration_array_destroy_b316a0(u32 s, u32 d) { PCORE_ENTER(12); (void)s; (void)d; Game32Env e; declaration_array_destroy_b316a0(e, s); }
extern "C" u32 __fastcall pcore32_mpkg_entry_exists_bb8e00(u32 s, u32 d, u32 a0) { PCORE_ENTER(13); (void)s; (void)d; Game32Env e; return mpkg_entry_exists_bb8e00(e, s, a0); }
extern "C" u32 __fastcall pcore32_structured_has_remaining_715bf0(u32 s, u32 d) { PCORE_ENTER(14); (void)s; (void)d; Game32Env e; return structured_has_remaining_715bf0(e, s); }
extern "C" u32 __fastcall pcore32_structured_read_u32_discarded_be99e0(u32 s, u32 d) { PCORE_ENTER(15); (void)s; (void)d; Game32Env e; return structured_read_dword(e, s, ::game::exe::fn::files::BSP_StreamReader_ReadDwordSlot34AndDebit); }
extern "C" u32 __fastcall pcore32_structured_read_dword38_be99f0(u32 s, u32 d) { PCORE_ENTER(16); (void)s; (void)d; Game32Env e; return structured_read_dword(e, s, ::game::exe::fn::files::BSP_StreamReader_ReadDwordAndDebit); }
extern "C" u32 __fastcall pcore32_structured_read_u32_out_be9a80(u32 s, u32 d, u32 a0) { PCORE_ENTER(17); (void)s; (void)d; Game32Env e; return structured_read_u32_out_be9a80(e, s, a0); }
extern "C" u32 __fastcall pcore32_structured_ref_release_be9b80(u32 s, u32 d) { PCORE_ENTER(18); (void)s; (void)d; Game32Env e; return structured_ref_release_be9b80(e, s); }
extern "C" void __fastcall pcore32_structured_handle_release_be9ed0(u32 s, u32 d) { PCORE_ENTER(19); (void)s; (void)d; Game32Env e; structured_handle_release_be9ed0(e, s); }
extern "C" void __fastcall pcore32_structured_node_destroy_be9df0(u32 s, u32 d) { PCORE_ENTER(20); (void)s; (void)d; Game32Env e; structured_node_destroy_be9df0(e, s); }
extern "C" u32 __fastcall pcore32_structured_node_delete_be9fc0(u32 s, u32 d, u32 a0) { PCORE_ENTER(21); (void)s; (void)d; Game32Env e; return structured_node_delete_be9fc0(e, s, a0); }
extern "C" void __fastcall pcore32_structured_reader_destroy_be9f10(u32 s, u32 d) { PCORE_ENTER(22); (void)s; (void)d; Game32Env e; structured_reader_destroy_be9f10(e, s); }
extern "C" u32 __fastcall pcore32_structured_read_string_be9fe0(u32 s, u32 d, u32 a0) { PCORE_ENTER(23); (void)s; (void)d; Game32Env e; return structured_read_string_be9fe0(e, s, a0); }
extern "C" u32 __fastcall pcore32_structured_create_child_bea680(u32 s, u32 d, u32 a0) { PCORE_ENTER(24); (void)s; (void)d; Game32Env e; return structured_create_child_bea680(e, s, a0); }
extern "C" u32 __fastcall pcore32_profile_bonus_assign_61f4a0(u32 s, u32 d, u32 a0) { PCORE_ENTER(25); (void)s; (void)d; Game32Env e; return profile_bonus_assign_61f4a0(e, s, a0); }
extern "C" void __fastcall pcore32_savereader_read_observer_ref_6e6a60(u32 s, u32 d, u32 a0, u32 a1) { PCORE_ENTER(26); (void)s; (void)d; Game32Env e; savereader_read_observer_ref_6e6a60(e, s, d, a0, a1); }
extern "C" void __fastcall pcore32_storage_read_immediate_bd4380(u32 s, u32 d, u32 a0, u32 a1) { PCORE_ENTER(27); (void)s; (void)d; Game32Env e; storage_read_immediate_bd4380(e, s, a0, a1); }
extern "C" void __fastcall pcore32_pcstorage_stamp_marker_beaf70(u32 s, u32 d, u32 a0) { PCORE_ENTER(28); (void)s; (void)d; Game32Env e; pcstorage_stamp_marker_beaf70(e, s, a0); }
extern "C" u32 __fastcall pcore32_fileprovider_resolve_bf0fb0(u32 s, u32 d, u32 a0, u32 a1) { PCORE_ENTER(29); (void)s; (void)d; Game32Env e; return fileprovider_resolve_bf0fb0(e, s, a0, a1); }
extern "C" void __fastcall pcore32_provider_pool_return_slot_bf2fc0(u32 s, u32 d, u32 a0) { PCORE_ENTER(30); (void)s; (void)d; Game32Env e; provider_pool_return_slot_bf2fc0(e, s, a0); }
extern "C" u32 __fastcall pcore32_physdir_build_path_bf3970(u32 s, u32 d, u32 a0, u32 a1) { PCORE_ENTER(31); (void)s; (void)d; Game32Env e; return physdir_build_path_bf3970(e, s, a0, a1); }
extern "C" u32 __fastcall pcore32_physdir_replace_if_exists_bf39c0(u32 s, u32 d, u32 a0) { PCORE_ENTER(32); (void)s; (void)d; Game32Env e; return physdir_replace_if_exists_bf39c0(e, s, a0); }
extern "C" void __fastcall pcore32_platform_run_loop_bec1a0(u32 s, u32 d) { PCORE_ENTER(33); (void)s; (void)d; Game32Env e; platform_run_loop_bec1a0(e, s); }
extern "C" void __fastcall pcore32_platform_pump_load_messages_beccd0(u32 s, u32 d) { PCORE_ENTER(34); (void)s; (void)d; Game32Env e; platform_pump_load_messages_beccd0(e, s); }
extern "C" void __fastcall pcore32_platform_update_cursor_becb20(u32 s, u32 d, u32 a0) { PCORE_ENTER(35); (void)s; (void)d; Game32Env e; platform_update_cursor_becb20(e, s, a0); }
extern "C" u32 __fastcall pcore32_physdir_exists_bf3f70(u32 s, u32 d, u32 a0) { PCORE_ENTER(36); (void)s; (void)d; Game32Env e; return physdir_exists_bf3f70(e, s, a0); }
extern "C" u32 __fastcall pcore32_structured_construct_child_bea250(u32 s, u32 d, u32 a0) { PCORE_ENTER(37); (void)s; (void)d; Game32Env e; return structured_construct_child_bea250(e, s, a0); }
extern "C" u32 __fastcall pcore32_physdir_open_bf4ba0(u32 s, u32 d, u32 a0, u32 a1) { PCORE_ENTER(38); (void)s; (void)d; Game32Env e; return physdir_open_bf4ba0(e, s, a0, a1); }
extern "C" void __fastcall pcore32_physdir_poll_bf46b0(u32 s, u32 d) { PCORE_ENTER(39); (void)s; (void)d; Game32Env e; physdir_poll_bf46b0(e, s); }
extern "C" u32 __fastcall pcore32_physdir_open_overlapped_bf43b0(u32 s, u32 d, u32 a0, u32 a1, u32 a2, u32 a3) { PCORE_ENTER(40); (void)s; (void)d; Game32Env e; return physdir_open_overlapped_bf43b0(e, s, a0, a1, a2, a3); }
extern "C" void __fastcall pcore32_profile_write_other_checkpoints_437250(u32 s, u32 d) { PCORE_ENTER(41); (void)s; (void)d; Game32Env e; profile_write_other_checkpoints_437250(e, s); }
extern "C" u32 __fastcall pcore32_hwreg_read_value_98d4e0(u32 s, u32 d, u32 a0, u32 a1) { PCORE_ENTER(42); (void)s; (void)d; Game32Env e; return hwreg_read_value_98d4e0(e, s, d, a0, a1); }
extern "C" u32 __fastcall pcore32_hwreg_read_string_98d5f0(u32 s, u32 d, u32 a0) { PCORE_ENTER(43); (void)s; (void)d; Game32Env e; return hwreg_read_string_98d5f0(e, s, d, a0); }
extern "C" u32 __fastcall pcore32_hwinfo_write_default_options_98f430(u32 s, u32 d, u32 a0) { PCORE_ENTER(44); (void)s; (void)d; Game32Env e; return hwinfo_write_default_options_98f430(e, s, a0); }
extern "C" u32 __fastcall pcore32_hwinfo_supports_mode_98e0e0(u32 s, u32 d, u32 a0, u32 a1) { PCORE_ENTER(45); (void)s; (void)d; Game32Env e; return hwinfo_supports_mode_98e0e0(e, s, a0, a1); }
extern "C" u32 __fastcall pcore32_win32_geo_region_439100(u32 s, u32 d) { PCORE_ENTER(46); (void)s; (void)d; Game32Env e; return win32_geo_region_439100(e); }
extern "C" u32 __fastcall pcore32_win32_is_admin_551cd0(u32 s, u32 d) { PCORE_ENTER(47); (void)s; (void)d; Game32Env e; return win32_is_admin_551cd0(e); }
extern "C" void __fastcall pcore32_error_fail_unknown_bf1fb0(u32 s, u32 d) { PCORE_ENTER(48); (void)s; (void)d; Game32Env e; error_fail_unknown_bf1fb0(e, s); }
extern "C" u32 __fastcall pcore32_ramimage_load_tga_beffa0(u32 s, u32 d) { PCORE_ENTER(49); (void)s; (void)d; Game32Env e; return ramimage_load_tga_beffa0(e, s); }
// round 3 (fn 50..61). fn 55 BF0050 RamImage_SaveTgaFile = NATIVE-ONLY (jump table BF0230): no entry, no site.
extern "C" void __fastcall pcore32_profile_save_checkpoint_438020(u32 s, u32 d) { PCORE_ENTER(50); (void)s; (void)d; Game32Env e; profile_save_checkpoint_438020(e, s); }
extern "C" void __fastcall pcore32_storage_run_continuation_6adb50(u32 s, u32 d) { PCORE_ENTER(51); (void)s; (void)d; Game32Env e; storage_run_continuation_6adb50(e, s); }
extern "C" void __fastcall pcore32_declaration_array_resize_b30270(u32 s, u32 d, u32 a0) { PCORE_ENTER(52); (void)s; (void)d; Game32Env e; declaration_array_resize_b30270(e, s, a0); }
extern "C" u32 __fastcall pcore32_declaration_registry_load_b305f0(u32 s, u32 d, u32 a0, u32 a1, u32 a2, u32 a3) { PCORE_ENTER(53); (void)s; (void)d; Game32Env e; return declaration_registry_load_b305f0(e, s, a0, a1, a2, a3); }
extern "C" u32 __fastcall pcore32_profiler_construct_be3820(u32 s, u32 d) { PCORE_ENTER(54); (void)s; (void)d; Game32Env e; return profiler_construct_be3820(e, s); }
extern "C" u32 __fastcall pcore32_assertion_format_report_bd2760(u32 s, u32 d, u32 a0) { PCORE_ENTER(56); (void)s; (void)d; Game32Env e; return assertion_format_report_bd2760(e, s, a0); }
extern "C" void __fastcall pcore32_assertion_destroy_bd2a50(u32 s, u32 d) { PCORE_ENTER(57); (void)s; (void)d; Game32Env e; assertion_destroy_bd2a50(e, s); }
extern "C" void __fastcall pcore32_error_fail_with_location_bd2b30(u32 s, u32 d) { PCORE_ENTER(58); (void)s; (void)d; Game32Env e; error_fail_with_location_bd2b30(e, s); }
extern "C" u32 __fastcall pcore32_physdir_get_file_date_bf3a80(u32 s, u32 d, u32 a0, u32 a1) { PCORE_ENTER(59); (void)s; (void)d; Game32Env e; return physdir_get_file_date_bf3a80(e, s, a0, a1); }
extern "C" double __fastcall pcore32_byteprofile_sample_9d6e50(u32 s, u32 d, u32 a0) { PCORE_ENTER(60); (void)s; (void)d; Game32Env e; return byteprofile_sample_9d6e50(e, s, a0); }
extern "C" u32 __fastcall pcore32_hwinfo_recommend_detail_98df90(u32 s, u32 d) { PCORE_ENTER(61); (void)s; (void)d; Game32Env e; return hwinfo_recommend_detail_98df90(e, s); }

// ------------------------------------------------------------------ site table for native-logic
struct Pcore32Site {
    int fn;
    u32 addr;
    u8 n;
    u8 prolog[11];
    u8 pop;
    void* entry;
    const char* name;
};
#define S_(fn, addr, pop, entry, name, n, ...) {fn, addr, n, {__VA_ARGS__}, pop, (void*)entry, name}
extern "C" const Pcore32Site pcore32_sites[] = {
// SITES-BEGIN
    S_(1, ::game::exe::fn::other::BSP_Profiler_BeginCounterRecord, 0, pcore32_profiler_begin_record_be3260, "Profiler_BeginCounterRecord", 6, 0x83, 0xEC, 0x08, 0x56, 0x8B, 0xF1),
    S_(2, ::game::exe::fn::other::BSP_ProfilerCounterRecord_End, 0, pcore32_profiler_record_end_be32b0, "ProfilerCounterRecord_End", 6, 0x83, 0xEC, 0x08, 0x56, 0x8B, 0xF1),
    S_(3, ::game::exe::fn::other::BSP_Profiler_BeginCounter, 4, pcore32_profiler_begin_counter_be3640, "Profiler_BeginCounter", 6, 0x8B, 0x44, 0x24, 0x04, 0x85, 0xC0),
    S_(4, ::game::exe::fn::other::BSP_Profiler_EndCounter, 4, pcore32_profiler_end_counter_be3660, "Profiler_EndCounter", 7, 0x8B, 0x44, 0x24, 0x04, 0x83, 0xEC, 0x08),
    S_(5, ::game::exe::fn::other::BSP_PerfCounter_CalibrateTicksPerSecond, 0, pcore32_perfcounter_calibrate_be3310, "PerfCounter_CalibrateTicksPerSecond", 10, 0x83, 0xEC, 0x10, 0x56, 0x8B, 0x35, 0x70, 0x22, 0xCE, 0x00),
    S_(6, ::game::exe::fn::other::BSP_Profiler_GetInstance, 0, pcore32_profiler_get_instance_4c1dd0, "Profiler_GetInstance", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(7, ::game::exe::fn::other::BSP_ObserverDispatchStorage_StaticPublish, 0, pcore32_observer_static_publish_ccd6a0, "ObserverDispatchStorage_StaticPublish", 5, 0xE8, 0xBB, 0x8C, 0x9C, 0xFF),
    S_(8, ::game::exe::fn::other::BSP_Static_DestroyPhysicalProviderPool, 0, pcore32_static_destroy_provider_pool_ce10f0, "Static_DestroyPhysicalProviderPool", 5, 0xB9, 0xF0, 0xDB, 0x09, 0x01),
    S_(9, ::game::exe::fn::other::BSP_FileManager_SetCachedLoad, 4, pcore32_filemanager_set_cached_load_bd9f90, "FileManager_SetCachedLoad", 7, 0x8A, 0x44, 0x24, 0x04, 0x88, 0x41, 0x78),
    S_(10, ::game::exe::fn::other::BSP_EntityRegistry_DestroyIdPair, 0, pcore32_entity_registry_destroy_pair_cdf500, "EntityRegistry_DestroyIdPair", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(11, ::game::exe::fn::other::BSP_DeclarationRegistry_Acquire, 4, pcore32_declaration_acquire_b31d20, "DeclarationRegistry_Acquire", 5, 0x56, 0x8B, 0x74, 0x24, 0x08),
    S_(12, ::game::exe::fn::other::BSP_NativeDeclarationRecordArray_Destroy, 0, pcore32_declaration_array_destroy_b316a0, "NativeDeclarationRecordArray_Destroy", 5, 0x56, 0x6A, 0x00, 0x8B, 0xF1),
    S_(13, ::game::exe::fn::other::BSP_MPKG_EntryExists, 4, pcore32_mpkg_entry_exists_bb8e00, "MPKG_EntryExists", 5, 0x53, 0x55, 0x56, 0x8B, 0xF1),
    S_(14, ::game::exe::fn::scene::fileHasMore, 0, pcore32_structured_has_remaining_715bf0, "StructuredNode_HasRemaining", 6, 0x8B, 0x01, 0x85, 0xC0, 0x74, 0x0C),
    S_(15, ::game::exe::fn::other::BSP_StructuredNode_ReadU32Discarded, 0, pcore32_structured_read_u32_discarded_be99e0, "StructuredNode_ReadU32Discarded", 5, 0x8B, 0x01, 0x8D, 0x48, 0x20),
    S_(16, ::game::exe::fn::scene::fileReadCount, 0, pcore32_structured_read_dword38_be99f0, "StructuredNode_ReadDwordSlot38", 5, 0x8B, 0x01, 0x8D, 0x48, 0x20),
    S_(17, ::game::exe::fn::physics::readNumber, 4, pcore32_structured_read_u32_out_be9a80, "StructuredNode_ReadU32ToOutParam", 5, 0x56, 0x8B, 0xF1, 0x8B, 0x06),
    S_(18, ::game::exe::fn::other::BSP_StructuredNodeRef_Release, 0, pcore32_structured_ref_release_be9b80, "StructuredNodeRef_Release", 6, 0x56, 0x8B, 0xF1, 0x57, 0x8B, 0x3E),
    S_(19, ::game::exe::fn::scene::fileClosePart, 0, pcore32_structured_handle_release_be9ed0, "StructuredNodeHandle_Release", 6, 0x56, 0x57, 0x8B, 0xF9, 0x8B, 0x37),
    S_(20, ::game::exe::fn::other::BSP_StructuredNode_Destroy, 0, pcore32_structured_node_destroy_be9df0, "StructuredNode_Destroy", 7, 0x6A, 0xFF, 0x68, 0xA8, 0x70, 0xCC, 0x00),
    S_(21, ::game::exe::fn::other::BSP_StructuredNode_DeletingDestructor, 4, pcore32_structured_node_delete_be9fc0, "StructuredNode_DeletingDestructor", 8, 0x56, 0x8B, 0xF1, 0xE8, 0x28, 0xFE, 0xFF, 0xFF),
    S_(22, ::game::exe::fn::other::BSP_StructuredReader_Destroy, 0, pcore32_structured_reader_destroy_be9f10, "StructuredReader_Destroy", 7, 0x6A, 0xFF, 0x68, 0xD3, 0x70, 0xCC, 0x00),
    S_(23, ::game::exe::fn::other::BSP_StructuredNode_ReadString, 4, pcore32_structured_read_string_be9fe0, "StructuredNode_ReadString", 6, 0x51, 0x56, 0x8B, 0x74, 0x24, 0x0C),
    S_(24, ::game::exe::fn::scene::fileOpenPart, 4, pcore32_structured_create_child_bea680, "StructuredNode_CreateChild", 7, 0x6A, 0xFF, 0x68, 0xFB, 0x71, 0xCC, 0x00),
    S_(25, ::game::exe::fn::other::BSP_ProfileBonusRecord_Assign, 4, pcore32_profile_bonus_assign_61f4a0, "ProfileBonusRecord_Assign", 5, 0x53, 0x8B, 0x5C, 0x24, 0x08),
    S_(26, ::game::exe::fn::other::BSP_SaveReader_ReadObserverRef_006e6a60, 8, pcore32_savereader_read_observer_ref_6e6a60, "SaveReader_ReadObserverRef", 6, 0x51, 0x56, 0x57, 0x83, 0xEC, 0x08),
    S_(27, ::game::exe::fn::other::BSP_StorageOperation_ReadImmediate, 8, pcore32_storage_read_immediate_bd4380, "StorageOperation_ReadImmediate", 5, 0x53, 0x8B, 0x5C, 0x24, 0x08),
    S_(28, ::game::exe::fn::other::BSP_PcStorage_StampValidMarker, 4, pcore32_pcstorage_stamp_marker_beaf70, "PcStorage_StampValidMarker", 6, 0x81, 0xEC, 0x18, 0x01, 0x00, 0x00),
    S_(29, ::game::exe::fn::other::BSP_FileProvider_ResolveLogicalName, 8, pcore32_fileprovider_resolve_bf0fb0, "FileProvider_ResolveLogicalName", 5, 0x8B, 0x01, 0x8B, 0x50, 0x10),
    S_(30, ::game::exe::fn::physicalProviderPool::returnSlot, 4, pcore32_provider_pool_return_slot_bf2fc0, "PhysicalProviderPool_ReturnSlot", 6, 0x53, 0x55, 0x56, 0x57, 0x8B, 0xF1),
    S_(31, ::game::exe::fn::other::BSP_PhysicalDirectory_BuildPath, 8, pcore32_physdir_build_path_bf3970, "PhysicalDirectory_BuildPath", 5, 0x51, 0x8B, 0x44, 0x24, 0x0C),
    S_(32, ::game::exe::fn::other::BSP_PhysicalDirectory_ReplacePathIfExists, 4, pcore32_physdir_replace_if_exists_bf39c0, "PhysicalDirectory_ReplacePathIfExists", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(33, ::game::exe::fn::other::BSP_Win32Platform_RunLoop, 0, pcore32_platform_run_loop_bec1a0, "Win32Platform_RunLoop", 10, 0x83, 0xEC, 0x1C, 0x53, 0x8B, 0x1D, 0x3C, 0x23, 0xCE, 0x00),
    S_(34, ::game::exe::fn::effects::pumpMessages, 0, pcore32_platform_pump_load_messages_beccd0, "Win32Platform_PumpLoadMessages", 10, 0x83, 0xEC, 0x1C, 0x53, 0x8B, 0x1D, 0x38, 0x23, 0xCE, 0x00),
    S_(35, ::game::exe::fn::other::BSP_Win32Platform_UpdateCursorFocusState, 4, pcore32_platform_update_cursor_becb20, "Win32Platform_UpdateCursorFocusState", 8, 0x51, 0x83, 0x3D, 0xE8, 0xAB, 0xF8, 0x00, 0x00),
    S_(36, ::game::exe::fn::other::BSP_PhysicalDirectory_Exists, 4, pcore32_physdir_exists_bf3f70, "PhysicalDirectory_Exists", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(37, ::game::exe::fn::other::BSP_StructuredNode_ConstructChild, 4, pcore32_structured_construct_child_bea250, "StructuredNode_ConstructChild", 7, 0x6A, 0xFF, 0x68, 0x6B, 0x71, 0xCC, 0x00),
    S_(38, ::game::exe::fn::other::BSP_PhysicalDirectory_Open, 8, pcore32_physdir_open_bf4ba0, "PhysicalDirectory_Open", 7, 0x6A, 0xFF, 0x68, 0x58, 0x7C, 0xCC, 0x00),
    S_(39, ::game::exe::fn::other::BSP_PhysicalDirectory_PollReadCompletions, 0, pcore32_physdir_poll_bf46b0, "PhysicalDirectory_PollReadCompletions", 6, 0x83, 0xEC, 0x08, 0x55, 0x33, 0xED),
    S_(40, ::game::exe::fn::other::BSP_PhysicalDirectory_OpenFileOverlapped, 16, pcore32_physdir_open_overlapped_bf43b0, "PhysicalDirectory_OpenFileOverlapped", 7, 0x6A, 0xFF, 0x68, 0xD8, 0x7B, 0xCC, 0x00),
    S_(41, ::game::exe::fn::other::BSP_ProfileManager_WriteOtherCheckpoints, 0, pcore32_profile_write_other_checkpoints_437250, "ProfileManager_WriteOtherCheckpoints", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(42, ::game::exe::fn::other::BSP_HardwareRegistry_ReadValue, 8, pcore32_hwreg_read_value_98d4e0, "HardwareRegistry_ReadValue", 8, 0x51, 0x53, 0x56, 0x57, 0x8D, 0x44, 0x24, 0x0C),
    S_(43, ::game::exe::fn::other::BSP_HardwareRegistry_ReadString, 4, pcore32_hwreg_read_string_98d5f0, "HardwareRegistry_ReadString", 5, 0x8B, 0x44, 0x24, 0x04, 0x50),
    S_(44, ::game::exe::fn::other::BSP_HardwareInfo_WriteDefaultOptionsFile, 4, pcore32_hwinfo_write_default_options_98f430, "HardwareInfo_WriteDefaultOptionsFile", 5, 0x8B, 0x44, 0x24, 0x04, 0x56),
    S_(45, ::game::exe::fn::other::BSP_HardwareInfo_SupportsDisplayMode, 8, pcore32_hwinfo_supports_mode_98e0e0, "HardwareInfo_SupportsDisplayMode", 6, 0x53, 0x55, 0x56, 0x57, 0x8B, 0xF1),
    S_(46, ::game::exe::fn::win32::getUserGeographyRegion, 0, pcore32_win32_geo_region_439100, "Win32_GetUserGeographyRegion", 5, 0x83, 0xEC, 0x64, 0x6A, 0x10),
    S_(47, ::game::exe::fn::other::BSP_Win32_IsUserAdministrator, 0, pcore32_win32_is_admin_551cd0, "Win32_IsUserAdministrator", 6, 0x83, 0xEC, 0x10, 0x53, 0x33, 0xDB),
    S_(48, ::game::exe::fn::other::BSP_ErrorReporter_FailUnknownAssertion, 0, pcore32_error_fail_unknown_bf1fb0, "ErrorReporter_FailUnknownAssertion", 7, 0x6A, 0xFF, 0x68, 0x68, 0x79, 0xCC, 0x00),
    S_(49, ::game::exe::fn::other::BSP_RamImage_LoadTgaFile, 0, pcore32_ramimage_load_tga_beffa0, "RamImage_LoadTgaFile", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(50, ::game::exe::fn::other::BSP_ProfileManager_SaveCheckpoint, 0, pcore32_profile_save_checkpoint_438020, "ProfileManager_SaveCheckpoint", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(51, ::game::exe::fn::mission::afterStorage, 0, pcore32_storage_run_continuation_6adb50, "StorageOperation_RunContinuation", 6, 0x55, 0x8B, 0xEC, 0x83, 0xE4, 0xF8),
    S_(52, ::game::exe::fn::other::BSP_NativeDeclarationRecordArray_Resize, 4, pcore32_declaration_array_resize_b30270, "NativeDeclarationRecordArray_Resize", 7, 0x6A, 0xFF, 0x68, 0x81, 0xDA, 0xCB, 0x00),
    S_(53, ::game::exe::fn::scene::takeDeclaration, 16, pcore32_declaration_registry_load_b305f0, "NativeDeclarationRegistry_Load", 7, 0x6A, 0xFF, 0x68, 0x18, 0xDB, 0xCB, 0x00),
    S_(54, ::game::exe::fn::other::BSP_Profiler_Construct, 0, pcore32_profiler_construct_be3820, "Profiler_Construct", 7, 0x6A, 0xFF, 0x68, 0xB3, 0x6B, 0xCC, 0x00),
    S_(56, ::game::exe::fn::other::BSP_AssertionRecord_FormatReport, 4, pcore32_assertion_format_report_bd2760, "AssertionRecord_FormatReport", 7, 0x6A, 0xFF, 0x68, 0x71, 0x56, 0xCC, 0x00),
    S_(57, ::game::exe::fn::other::BSP_AssertionRecord_Destroy, 0, pcore32_assertion_destroy_bd2a50, "AssertionRecord_Destroy", 7, 0x6A, 0xFF, 0x68, 0xBE, 0x56, 0xCC, 0x00),
    S_(58, ::game::exe::fn::other::BSP_ErrorReporter_FailWithLocation, 0, pcore32_error_fail_with_location_bd2b30, "ErrorReporter_FailWithLocation", 7, 0x6A, 0xFF, 0x68, 0x30, 0x57, 0xCC, 0x00),
    S_(59, ::game::exe::fn::scene::PhysicalDirectory_GetFileDate, 8, pcore32_physdir_get_file_date_bf3a80, "PhysicalDirectory_GetFileDate", 7, 0x6A, 0xFF, 0x68, 0xF8, 0x7A, 0xCC, 0x00),
    S_(60, ::game::exe::fn::other::BSP_ByteProfile65_Sample_009d6e50, 4, pcore32_byteprofile_sample_9d6e50, "ByteProfile65_Sample", 7, 0x83, 0xEC, 0x18, 0x8B, 0x44, 0x24, 0x1C),
    S_(61, ::game::exe::fn::other::BSP_HardwareInfo_RecommendDetailLevel, 0, pcore32_hwinfo_recommend_detail_98df90, "HardwareInfo_RecommendDetailLevel", 5, 0x83, 0xEC, 0x0C, 0x53, 0x56),
// SITES-END
};
#undef S_
extern "C" const int pcore32_nsites = (int)(sizeof(pcore32_sites) / sizeof(pcore32_sites[0]));

// ---- dcall DC_ENTRY rows (claude2 direct_calls_1312, generated by tools/gen_entry_rows.py; CHUA THU) ----
// 60 rows: {exe VA, the HookJmp target (exe-convention C entry), stack dwords, ret N, F_ST0 1 | F_CDECL 16}.
// A row counts only when the VA's E9 really reaches the entry (dcall_build); [direct_calls] default 0 = unused.
#include "../../x32common/include/dcall.h"
#if DCALL_ENABLE   // bsp_ultra only (CMakeLists.txt): module harnesses link without dcall.cpp
static constexpr dcall::EntryRow kpcore32_dc_rows[] = {
    {::game::exe::fn::other::BSP_Profiler_BeginCounterRecord, (const void*)&pcore32_profiler_begin_record_be3260, 0, 0, 0u},
    {::game::exe::fn::other::BSP_ProfilerCounterRecord_End, (const void*)&pcore32_profiler_record_end_be32b0, 0, 0, 0u},
    {::game::exe::fn::other::BSP_Profiler_BeginCounter, (const void*)&pcore32_profiler_begin_counter_be3640, 1, 4, 0u},
    {::game::exe::fn::other::BSP_Profiler_EndCounter, (const void*)&pcore32_profiler_end_counter_be3660, 1, 4, 0u},
    {::game::exe::fn::other::BSP_PerfCounter_CalibrateTicksPerSecond, (const void*)&pcore32_perfcounter_calibrate_be3310, 0, 0, dcall::F_ST0},
    {::game::exe::fn::other::BSP_Profiler_GetInstance, (const void*)&pcore32_profiler_get_instance_4c1dd0, 0, 0, 0u},
    {::game::exe::fn::other::BSP_ObserverDispatchStorage_StaticPublish, (const void*)&pcore32_observer_static_publish_ccd6a0, 0, 0, 0u},
    {::game::exe::fn::other::BSP_Static_DestroyPhysicalProviderPool, (const void*)&pcore32_static_destroy_provider_pool_ce10f0, 0, 0, 0u},
    {::game::exe::fn::other::BSP_FileManager_SetCachedLoad, (const void*)&pcore32_filemanager_set_cached_load_bd9f90, 1, 4, 0u},
    {::game::exe::fn::other::BSP_EntityRegistry_DestroyIdPair, (const void*)&pcore32_entity_registry_destroy_pair_cdf500, 0, 0, 0u},
    {::game::exe::fn::other::BSP_DeclarationRegistry_Acquire, (const void*)&pcore32_declaration_acquire_b31d20, 1, 4, 0u},
    {::game::exe::fn::other::BSP_NativeDeclarationRecordArray_Destroy, (const void*)&pcore32_declaration_array_destroy_b316a0, 0, 0, 0u},
    {::game::exe::fn::other::BSP_MPKG_EntryExists, (const void*)&pcore32_mpkg_entry_exists_bb8e00, 1, 4, 0u},
    {::game::exe::fn::scene::fileHasMore, (const void*)&pcore32_structured_has_remaining_715bf0, 0, 0, 0u},
    {::game::exe::fn::other::BSP_StructuredNode_ReadU32Discarded, (const void*)&pcore32_structured_read_u32_discarded_be99e0, 0, 0, 0u},
    {::game::exe::fn::scene::fileReadCount, (const void*)&pcore32_structured_read_dword38_be99f0, 0, 0, 0u},
    {::game::exe::fn::physics::readNumber, (const void*)&pcore32_structured_read_u32_out_be9a80, 1, 4, 0u},
    {::game::exe::fn::other::BSP_StructuredNodeRef_Release, (const void*)&pcore32_structured_ref_release_be9b80, 0, 0, 0u},
    {::game::exe::fn::scene::fileClosePart, (const void*)&pcore32_structured_handle_release_be9ed0, 0, 0, 0u},
    {::game::exe::fn::other::BSP_StructuredNode_Destroy, (const void*)&pcore32_structured_node_destroy_be9df0, 0, 0, 0u},
    {::game::exe::fn::other::BSP_StructuredNode_DeletingDestructor, (const void*)&pcore32_structured_node_delete_be9fc0, 1, 4, 0u},
    {::game::exe::fn::other::BSP_StructuredReader_Destroy, (const void*)&pcore32_structured_reader_destroy_be9f10, 0, 0, 0u},
    {::game::exe::fn::other::BSP_StructuredNode_ReadString, (const void*)&pcore32_structured_read_string_be9fe0, 1, 4, 0u},
    {::game::exe::fn::scene::fileOpenPart, (const void*)&pcore32_structured_create_child_bea680, 1, 4, 0u},
    {::game::exe::fn::other::BSP_ProfileBonusRecord_Assign, (const void*)&pcore32_profile_bonus_assign_61f4a0, 1, 4, 0u},
    {::game::exe::fn::other::BSP_SaveReader_ReadObserverRef_006e6a60, (const void*)&pcore32_savereader_read_observer_ref_6e6a60, 2, 8, 0u},
    {::game::exe::fn::other::BSP_StorageOperation_ReadImmediate, (const void*)&pcore32_storage_read_immediate_bd4380, 2, 8, 0u},
    {::game::exe::fn::other::BSP_PcStorage_StampValidMarker, (const void*)&pcore32_pcstorage_stamp_marker_beaf70, 1, 4, 0u},
    {::game::exe::fn::other::BSP_FileProvider_ResolveLogicalName, (const void*)&pcore32_fileprovider_resolve_bf0fb0, 2, 8, 0u},
    {::game::exe::fn::physicalProviderPool::returnSlot, (const void*)&pcore32_provider_pool_return_slot_bf2fc0, 1, 4, 0u},
    {::game::exe::fn::other::BSP_PhysicalDirectory_BuildPath, (const void*)&pcore32_physdir_build_path_bf3970, 2, 8, 0u},
    {::game::exe::fn::other::BSP_PhysicalDirectory_ReplacePathIfExists, (const void*)&pcore32_physdir_replace_if_exists_bf39c0, 1, 4, 0u},
    {::game::exe::fn::other::BSP_Win32Platform_RunLoop, (const void*)&pcore32_platform_run_loop_bec1a0, 0, 0, 0u},
    {::game::exe::fn::effects::pumpMessages, (const void*)&pcore32_platform_pump_load_messages_beccd0, 0, 0, 0u},
    {::game::exe::fn::other::BSP_Win32Platform_UpdateCursorFocusState, (const void*)&pcore32_platform_update_cursor_becb20, 1, 4, 0u},
    {::game::exe::fn::other::BSP_PhysicalDirectory_Exists, (const void*)&pcore32_physdir_exists_bf3f70, 1, 4, 0u},
    {::game::exe::fn::other::BSP_StructuredNode_ConstructChild, (const void*)&pcore32_structured_construct_child_bea250, 1, 4, 0u},
    {::game::exe::fn::other::BSP_PhysicalDirectory_Open, (const void*)&pcore32_physdir_open_bf4ba0, 2, 8, 0u},
    {::game::exe::fn::other::BSP_PhysicalDirectory_PollReadCompletions, (const void*)&pcore32_physdir_poll_bf46b0, 0, 0, 0u},
    {::game::exe::fn::other::BSP_PhysicalDirectory_OpenFileOverlapped, (const void*)&pcore32_physdir_open_overlapped_bf43b0, 4, 16, 0u},
    {::game::exe::fn::other::BSP_ProfileManager_WriteOtherCheckpoints, (const void*)&pcore32_profile_write_other_checkpoints_437250, 0, 0, 0u},
    {::game::exe::fn::other::BSP_HardwareRegistry_ReadValue, (const void*)&pcore32_hwreg_read_value_98d4e0, 2, 8, 0u},
    {::game::exe::fn::other::BSP_HardwareRegistry_ReadString, (const void*)&pcore32_hwreg_read_string_98d5f0, 1, 4, 0u},
    {::game::exe::fn::other::BSP_HardwareInfo_WriteDefaultOptionsFile, (const void*)&pcore32_hwinfo_write_default_options_98f430, 1, 4, 0u},
    {::game::exe::fn::other::BSP_HardwareInfo_SupportsDisplayMode, (const void*)&pcore32_hwinfo_supports_mode_98e0e0, 2, 8, 0u},
    {::game::exe::fn::win32::getUserGeographyRegion, (const void*)&pcore32_win32_geo_region_439100, 0, 0, 0u},
    {::game::exe::fn::other::BSP_Win32_IsUserAdministrator, (const void*)&pcore32_win32_is_admin_551cd0, 0, 0, 0u},
    {::game::exe::fn::other::BSP_ErrorReporter_FailUnknownAssertion, (const void*)&pcore32_error_fail_unknown_bf1fb0, 0, 0, 0u},
    {::game::exe::fn::other::BSP_RamImage_LoadTgaFile, (const void*)&pcore32_ramimage_load_tga_beffa0, 0, 0, 0u},
    {::game::exe::fn::other::BSP_ProfileManager_SaveCheckpoint, (const void*)&pcore32_profile_save_checkpoint_438020, 0, 0, 0u},
    {::game::exe::fn::mission::afterStorage, (const void*)&pcore32_storage_run_continuation_6adb50, 0, 0, 0u},
    {::game::exe::fn::other::BSP_NativeDeclarationRecordArray_Resize, (const void*)&pcore32_declaration_array_resize_b30270, 1, 4, 0u},
    {::game::exe::fn::scene::takeDeclaration, (const void*)&pcore32_declaration_registry_load_b305f0, 4, 16, 0u},
    {::game::exe::fn::other::BSP_Profiler_Construct, (const void*)&pcore32_profiler_construct_be3820, 0, 0, 0u},
    {::game::exe::fn::other::BSP_AssertionRecord_FormatReport, (const void*)&pcore32_assertion_format_report_bd2760, 1, 4, 0u},
    {::game::exe::fn::other::BSP_AssertionRecord_Destroy, (const void*)&pcore32_assertion_destroy_bd2a50, 0, 0, 0u},
    {::game::exe::fn::other::BSP_ErrorReporter_FailWithLocation, (const void*)&pcore32_error_fail_with_location_bd2b30, 0, 0, 0u},
    {::game::exe::fn::scene::PhysicalDirectory_GetFileDate, (const void*)&pcore32_physdir_get_file_date_bf3a80, 2, 8, 0u},
    {::game::exe::fn::other::BSP_ByteProfile65_Sample_009d6e50, (const void*)&pcore32_byteprofile_sample_9d6e50, 1, 4, dcall::F_ST0},
    {::game::exe::fn::other::BSP_HardwareInfo_RecommendDetailLevel, (const void*)&pcore32_hwinfo_recommend_detail_98df90, 0, 0, 0u},
};
extern "C" void __cdecl pcore32_dcall_register() {
    dcall_add_entry(dcall::M_PLATFORM_CORE, kpcore32_dc_rows, (int)(sizeof(kpcore32_dc_rows) / sizeof(kpcore32_dc_rows[0])));
}
#endif  // DCALL_ENABLE
#endif
