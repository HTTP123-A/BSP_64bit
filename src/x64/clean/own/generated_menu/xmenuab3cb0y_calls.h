// xmenuab3cb0y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenuab3cb0y_types.h"

namespace game::xmenuab3cb0y {
constexpr u32 kText_GuiCursor_mshd = 0xD5C778;   // "GuiCursor.mshd"
constexpr u32 kText_SimpleColor_mvfm = 0xCF0078;   // "SimpleColor.mvfm"
constexpr u32 kText_cBlendFactor = 0xD5C454;   // "cBlendFactor"
constexpr u32 kText_cHighColor = 0xD5C464;   // "cHighColor"
constexpr u32 kText_cLowColor = 0xD5C470;   // "cLowColor"
constexpr u32 kText_cOverbrightFactor = 0xD5C47C;   // "cOverbrightFactor"
constexpr u32 kText_gui_cursor = 0xD5C788;   // "gui_cursor"
constexpr u32 kText_guidefault_mshd = 0xD5C25C;   // "guidefault.mshd"
constexpr u32 kText_guidefault_point_mshd = 0xD5C490;   // "guidefault_point.mshd"
constexpr u32 kText_guifade_mshd = 0xD5C4A8;   // "guifade.mshd"
constexpr u32 kText_simplecolor_mvfm = 0xCFADA4;   // "simplecolor.mvfm"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline Ref<Object_22>& g_F8D394 = global<Ref<Object_22>>(0xF8D394);
namespace exe {
inline s32 GuiWidget_RecomposeLocalTransform(Word self) { return call<s32>(0xAA7220, self); }
inline s32 UIContext_RegisterClipParameters(Word self, Word a1) { return call<s32>(0xAA9F10, self, {a1}); }
inline bool GuiIcon_PrefersBilinearFilter(Word self) { return call<bool>(0xAB2600, self); }
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return call<s32>(0xB189F0, self, {a1, a2}); }
inline s32 Material_SetParameterOwner(Word self, Word a1, Word a2) { return call<s32>(0xB18A40, self, {a1, a2}); }
inline s32 Material_RegisterFloat4Parameter(Word self, Word a1, Word a2) { return call<s32>(0xB18AA0, self, {a1, a2}); }
inline s32 Material_RegisterFloatParameter(Word self, Word a1, Word a2) { return call<s32>(0xB18B20, self, {a1, a2}); }
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return call<s32>(0xB6DA70, self, {a1, a2}); }
inline s32 Node_SetParent(Word self, Word a1) { return call<s32>(0xB6E680, self, {a1}); }
inline s32 Geometry_GetVertexStreamCount(Word self) { return call<s32>(0xB72B20, self); }
inline s32 MeshObject_GetCount58(Word self) { return call<s32>(0xB72B40, self); }
inline Object_7* Geometry_GetVertexStream(Word self, Word a1) { return call<Object_7*>(0xB73260, self, {a1}); }
inline DrawSection* MeshObject_GetElement(Word self, Word a1) { return call<DrawSection*>(0xB732C0, self, {a1}); }
inline MeshObject* MeshObject_AllocationContextEntry() { return call<MeshObject*>(0xB73B60, 0); }
inline s32 Geometry_SetVertexStream(Word self, Word a1, Word a2) { return call<s32>(0xB73BB0, self, {a1, a2}); }
inline s32 Geometry_AppendDrawSection(Word self, Word a1) { return call<s32>(0xB73C60, self, {a1}); }
inline Geometry* MeshObject_Construct(Word self) { return call<Geometry*>(0xB73D70, self); }
inline Geometry* GeneratedModel_GetGeometry(Word self, Word a1) { return call<Geometry*>(0xB74640, self, {a1}); }
inline GeneratedModel* NativeModelPool_AllocateCanonicalSlot() { return call<GeneratedModel*>(0xB74EB0, 0); }
inline Node* GeneratedModel_Construct(Word self, Word a1) { return call<Node*>(0xB75030, self, {a1}); }
inline s32 GeneratedModel_SetGeometry(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xB75170, self, {a1, a2, a3, a4}); }
inline s32 DrawSection_SetMaterial(Word self, Word a1) { return call<s32>(0xB864C0, self, {a1}); }
inline s32 DrawSection_RebuildVertexLayout(Word self, Word a1) { return call<s32>(0xB865A0, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline DrawSection* DrawSection_Create() { return call<DrawSection*>(0x533FA0, 0); }
inline Material* Material_CreateForEffectName(Word self) { return call<Material*>(0x535320, self); }
}
}
