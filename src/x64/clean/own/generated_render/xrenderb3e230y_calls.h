// xrenderb3e230y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb3e230y_types.h"

namespace game::xrenderb3e230y {
constexpr u32 kText_detail_dds = 0xD5E7F0;   // "detail.dds"
constexpr u32 kText_interface_textures_gui_units = 0xD5E7C8;   // "interface/textures/gui/units"
constexpr u32 kText_noseart = 0xD5E7E8;   // "noseart"
inline Ref<D3D9Renderer>& g_F8D394 = global<Ref<D3D9Renderer>>(0xF8D394);
inline Ref<Object_12>& g_109CEEC = global<Ref<Object_12>>(0x109CEEC);
namespace exe {
inline s32 D3D9Renderer_GetDevice(Word self) { return call<s32>(0xB1FEF0, self); }
inline s32 Renderer_UnregisterTexture(Word self, Word edi_, Word a1) { return callWith<s32>(0xB27D40, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {a1}); }
inline s32 LogicalTextureBase_GetNameAddress(Word self) { return call<s32>(0xB33E40, self); }
inline s32 bsp_resource_support_get_singleton(Word self) { return call<s32>(0xB3E730, self); }
inline s32 TextureReloadDiagnostic_Construct(Word self, Word a1, Word a2) { return call<s32>(0xB3F5D0, self, {a1, a2}); }
inline s32 MemoryStream_GetData(Word self) { return callVia<s32>(k3_00BEF610, 0xBEF610, self); }
inline MemoryStream* Stream_ConvertToMemory(Word self) { return callVia<MemoryStream*>(k3_00BEF750, 0xBEF750, self); }
inline s32 strstr(Word a1, Word a2) { return call<s32>(0xBF9440, 0, {a1, a2}); }
inline s32 function_C2DFDA(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xC2DFDA, 0, {a1, a2, a3, a4}); }
inline s32 function_C2DFE6(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15) { return call<s32>(0xC2DFE6, 0, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15}); }
inline s32 function_C2DFEC(Word a1, Word a2, Word a3) { return call<s32>(0xC2DFEC, 0, {a1, a2, a3}); }
}
}
