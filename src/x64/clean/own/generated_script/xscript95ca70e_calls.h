// xscript95ca70e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript95ca70e_types.h"

namespace game::xscript95ca70e {
constexpr u32 kText_Got = 0xCE452C;   // "Got"
constexpr u32 kText_VehicleClass = 0xCE5880;   // "VehicleClass"
constexpr u32 kText_VehicleClass_d_nil = 0xD1A964;   // "VehicleClass[%d]=nil"
inline Ref<Object_3>& g_E188A8 = global<Ref<Object_3>>(0xE188A8);
namespace exe {
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, 0xB65F50, self); }
inline bool LuaObject_IsBoolean(Word self) { return call<bool>(0xB66000, self); }
inline s32 LuaObject_GetInteger(Word self) { return call<s32>(0xB66290, self); }
inline bool LuaObject_IsUnbound(Word a1) { return callVia<bool>(k3_00B66420, 0xB66420, 0, {a1}); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, 0xB67080, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return call<s32>(0xB67190, self, {a1, a2}); }
inline LuaObject* LuaObject_Destruct(Word self, Word eax_) { return callWith<LuaObject*>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return call<LuaObject*>(0xB67980, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline LuaObject* function_415450(Word self) { return callVia<LuaObject*>(k3_00415450, 0x415450, self); }
template <class... A> s32 String_FormatBuffer2A(A... a) { return callVia<s32>(k3_0043EE60, 0x43EE60, 0, {Word(a)...}); }
inline s32 function_442190(Word self, Word a1) { return call<s32>(0x442190, self, {a1}); }
inline s32 LuaMachine_RunString(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_006B8AD0, 0x6B8AD0, self, {a1, a2, a3, a4}); }
inline s32 function_744700(Word self) { return call<s32>(0x744700, self); }
inline s32 function_747800() { return callVia<s32>(k3_00747800, 0x747800, 0); }
inline s32 function_7480A0(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_007480A0, 0x7480A0, self, edx_, {a1, a2}); }
inline s32 function_9525D0(Word self) { return call<s32>(0x9525D0, self); }
inline s32 function_958F70(Word self, Word a1) { return call<s32>(0x958F70, self, {a1}); }
inline s32 function_959120(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00959120, 0x959120, 0, {a1, a2, a3}); }
inline s32 uninitialized_copy_14(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_009597E0, 0x9597E0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_95A700(Word a1, Word a2, Word a3) { return call<s32>(0x95A700, 0, {a1, a2, a3}); }
inline s32 function_95C090(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0095C090, 0x95C090, self, {a1, a2, a3, a4, a5}); }
inline s32 function_95C0F0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0095C0F0, 0x95C0F0, self, {a1, a2, a3}); }
inline s32 function_95D390(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x95D390, self, {a1, a2, a3}); }
inline s32 function_95D510(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_0095D510, 0x95D510, self, {a1, a2, a3, a4}); }
}
}
