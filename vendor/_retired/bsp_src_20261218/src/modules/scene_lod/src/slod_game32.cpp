// slod_game32.cpp - x86 adapter of the scene/LOD/visibility port for bsp_ultra.dll (port_scene_lod_1211, 11/12/2026).
// CHUA GHEP, CHUA THU GAME.
//
// One entry per exe function with the exe calling convention: thiscall -> __fastcall(ecx = self, edx = junk, stack args),
// so MSVC emits exactly `ret 4*nstack` (decorated name @entry@(8+4*nstack)); harness/run_slod.py --abi reads the
// decorations from slod_game32.obj and checks them against the exe `ret N` (capstone) and the harness case `pop`.
// Precision (coordinator rule 11/12): every entry reads the caller's x87 control word (fnstcw) and runs the port under
// PcScope(PC24 | PC53) like guns::EnterPc - device thread CW 007F -> PC24, worker CW 027F -> PC53. The port itself is
// SSE2 (template R = float | double), so it never depends on the hardware PC; children stay in the exe at the caller CW.
// Replace only (no shadow): every function here has side effects through exe children (vcalls, GUI, sound, Lua).
// native-logic: [scene_lod] replace=0 (default) -> install nothing; replace=1 -> for each slod32_sites[] row whose bit is
// set in slod_enable_mask (default all rows), memcmp(addr, prolog, n) then HookJmp(addr, entry). See HOOK_NOTES.md.
#if defined(_M_IX86)
#include <intrin.h>
#include "slod_scene.h"
#include "slod_gui.h"
#include "slod_misc.h"
#include "slod_more.h"
#include "../../../shared/ipc/lift_counter.h"   // plain call counters (BSP_LIFT_PLAIN_COUNTER), L 13/12
using namespace slod;

extern "C" {
volatile unsigned long long slod_enable_mask = ~0ull;   // bit fn (slod_call id): 1 = row may be installed
volatile long slod32_calls[64];                         // entries per fn (report)
volatile long slod32_pc53[64];                          // ... of which from a PC53 thread
}

namespace {
inline int EnterPc(int fn) {
    const unsigned b = pc_bits_now();
    ::lift_bridge::Count(&slod32_calls[fn]);
    if (b) ::lift_bridge::Count(&slod32_pc53[fn]);
    return b ? PC53 : PC24;
}
}  // namespace

#define SLOD_ENTER(fn) PcScope pcs_(EnterPc(fn))

