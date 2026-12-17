// xscript414eb0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript414eb0_types.h"

namespace game::xscript414eb0 {
constexpr u32 kText_memory_allocation_error_block_too_big = game::exe::var::text::memory_allocation_error_block_too_big;   // "memory allocation error: block too big"
constexpr u32 kText_param00 = game::exe::var::text::param00;   // "param00"
constexpr u32 kText_rpm = game::exe::var::text::rpm;   // "rpm"
namespace exe {
inline s32 function_A6B6D0(Word a1, Word a2) { return call<s32>(game::exe::fn::script::fn_A6B6D0, 0, {a1, a2}); }
inline s32 luaC_barrierf(Word self, Word edx_, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::script::luaC_barrierf, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 luaC_linkupval(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A6D040, game::exe::fn::script::luaC_linkupval, self, edx_); }
inline s32 luaF_close(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A70070, game::exe::fn::script::luaF_close, self, edx_); }
inline s32 luaM_toobig(Word self) { return callVia<s32>(k3_00A709F0, game::exe::fn::script::luaM_toobig, self); }
inline s32 luaM_realloc(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A70A10, game::exe::fn::script::luaM_realloc, self, {a1, a2}); }
inline s32 GameSettings_GetSingleton(Word self) { return callVia<s32>(k3_00424C40, game::exe::fn::settings::get, self); }
inline s32 Math_StepTowards(Word self, Word a1, Word a2) { return callVia<s32>(k3_0042AC60, game::exe::fn::math::stepTowards, self, {a1, a2}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloatVia(k3_00438B10, game::exe::fn::math::turnBetween, 0, {a1, a2}); }
inline float UnitInstance_GetReferenceSpeed(Word self) { return callFloatVia(k3_0080FC30, game::exe::fn::hullBody::referenceSpeed, self); }
inline float UnitController_GetBodyAxisSpeed(Word self) { return callFloatVia(k3_0092D730, game::exe::fn::body::axisSpeed, self); }
}
}
