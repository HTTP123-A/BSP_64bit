// xscript6e9c50e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript6e9c50e_types.h"

namespace game::xscript6e9c50e {
constexpr u32 kText_Bullets = game::exe::var::text::Bullets;   // "Bullets"
constexpr u32 kText_Bullets_d_nil = game::exe::var::text::Bullets_d_nil;   // "Bullets[%d]=nil"
constexpr u32 kText_Got = game::exe::var::text::Got;   // "Got"
constexpr u32 kText_Junk = game::exe::var::text::Junk;   // "Junk"
constexpr u32 kText_SubType = game::exe::var::text::SubType;   // "SubType"
constexpr u32 kText_TroopTransport = game::exe::var::text::TroopTransport;   // "TroopTransport"
inline Ref<Object_3>& g_E188A8 = global<Ref<Object_3>>(game::exe::var::theGame);
namespace exe {
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, game::exe::fn::luaObject::construct, self); }
inline bool LuaObject_IsBoolean(Word self) { return callVia<bool>(k3_00B66000, game::exe::fn::luaObject::isBoolean, self); }
inline u8 LuaObject_IsString(Word self) { return callVia<u8>(k3_00B660A0, game::exe::fn::script::BSP_LuaObject_IsString, self); }
inline s32 LuaObject_GetInteger(Word self) { return callVia<s32>(k3_00B66290, game::exe::fn::scriptArgs::toInteger, self); }
inline s32 LuaObject_GetString(Word self) { return callVia<s32>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline bool LuaObject_IsUnbound(Word a1) { return callVia<bool>(k3_00B66420, game::exe::fn::mission::pairsOver, 0, {a1}); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, game::exe::fn::mission::firstPair, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67190, game::exe::fn::mission::nextPair, self, {a1, a2}); }
inline LuaObject* LuaObject_Destruct(Word self, Word eax_) { return callWith<LuaObject*>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<LuaObject*>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline LuaObject* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<LuaObject*>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline LuaObject* function_415450(Word self) { return callVia<LuaObject*>(k3_00415450, game::exe::fn::shared::fn_415450, self); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline GameplaySettings* GameSettings_GetSingleton(Word self) { return callVia<GameplaySettings*>(k3_00424C40, game::exe::fn::settings::get, self); }
inline u8 NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<u8>(k3_00425850, game::exe::fn::nativeString::equalsCStringInsensitive, self, {a1}); }
template <class... A> s32 String_FormatBuffer2A(A... a) { return callVia<s32>(k3_0043EE60, game::exe::fn::other::BSP_String_FormatBuffer2A, 0, {Word(a)...}); }
inline s32 function_442190(Word self, Word a1) { return callVia<s32>(k3_00442190, game::exe::fn::other::fn_442190, self, {a1}); }
inline s32 LuaMachine_RunString(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_006B8AD0, game::exe::fn::script::BSP_LuaMachine_RunString, self, {a1, a2, a3, a4}); }
inline s32 ShipClass_ReadLuaFields(Word self, Word a1) { return callVia<s32>(k3_00831840, game::exe::fn::ships::BSP_ShipClass_ReadLuaFields, self, {a1}); }
inline Object_8* GameplaySettings_GetShipTuningBlock(Word self) { return callVia<Object_8*>(k3_00837DE0, game::exe::fn::ships::BSP_GameplaySettings_GetShipTuningBlock, self); }
}
}
