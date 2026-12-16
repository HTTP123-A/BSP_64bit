// xscript9238a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript9238a0e_types.h"

namespace game::xscript9238a0e {
constexpr u32 kText_entities = 0xCF825C;   // "_entities"
constexpr u32 kText_savedata = 0xCF8250;   // "_savedata"
constexpr u32 kText_thisTable = 0xCE7494;   // "thisTable"
inline s32& g_E188A8 = global<s32>(0xE188A8);
namespace exe {
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_GetByIndex(Word self, Word a1, Word a2) { return call<s32>(0xB67720, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return call<LuaObject*>(0xB67980, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 function_BF9010(Word a1, Word a2, Word a3) { return call<s32>(0xBF9010, 0, {a1, a2, a3}); }
inline s32 LuaMachine_Remove(Word self, Word a1) { return callVia<s32>(k3_006B7EA0, 0x6B7EA0, self, {a1}); }
inline s32 LuaMachine_PushString(Word self, Word a1) { return call<s32>(0x6B8120, self, {a1}); }
inline s32 LuaMachine_GetGlobal(Word self, Word a1) { return callVia<s32>(k3_006B8460, 0x6B8460, self, {a1}); }
inline s32 LuaMachine_GetTable(Word self, Word a1) { return call<s32>(0x6B8470, self, {a1}); }
inline s32 STL_list_InsertRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return call<s32>(0x9269B0, self, {a1, a2, a3, a4, a5, a6, a7}); }
}
}
