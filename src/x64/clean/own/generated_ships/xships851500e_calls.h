// xships851500e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships851500e_types.h"

namespace game::xships851500e {
constexpr u32 kTable_StationaryClass = 0xD0BE38;   // table of functions
constexpr u32 kText_StationaryClass = 0xD0BE9C;   // "StationaryClass"
inline s32& g_E188A8 = global<s32>(0xE188A8);
namespace exe {
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_GetByName(Word self, Word a1, Word a2) { return call<s32>(0xB67800, self, {a1, a2}); }
inline s32 LuaStateOwner_GetGlobals(Word self, Word a1) { return call<s32>(0xB67980, self, {a1}); }
inline s32 LuaObject_GetByNativeString(Word self, Word a1, Word a2) { return call<s32>(0xB68100, self, {a1, a2}); }
inline StationaryProp* operator_new(Word a1) { return call<StationaryProp*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline Object_9* function_C31DC0(Word self) { return callVia<Object_9*>(k3_00C31DC0, 0xC31DC0, self); }
inline u32 function_C32450(Word self) { return call<u32>(0xC32450, self); }
inline s32 StationaryProp_Construct(Word self) { return callVia<s32>(k3_00748A40, 0x748A40, self); }
inline s32 stationary_apply_class(Word self, Word a1) { return call<s32>(0x84F750, self, {a1}); }
inline Ref<Object_4>* function_851B40(Word self, Word a1) { return call<Ref<Object_4>*>(0x851B40, self, {a1}); }
inline s32 SubmarineUnit_Destruct(Word self) { return callVia<s32>(k3_00853110, 0x853110, self); }
inline Object_8* UnitController_ConstructVariantB(Word self, Word a1) { return call<Object_8*>(0x939E50, self, {a1}); }
}
}