// ------------------------------------------------------------------ scene / frustum / LOD
extern "C" void __fastcall slod32_node_set_visibility_b6da70(u32 s, u32, u32 f, u32 rec) { SLOD_ENTER(12); Game32Env e; node_set_visibility_b6da70(e, s, f, rec); }
extern "C" void __fastcall slod32_scene_traverse_b72190(u32 s, u32, u32 ctx) { SLOD_ENTER(1); Game32Env e; scene_traverse_b72190(e, s, ctx); }
extern "C" void __fastcall slod32_owner_restore_visibility_84f000(u32 s, u32, u32 /*unused, ret 4*/) { SLOD_ENTER(6); Game32Env e; owner_restore_visibility_84f000(e, s); }
extern "C" void __fastcall slod32_part_refresh_visibility_4a7650(u32 s, u32) { SLOD_ENTER(13); Game32Env e; part_refresh_visibility_4a7650(e, s); }
extern "C" void __fastcall slod32_ship_part_refresh_visibility_4ac0b0(u32 s, u32) { SLOD_ENTER(32); Game32Env e; part_refresh_visibility_4a7650(e, s); }
extern "C" void __fastcall slod32_entity_refresh_visibility_484940(u32 s, u32) { SLOD_ENTER(33); Game32Env e; entity_refresh_visibility_484940(e, s); }
extern "C" u32 __fastcall slod32_cockpit_is_node_visible_b3c550(u32 s, u32) { SLOD_ENTER(20); Game32Env e; return cockpit_is_node_visible_b3c550(e, s); }
extern "C" u32 __fastcall slod32_frustum_extract_b653f0(u32 s, u32, u32 m) { SLOD_ENTER(14); Game32Env e; return frustum_extract_b653f0(e, s, m); }
extern "C" void __fastcall slod32_planeset_assign_b658e0(u32 s, u32, u32 src, u32 tag) { SLOD_ENTER(16); Game32Env e; planeset_assign_b658e0(e, s, src, tag); }
extern "C" u32 __fastcall slod32_camera_get_frustum_b70710(u32 s, u32) { SLOD_ENTER(17); Game32Env e; return camera_get_frustum_b70710(e, s); }
extern "C" float __fastcall slod32_particle_lod_fade_af4130(u32 s, u32, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4) { SLOD_ENTER(5); Game32Env e; return particle_lod_fade_af4130(e, s, a0, a1, a2, a3, a4); }
extern "C" float __fastcall slod32_model_lod_fade_af6300(u32 s, u32, u32 cam) { SLOD_ENTER(9); Game32Env e; return model_lod_fade_af6300(e, s, cam); }
extern "C" u32 __fastcall slod32_model_update_visibility_af6360(u32 s, u32, u32 cam) { SLOD_ENTER(18); Game32Env e; return model_update_visibility_af6360(e, s, cam); }
extern "C" u32 __fastcall slod32_particle_sphere_visible_af3f80(u32 s, u32, u32 a0, u32 a1, u32 a2, u32 a3) { SLOD_ENTER(25); Game32Env e; return particle_sphere_visible_af3f80(e, s, a0, a1, a2, a3); }
extern "C" void __fastcall slod32_foliage_build_visible_af0c50(u32 s, u32, u32 a0, u32 a1) { SLOD_ENTER(7); Game32Env e; foliage_build_visible_af0c50(e, s, a0, a1); }
// ------------------------------------------------------------------ misc (weapon, model groups, foliage, gunnery)
extern "C" void __fastcall slod32_gun_apply_wreck_7297b0(u32 s, u32) { SLOD_ENTER(8); Game32Env e; gun_apply_wreck_7297b0(e, s); }
extern "C" void __fastcall slod32_modelgroups_select_710bb0(u32 s, u32, u32 idx) { SLOD_ENTER(34); Game32Env e; modelgroups_select_710bb0(e, s, idx); }
extern "C" u32 __fastcall slod32_bushcell_cull_ae1a10(u32 s, u32, u32 a0, u32 a1) { SLOD_ENTER(29); Game32Env e; return bushcell_cull_ae1a10(e, s, a0, a1); }
extern "C" u32 __fastcall slod32_gunnery_trace_los_864680(u32 s, u32, u32 a0, u32 a1, u32 a2) { SLOD_ENTER(23); Game32Env e; return gunnery_trace_los_864680(e, s, a0, a1, a2); }
// ------------------------------------------------------------------ GUI
extern "C" u32 __fastcall slod32_gui_is_visible_a9e0d0(u32 s, u32) { SLOD_ENTER(2); Game32Env e; return gui_is_visible_a9e0d0(e, s); }
extern "C" u32 __fastcall slod32_gui_layer_is_visible_aa38e0(u32 s, u32) { SLOD_ENTER(11); Game32Env e; return gui_layer_is_visible_aa38e0(e, s); }
extern "C" void __fastcall slod32_gui_propagate_aa8450(u32 s, u32, u32 a0, u32 a1, u32 a2, u32 a3, u32 a4) { SLOD_ENTER(3); Game32Env e; gui_propagate_aa8450(e, s, a0, a1, a2, a3, a4); }
extern "C" void __fastcall slod32_gui_set_visible_aa8530(u32 s, u32, u32 a0) { SLOD_ENTER(4); Game32Env e; gui_set_visible_aa8530(e, s, a0); }
extern "C" void __fastcall slod32_gui_layer_set_visible_ac4450(u32 s, u32, u32 a0) { SLOD_ENTER(15); Game32Env e; gui_layer_set_visible_ac4450(e, s, a0); }
extern "C" void __fastcall slod32_commandbar_set_all_visible_543210(u32 s, u32, u32 a0) { SLOD_ENTER(26); Game32Env e; commandbar_set_all_visible_543210(e, s, a0); }
extern "C" void __fastcall slod32_game_apply_gui_visibility_4c6c70(u32 s, u32) { SLOD_ENTER(19); Game32Env e; game_apply_gui_visibility_4c6c70(e, s); }
extern "C" u32 __fastcall slod32_hudmap_icon_update_59cef0(u32 s, u32, u32 a0) { SLOD_ENTER(22); Game32Env e; return hudmap_icon_update_59cef0(e, s, a0); }
extern "C" void __fastcall slod32_gui_icon_visibility_changed_ab6120(u32 s, u32, u32 a0) { SLOD_ENTER(10); Game32Env e; gui_icon_visibility_changed_ab6120(e, s, a0); }
extern "C" void __fastcall slod32_gui_sound_set_visible_acdf10(u32 s, u32, u32 a0) { SLOD_ENTER(21); Game32Env e; gui_sound_set_visible_acdf10(e, s, a0); }
extern "C" void __fastcall slod32_game_set_gui_layers_visible_4d9830(u32 s, u32, u32 a0) { SLOD_ENTER(31); Game32Env e; game_set_gui_layers_visible_4d9830(e, s, a0); }
// ------------------------------------------------------------------ Lua / data
extern "C" u32 __fastcall slod32_mshd_lodphase_read_b5b240(u32 s, u32, u32 t) { SLOD_ENTER(30); Game32Env e; return mshd_lodphase_read_b5b240(e, s, t); }
extern "C" u32 __fastcall slod32_lua_explode_to_parts_88e1b0(u32 L, u32) { SLOD_ENTER(27); Game32EnvLua e; return lua_explode_to_parts_88e1b0(e, L); }
extern "C" u32 __fastcall slod32_lua_set_visibility_8a13d0(u32 L, u32) { SLOD_ENTER(28); Game32EnvLua e; return lua_set_visibility_8a13d0(e, L); }
extern "C" void __fastcall slod32_terrain_visgroup_build_adc930(u32 s, u32, u32 src, u32 dims) { SLOD_ENTER(24); Game32Env e; terrain_visgroup_build_adc930(e, s, src, dims); }

