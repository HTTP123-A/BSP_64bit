// xmenuab5850e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenuab5850e_types.h"

namespace game::xmenuab5850e {
constexpr u32 kText_Active_Left_Icon = 0xD5C764;   // "__Active_Left_Icon"
constexpr u32 kText_Active_Right_Icon = 0xD5C750;   // "__Active_Right_Icon"
constexpr u32 kText_GuiFontBilinear_mshd = 0xCEFD78;   // "GuiFontBilinear.mshd"
constexpr u32 kText_GuiFont_mshd = 0xD5C794;   // "GuiFont.mshd"
inline Ref<Object_28>& g_F8D394 = global<Ref<Object_28>>(0xF8D394);
inline Ref<Object_25>& g_109CF04 = global<Ref<Object_25>>(0x109CF04);
namespace exe {
inline s32 GuiWidget_SetLocalPositionAndBounds(Word self, Word a1) { return call<s32>(0xAA7DC0, self, {a1}); }
inline Object_24* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<Object_24*>(0xAA7E00, self, {a1, a2}); }
inline s32 GuiWidget_DetachChild(Word self, Word a1) { return call<s32>(0xAA83A0, self, {a1}); }
inline s32 UIContext_RegisterClipParameters(Word self, Word a1) { return call<s32>(0xAA9F10, self, {a1}); }
inline s32 function_AB1520(Word self) { return call<s32>(0xAB1520, self); }
inline s32 GuiTextureRef_Release(Word self) { return call<s32>(0xAB3280, self); }
inline s32 GuiRecord_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00AB3A70, 0xAB3A70, self, {a1}); }
inline s32 GuiRecord40_Assign(Word self, Word a1) { return callVia<s32>(k3_00AB3C10, 0xAB3C10, self, {a1}); }
inline s32 function_AB4A70() { return callVia<s32>(k3_00AB4A70, 0xAB4A70, 0); }
inline s32 function_AB4AF0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00AB4AF0, 0xAB4AF0, 0, {a1, a2, a3}); }
inline s32 function_AB4B80(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0xAB4B80, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_AB4C50(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0xAB4C50, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_AB5650(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00AB5650, 0xAB5650, 0, {a1, a2, a3}); }
inline s32 function_AB56C0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00AB56C0, 0xAB56C0, self, {a1, a2, a3}); }
inline s32 function_AB57E0(Word a1, Word a2) { return callVia<s32>(k3_00AB57E0, 0xAB57E0, 0, {a1, a2}); }
inline s32 function_AB58A0(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xAB58A0, self, {a1, a2, a3}); }
inline s32 function_AB63A0(Word self, Word a1) { return call<s32>(0xAB63A0, self, {a1}); }
inline float TextContext_GetNormalizedTextHeight(Word self) { return callFloat(0xAB6BD0, self); }
inline String* LogicalTextureBase_GetNameAddress(Word self) { return call<String*>(0xB33E40, self); }
inline s32 MeshObject_GetCount58(Word self) { return call<s32>(0xB72B40, self); }
inline Object_18* MeshObject_GetElement(Word self, Word a1) { return call<Object_18*>(0xB732C0, self, {a1}); }
inline MeshObject* MeshObject_AllocationContextEntry() { return call<MeshObject*>(0xB73B60, 0); }
inline Object_17* MeshObject_Construct(Word self) { return call<Object_17*>(0xB73D70, self); }
inline MeshObject* GeneratedModel_GetGeometry(Word self, Word a1) { return call<MeshObject*>(0xB74640, self, {a1}); }
inline s32 GeneratedModel_HasGeometry(Word self) { return call<s32>(0xB74650, self); }
inline s32 GeneratedModel_SetGeometry(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xB75170, self, {a1, a2, a3, a4}); }
inline char* SizedStoragePool_AllocateBlock(Word self, Word a1, Word a2) { return call<char*>(0xBD1120, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF67A7, 0, {a1, a2, a3, a4}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline u8 NativeString_NotEqualCaseInsensitive(Word self, Word a1) { return callVia<u8>(k3_00449AF0, 0x449AF0, self, {a1}); }
}
}
