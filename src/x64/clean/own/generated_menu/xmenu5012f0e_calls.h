// xmenu5012f0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu5012f0e_types.h"

namespace game::xmenu5012f0e {
constexpr u32 kText_FE_unitlib_nounlock = game::exe::var::text::FE_unitlib_nounlock;   // "FE.unitlib_nounlock"
constexpr u32 kText_HDR = game::exe::var::text::HDR;   // "HDR_"
constexpr u32 kText_MenuItem_Text = game::exe::var::text::MenuItem_Text;   // "MenuItem_Text"
constexpr u32 kText_ReflectionCubeMap = game::exe::var::text::ReflectionCubeMap;   // "ReflectionCubeMap"
constexpr u32 kText_StaticShadowTexture = game::exe::var::text::StaticShadowTexture;   // "StaticShadowTexture"
constexpr u32 kText_hdr_RCS_usn_04_Defend_G_dds = game::exe::var::text::hdr_RCS_usn_04_Defend_G_dds;   // "hdr_RCS_usn_04_Defend_G.dds"
constexpr u32 kText_hdr_RCS_usn_04_Defend_G_ocean_dds = game::exe::var::text::hdr_RCS_usn_04_Defend_G_ocean_dds;   // "hdr_RCS_usn_04_Defend_G_ocean.dds"
constexpr u32 kText_oceannormalmap04_tga = game::exe::var::text::oceannormalmap04_tga;   // "oceannormalmap04.tga"
constexpr u32 kText_s = game::exe::var::rdata::rdata_CEB484;   // "%s"
constexpr u32 kText_sky_069 = game::exe::var::text::sky_069;   // "sky_069"
constexpr u32 kText_white_tga = game::exe::var::text::white_tga;   // "white.tga"
constexpr u32 kText_x = game::exe::var::rdata::rdata_CEB580;   // "|.* |"
inline s32& g_CE221C = global<s32>(game::exe::var::imports::interlockedIncrement);
inline s32* const table_E084D8 = &global<s32>(game::exe::var::data::data_E084D8);
inline u8& g_F88A0C = global<u8>(game::exe::var::data::sceneOption1);
inline Ref<Object_23>& g_F8D394 = global<Ref<Object_23>>(game::exe::var::mission::renderer);
inline Ref<WorldParameterTable>& g_F8D434 = global<Ref<WorldParameterTable>>(game::exe::var::data::data_F8D434);
namespace exe {
inline GuiWidget* STL_inst(Word self, Word a1) { return callVia<GuiWidget*>(k3_00A9BE00, game::exe::fn::other::STL_inst_00a9be00, self, {a1}); }
inline GuiWidget* function_A9CA00(Word self) { return callVia<GuiWidget*>(k3_00A9CA00, game::exe::fn::other::fn_A9CA00, self); }
inline s32 GuiListbox_ResetHighlight(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A9CF30, game::exe::fn::render::BSP_GuiListbox_ResetHighlight, self, {a1, a2}); }
inline s32 GuiListbox_InsertRow(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A9D750, game::exe::fn::guiListbox::insertRow, self, {a1, a2, a3}); }
inline GuiText* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<GuiText*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline GuiWidget* GuiWidget_CloneSubtree(Word self, Word a1) { return callVia<GuiWidget*>(k3_00AAB4C0, game::exe::fn::widget::clone, self, {a1}); }
inline s32 GuiText_SetEllipsizedSource(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::hud::BSP_GuiText_SetEllipsizedSource, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline s32 WorldParameterTable_SetString(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B1B830, game::exe::fn::other::BSP_WorldParameterTable_SetString, self, {a1, a2}); }
inline s32 Camera_SetClearColorWord(Word self, Word a1) { return callVia<s32>(k3_00B6FE50, game::exe::fn::render::clearColour, self, {a1}); }
inline s32 SystemFogOwner_SetColor08(Word self, Word a1) { return callVia<s32>(k3_00B84C40, game::exe::fn::ocean::fogColour, self, {a1}); }
inline s32 SystemFogOwner_SetScalar68(Word self, Word a1) { return callVia<s32>(k3_00B84D00, game::exe::fn::ocean::fog68, self, {a1}); }
inline s32 SystemFogOwner_SetScalar6C(Word self, Word a1) { return callVia<s32>(k3_00B84D10, game::exe::fn::ocean::fog6C, self, {a1}); }
inline s32 SystemFogOwner_SetScalar70(Word self, Word a1) { return callVia<s32>(k3_00B84D20, game::exe::fn::ocean::fog70, self, {a1}); }
inline s32 SystemFogOwner_SetScalar74(Word self, Word a1) { return callVia<s32>(k3_00B84D30, game::exe::fn::ocean::fog74, self, {a1}); }
inline s32 SystemFogOwner_SetScalar78(Word self, Word a1) { return callVia<s32>(k3_00B84D40, game::exe::fn::ocean::fog78, self, {a1}); }
inline s32 SystemFogOwner_SetDirectionalColor28(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B84FA0, game::exe::fn::ocean::fogDirection, self, {a1, a2}); }
inline SkyBox* Atmosphere_GetSkyBox(Word self) { return callVia<SkyBox*>(k3_00BBDDB0, game::exe::fn::ocean::BSP_Atmosphere_GetSkyBox, self); }
inline Atmosphere* Atmosphere_Construct(Word self, Word a1, Word a2) { return callVia<Atmosphere*>(k3_00BBDFF0, game::exe::fn::other::BSP_Atmosphere_Construct, self, {a1, a2}); }
inline s32 SkyBox_SetRotationDegrees(Word self, Word a1) { return callVia<s32>(k3_00BBF1A0, game::exe::fn::ocean::BSP_SkyBox_SetRotationDegrees, self, {a1}); }
inline s32 SkyBox_SetLuminance(Word self, Word a1) { return callVia<s32>(k3_00BBF200, game::exe::fn::ocean::BSP_SkyBox_SetLuminance, self, {a1}); }
inline s32 SizedStoragePool_AllocateBlock(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BD1120, game::exe::fn::other::BSP_SizedStoragePool_AllocateBlock, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
template <class... A> s32 sprintf(A... a) { return callVia<s32>(k3_00BF7A6A, game::exe::fn::other::sprintf, 0, {Word(a)...}); }
inline s32 function_BF8417(Word a1) { return callVia<s32>(k3_00BF8417, game::exe::fn::other::fn_BF8417, 0, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, game::exe::fn::other::BSP_NativeString_AssignCString, self, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 NativeString_FromInt(Word self, Word a1) { return callVia<s32>(k3_004260B0, game::exe::fn::other::BSP_NativeString_FromInt, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline String* NativeString_ConstructPrefixedHeader(Word self, Word edx_, Word ebx_, Word a1) { return callWith<String*>(game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 function_4870F0() { return callVia<s32>(k3_004870F0, game::exe::fn::other::makeRowListHead, 0); }
inline s32 SceneRecordHeader_Destruct(Word self) { return callVia<s32>(k3_004C6520, game::exe::fn::other::BSP_SceneRecordHeader_Destruct, self); }
inline s32 SceneEnvironmentBlock_ConstructDefault(Word self) { return callVia<s32>(k3_004CB420, game::exe::fn::other::BSP_SceneEnvironmentBlock_ConstructDefault, self); }
inline s32 Color_LinearizeRgbGamma22(Word self) { return callVia<s32>(k3_004E5C00, game::exe::fn::render::BSP_Color_LinearizeRgbGamma22, self); }
inline s32 TacticalLibrary_FindEntryById(Word self, Word a1) { return callVia<s32>(k3_004FB090, game::exe::fn::other::BSP_TacticalLibrary_FindEntryById, self, {a1}); }
inline s32 Color_ConvertFloatRgbaToArgb(Word self, Word a1) { return callVia<s32>(k3_004FB850, game::exe::fn::ocean::packColour, self, {a1}); }
inline s32 VehicleClassLua_GetNameOrNoUnlock(Word a1, Word a2) { return callVia<s32>(k3_004FDA50, game::exe::fn::script::BSP_VehicleClassLua_GetNameOrNoUnlock, 0, {a1, a2}); }
inline s32 TacticalLibraryEntry_Assign(Word self, Word a1) { return callVia<s32>(k3_004FE310, game::exe::fn::other::BSP_TacticalLibraryEntry_Assign, self, {a1}); }
inline s32 TMPL_RefPtrArray_Reserve(Word self, Word a1) { return callVia<s32>(k3_005017A0, game::exe::fn::other::TMPL_RefPtrArray_Reserve_005017a0, self, {a1}); }
inline s32 AwardRecord_DestroyActualStorage(Word self) { return callVia<s32>(k3_00501FA0, game::exe::fn::other::BSP_AwardRecord_DestroyActualStorage, self); }
inline s32 FUN(Word self, Word a1) { return callVia<s32>(k3_0078C9B0, game::exe::fn::other::fn_78C9B0, self, {a1}); }
inline s32 OceanEnvironment_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_0078DAA0, game::exe::fn::ocean::BSP_OceanEnvironment_Construct, self, {a1, a2}); }
}
}
