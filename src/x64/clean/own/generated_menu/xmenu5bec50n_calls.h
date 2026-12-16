// xmenu5bec50n_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu5bec50n_types.h"

namespace game::xmenu5bec50n {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kText_C = 0xCF12FC;   // "_C"
constexpr u32 kText_D = 0xCF1308;   // "_D"
constexpr u32 kText_E = 0xCF1304;   // "_E"
constexpr u32 kText_GUI_minimap = 0xCF13E0;   // "GUI_minimap"
constexpr u32 kText_ICH = 0xCF130C;   // "_ICH"
constexpr u32 kText_ICL = 0xCF1314;   // "_ICL"
constexpr u32 kText_ICM = 0xCF131C;   // "_ICM"
constexpr u32 kText_ICS = 0xCF1324;   // "_ICS"
constexpr u32 kText_S = 0xCF1300;   // "_S"
constexpr u32 kText_bluecapture_Section = 0xCF1354;   // "bluecapture_Section"
constexpr u32 kText_cBorderFlash = 0xCF1298;   // "cBorderFlash"
constexpr u32 kText_cWorldBorderNWSE = 0xCF12A8;   // "cWorldBorderNWSE"
constexpr u32 kText_cWorldCamPos = 0xCF13B8;   // "cWorldCamPos"
constexpr u32 kText_capture_icon_Group = 0xCF13A4;   // "capture_icon_Group"
constexpr u32 kText_capturebg_Section = 0xCF132C;   // "capturebg_Section"
constexpr u32 kText_dds = 0xCE9BC8;   // ".dds"
constexpr u32 kText_icon_big_Icon = 0xCF1368;   // "icon_big_Icon"
constexpr u32 kText_icon_big_item_Icon = 0xCF1390;   // "icon_big_item_Icon"
constexpr u32 kText_icon_big_item_hit_Icon = 0xCF1378;   // "icon_big_item_hit_Icon"
constexpr u32 kText_interface_textures_gui_radarshots = 0xCF12D0;   // "interface/textures/gui/radarshots/"
constexpr u32 kText_map_bordergrid_tga = 0xCF12BC;   // "map_bordergrid.tga"
constexpr u32 kText_minimap_islandmap_Icon = 0xCF13C8;   // "minimap_islandmap_Icon"
constexpr u32 kText_redcapture_Section = 0xCF1340;   // "redcapture_Section"
constexpr u32 kText_xxx = 0xCF12F4;   // "_xxx"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline Ref<Object_13>& g_F8D394 = global<Ref<Object_13>>(0xF8D394);
namespace exe {
inline GuiWidget* GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<GuiWidget*>(0xAA5840, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<GuiWidget*>(0xAA7E00, self, {a1, a2}); }
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return call<s32>(0xB189F0, self, {a1, a2}); }
inline s32 Material_RegisterFloat4ArrayParameter(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xB18AC0, self, {a1, a2, a3}); }
inline s32 Material_RegisterFloat3Parameter(Word self, Word a1, Word a2) { return call<s32>(0xB18AE0, self, {a1, a2}); }
inline s32 Material_RegisterFloatParameter(Word self, Word a1, Word a2) { return call<s32>(0xB18B20, self, {a1, a2}); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return call<s32>(0xB6DB70, self); }
inline Object_7* MeshObject_GetElement(Word self, Word a1) { return call<Object_7*>(0xB732C0, self, {a1}); }
inline MeshObject* GeneratedModel_GetGeometry(Word self, Word a1) { return call<MeshObject*>(0xB74640, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, 0x41DD20, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 NativeString_Append(Word self, Word a1) { return callVia<s32>(k3_00425E10, 0x425E10, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline String* NativeString_ConstructPrefixedHeader(Word self, Word edx_, Word ebx_, Word a1) { return callWith<String*>(0x43C130, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {a1}); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return call<String*>(0x469840, self, {a1, a2, a3}); }
inline s32 Game_GetEffectiveGameMode(Word self) { return callVia<s32>(k3_004BCA50, 0x4BCA50, self); }
inline s32 NativeString_ReverseFindAnyByte(Word self, Word a1, Word a2) { return callVia<s32>(k3_004BCB80, 0x4BCB80, self, {a1, a2}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline s32 FrontEndScreen_Register(Word self) { return call<s32>(0x4F71D0, self); }
}
}
