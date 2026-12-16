// xphysics4062f0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xphysics4062f0_types.h"

namespace game::xphysics4062f0 {
constexpr u32 kTable_Shape_Dyn = game::exe::vtable::HullBase;   // table of functions
constexpr u32 kTable_Task_Dyn = game::exe::var::rdata::rdata_D7A080;   // table of functions
constexpr u32 kTable_logic_error_std = game::exe::var::rdata::rdata_D69248;   // table of functions
constexpr u32 kText_P8 = game::exe::var::rdata::rdata_D7A090;   // "P8@"
namespace exe {
inline s32* operator_new(Word a1) { return call<s32*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 AllocatorExceptionBase_Cleanup(Word self) { return callVia<s32>(k3_00BF6454, game::exe::fn::other::BSP_AllocatorExceptionBase_Cleanup, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline Object_13* malloc(Word a1) { return call<Object_13*>(game::exe::fn::shared::malloc, 0, {a1}); }
}
}
