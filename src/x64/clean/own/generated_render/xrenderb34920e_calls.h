// xrenderb34920e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrenderb34920e_types.h"

namespace game::xrenderb34920e {
constexpr u32 kFunction_ShaderBinaryCacheRecord_Destroy = 0xB34C80;
constexpr u32 kFunction_ShaderBinaryCacheRecord_InitializePrefix = 0xB34C70;
constexpr u32 kTable_ShaderBuilder = 0xD5F314;   // table of functions
constexpr u32 kText_xy = 0xD5F310;   // "xy"
constexpr u32 kText_xyz = 0xD5F30C;   // "xyz"
constexpr u32 kText_xyzw = 0xD5F304;   // "xyzw"
inline u8& g_108D6F0 = global<u8>(0x108D6F0);
inline u8& g_108D6F1 = global<u8>(0x108D6F1);
namespace exe {
inline s32 ShaderInterpolatorWordArray_Reserve(Word self, Word a1) { return call<s32>(0xB346E0, self, {a1}); }
inline s32 MaterialPass_SetRenderState(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B5EC40, 0xB5EC40, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline u32* operator_new(Word a1) { return call<u32*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xBF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, 0x41E350, self, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
}
}
