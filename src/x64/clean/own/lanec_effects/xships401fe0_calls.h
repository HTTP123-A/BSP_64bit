// xships401fe0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships401fe0_types.h"

namespace game::xships401fe0 {
constexpr u32 kFunction_DYN_Vector_FreeBuffer = game::exe::fn::other::DYN_Vector_FreeBuffer_0040AB90;
constexpr u32 kTable_BroadPhaseManager_Dyn = game::exe::vtable::PhysicsBase;   // table of functions
constexpr u32 kTable_Shape_Dyn = game::exe::vtable::HullBase;   // table of functions
namespace exe {
inline Object_14* operator_new(Word a1) { return call<Object_14*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::other::fn_BF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 Dyn_LCPSolver_SolveGroupConstraints(Word eax_) { return callWith<s32>(game::exe::fn::other::Dyn_LCPSolver_SolveGroupConstraints, {{&Cpu::eax, eax_}}, {}); }
inline s32 Dyn_LCPSolver_PreStepGroup(Word a1, Word a2) { return call<s32>(game::exe::fn::other::Dyn_LCPSolver_PreStepGroup, 0, {a1, a2}); }
inline float Math_SqrtFloat(Word a1) { return callFloatVia(k3_004011D0, game::exe::fn::other::BSP_Math_SqrtFloat, 0, {a1}); }
inline s32 Unknown_Dtor(Word a1) { return callVia<s32>(k3_004042C0, game::exe::fn::other::Unknown_Dtor_004042c0, 0, {a1}); }
inline s32 function_58D4B0(Word self, Word a1) { return callVia<s32>(k3_0058D4B0, game::exe::fn::other::fn_58D4B0, self, {a1}); }
inline s32 function_665340(Word self, Word a1) { return callVia<s32>(k3_00665340, game::exe::fn::other::fn_665340, self, {a1}); }
inline s32 function_8003D0(Word self) { return callVia<s32>(k3_008003D0, game::exe::fn::other::fn_8003D0, self); }
inline Object_10* function_800630(Word self) { return callVia<Object_10*>(k3_00800630, game::exe::fn::other::fn_800630, self); }
inline s32 STL_UninitializedCopy20(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_008011C0, game::exe::fn::app::STL_UninitializedCopy20_008011C0, self, edx_, {a1, a2, a3, a4}); }
inline Object_10* function_801910(Word a1, Word a2, Word a3) { return callVia<Object_10*>(k3_00801910, game::exe::fn::other::fn_801910, 0, {a1, a2, a3}); }
inline s32 function_801AA0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00801AA0, game::exe::fn::effects::fn_801AA0, self, {a1, a2, a3}); }
inline s32 function_801B40(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00801B40, game::exe::fn::other::fn_801B40, self, {a1, a2, a3}); }
inline s32 function_801D40() { return callVia<s32>(k3_00801D40, game::exe::fn::effects::fn_801D40, 0); }
}
}
