// xscript6aff20e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript6aff20e_types.h"

namespace game::xscript6aff20e {
constexpr u32 kFunction_callallgcTM = game::exe::fn::other::callallgcTM;
constexpr u32 kTable_LuaStateHolder = game::exe::var::rdata::luaMachineVtable;   // table of functions
constexpr u32 kTable_MissionLuaFunctionNames = game::exe::var::rdata::rdata_CF82E8;   // table of functions
namespace exe {
inline s32 close_state(Word esi_) { return callWith<s32>(game::exe::fn::other::close_state, {{&Cpu::esi, esi_}}, {}); }
inline s32 function_A68B80(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A68B80, game::exe::fn::other::fn_A68B80, self, edx_, {a1}); }
inline s32 luaC_separateudata(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A6C1F0, game::exe::fn::script::luaC_separateudata, self, edx_); }
inline s32 luaF_close(Word self, Word edx_) { return callRegistersVia<s32>(k3_00A70070, game::exe::fn::script::luaF_close, self, edx_); }
inline Object_3* function_5FD1B0() { return callVia<Object_3*>(k3_005FD1B0, game::exe::fn::other::fn_5FD1B0, 0); }
}
}
