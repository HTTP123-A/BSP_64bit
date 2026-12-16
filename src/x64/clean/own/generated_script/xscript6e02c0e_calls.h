// xscript6e02c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript6e02c0e_types.h"

namespace game::xscript6e02c0e {
constexpr u32 kText_Platforms = 0xCEB734;   // "Platforms"
constexpr u32 kText_TimeOutEfx = 0xCF93A4;   // "TimeOutEfx"
constexpr u32 kText_platform = 0xCE4460;   // "platform"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline Ref<Object_7>& g_E188A8 = global<Ref<Object_7>>(0xE188A8);
namespace exe {
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, 0xB65F50, self); }
inline bool LuaObject_IsNil(Word self) { return call<bool>(0xB65FB0, self); }
inline LuaObject* LuaObject_GetInteger(Word self) { return call<LuaObject*>(0xB66290, self); }
inline s32 LuaReference_GetIntegerOrDefault(Word self, Word a1) { return callVia<s32>(k3_00B66380, 0xB66380, self, {a1}); }
inline LuaObject* LuaObject_Assign(Word self, Word a1) { return call<LuaObject*>(0xB67690, self, {a1}); }
inline LuaObject* LuaObject_Destruct(Word self, Word eax_) { return callWith<LuaObject*>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return call<s32>(0xB677E0, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline s32 BombPlatformClass_ReadLuaFields(Word self, Word a1) { return callVia<s32>(k3_006E01C0, 0x6E01C0, self, {a1}); }
inline s32 BulletClass_ReadLuaFields(Word self, Word a1) { return call<s32>(0x6E8770, self, {a1}); }
inline Ref<Object_5>* EffectHandle_Acquire(Word self, Word edx_, Word a1) { return callRegistersVia<Ref<Object_5>*>(k3_00870CD0, 0x870CD0, self, edx_, {a1}); }
}
}
