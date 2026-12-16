// xmenuabf770y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenuabf770y_types.h"

namespace game::xmenuabf770y {
constexpr u32 kText_GuiDefault_mshd = 0xD5C3D8;   // "GuiDefault.mshd"
constexpr u32 kText_SimpleColor_mvfm = 0xCF0078;   // "SimpleColor.mvfm"
constexpr u32 kText_cBlendFactor = 0xD5C454;   // "cBlendFactor"
constexpr u32 kText_cHighColor = 0xD5C464;   // "cHighColor"
constexpr u32 kText_cLowColor = 0xD5C470;   // "cLowColor"
constexpr u32 kText_cOverbrightFactor = 0xD5C47C;   // "cOverbrightFactor"
constexpr u32 kText_guifade_mshd = 0xD5C4A8;   // "guifade.mshd"
inline s32& g_CE221C = global<s32>(0xCE221C);
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline Ref<Object_29>& g_F8D394 = global<Ref<Object_29>>(0xF8D394);
namespace exe {
inline s32 GuiWidget_RecomposeLocalTransform(Word self) { return call<s32>(0xAA7220, self); }
inline s32 UIContext_RegisterClipParameters(Word self, Word a1) { return call<s32>(0xAA9F10, self, {a1}); }
inline float GuiSection_NormalizeAngle_Provisional(Word a1) { return callFloat(0xABE960, 0, {a1}); }
inline s32 STL_Vector_FrameBoxState_At(Word self, Word a1) { return call<s32>(0xACEC40, self, {a1}); }
inline s32 Material_SetTextureSlot(Word self, Word a1, Word a2) { return call<s32>(0xB189F0, self, {a1, a2}); }
inline s32 Material_SetParameterOwner(Word self, Word a1, Word a2) { return call<s32>(0xB18A40, self, {a1, a2}); }
inline s32 Material_RegisterFloat4Parameter(Word self, Word a1, Word a2) { return call<s32>(0xB18AA0, self, {a1, a2}); }
inline s32 Material_RegisterFloatParameter(Word self, Word a1, Word a2) { return call<s32>(0xB18B20, self, {a1, a2}); }
inline s32 Geometry_GetVertexStreamCount(Word self) { return call<s32>(0xB72B20, self); }
inline s32 MeshObject_GetCount58(Word self) { return call<s32>(0xB72B40, self); }
inline Object_7* Geometry_GetVertexStream(Word self, Word a1) { return call<Object_7*>(0xB73260, self, {a1}); }
inline DrawSection* MeshObject_GetElement(Word self, Word a1) { return call<DrawSection*>(0xB732C0, self, {a1}); }
inline s32 Geometry_SetIndexStream(Word self, Word a1) { return call<s32>(0xB73B70, self, {a1}); }
inline s32 Geometry_SetVertexStream(Word self, Word a1, Word a2) { return call<s32>(0xB73BB0, self, {a1, a2}); }
inline s32 Geometry_AppendDrawSection(Word self, Word a1) { return call<s32>(0xB73C60, self, {a1}); }
inline Geometry* GeneratedModel_GetGeometry(Word self, Word a1) { return call<Geometry*>(0xB74640, self, {a1}); }
inline DrawSection* DrawSection_Construct(Word self) { return call<DrawSection*>(0xB857F0, self); }
inline DrawSection* DrawSectionPool_AllocateStaticSlot() { return call<DrawSection*>(0xB85EE0, 0); }
inline s32 DrawSection_SetMaterial(Word self, Word a1) { return call<s32>(0xB864C0, self, {a1}); }
inline s32 DrawSection_RebuildVertexLayout(Word self, Word a1) { return call<s32>(0xB865A0, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline u8 NativeString_NotEqualCaseInsensitive(Word self, Word a1) { return callVia<u8>(k3_00449AF0, 0x449AF0, self, {a1}); }
inline DrawSection* DrawSection_Create() { return call<DrawSection*>(0x533FA0, 0); }
inline Material* Material_CreateForEffectName(Word self) { return call<Material*>(0x535320, self); }
}
}
