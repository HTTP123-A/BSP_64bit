// xrenderb34920e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb34920e_types.h"

namespace game::xrenderb34920e {
constexpr u32 kFunction_ShaderBinaryCacheRecord_Destroy = game::exe::fn::render::BSP_ShaderBinaryCacheRecord_Destroy;
constexpr u32 kFunction_ShaderBinaryCacheRecord_InitializePrefix = game::exe::fn::render::BSP_ShaderBinaryCacheRecord_InitializePrefix;
constexpr u32 kTable_ShaderBuilder = game::exe::var::rdata::rdata_D5F314;   // table of functions
constexpr u32 kText_xy = game::exe::var::text::xy;   // "xy"
constexpr u32 kText_xyz = game::exe::var::text::xyz;   // "xyz"
constexpr u32 kText_xyzw = game::exe::var::text::xyzw;   // "xyzw"
inline u8& g_108D6F0 = global<u8>(game::exe::var::data::data_108D6F0);
inline u8& g_108D6F1 = global<u8>(game::exe::var::data::data_108D6F1);
namespace exe {
inline s32 ShaderInterpolatorWordArray_Reserve(Word self, Word a1) { return callVia<s32>(k3_00B346E0, game::exe::fn::render::BSP_ShaderInterpolatorWordArray_Reserve, self, {a1}); }
inline s32 MaterialPass_SetRenderState(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B5EC40, game::exe::fn::render::BSP_MaterialPass_SetRenderState, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline u32* operator_new(Word a1) { return call<u32*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::other::fn_BF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(game::exe::fn::other::fn_BF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, game::exe::fn::other::BSP_NativeString_AssignCString, self, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
}
}
