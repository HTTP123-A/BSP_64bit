// xships475710e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships475710e_types.h"

namespace game::xships475710e {
constexpr u32 kText_BuoyClass = 0xCE5E3C;   // "BuoyClass"
constexpr u32 kText__0AG = 0xCE5E14;   // "0AG"
inline s32& g_E188A8 = global<s32>(0xE188A8);
namespace exe {
inline Ref<NamedClassBase>* LuaObject_Destruct(Word self, Word eax_) { return callWith<Ref<NamedClassBase>*>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_GetByName(Word self, Word a1, Word a2) { return call<s32>(0xB67800, self, {a1, a2}); }
inline s32 LuaStateOwner_GetGlobals(Word self, Word a1) { return call<s32>(0xB67980, self, {a1}); }
inline s32 function_474420(Word self) { return call<s32>(0x474420, self); }
inline s32 function_474CF0(Word self, Word a1) { return call<s32>(0x474CF0, self, {a1}); }
inline Ref<NamedClassBase>* BuoyClassRegistry_Index(Word self, Word a1) { return call<Ref<NamedClassBase>*>(0x4753A0, self, {a1}); }
inline Object_5* BuoyClassRegistry_GetSingleton(Word self) { return call<Object_5*>(0x475640, self); }
inline s32 NamedClassBase_Construct(Word self) { return callVia<s32>(k3_00489E60, 0x489E60, self); }
}
}
