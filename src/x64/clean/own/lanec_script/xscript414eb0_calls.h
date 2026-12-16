// xscript414eb0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript414eb0_types.h"

namespace game::xscript414eb0 {
constexpr u32 kText_memory_allocation_error_block_too_big = 0xD58718;   // "memory allocation error: block too big"
constexpr u32 kText_param00 = 0xD09998;   // "param00"
constexpr u32 kText_rpm = 0xD08688;   // "rpm"
namespace exe {
inline s32 function_A6B6D0(Word a1, Word a2) { return call<s32>(0xA6B6D0, 0, {a1, a2}); }
inline s32 luaC_barrierf(Word self, Word edx_, Word ebx_, Word a1) { return callWith<s32>(0xA6CFD0, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 luaC_linkupval(Word self, Word edx_) { return callRegisters<s32>(0xA6D040, self, edx_); }
inline s32 luaF_close(Word self, Word edx_) { return callRegisters<s32>(0xA70070, self, edx_); }
inline s32 luaM_toobig(Word self) { return call<s32>(0xA709F0, self); }
inline s32 luaM_realloc(Word self, Word a1, Word a2) { return call<s32>(0xA70A10, self, {a1, a2}); }
inline s32 GameSettings_GetSingleton(Word self) { return call<s32>(0x424C40, self); }
inline s32 Math_StepTowards(Word self, Word a1, Word a2) { return call<s32>(0x42AC60, self, {a1, a2}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloat(0x438B10, 0, {a1, a2}); }
inline float UnitInstance_GetReferenceSpeed(Word self) { return callFloatVia(k3_0080FC30, 0x80FC30, self); }
inline float UnitController_GetBodyAxisSpeed(Word self) { return callFloat(0x92D730, self); }
}
}
