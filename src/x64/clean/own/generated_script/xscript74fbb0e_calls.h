// xscript74fbb0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript74fbb0e_types.h"

namespace game::xscript74fbb0e {
constexpr u32 kTable_EntityWarning = game::exe::vtable::Observer;   // table of functions
constexpr u32 kTable_LuaTrigger = game::exe::var::rdata::rdata_D00554;   // table of functions
constexpr u32 kTable_ProximityTrigger = game::exe::var::rdata::rdata_D00580;   // table of functions
constexpr u32 kTable_ProximityTrigger_ = game::exe::var::rdata::rdata_D00568;   // table of functions
inline Ref<Object_9>& g_E188A8 = global<Ref<Object_9>>(game::exe::var::theGame);
namespace exe {
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline bool NativeString_EqualsInsensitive(Word self, Word a1) { return callVia<bool>(k3_00435C40, game::exe::fn::menu::equalNames, self, {a1}); }
inline Observer* CommandTarget_ResolveObject(Word self) { return callVia<Observer*>(k3_00521EA0, game::exe::fn::crew::orderedTarget, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 LuaVariantVector_Resize(Word self, Word a1) { return callVia<s32>(k3_006B88E0, game::exe::fn::script::BSP_LuaVariantVector_Resize, self, {a1}); }
inline s32 LuaVariantVector_PushBack(Word self, Word a1) { return callVia<s32>(k3_006EDF00, game::exe::fn::luaVariantVector::pushBack, self, {a1}); }
inline s32 ProximityTrigger_DestructBody(Word self) { return callVia<s32>(k3_00750090, game::exe::fn::other::BSP_ProximityTrigger_DestructBody, self); }
inline s32 TickSubnode_BaseCleanup(Word self) { return callVia<s32>(k3_00875B30, game::exe::fn::other::BSP_TickSubnode_BaseCleanup, self); }
inline s32 MissionLuaVariant_InitializeRaw20(Word self) { return callVia<s32>(k3_008849B0, game::exe::fn::script::BSP_MissionLuaVariant_InitializeRaw20, self); }
inline MissionLuaVariant* variant_construct_entity(Word self, Word a1) { return callVia<MissionLuaVariant*>(k3_00884A90, game::exe::fn::other::variant_construct_entity_00884a90, self, {a1}); }
inline s32 variant_destruct(Word self) { return callVia<s32>(k3_00884AF0, game::exe::fn::other::variant_destruct_00884af0, self); }
inline s32 variant_clear(Word self) { return callVia<s32>(k3_00886920, game::exe::fn::other::variant_clear_00886920, self); }
inline s32 variant_set_string(Word self, Word a1) { return callVia<s32>(k3_00886A10, game::exe::fn::other::variant_set_string_00886a10, self, {a1}); }
inline s32 MissionLuaHost_CallNamedThreadSafe(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00887E50, game::exe::fn::menu::callLua, self, {a1, a2, a3, a4, a5}); }
}
}
