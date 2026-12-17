// xrenderb3e230y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb3e230y_types.h"

namespace game::xrenderb3e230y {
constexpr u32 kText_detail_dds = game::exe::var::text::detail_dds;   // "detail.dds"
constexpr u32 kText_interface_textures_gui_units = game::exe::var::text::interface_textures_gui_units;   // "interface/textures/gui/units"
constexpr u32 kText_noseart = game::exe::var::text::noseart;   // "noseart"
inline Ref<D3D9Renderer>& g_F8D394 = global<Ref<D3D9Renderer>>(game::exe::var::mission::renderer);
inline Ref<Object_12>& g_109CEEC = global<Ref<Object_12>>(game::exe::var::mission::fileSystem);
namespace exe {
inline s32 D3D9Renderer_GetDevice(Word self) { return callVia<s32>(k3_00B1FEF0, game::exe::fn::render::BSP_D3D9Renderer_GetDevice, self); }
inline s32 Renderer_UnregisterTexture(Word self, Word edi_, Word a1) { return callWith<s32>(game::exe::fn::scene::unregisterTexture, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {a1}); }
inline s32 LogicalTextureBase_GetNameAddress(Word self) { return callVia<s32>(k3_00B33E40, game::exe::fn::render::BSP_LogicalTextureBase_GetNameAddress, self); }
inline s32 bsp_resource_support_get_singleton(Word self) { return callVia<s32>(k3_00B3E730, game::exe::fn::files::bsp_resource_support_get_singleton, self); }
inline s32 TextureReloadDiagnostic_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B3F5D0, game::exe::fn::render::BSP_TextureReloadDiagnostic_Construct, self, {a1, a2}); }
inline s32 MemoryStream_GetData(Word self) { return callVia<s32>(k3_00BEF610, game::exe::fn::scene::content, self); }
inline MemoryStream* Stream_ConvertToMemory(Word self) { return callVia<MemoryStream*>(k3_00BEF750, game::exe::fn::scene::toMemory, self); }
inline s32 strstr(Word a1, Word a2) { return callVia<s32>(k3_00BF9440, game::exe::fn::other::strstr, 0, {a1, a2}); }
inline s32 function_C2DFDA(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::scene::makeVolume, 0, {a1, a2, a3, a4}); }
inline s32 function_C2DFE6(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15) { return call<s32>(game::exe::fn::scene::makeFlat, 0, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15}); }
inline s32 function_C2DFEC(Word a1, Word a2, Word a3) { return call<s32>(game::exe::fn::scene::pictureInfo, 0, {a1, a2, a3}); }
}
}