// ------------------------------------------------------------------ site table for native-logic
// prolog = first whole instructions (>= 5 bytes, no relative operand) of bsp_vanilla.exe == bsp_hybrid.exe (tools/sites.py,
// 11/12). pop = exe `ret N` (checked by run_slod.py --abi against the decorated entry name and the harness case).
struct Slod32Site {
    int fn;
    u32 addr;
    u8 n;
    u8 prolog[11];
    u8 pop;
    void* entry;
    const char* name;
};
#define S_(fn, addr, pop, entry, name, n, ...) {fn, addr, n, {__VA_ARGS__}, pop, (void*)entry, name}
extern "C" const Slod32Site slod32_sites[] = {
    S_(1, ::game::exe::fn::other::BSP_Scene_TraverseVisibleNodes, 4, slod32_scene_traverse_b72190, "Scene_TraverseVisibleNodes", 5, 0xF3, 0x0F, 0x10, 0x41, 0x18),
    S_(2, ::game::exe::fn::hud::BSP_GuiWidget_IsVisible, 0, slod32_gui_is_visible_a9e0d0, "GuiWidget_IsVisible", 5, 0x8B, 0x41, 0x4C, 0x85, 0xC0),
    S_(3, ::game::exe::fn::hud::BSP_GuiWidget_PropagateVisibility, 20, slod32_gui_propagate_aa8450, "GuiWidget_PropagateVisibility", 6, 0x83, 0xEC, 0x0C, 0x57, 0x8B, 0xF9),
    S_(4, ::game::exe::fn::guiWidget::setVisible, 4, slod32_gui_set_visible_aa8530, "GuiWidget_SetVisible", 6, 0x51, 0x53, 0x56, 0x57, 0x8B, 0xF9),
    S_(5, ::game::exe::fn::effects::systemFade, 20, slod32_particle_lod_fade_af4130, "ParticleSystem_ComputeLodFade", 8, 0x83, 0xEC, 0x28, 0xF3, 0x0F, 0x10, 0x41, 0x68),
    S_(6, ::game::exe::fn::other::BSP_owner_restore_visibility_0084f000, 4, slod32_owner_restore_visibility_84f000, "owner_restore_visibility", 6, 0x8B, 0x81, 0x9C, 0x01, 0x00, 0x00),
    S_(7, ::game::exe::fn::ocean::BSP_FoliageGroups_BuildVisibleSet, 8, slod32_foliage_build_visible_af0c50, "FoliageGroups_BuildVisibleSet", 5, 0x83, 0xEC, 0x10, 0x53, 0x55),
    S_(8, ::game::exe::fn::gun::showState, 0, slod32_gun_apply_wreck_7297b0, "Gun_ApplyWreckVisibility", 10, 0x56, 0x8B, 0xC1, 0x83, 0xB8, 0x58, 0x03, 0x00, 0x00, 0x00),
    S_(9, ::game::exe::fn::effects::modelFade, 4, slod32_model_lod_fade_af6300, "NativeParticleModel_ComputeLodFade", 7, 0x56, 0x8B, 0xF1, 0x8B, 0x4C, 0x24, 0x08),
    S_(10, ::game::exe::fn::hud::BSP_GuiIcon_VisibilityChanged, 4, slod32_gui_icon_visibility_changed_ab6120, "GuiIcon_VisibilityChanged", 8, 0x6A, 0xFF, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(11, ::game::exe::fn::hud::BSP_GuiLayer_IsVisible, 0, slod32_gui_layer_is_visible_aa38e0, "GuiLayer_IsVisible", 6, 0x8A, 0x81, 0xF5, 0x00, 0x00, 0x00),
    S_(12, ::game::exe::fn::node::setVisibility, 8, slod32_node_set_visibility_b6da70, "SceneNode_SetVisibilityFactor", 6, 0xF3, 0x0F, 0x10, 0x44, 0x24, 0x04),
    S_(13, ::game::exe::fn::planes::BSP_PlanePart_RefreshVisibility, 0, slod32_part_refresh_visibility_4a7650, "PlanePart_RefreshVisibility", 9, 0x56, 0x8B, 0xF1, 0x8B, 0x86, 0x78, 0x01, 0x00, 0x00),
    S_(14, ::game::exe::fn::other::BSP_Frustum_ExtractAndNormalize, 4, slod32_frustum_extract_b653f0, "Frustum_ExtractAndNormalize", 6, 0x8B, 0x44, 0x24, 0x04, 0xD9, 0x00),
    S_(15, ::game::exe::fn::hud::BSP_GuiLayer_SetVisible, 4, slod32_gui_layer_set_visible_ac4450, "GuiLayer_SetVisible", 5, 0x53, 0x8B, 0x5C, 0x24, 0x08),
    S_(16, ::game::exe::fn::planes::BSP_PlaneSet_AssignSixFrustumPlanes, 8, slod32_planeset_assign_b658e0, "PlaneSet_AssignSixFrustumPlanes", 6, 0x8B, 0x44, 0x24, 0x04, 0xD9, 0x00),
    S_(17, ::game::exe::fn::scene::cameraPlanes, 0, slod32_camera_get_frustum_b70710, "Camera_GetFrustum", 6, 0x83, 0xEC, 0x60, 0x56, 0x8B, 0xF1),
    S_(18, ::game::exe::fn::models::BSP_NativeParticleModel_UpdateVisibility, 4, slod32_model_update_visibility_af6360, "NativeParticleModel_UpdateVisibility", 5, 0x8B, 0x44, 0x24, 0x04, 0x56),
    S_(19, ::game::exe::fn::hud::BSP_Game_ApplyGuiVisibility, 0, slod32_game_apply_gui_visibility_4c6c70, "Game_ApplyGuiVisibility", 5, 0xA1, 0xB4, 0x98, 0xE1, 0x00),
    S_(20, ::game::exe::fn::other::BSP_CockpitHelper_IsNodeVisible, 0, slod32_cockpit_is_node_visible_b3c550, "CockpitHelper_IsNodeVisible", 5, 0x8B, 0x41, 0x08, 0x85, 0xC0),
    S_(21, ::game::exe::fn::hud::BSP_GuiSound_SetVisible, 4, slod32_gui_sound_set_visible_acdf10, "GuiSound_SetVisible", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(22, ::game::exe::fn::hud::BSP_HudMapIcon_UpdateSizeAndVisibility, 4, slod32_hudmap_icon_update_59cef0, "HudMapIcon_UpdateSizeAndVisibility", 11, 0x83, 0xEC, 0x14, 0xF3, 0x0F, 0x10, 0x05, 0x4C, 0xA2, 0xD7, 0x00),
    S_(23, ::game::exe::fn::hit::traceLine, 12, slod32_gunnery_trace_los_864680, "UnitGunneryVisibility_TraceLineOfSight", 6, 0x64, 0xA1, 0x00, 0x00, 0x00, 0x00),
    S_(24, ::game::exe::fn::ocean::BSP_TerrainVisibilityGroup_BuildFromSource_Provi, 8, slod32_terrain_visgroup_build_adc930, "TerrainVisibilityGroup_BuildFromSource", 7, 0x6A, 0xFF, 0x68, 0x46, 0x9A, 0xCB, 0x00),
    S_(25, ::game::exe::fn::effects::systemIsSeen, 16, slod32_particle_sphere_visible_af3f80, "ParticleSystem_IsSphereVisible", 9, 0x83, 0xEC, 0x10, 0xD9, 0x81, 0x8C, 0x00, 0x00, 0x00),
    S_(26, ::game::exe::fn::other::BSP_CommandBar_SetAllButtonsVisible_00543210, 4, slod32_commandbar_set_all_visible_543210, "CommandBar_SetAllButtonsVisible", 6, 0x53, 0x55, 0x56, 0x8B, 0x71, 0x08),
    S_(27, ::game::exe::fn::models::BSP_LuaBinding_ExplodeToParts, 0, slod32_lua_explode_to_parts_88e1b0, "LuaBinding_ExplodeToParts", 7, 0x6A, 0xFF, 0x68, 0xBF, 0x7E, 0xC9, 0x00),
    S_(28, ::game::exe::fn::camera::BSP_LuaBinding_SetVisibility, 0, slod32_lua_set_visibility_8a13d0, "LuaBinding_SetVisibility", 7, 0x6A, 0xFF, 0x68, 0xFA, 0xB1, 0xC9, 0x00),
    S_(29, ::game::exe::fn::models::BSP_BushCell_CullAndEmitLod, 8, slod32_bushcell_cull_ae1a10, "BushCell_CullAndEmitLod", 8, 0x83, 0xEC, 0x18, 0x53, 0x8B, 0x5C, 0x24, 0x20),
    S_(30, ::game::exe::fn::models::BSP_MshdLodPhase_ReadLua, 4, slod32_mshd_lodphase_read_b5b240, "MshdLodPhase_ReadLua", 7, 0x6A, 0xFF, 0x68, 0xD0, 0x0B, 0xCC, 0x00),
    S_(31, ::game::exe::fn::hud::BSP_Game_SetGuiLayersVisible, 4, slod32_game_set_gui_layers_visible_4d9830, "Game_SetGuiLayersVisible", 7, 0x6A, 0xFF, 0x68, 0xF2, 0x65, 0xC6, 0x00),
    S_(32, ::game::exe::fn::ships::BSP_ShipPart_RefreshVisibility, 0, slod32_ship_part_refresh_visibility_4ac0b0, "ShipPart_RefreshVisibility", 9, 0x56, 0x8B, 0xF1, 0x8B, 0x86, 0x78, 0x01, 0x00, 0x00),
    S_(33, ::game::exe::fn::other::BSP_SceneEntity_RefreshVisibilityFactor, 0, slod32_entity_refresh_visibility_484940, "SceneEntity_RefreshVisibilityFactor", 9, 0x56, 0x8B, 0xF1, 0x8B, 0x86, 0x78, 0x01, 0x00, 0x00),
    S_(34, ::game::exe::fn::models::BSP_ModelGroups_SelectVisibleGroup, 4, slod32_modelgroups_select_710bb0, "ModelGroups_SelectVisibleGroup", 5, 0x83, 0xEC, 0x28, 0x55, 0x56),
};
#undef S_
extern "C" const int slod32_nsites = (int)(sizeof(slod32_sites) / sizeof(slod32_sites[0]));

// ---- dcall DC_ENTRY rows (claude2 direct_calls_1312, generated by tools/gen_entry_rows.py; CHUA THU) ----
// 34 rows: {exe VA, the HookJmp target (exe-convention C entry), stack dwords, ret N, F_ST0 1 | F_CDECL 16}.
// A row counts only when the VA's E9 really reaches the entry (dcall_build); [direct_calls] default 0 = unused.
#include "../../x32common/include/dcall.h"
#if DCALL_ENABLE   // bsp_ultra only (CMakeLists.txt): module harnesses link without dcall.cpp
static constexpr dcall::EntryRow kslod32_dc_rows[] = {
    {::game::exe::fn::other::BSP_Scene_TraverseVisibleNodes, (const void*)&slod32_scene_traverse_b72190, 1, 4, 0u},
    {::game::exe::fn::hud::BSP_GuiWidget_IsVisible, (const void*)&slod32_gui_is_visible_a9e0d0, 0, 0, 0u},
    {::game::exe::fn::hud::BSP_GuiWidget_PropagateVisibility, (const void*)&slod32_gui_propagate_aa8450, 5, 20, 0u},
    {::game::exe::fn::guiWidget::setVisible, (const void*)&slod32_gui_set_visible_aa8530, 1, 4, 0u},
    {::game::exe::fn::effects::systemFade, (const void*)&slod32_particle_lod_fade_af4130, 5, 20, dcall::F_ST0},
    {::game::exe::fn::other::BSP_owner_restore_visibility_0084f000, (const void*)&slod32_owner_restore_visibility_84f000, 1, 4, 0u},
    {::game::exe::fn::ocean::BSP_FoliageGroups_BuildVisibleSet, (const void*)&slod32_foliage_build_visible_af0c50, 2, 8, 0u},
    {::game::exe::fn::gun::showState, (const void*)&slod32_gun_apply_wreck_7297b0, 0, 0, 0u},
    {::game::exe::fn::effects::modelFade, (const void*)&slod32_model_lod_fade_af6300, 1, 4, dcall::F_ST0},
    {::game::exe::fn::hud::BSP_GuiIcon_VisibilityChanged, (const void*)&slod32_gui_icon_visibility_changed_ab6120, 1, 4, 0u},
    {::game::exe::fn::hud::BSP_GuiLayer_IsVisible, (const void*)&slod32_gui_layer_is_visible_aa38e0, 0, 0, 0u},
    {::game::exe::fn::node::setVisibility, (const void*)&slod32_node_set_visibility_b6da70, 2, 8, 0u},
    {::game::exe::fn::planes::BSP_PlanePart_RefreshVisibility, (const void*)&slod32_part_refresh_visibility_4a7650, 0, 0, 0u},
    {::game::exe::fn::other::BSP_Frustum_ExtractAndNormalize, (const void*)&slod32_frustum_extract_b653f0, 1, 4, 0u},
    {::game::exe::fn::hud::BSP_GuiLayer_SetVisible, (const void*)&slod32_gui_layer_set_visible_ac4450, 1, 4, 0u},
    {::game::exe::fn::planes::BSP_PlaneSet_AssignSixFrustumPlanes, (const void*)&slod32_planeset_assign_b658e0, 2, 8, 0u},
    {::game::exe::fn::scene::cameraPlanes, (const void*)&slod32_camera_get_frustum_b70710, 0, 0, 0u},
    {::game::exe::fn::models::BSP_NativeParticleModel_UpdateVisibility, (const void*)&slod32_model_update_visibility_af6360, 1, 4, 0u},
    {::game::exe::fn::hud::BSP_Game_ApplyGuiVisibility, (const void*)&slod32_game_apply_gui_visibility_4c6c70, 0, 0, 0u},
    {::game::exe::fn::other::BSP_CockpitHelper_IsNodeVisible, (const void*)&slod32_cockpit_is_node_visible_b3c550, 0, 0, 0u},
    {::game::exe::fn::hud::BSP_GuiSound_SetVisible, (const void*)&slod32_gui_sound_set_visible_acdf10, 1, 4, 0u},
    {::game::exe::fn::hud::BSP_HudMapIcon_UpdateSizeAndVisibility, (const void*)&slod32_hudmap_icon_update_59cef0, 1, 4, 0u},
    {::game::exe::fn::hit::traceLine, (const void*)&slod32_gunnery_trace_los_864680, 3, 12, 0u},
    {::game::exe::fn::ocean::BSP_TerrainVisibilityGroup_BuildFromSource_Provi, (const void*)&slod32_terrain_visgroup_build_adc930, 2, 8, 0u},
    {::game::exe::fn::effects::systemIsSeen, (const void*)&slod32_particle_sphere_visible_af3f80, 4, 16, 0u},
    {::game::exe::fn::other::BSP_CommandBar_SetAllButtonsVisible_00543210, (const void*)&slod32_commandbar_set_all_visible_543210, 1, 4, 0u},
    {::game::exe::fn::models::BSP_LuaBinding_ExplodeToParts, (const void*)&slod32_lua_explode_to_parts_88e1b0, 0, 0, 0u},
    {::game::exe::fn::camera::BSP_LuaBinding_SetVisibility, (const void*)&slod32_lua_set_visibility_8a13d0, 0, 0, 0u},
    {::game::exe::fn::models::BSP_BushCell_CullAndEmitLod, (const void*)&slod32_bushcell_cull_ae1a10, 2, 8, 0u},
    {::game::exe::fn::models::BSP_MshdLodPhase_ReadLua, (const void*)&slod32_mshd_lodphase_read_b5b240, 1, 4, 0u},
    {::game::exe::fn::hud::BSP_Game_SetGuiLayersVisible, (const void*)&slod32_game_set_gui_layers_visible_4d9830, 1, 4, 0u},
    {::game::exe::fn::ships::BSP_ShipPart_RefreshVisibility, (const void*)&slod32_ship_part_refresh_visibility_4ac0b0, 0, 0, 0u},
    {::game::exe::fn::other::BSP_SceneEntity_RefreshVisibilityFactor, (const void*)&slod32_entity_refresh_visibility_484940, 0, 0, 0u},
    {::game::exe::fn::models::BSP_ModelGroups_SelectVisibleGroup, (const void*)&slod32_modelgroups_select_710bb0, 1, 4, 0u},
};
extern "C" void __cdecl slod32_dcall_register() {
    dcall_add_entry(dcall::M_SCENE_LOD, kslod32_dc_rows, (int)(sizeof(kslod32_dc_rows) / sizeof(kslod32_dc_rows[0])));
}
#endif  // DCALL_ENABLE
#endif
