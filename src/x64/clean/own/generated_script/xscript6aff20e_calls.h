// xscript6aff20e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xscript6aff20e_types.h"

namespace game::xscript6aff20e {
constexpr u32 kFunction_callallgcTM = 0xA68A80;
constexpr u32 kTable_LuaStateHolder = 0xCF8394;   // table of functions
constexpr u32 kTable_MissionLuaFunctionNames = 0xCF82E8;   // table of functions
namespace exe {
inline s32 close_state(Word esi_) { return callWith<s32>(0xA687E0, {{&Cpu::esi, esi_}}, {}); }
inline s32 function_A68B80(Word self, Word edx_, Word a1) { return callRegisters<s32>(0xA68B80, self, edx_, {a1}); }
inline s32 luaC_separateudata(Word self, Word edx_) { return callRegisters<s32>(0xA6C1F0, self, edx_); }
inline s32 luaF_close(Word self, Word edx_) { return callRegisters<s32>(0xA70070, self, edx_); }
inline Object_3* function_5FD1B0() { return call<Object_3*>(0x5FD1B0, 0); }
}
}
