// xmenu59d940e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu59d940e_types.h"

namespace game::xmenu59d940e {
constexpr u32 kTable_HudMapLayer = 0xCEFFE4;   // table of functions
constexpr u32 kText_StoredQuad = 0xCF004C;   // "StoredQuad"
constexpr u32 kText_alphablend = 0xCF0020;   // "alphablend"
constexpr u32 kText_cAlpha = 0xCF000C;   // "cAlpha"
constexpr u32 kText_map_cmd_building_mshd = 0xCF002C;   // "map_cmd_building.mshd"
constexpr u32 kText_mapmodel = 0xCF0014;   // "mapmodel"
constexpr u32 kText_pf43_mvfm = 0xCED5A0;   // "pf43.mvfm"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline float& g_E08890 = global<float>(0xE08890);
inline float& g_E08894 = global<float>(0xE08894);
inline Ref<Object_5>& g_E188A8 = global<Ref<Object_5>>(0xE188A8);
inline u32& g_E188D8 = global<u32>(0xE188D8);
inline float& g_F876A4 = global<float>(0xF876A4);
inline Ref<Object_43>& g_F8D394 = global<Ref<Object_43>>(0xF8D394);
namespace exe {
inline s32 GuiWidget_CloneSubtree(Word self, Word a1) { return call<s32>(0xAAB4C0, self, {a1}); }
inline s32 Material_RegisterFloatParameter(Word self, Word a1, Word a2) { return call<s32>(0xB18B20, self, {a1, a2}); }
inline s32 Node_PropagateRootRegistration(Word self, Word eax_, Word a1) { return callWith<s32>(0xB6D890, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline MeshObject* MeshObject_AllocationContextEntry() { return call<MeshObject*>(0xB73B60, 0); }
inline s32 Geometry_SetVertexStream(Word self, Word a1, Word a2) { return call<s32>(0xB73BB0, self, {a1, a2}); }
inline s32 Geometry_AppendDrawSection(Word self, Word a1) { return call<s32>(0xB73C60, self, {a1}); }
inline Geometry* MeshObject_Construct(Word self) { return call<Geometry*>(0xB73D70, self); }
inline s32 GeneratedModel_GetCurrentType() { return call<s32>(0xB74310, 0); }
inline GeneratedModel* NativeModelPool_AllocateCanonicalSlot() { return call<GeneratedModel*>(0xB74EB0, 0); }
inline GeneratedModel* GeneratedModel_Construct(Word self, Word a1) { return call<GeneratedModel*>(0xB75030, self, {a1}); }
inline s32 GeneratedModel_SetGeometry(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xB75170, self, {a1, a2, a3, a4}); }
inline s32 DrawSection_SetMaterial(Word self, Word a1) { return call<s32>(0xB864C0, self, {a1}); }
inline s32 DrawSection_RebuildVertexLayout(Word self, Word a1) { return call<s32>(0xB865A0, self, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 UnitPickRows_GetValue(Word self, Word a1) { return call<s32>(0x521F10, self, {a1}); }
inline DrawSection* DrawSection_Create() { return call<DrawSection*>(0x533FA0, 0); }
inline s32 function_535110(Word self) { return call<s32>(0x535110, self); }
inline Object_36* Material_CreateForEffectName(Word self) { return call<Object_36*>(0x535320, self); }
inline s32 HudMapIconArray_Reserve(Word self, Word a1) { return call<s32>(0x59E690, self, {a1}); }
inline Material* GeneratedModel_FindMaterialByEffectName(Word self, Word edx_) { return callRegistersVia<Material*>(k3_005A07B0, 0x5A07B0, self, edx_); }
inline Object_20* function_5A1800(Word self, Word a1, Word a2) { return callVia<Object_20*>(k3_005A1800, 0x5A1800, self, {a1, a2}); }
inline s32 HudMapIcon_ReleaseWidgets(Word self, Word a1) { return call<s32>(0x5A1C60, self, {a1}); }
inline Object_17* HudMapScreen_FindUnitIcon(Word self, Word a1) { return callVia<Object_17*>(k3_005A22D0, 0x5A22D0, self, {a1}); }
template <class... A> bool Unit_IsFormationFollower(Word self, A... a) { return call<bool>(0x7788B0, self, {Word(a)...}); }
inline bool SzurkeNyil_ContainsUnit(Word self, Word a1) { return call<bool>(0x8DDF90, self, {a1}); }
}
}
