// xmenuad4500e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenuad4500e_types.h"

namespace game::xmenuad4500e {
constexpr u32 kText_bmp = 0xD63178;   // ".bmp"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline SizedStoragePool& g_F8C2C8 = global<SizedStoragePool>(0xF8C2C8);
inline Ref<Object_24>& g_F8D394 = global<Ref<Object_24>>(0xF8D394);
namespace exe {
inline s32 function_AD40D0(Word self) { return call<s32>(0xAD40D0, self); }
inline s32 function_AD41F0(Word self, Word a1) { return call<s32>(0xAD41F0, self, {a1}); }
inline Object_10* STL_Tree_BuyHeadNode() { return call<Object_10*>(0xAD42C0, 0); }
inline Object_2* STL_Tree_LboundU16(Word self, Word a1, Word a2) { return call<Object_2*>(0xAD4370, self, {a1, a2}); }
inline s32 Font_LoadGlyphDataAndTextures(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xAD4C30, self, {a1, a2, a3, a4, a5}); }
inline SizedStoragePool* NativePooledText_Construct(Word self, Word a1) { return callVia<SizedStoragePool*>(k3_00AF5660, 0xAF5660, self, {a1}); }
inline Ref<SizedStoragePool>* NativePooledText_Assign(Word self, Word a1) { return callVia<Ref<SizedStoragePool>*>(k3_00AF56C0, 0xAF56C0, self, {a1}); }
inline s32 RenderCommandQueue_SubmitScene(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xB1F4D0, self, {a1, a2, a3, a4, a5}); }
inline Object_22* Viewport_GetSize(Word self) { return call<Object_22*>(0xB1F740, self); }
inline s32 D3D9Surface_ConstructDefault(Word self) { return call<s32>(0xB3F450, self); }
inline s32 NativeSurfaceOwner_Destroy(Word self) { return call<s32>(0xB3F4E0, self); }
inline Viewport* Camera_GetViewport(Word self) { return call<Viewport*>(0xB6FDE0, self); }
inline SizedStoragePool* SizedStoragePool_AllocateBlock(Word self, Word a1, Word a2) { return call<SizedStoragePool*>(0xBD1120, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return call<s32>(0x4261A0, self, {a1, a2}); }
inline bool NativeString_EqualsInsensitive(Word self, Word a1) { return callVia<bool>(k3_00435C40, 0x435C40, self, {a1}); }
inline RenderCommandQueue* RenderCommandQueue_GetSingleton(Word self) { return call<RenderCommandQueue*>(0x4C11F0, self); }
}
}
