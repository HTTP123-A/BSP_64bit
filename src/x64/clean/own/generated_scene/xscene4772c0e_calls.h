// xscene4772c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene4772c0e_types.h"

namespace game::xscene4772c0e {
constexpr u32 kTable_Path = 0xCE63E8;   // table of functions
constexpr u32 kTable_Path_ = 0xCE6274;   // table of functions
constexpr u32 kTable_Path__ = 0xCE626C;   // table of functions
constexpr u32 kTable_Path___ = 0xCE6268;   // table of functions
constexpr u32 kTable_VehicleVisualClassRegistry = 0xCE6264;   // table of functions
constexpr u32 kTable_bad_alloc_std = 0xD6923C;   // table of functions
constexpr u32 kText_A = 0xCE3818;   // "@$A"
constexpr u32 kText_p_H = 0xCE6290;   // "p	H"
inline s32& g_E186DC = global<s32>(0xE186DC);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 exception(Word self, Word a1) { return call<s32>(0xBF6340, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 function_47A2C0(Word self) { return call<s32>(0x47A2C0, self); }
inline s32 function_47A440(Word self, Word a1) { return call<s32>(0x47A440, self, {a1}); }
inline Object_7* function_47A510() { return call<Object_7*>(0x47A510, 0); }
inline s32 function_47ADF0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x47ADF0, self, {a1, a2, a3, a4, a5}); }
inline Object_9* VehicleVisualClassRegistry_GetSingleton(Word self) { return call<Object_9*>(0x47B2F0, self); }
inline s32 ClassEntity37_SEntityInitBase(Word self) { return callVia<s32>(k3_0048DBD0, 0x48DBD0, self); }
inline s32 PathComponent_Destruct(Word self) { return call<s32>(0x7B1BD0, self); }
inline s32 PathComponent_Construct(Word self, Word a1) { return callVia<s32>(k3_007B28C0, 0x7B28C0, self, {a1}); }
inline s32 ScenePropertyBag_Find(Word self, Word a1) { return callVia<s32>(k3_008F2260, 0x8F2260, self, {a1}); }
inline s32 GameEntity_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00928630, 0x928630, self, {a1, a2}); }
inline s32 GameEntity_Destruct(Word self, Word ebx_) { return callWith<s32>(0x9287B0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
}
}
