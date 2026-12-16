// xscript6e9c50e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript6e9c50e_types.h"

namespace game::xscript6e9c50e {
constexpr u32 kText_Bullets = 0xCE5CC8;   // "Bullets"
constexpr u32 kText_Bullets_d_nil = 0xCFA430;   // "Bullets[%d]=nil"
constexpr u32 kText_Got = 0xCE452C;   // "Got"
constexpr u32 kText_Junk = 0xCFA9C8;   // "Junk"
constexpr u32 kText_SubType = 0xCFA9D0;   // "SubType"
constexpr u32 kText_TroopTransport = 0xCFA9B8;   // "TroopTransport"
inline Ref<Object_3>& g_E188A8 = global<Ref<Object_3>>(0xE188A8);
namespace exe {
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, 0xB65F50, self); }
inline bool LuaObject_IsBoolean(Word self) { return call<bool>(0xB66000, self); }
inline u8 LuaObject_IsString(Word self) { return call<u8>(0xB660A0, self); }
inline s32 LuaObject_GetInteger(Word self) { return call<s32>(0xB66290, self); }
inline s32 LuaObject_GetString(Word self) { return call<s32>(0xB662B0, self); }
inline bool LuaObject_IsUnbound(Word a1) { return callVia<bool>(k3_00B66420, 0xB66420, 0, {a1}); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, 0xB67080, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return call<s32>(0xB67190, self, {a1, a2}); }
inline LuaObject* LuaObject_Destruct(Word self, Word eax_) { return callWith<LuaObject*>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return call<LuaObject*>(0xB67980, self, {a1}); }
inline LuaObject* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<LuaObject*>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline LuaObject* function_415450(Word self) { return callVia<LuaObject*>(k3_00415450, 0x415450, self); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline GameplaySettings* GameSettings_GetSingleton(Word self) { return call<GameplaySettings*>(0x424C40, self); }
inline u8 NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<u8>(k3_00425850, 0x425850, self, {a1}); }
template <class... A> s32 String_FormatBuffer2A(A... a) { return callVia<s32>(k3_0043EE60, 0x43EE60, 0, {Word(a)...}); }
inline s32 function_442190(Word self, Word a1) { return call<s32>(0x442190, self, {a1}); }
inline s32 LuaMachine_RunString(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_006B8AD0, 0x6B8AD0, self, {a1, a2, a3, a4}); }
inline s32 ShipClass_ReadLuaFields(Word self, Word a1) { return call<s32>(0x831840, self, {a1}); }
inline Object_8* GameplaySettings_GetShipTuningBlock(Word self) { return call<Object_8*>(0x837DE0, self); }
}
}
