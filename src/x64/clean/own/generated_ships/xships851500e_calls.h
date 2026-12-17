// xships851500e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships851500e_types.h"

namespace game::xships851500e {
constexpr u32 kTable_StationaryClass = game::exe::var::rdata::rdata_D0BE38;   // table of functions
constexpr u32 kText_StationaryClass = game::exe::var::text::StationaryClass;   // "StationaryClass"
inline s32& g_E188A8 = global<s32>(game::exe::var::theGame);
namespace exe {
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline s32 LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<s32>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline s32 LuaObject_GetByNativeString(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B68100, game::exe::fn::units::valueAtString, self, {a1, a2}); }
inline StationaryProp* operator_new(Word a1) { return call<StationaryProp*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline Object_9* function_C31DC0(Word self) { return callVia<Object_9*>(k3_00C31DC0, game::exe::fn::hullBody::firstShape, self); }
inline u32 function_C32450(Word self) { return call<u32>(game::exe::fn::other::fn_C32450, self); }
inline s32 StationaryProp_Construct(Word self) { return callVia<s32>(k3_00748A40, game::exe::fn::stationaryProp::construct, self); }
inline s32 stationary_apply_class(Word self, Word a1) { return callVia<s32>(k3_0084F750, game::exe::fn::other::stationary_apply_class_0084f750, self, {a1}); }
inline Ref<Object_4>* function_851B40(Word self, Word a1) { return callVia<Ref<Object_4>*>(k3_00851B40, game::exe::fn::other::fn_851B40, self, {a1}); }
inline s32 SubmarineUnit_Destruct(Word self) { return callVia<s32>(k3_00853110, game::exe::fn::ships::BSP_SubmarineUnit_Destruct, self); }
inline Object_8* UnitController_ConstructVariantB(Word self, Word a1) { return callVia<Object_8*>(k3_00939E50, game::exe::fn::other::BSP_UnitController_ConstructVariantB, self, {a1}); }
}
}
