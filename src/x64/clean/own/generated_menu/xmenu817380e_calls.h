// xmenu817380e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu817380e_types.h"

namespace game::xmenu817380e {
constexpr u32 kTable_FixedStringBuilder = game::exe::var::rdata::rdata_D0BEAC;   // table of functions
constexpr u32 kText_C_Ptr = game::exe::var::text::C_Ptr;   // " <C Ptr>"
constexpr u32 kText_Map = game::exe::var::text::Map;   // "{Map}"
constexpr u32 kText_NIL = game::exe::var::text::NIL;   // "<NIL>"
constexpr u32 kText_movies = game::exe::var::text::movies;   // "movies/"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 operator_new(Word a1) { return call<s32>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 function_BF7289(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF7289, game::exe::fn::other::fn_BF7289, 0, {a1, a2, a3, a4}); }
inline s32 function_BF9010(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BF9010, game::exe::fn::other::fn_BF9010, 0, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, game::exe::fn::other::BSP_NativeString_DestroyStorage, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 NativeString_Append(Word self, Word a1) { return callVia<s32>(k3_00425E10, game::exe::fn::other::BSP_NativeString_Append, self, {a1}); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return callVia<s32>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline s32 NativeString_ConstructFromFloat(Word self, Word a1) { return callVia<s32>(k3_0043BDF0, game::exe::fn::other::BSP_NativeString_ConstructFromFloat, self, {a1}); }
inline String* NativeString_ConstructPrefixedHeader(Word self, Word edx_, Word ebx_, Word a1) { return callWith<String*>(game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 Game_SetEndOfMissionMovie(Word self, Word a1, Word a2) { return callVia<s32>(k3_004CD390, game::exe::fn::script::BSP_Game_SetEndOfMissionMovie, self, {a1, a2}); }
inline s32 Game_EndScene(Word self, Word a1) { return callVia<s32>(k3_004D7970, game::exe::fn::units::endScene, self, {a1}); }
inline s32 MissionLuaVariant_AdvancePair(Word self) { return callVia<s32>(k3_006EDA20, game::exe::fn::script::BSP_MissionLuaVariant_AdvancePair, self); }
inline s32 NativeString_AppendFloat(Word self, Word a1) { return callVia<s32>(k3_00781740, game::exe::fn::other::BSP_NativeString_AppendFloat, self, {a1}); }
inline s32 EffectGroup_SetScalar(Word self, Word a1) { return callVia<s32>(k3_00815370, game::exe::fn::other::BSP_EffectGroup_SetScalar, self, {a1}); }
inline s32 ShipyardSlot_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00846970, game::exe::fn::ships::BSP_ShipyardSlot_CopyConstruct, self, {a1}); }
inline Object_11* lua_key_to_text(Word self, Word a1) { return callVia<Object_11*>(k3_00885400, game::exe::fn::script::lua_key_to_text_00885400, self, {a1}); }
inline s32 variant_append_text(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::hud::variant_append_text_008855b0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
}
}
