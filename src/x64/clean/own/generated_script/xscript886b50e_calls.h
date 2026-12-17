// xscript886b50e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript886b50e_types.h"

namespace game::xscript886b50e {
constexpr u32 kTable_MissionLua = game::exe::var::rdata::rdata_D0E6F4;   // table of functions
namespace exe {
inline s32 LuaMachine_GetTop(Word self) { return callVia<s32>(k3_006B7E70, game::exe::fn::script::BSP_LuaMachine_GetTop, self); }
inline Object_3* MissionLuaVariant_AllocateLinkRecord() { return callVia<Object_3*>(k3_006EDEA0, game::exe::fn::script::BSP_MissionLuaVariant_AllocateLinkRecord, 0); }
inline s32 LuaVariantVector_PushBack(Word self, Word a1) { return callVia<s32>(k3_006EDF00, game::exe::fn::luaVariantVector::pushBack, self, {a1}); }
inline s32 function_6EE960(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_006EE960, game::exe::fn::other::fn_6EE960, self, {a1, a2, a3, a4, a5}); }
inline s32 function_781890(Word self, Word a1) { return callVia<s32>(k3_00781890, game::exe::fn::other::fn_781890, self, {a1}); }
inline s32 variant_clear(Word self) { return callVia<s32>(k3_00886920, game::exe::fn::other::variant_clear_00886920, self); }
inline s32 variant_assign(Word self, Word a1) { return callVia<s32>(k3_00886C10, game::exe::fn::other::variant_assign_00886c10, self, {a1}); }
inline s32 MissionLua_BuildVariantFromStack(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00886E00, game::exe::fn::script::BSP_MissionLua_BuildVariantFromStack, self, {a1, a2, a3, a4}); }
}
}
