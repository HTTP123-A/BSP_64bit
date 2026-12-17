// xscript4af930e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript4af930e_types.h"

namespace game::xscript4af930e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kText_Chance = game::exe::var::text::Chance;   // "Chance"
constexpr u32 kText_EmitterEfx = game::exe::var::text::EmitterEfx;   // "EmitterEfx"
constexpr u32 kText_Fire = game::exe::var::text::Fire;   // "Fire"
constexpr u32 kText_LoopLengths = game::exe::var::text::LoopLengths;   // "LoopLengths"
constexpr u32 kText_Remain = game::exe::var::text::Remain;   // "Remain"
constexpr u32 kText_Smoke = game::exe::var::text::Smoke;   // "Smoke"
constexpr u32 kText_SoldierClass_nil = game::exe::var::rdata::rdata_CE712C;   // "SoldierClass=nil\n"
constexpr u32 kText_TimeMax = game::exe::var::text::TimeMax;   // "TimeMax"
constexpr u32 kText_TimeMin = game::exe::var::text::TimeMin;   // "TimeMin"
constexpr u32 kText_WreckClass_nil = game::exe::var::rdata::rdata_CE7174;   // "WreckClass=nil\n"
constexpr u32 kText_nil = game::exe::var::text::nil_CE78F4;   // " = nil"
inline s32& g_CE221C = global<s32>(game::exe::var::imports::interlockedIncrement);
inline Ref<Object_1>& g_E188A8 = global<Ref<Object_1>>(game::exe::var::theGame);
namespace exe {
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, game::exe::fn::luaObject::construct, self); }
inline u8 LuaObject_IsNil(Word self) { return callVia<u8>(k3_00B65FB0, game::exe::fn::planes::luaIsNil, self); }
inline bool LuaObject_IsFunction(Word self) { return callVia<bool>(k3_00B66200, game::exe::fn::script::BSP_LuaObject_IsFunction, self); }
inline float LuaObject_GetNumber(Word self) { return callFloatVia(k3_00B66270, game::exe::fn::scriptArgs::toNumber, self); }
inline s32 LuaObject_GetInteger(Word self) { return callVia<s32>(k3_00B66290, game::exe::fn::scriptArgs::toInteger, self); }
inline s32 LuaObject_GetString(Word self) { return callVia<s32>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline u8 LuaObject_IsUnbound(Word a1) { return callVia<u8>(k3_00B66420, game::exe::fn::mission::pairsOver, 0, {a1}); }
inline s32 LuaStateOwner_ExecuteString(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::script::BSP_LuaStateOwner_ExecuteString, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, game::exe::fn::mission::firstPair, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67190, game::exe::fn::mission::nextPair, self, {a1, a2}); }
inline LuaObject* LuaObject_Destruct(Word self, Word eax_) { return callWith<LuaObject*>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline s32 LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<s32>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return callVia<s32>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline s32 NativeStringVector_Resize(Word self, Word a1) { return callVia<s32>(k3_00427110, game::exe::fn::stringArray::resize, self, {a1}); }
inline float* WeatherFloatMap_LookupOrInsert(Word self, Word a1) { return callVia<float*>(k3_00444BE0, game::exe::fn::ocean::BSP_WeatherFloatMap_LookupOrInsert, self, {a1}); }
inline s32 NamedClassBase_ReadLua(Word self, Word a1) { return callVia<s32>(k3_0048F670, game::exe::fn::script::NamedClassBase_ReadLua_0048F670, self, {a1}); }
inline Object_15* TMPL_RefPtrRange_CopyBackward(Word a1, Word a2, Word a3) { return callVia<Object_15*>(k3_004C35C0, game::exe::fn::other::TMPL_RefPtrRange_CopyBackward, 0, {a1, a2, a3}); }
inline Object_19* NativeStringSet_Find(Word self, Word a1, Word a2) { return callVia<Object_19*>(k3_004C7F10, game::exe::fn::other::BSP_NativeStringSet_Find, self, {a1, a2}); }
inline s32 NativeStringVector_Append(Word self, Word a1) { return callVia<s32>(k3_004CDC20, game::exe::fn::stringArray::append, self, {a1}); }
inline s32 NativeStringSet_EraseSubtree(Word self, Word a1) { return callVia<s32>(k3_004CEC60, game::exe::fn::other::BSP_NativeStringSet_EraseSubtree, self, {a1}); }
inline s32 STL_NativeStringSetCI_Insert(Word self, Word a1, Word a2) { return callVia<s32>(k3_004D0640, game::exe::fn::stl::nativeStringSetCIInsert, self, {a1, a2}); }
inline s32 LuaMachine_RunString(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_006B8AD0, game::exe::fn::script::BSP_LuaMachine_RunString, self, {a1, a2, a3, a4}); }
inline Ref<Object_12>* EffectHandle_Acquire(Word self, Word edx_, Word a1) { return callRegistersVia<Ref<Object_12>*>(k3_00870CD0, game::exe::fn::units::effectByName, self, edx_, {a1}); }
}
}
