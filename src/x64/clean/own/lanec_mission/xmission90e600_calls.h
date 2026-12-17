// xmission90e600_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmission90e600_types.h"

namespace game::xmission90e600 {
constexpr u32 kText_active = game::exe::var::text::active;   // "active"
constexpr u32 kText_deadMeat = game::exe::var::text::deadMeat;   // "deadMeat"
constexpr u32 kText_entity = game::exe::var::text::entity_D190E4;   // "_entity"
constexpr u32 kText_invincible = game::exe::var::text::invincible;   // "invincible"
constexpr u32 kText_localFrame = game::exe::var::text::localFrame;   // "localFrame"
constexpr u32 kText_name = game::exe::var::text::name;   // "name"
constexpr u32 kText_parentID = game::exe::var::text::parentID;   // "parentID"
constexpr u32 kText_party = game::exe::var::text::party;   // "party"
constexpr u32 kText_race = game::exe::var::text::race;   // "race"
constexpr u32 kText_type = game::exe::var::strings::type;   // "type"
constexpr u32 kText_x = game::exe::var::rdata::rdata_D18BE4;   // "{...}"
constexpr u32 kText_x_ = game::exe::var::rdata::rdata_CF3F98;   // "..."
inline Ref<WarningManager>& g_F8A0C4 = global<Ref<WarningManager>>(game::exe::var::missionEvents);
namespace exe {
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, game::exe::fn::luaObject::construct, self); }
inline bool LuaObject_IsTable(Word self) { return callVia<bool>(k3_00B661B0, game::exe::fn::luaObject::isTable, self); }
inline bool LuaObject_IsUnbound(Word a1) { return callVia<bool>(k3_00B66420, game::exe::fn::mission::pairsOver, 0, {a1}); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, game::exe::fn::mission::firstPair, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67190, game::exe::fn::mission::nextPair, self, {a1, a2}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline u32 RandomThreads_NextU32(Word self) { return callVia<u32>(k3_00BD2FC0, game::exe::fn::random::bits, self); }
inline bool TaggedValue_Equals(Word self, Word a1) { return callVia<bool>(k3_00BD5680, game::exe::fn::taggedValue::equals, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline Object_27* GameSettings_GetSingleton(Word self) { return callVia<Object_27*>(k3_00424C40, game::exe::fn::settings::get, self); }
inline Object_6* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<Object_6*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline String* LuaValue_FormatSourceText(Word self, Word edx_) { return callRegistersVia<String*>(k3_0043C1C0, game::exe::fn::script::BSP_LuaValue_FormatSourceText, self, edx_); }
inline s32 DecalList_AddDecal(Word ebx_, Word a1, Word a2, Word a3, Word a4) { return callWith<s32>(game::exe::fn::effects::BSP_DecalList_AddDecal, {{&Cpu::ebx, ebx_}}, {a1, a2, a3, a4}); }
inline u8 World_GroundHeightAt(Word self, Word a1, Word a2) { return callVia<u8>(k3_00903860, game::exe::fn::planes::groundHeight, self, {a1, a2}); }
inline s32 function_90E600(Word self, Word a1) { return callVia<s32>(k3_0090E600, game::exe::fn::mission::fn_90E600, self, {a1}); }
inline s32 ObserverEndpoint_NotifySlot08IfAny(Word self) { return callVia<s32>(k3_00925C90, game::exe::fn::other::BSP_ObserverEndpoint_NotifySlot08IfAny, self); }
inline s32 GameEntity_ScalarDeletingDtor(Word self, Word a1) { return callVia<s32>(k3_009289E0, game::exe::fn::other::BSP_GameEntity_ScalarDeletingDtor, self, {a1}); }
inline s32 function_92CD30(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0092CD30, game::exe::fn::ships::fn_92CD30, 0, {a1, a2, a3}); }
inline s32 function_92CD70(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0092CD70, game::exe::fn::effects::fn_92CD70, 0, {a1, a2, a3}); }
inline s32 function_92F080(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0092F080, game::exe::fn::effects::fn_92F080, 0, {a1, a2, a3}); }
inline s32 named_row_find(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_0093A8B0, game::exe::fn::other::named_row_find_0093a8b0, self, edx_, {a1}); }
inline s32 function_93BC30(Word self, Word a1) { return callVia<s32>(k3_0093BC30, game::exe::fn::other::fn_93BC30, self, {a1}); }
inline float Math_RoundToStep(Word a1, Word a2) { return callFloatVia(k3_0093EEE0, game::exe::fn::other::BSP_Math_RoundToStep, 0, {a1, a2}); }
inline s32 WarningManager_FireFailure(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00982C50, game::exe::fn::other::BSP_WarningManager_FireFailure, self, {a1, a2, a3}); }
}
}
