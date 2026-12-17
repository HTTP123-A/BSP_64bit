// xmenu5bec50n_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu5bec50n_types.h"

namespace game::xmenu5bec50n {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kText_C = game::exe::var::rdata::rdata_CF12FC;   // "_C"
constexpr u32 kText_D = game::exe::var::rdata::rdata_CF1308;   // "_D"
constexpr u32 kText_E = game::exe::var::rdata::rdata_CF1304;   // "_E"
constexpr u32 kText_GUI_minimap = game::exe::var::text::GUI_minimap;   // "GUI_minimap"
constexpr u32 kText_ICH = game::exe::var::text::ICH;   // "_ICH"
constexpr u32 kText_ICL = game::exe::var::text::ICL;   // "_ICL"
constexpr u32 kText_ICM = game::exe::var::text::ICM;   // "_ICM"
constexpr u32 kText_ICS = game::exe::var::text::ICS;   // "_ICS"
constexpr u32 kText_S = game::exe::var::rdata::rdata_CF1300;   // "_S"
constexpr u32 kText_bluecapture_Section = game::exe::var::text::bluecapture_Section;   // "bluecapture_Section"
constexpr u32 kText_cBorderFlash = game::exe::var::text::cBorderFlash;   // "cBorderFlash"
constexpr u32 kText_cWorldBorderNWSE = game::exe::var::text::cWorldBorderNWSE;   // "cWorldBorderNWSE"
constexpr u32 kText_cWorldCamPos = game::exe::var::text::cWorldCamPos;   // "cWorldCamPos"
constexpr u32 kText_capture_icon_Group = game::exe::var::text::capture_icon_Group;   // "capture_icon_Group"
constexpr u32 kText_capturebg_Section = game::exe::var::text::capturebg_Section;   // "capturebg_Section"
constexpr u32 kText_dds = game::exe::var::text::dds;   // ".dds"
constexpr u32 kText_icon_big_Icon = game::exe::var::text::icon_big_Icon;   // "icon_big_Icon"
constexpr u32 kText_icon_big_item_Icon = game::exe::var::text::icon_big_item_Icon;   // "icon_big_item_Icon"
constexpr u32 kText_icon_big_item_hit_Icon = game::exe::var::text::icon_big_item_hit_Icon;   // "icon_big_item_hit_Icon"
constexpr u32 kText_interface_textures_gui_radarshots = game::exe::var::text::interface_textures_gui_radarshots;   // "interface/textures/gui/radarshots/"
constexpr u32 kText_map_bordergrid_tga = game::exe::var::text::map_bordergrid_tga;   // "map_bordergrid.tga"
constexpr u32 kText_minimap_islandmap_Icon = game::exe::var::text::minimap_islandmap_Icon;   // "minimap_islandmap_Icon"
constexpr u32 kText_redcapture_Section = game::exe::var::text::redcapture_Section;   // "redcapture_Section"
constexpr u32 kText_xxx = game::exe::var::text::xxx;   // "_xxx"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline Ref<Object_13>& g_F8D394 = global<Ref<Object_13>>(game::exe::var::mission::renderer);
namespace exe {
inline GuiWidget* GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<GuiWidget*>(game::exe::fn::weaponGroups::loadPage, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<GuiWidget*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B189F0, game::exe::fn::material::setTextureSlot, self, {a1, a2}); }
inline s32 Material_RegisterFloat4ArrayParameter(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00B18AC0, game::exe::fn::render::floats4, self, {a1, a2, a3}); }
inline s32 Material_RegisterFloat3Parameter(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B18AE0, game::exe::fn::effects::vectorOfMaterial, self, {a1, a2}); }
inline s32 Material_RegisterFloatParameter(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B18B20, game::exe::fn::effects::numberOfMaterial, self, {a1, a2}); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return callVia<s32>(k3_00B6DB70, game::exe::fn::node::refreshWorld, self); }
inline Object_7* MeshObject_GetElement(Word self, Word a1) { return callVia<Object_7*>(k3_00B732C0, game::exe::fn::effects::part, self, {a1}); }
inline MeshObject* GeneratedModel_GetGeometry(Word self, Word a1) { return callVia<MeshObject*>(k3_00B74640, game::exe::fn::effects::geometry, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, game::exe::fn::other::BSP_NativeString_DestroyStorage, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 NativeString_Append(Word self, Word a1) { return callVia<s32>(k3_00425E10, game::exe::fn::other::BSP_NativeString_Append, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline String* NativeString_ConstructPrefixedHeader(Word self, Word edx_, Word ebx_, Word a1) { return callWith<String*>(game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {a1}); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return callVia<String*>(k3_00469840, game::exe::fn::other::BSP_NativeString_Substring, self, {a1, a2, a3}); }
inline s32 Game_GetEffectiveGameMode(Word self) { return callVia<s32>(k3_004BCA50, game::exe::fn::session::gameMode, self); }
inline s32 NativeString_ReverseFindAnyByte(Word self, Word a1, Word a2) { return callVia<s32>(k3_004BCB80, game::exe::fn::other::BSP_NativeString_ReverseFindAnyByte, self, {a1, a2}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline s32 FrontEndScreen_Register(Word self) { return callVia<s32>(k3_004F71D0, game::exe::fn::weaponGroups::beginScreen, self); }
}
}
