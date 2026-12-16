// xmenu5a2730e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu5a2730e_types.h"

namespace game::xmenu5a2730e {
constexpr u32 kTable_HudMapObject = 0xCF00AC;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_ACircle = 0xCF00A0;   // "ACircle"
constexpr u32 kText_SimpleColor_mvfm = 0xCF0078;   // "SimpleColor.mvfm"
constexpr u32 kText_guialphawritediff_mshd = 0xCF0060;   // "guialphawritediff.mshd"
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline float& g_E08890 = global<float>(0xE08890);
inline float& g_E08894 = global<float>(0xE08894);
inline Ref<Object_20>& g_E198C4 = global<Ref<Object_20>>(0xE198C4);
inline float& g_F876A4 = global<float>(0xF876A4);
inline Ref<Object_44>& g_F8D394 = global<Ref<Object_44>>(0xF8D394);
namespace exe {
inline Object_40* GuiWidget_CloneSubtree(Word self, Word a1) { return call<Object_40*>(0xAAB4C0, self, {a1}); }
inline Object_12* Material_GetDiffuseColor(Word self, Word a1) { return call<Object_12*>(0xB179F0, self, {a1}); }
inline GeneratedModel* MeshObject_AllocationContextEntry() { return call<GeneratedModel*>(0xB73B60, 0); }
inline s32 Geometry_SetIndexStream(Word self, Word a1) { return call<s32>(0xB73B70, self, {a1}); }
inline s32 Geometry_SetVertexStream(Word self, Word a1, Word a2) { return call<s32>(0xB73BB0, self, {a1, a2}); }
inline s32 Geometry_AppendDrawSection(Word self, Word a1) { return call<s32>(0xB73C60, self, {a1}); }
inline Geometry* MeshObject_Construct(Word self) { return call<Geometry*>(0xB73D70, self); }
inline GeneratedModel* NativeModelPool_AllocateCanonicalSlot() { return call<GeneratedModel*>(0xB74EB0, 0); }
inline GeneratedModel* GeneratedModel_Construct(Word self, Word a1) { return call<GeneratedModel*>(0xB75030, self, {a1}); }
inline s32 GeneratedModel_SetGeometry(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xB75170, self, {a1, a2, a3, a4}); }
inline s32 DrawSection_SetMaterial(Word self, Word a1) { return call<s32>(0xB864C0, self, {a1}); }
inline s32 DrawSection_RebuildVertexLayout(Word self, Word a1) { return call<s32>(0xB865A0, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF67A7, 0, {a1, a2, a3, a4}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline Object_22* InputManager_GetSingleton(Word self) { return call<Object_22*>(0x4BEC00, self); }
inline DrawSection* DrawSection_Create() { return call<DrawSection*>(0x533FA0, 0); }
inline s32 function_535110(Word self) { return call<s32>(0x535110, self); }
inline GeneratedModel* Material_CreateForEffectName(Word self) { return call<GeneratedModel*>(0x535320, self); }
inline s32 HudMapIcon_RefreshSideTexture(Word self) { return callVia<s32>(k3_0059D2A0, 0x59D2A0, self); }
inline HudMapIcon* HudMapScreen_FindIconCarryingUnit(Word self, Word a1) { return call<HudMapIcon*>(0x5A1220, self, {a1}); }
inline s32 HudMapScreen_PickNearestUnit(Word self, Word a1) { return callVia<s32>(k3_005A1310, 0x5A1310, self, {a1}); }
inline s32 function_5A1800(Word self, Word a1, Word a2) { return callVia<s32>(k3_005A1800, 0x5A1800, self, {a1, a2}); }
inline s32 HudMapIcon_ReleaseWidgets(Word self, Word a1) { return call<s32>(0x5A1C60, self, {a1}); }
inline s32 HudMapIcon_StartBlink(Word self) { return callVia<s32>(k3_005A21E0, 0x5A21E0, self); }
inline HudMapIcon* HudMapScreen_FindUnitIcon(Word self, Word a1) { return callVia<HudMapIcon*>(k3_005A22D0, 0x5A22D0, self, {a1}); }
inline s32 Node_FindChildByName(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x5A3EF0, 0, {a1, a2, a3, a4}); }
}
}
