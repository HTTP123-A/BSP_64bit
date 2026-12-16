// xmenu5012f0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu5012f0e_types.h"

namespace game::xmenu5012f0e {
constexpr u32 kText_FE_unitlib_nounlock = 0xCEB184;   // "FE.unitlib_nounlock"
constexpr u32 kText_HDR = 0xCE9BFC;   // "HDR_"
constexpr u32 kText_MenuItem_Text = 0xCEB474;   // "MenuItem_Text"
constexpr u32 kText_ReflectionCubeMap = 0xCE9B98;   // "ReflectionCubeMap"
constexpr u32 kText_StaticShadowTexture = 0xCE9B38;   // "StaticShadowTexture"
constexpr u32 kText_hdr_RCS_usn_04_Defend_G_dds = 0xCEB564;   // "hdr_RCS_usn_04_Defend_G.dds"
constexpr u32 kText_hdr_RCS_usn_04_Defend_G_ocean_dds = 0xCEB540;   // "hdr_RCS_usn_04_Defend_G_ocean.dds"
constexpr u32 kText_oceannormalmap04_tga = 0xCEB4F0;   // "oceannormalmap04.tga"
constexpr u32 kText_s = 0xCEB484;   // "%s"
constexpr u32 kText_sky_069 = 0xCEB4A8;   // "sky_069"
constexpr u32 kText_white_tga = 0xCE77A4;   // "white.tga"
constexpr u32 kText_x = 0xCEB580;   // "|.* |"
inline s32& g_CE221C = global<s32>(0xCE221C);
inline s32* const table_E084D8 = &global<s32>(0xE084D8);
inline u8& g_F88A0C = global<u8>(0xF88A0C);
inline Ref<Object_23>& g_F8D394 = global<Ref<Object_23>>(0xF8D394);
inline Ref<WorldParameterTable>& g_F8D434 = global<Ref<WorldParameterTable>>(0xF8D434);
namespace exe {
inline GuiWidget* STL_inst(Word self, Word a1) { return call<GuiWidget*>(0xA9BE00, self, {a1}); }
inline GuiWidget* function_A9CA00(Word self) { return call<GuiWidget*>(0xA9CA00, self); }
inline s32 GuiListbox_ResetHighlight(Word self, Word a1, Word a2) { return call<s32>(0xA9CF30, self, {a1, a2}); }
inline s32 GuiListbox_InsertRow(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A9D750, 0xA9D750, self, {a1, a2, a3}); }
inline GuiText* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<GuiText*>(0xAA7E00, self, {a1, a2}); }
inline GuiWidget* GuiWidget_CloneSubtree(Word self, Word a1) { return call<GuiWidget*>(0xAAB4C0, self, {a1}); }
inline s32 GuiText_SetEllipsizedSource(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<s32>(0xABB000, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline s32 WorldParameterTable_SetString(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B1B830, 0xB1B830, self, {a1, a2}); }
inline s32 Camera_SetClearColorWord(Word self, Word a1) { return callVia<s32>(k3_00B6FE50, 0xB6FE50, self, {a1}); }
inline s32 SystemFogOwner_SetColor08(Word self, Word a1) { return call<s32>(0xB84C40, self, {a1}); }
inline s32 SystemFogOwner_SetScalar68(Word self, Word a1) { return callVia<s32>(k3_00B84D00, 0xB84D00, self, {a1}); }
inline s32 SystemFogOwner_SetScalar6C(Word self, Word a1) { return callVia<s32>(k3_00B84D10, 0xB84D10, self, {a1}); }
inline s32 SystemFogOwner_SetScalar70(Word self, Word a1) { return callVia<s32>(k3_00B84D20, 0xB84D20, self, {a1}); }
inline s32 SystemFogOwner_SetScalar74(Word self, Word a1) { return callVia<s32>(k3_00B84D30, 0xB84D30, self, {a1}); }
inline s32 SystemFogOwner_SetScalar78(Word self, Word a1) { return callVia<s32>(k3_00B84D40, 0xB84D40, self, {a1}); }
inline s32 SystemFogOwner_SetDirectionalColor28(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B84FA0, 0xB84FA0, self, {a1, a2}); }
inline SkyBox* Atmosphere_GetSkyBox(Word self) { return call<SkyBox*>(0xBBDDB0, self); }
inline Atmosphere* Atmosphere_Construct(Word self, Word a1, Word a2) { return call<Atmosphere*>(0xBBDFF0, self, {a1, a2}); }
inline s32 SkyBox_SetRotationDegrees(Word self, Word a1) { return callVia<s32>(k3_00BBF1A0, 0xBBF1A0, self, {a1}); }
inline s32 SkyBox_SetLuminance(Word self, Word a1) { return call<s32>(0xBBF200, self, {a1}); }
inline s32 SizedStoragePool_AllocateBlock(Word self, Word a1, Word a2) { return call<s32>(0xBD1120, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
template <class... A> s32 sprintf(A... a) { return call<s32>(0xBF7A6A, 0, {Word(a)...}); }
inline s32 function_BF8417(Word a1) { return call<s32>(0xBF8417, 0, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, 0x41E350, self, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 NativeString_FromInt(Word self, Word a1) { return call<s32>(0x4260B0, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline String* NativeString_ConstructPrefixedHeader(Word self, Word edx_, Word ebx_, Word a1) { return callWith<String*>(0x43C130, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 function_4870F0() { return call<s32>(0x4870F0, 0); }
inline s32 SceneRecordHeader_Destruct(Word self) { return call<s32>(0x4C6520, self); }
inline s32 SceneEnvironmentBlock_ConstructDefault(Word self) { return call<s32>(0x4CB420, self); }
inline s32 Color_LinearizeRgbGamma22(Word self) { return callVia<s32>(k3_004E5C00, 0x4E5C00, self); }
inline s32 TacticalLibrary_FindEntryById(Word self, Word a1) { return callVia<s32>(k3_004FB090, 0x4FB090, self, {a1}); }
inline s32 Color_ConvertFloatRgbaToArgb(Word self, Word a1) { return call<s32>(0x4FB850, self, {a1}); }
inline s32 VehicleClassLua_GetNameOrNoUnlock(Word a1, Word a2) { return call<s32>(0x4FDA50, 0, {a1, a2}); }
inline s32 TacticalLibraryEntry_Assign(Word self, Word a1) { return call<s32>(0x4FE310, self, {a1}); }
inline s32 TMPL_RefPtrArray_Reserve(Word self, Word a1) { return call<s32>(0x5017A0, self, {a1}); }
inline s32 AwardRecord_DestroyActualStorage(Word self) { return call<s32>(0x501FA0, self); }
inline s32 FUN(Word self, Word a1) { return callVia<s32>(k3_0078C9B0, 0x78C9B0, self, {a1}); }
inline s32 OceanEnvironment_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_0078DAA0, 0x78DAA0, self, {a1, a2}); }
}
}
