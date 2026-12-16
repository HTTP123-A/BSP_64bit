// xmenu817380e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu817380e_types.h"

namespace game::xmenu817380e {
constexpr u32 kTable_FixedStringBuilder = 0xD0BEAC;   // table of functions
constexpr u32 kText_C_Ptr = 0xD0E724;   // " <C Ptr>"
constexpr u32 kText_Map = 0xD0E71C;   // "{Map}"
constexpr u32 kText_NIL = 0xD0E730;   // "<NIL>"
constexpr u32 kText_movies = 0xCEB368;   // "movies/"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 operator_new(Word a1) { return call<s32>(0xBF55BE, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 function_BF7289(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF7289, 0, {a1, a2, a3, a4}); }
inline s32 function_BF9010(Word a1, Word a2, Word a3) { return call<s32>(0xBF9010, 0, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, 0x41DD20, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 NativeString_Append(Word self, Word a1) { return callVia<s32>(k3_00425E10, 0x425E10, self, {a1}); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return call<s32>(0x4261A0, self, {a1, a2}); }
inline s32 NativeString_ConstructFromFloat(Word self, Word a1) { return call<s32>(0x43BDF0, self, {a1}); }
inline String* NativeString_ConstructPrefixedHeader(Word self, Word edx_, Word ebx_, Word a1) { return callWith<String*>(0x43C130, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 Game_SetEndOfMissionMovie(Word self, Word a1, Word a2) { return callVia<s32>(k3_004CD390, 0x4CD390, self, {a1, a2}); }
inline s32 Game_EndScene(Word self, Word a1) { return call<s32>(0x4D7970, self, {a1}); }
inline s32 MissionLuaVariant_AdvancePair(Word self) { return call<s32>(0x6EDA20, self); }
inline s32 NativeString_AppendFloat(Word self, Word a1) { return callVia<s32>(k3_00781740, 0x781740, self, {a1}); }
inline s32 EffectGroup_SetScalar(Word self, Word a1) { return call<s32>(0x815370, self, {a1}); }
inline s32 ShipyardSlot_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00846970, 0x846970, self, {a1}); }
inline Object_11* lua_key_to_text(Word self, Word a1) { return callVia<Object_11*>(k3_00885400, 0x885400, self, {a1}); }
inline s32 variant_append_text(Word self, Word ebx_, Word a1) { return callWith<s32>(0x8855B0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
}
}
