// xmenuab5850e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenuab5850e_types.h"

namespace game::xmenuab5850e {
constexpr u32 kText_Active_Left_Icon = game::exe::var::text::Active_Left_Icon;   // "__Active_Left_Icon"
constexpr u32 kText_Active_Right_Icon = game::exe::var::text::Active_Right_Icon;   // "__Active_Right_Icon"
constexpr u32 kText_GuiFontBilinear_mshd = game::exe::var::text::GuiFontBilinear_mshd;   // "GuiFontBilinear.mshd"
constexpr u32 kText_GuiFont_mshd = game::exe::var::text::GuiFont_mshd;   // "GuiFont.mshd"
inline Ref<Object_28>& g_F8D394 = global<Ref<Object_28>>(game::exe::var::mission::renderer);
inline Ref<Object_25>& g_109CF04 = global<Ref<Object_25>>(game::exe::var::application);
namespace exe {
inline s32 GuiWidget_SetLocalPositionAndBounds(Word self, Word a1) { return callVia<s32>(k3_00AA7DC0, game::exe::fn::widget::setLocalPlace, self, {a1}); }
inline Object_24* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<Object_24*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline s32 GuiWidget_DetachChild(Word self, Word a1) { return callVia<s32>(k3_00AA83A0, game::exe::fn::hud::BSP_GuiWidget_DetachChild, self, {a1}); }
inline s32 UIContext_RegisterClipParameters(Word self, Word a1) { return callVia<s32>(k3_00AA9F10, game::exe::fn::menu::linkClipping, self, {a1}); }
inline s32 function_AB1520(Word self) { return callVia<s32>(k3_00AB1520, game::exe::fn::menu::fn_AB1520, self); }
inline s32 GuiTextureRef_Release(Word self) { return callVia<s32>(k3_00AB3280, game::exe::fn::render::BSP_GuiTextureRef_Release_00ab3280, self); }
inline s32 GuiRecord_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00AB3A70, game::exe::fn::hud::BSP_GuiRecord_CopyConstruct_00ab3a70, self, {a1}); }
inline s32 GuiRecord40_Assign(Word self, Word a1) { return callVia<s32>(k3_00AB3C10, game::exe::fn::hud::BSP_GuiRecord40_Assign, self, {a1}); }
inline s32 function_AB4A70() { return callVia<s32>(k3_00AB4A70, game::exe::fn::menu::fn_AB4A70, 0); }
inline s32 function_AB4AF0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00AB4AF0, game::exe::fn::menu::fn_AB4AF0, 0, {a1, a2, a3}); }
inline s32 function_AB4B80(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00AB4B80, game::exe::fn::other::fn_AB4B80, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_AB4C50(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00AB4C50, game::exe::fn::other::fn_AB4C50, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_AB5650(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00AB5650, game::exe::fn::menu::fn_AB5650, 0, {a1, a2, a3}); }
inline s32 function_AB56C0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00AB56C0, game::exe::fn::menu::fn_AB56C0, self, {a1, a2, a3}); }
inline s32 function_AB57E0(Word a1, Word a2) { return callVia<s32>(k3_00AB57E0, game::exe::fn::menu::fn_AB57E0, 0, {a1, a2}); }
inline s32 function_AB58A0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00AB58A0, game::exe::fn::other::fn_AB58A0, self, {a1, a2, a3}); }
inline s32 function_AB63A0(Word self, Word a1) { return callVia<s32>(k3_00AB63A0, game::exe::fn::other::fn_AB63A0, self, {a1}); }
inline float TextContext_GetNormalizedTextHeight(Word self) { return callFloatVia(k3_00AB6BD0, game::exe::fn::hud::BSP_TextContext_GetNormalizedTextHeight, self); }
inline String* LogicalTextureBase_GetNameAddress(Word self) { return callVia<String*>(k3_00B33E40, game::exe::fn::render::BSP_LogicalTextureBase_GetNameAddress, self); }
inline s32 MeshObject_GetCount58(Word self) { return callVia<s32>(k3_00B72B40, game::exe::fn::menu::elements, self); }
inline Object_18* MeshObject_GetElement(Word self, Word a1) { return callVia<Object_18*>(k3_00B732C0, game::exe::fn::effects::part, self, {a1}); }
inline MeshObject* MeshObject_AllocationContextEntry() { return callVia<MeshObject*>(k3_00B73B60, game::exe::fn::menu::allocateMesh, 0); }
inline Object_17* MeshObject_Construct(Word self) { return callVia<Object_17*>(k3_00B73D70, game::exe::fn::menu::constructMesh, self); }
inline MeshObject* GeneratedModel_GetGeometry(Word self, Word a1) { return callVia<MeshObject*>(k3_00B74640, game::exe::fn::effects::geometry, self, {a1}); }
inline s32 GeneratedModel_HasGeometry(Word self) { return callVia<s32>(k3_00B74650, game::exe::fn::menu::hasGeometry, self); }
inline s32 GeneratedModel_SetGeometry(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00B75170, game::exe::fn::menu::setMesh, self, {a1, a2, a3, a4}); }
inline char* SizedStoragePool_AllocateBlock(Word self, Word a1, Word a2) { return callVia<char*>(k3_00BD1120, game::exe::fn::other::BSP_SizedStoragePool_AllocateBlock, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF67A7, game::exe::fn::other::memmove_s, 0, {a1, a2, a3, a4}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline u8 NativeString_NotEqualCaseInsensitive(Word self, Word a1) { return callVia<u8>(k3_00449AF0, game::exe::fn::other::BSP_NativeString_NotEqualCaseInsensitive, self, {a1}); }
}
}
