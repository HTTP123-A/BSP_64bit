// xscene4772c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene4772c0e_types.h"

namespace game::xscene4772c0e {
constexpr u32 kTable_Path = game::exe::var::rdata::rdata_CE63E8;   // table of functions
constexpr u32 kTable_Path_ = game::exe::var::rdata::rdata_CE6274;   // table of functions
constexpr u32 kTable_Path__ = game::exe::var::rdata::rdata_CE626C;   // table of functions
constexpr u32 kTable_Path___ = game::exe::var::rdata::rdata_CE6268;   // table of functions
constexpr u32 kTable_VehicleVisualClassRegistry = game::exe::var::rdata::rdata_CE6264;   // table of functions
constexpr u32 kTable_bad_alloc_std = game::exe::var::rdata::rdata_D6923C;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
constexpr u32 kText_p_H = game::exe::var::rdata::rdata_CE6290;   // "p	H"
inline s32& g_E186DC = global<s32>(game::exe::var::vehicleVisualClassRegistry::at);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 exception(Word self, Word a1) { return call<s32>(game::exe::fn::other::exception, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 function_47A2C0(Word self) { return callVia<s32>(k3_0047A2C0, game::exe::fn::other::fn_47A2C0, self); }
inline s32 function_47A440(Word self, Word a1) { return callVia<s32>(k3_0047A440, game::exe::fn::other::fn_47A440, self, {a1}); }
inline Object_7* function_47A510() { return callVia<Object_7*>(k3_0047A510, game::exe::fn::other::fn_47A510, 0); }
inline s32 function_47ADF0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0047ADF0, game::exe::fn::other::fn_47ADF0, self, {a1, a2, a3, a4, a5}); }
inline Object_9* VehicleVisualClassRegistry_GetSingleton(Word self) { return callVia<Object_9*>(k3_0047B2F0, game::exe::fn::app::BSP_VehicleVisualClassRegistry_GetSingleton, self); }
inline s32 ClassEntity37_SEntityInitBase(Word self) { return callVia<s32>(k3_0048DBD0, game::exe::fn::app::BSP_ClassEntity37_SEntityInitBase, self); }
inline s32 PathComponent_Destruct(Word self) { return callVia<s32>(k3_007B1BD0, game::exe::fn::other::BSP_PathComponent_Destruct_007b1bd0, self); }
inline s32 PathComponent_Construct(Word self, Word a1) { return callVia<s32>(k3_007B28C0, game::exe::fn::other::BSP_PathComponent_Construct, self, {a1}); }
inline s32 ScenePropertyBag_Find(Word self, Word a1) { return callVia<s32>(k3_008F2260, game::exe::fn::scenePropertyBag::find, self, {a1}); }
inline s32 GameEntity_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00928630, game::exe::fn::units::constructEntity, self, {a1, a2}); }
inline s32 GameEntity_Destruct(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::units::endEntity, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
}
}
