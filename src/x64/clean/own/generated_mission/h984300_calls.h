#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h984300_types.h"

namespace game::h984300 {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_PartyRecord = game::exe::var::rdata::rdata_D1AF24;   // table of functions
constexpr u32 kTable_PartyObserver = game::exe::vtable::TargetWatcher;   // table of functions
constexpr u32 kText_command = game::exe::var::text::command;   // "command"
inline Ref<Game>& g_game = global<Ref<Game>>(game::exe::var::theGame);
namespace exe {
inline void free_BF65AC(Word a1) { call(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline void free(Word a1) { call(game::exe::fn::crt::free, 0, {a1}); }
inline void NativeString_Resize(Word self, Word a1, Word a2) { callVia<u32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline void NativeString_Assign(Word self, Word a1) { callVia<u32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline void NativeString_CopyConstruct(Word self, Word a1) { callVia<u32>(k3_00426060, game::exe::fn::other::BSP_NativeString_CopyConstruct, self, {a1}); }
inline Entity* CommandTarget_ResolveObject(Word self) { return callVia<Entity*>(k3_00521EA0, game::exe::fn::crew::orderedTarget, self); }
inline void LuaVariantVector_Resize(Word self, Word a1) { callVia<u32>(k3_006B88E0, game::exe::fn::script::BSP_LuaVariantVector_Resize, self, {a1}); }
inline void ObserverMember9348_Destruct(Word self) { callVia<u32>(k3_006E0860, game::exe::fn::director::destructTargetWatcher, self); }
inline void ObserverMember9348_Construct(Word self, Word a1) { callVia<u32>(k3_006E0E00, game::exe::fn::other::BSP_ObserverMember9348_Construct, self, {a1}); }
inline void LuaVariantVector_PushBack(Word self, Word a1) { callVia<u32>(k3_006EDF00, game::exe::fn::luaVariantVector::pushBack, self, {a1}); }
inline void variant_construct_entity(Word self, Word a1) { callVia<u32>(k3_00884A90, game::exe::fn::other::variant_construct_entity_00884a90, self, {a1}); }
inline void variant_destruct(Word self) { callVia<u32>(k3_00884AF0, game::exe::fn::other::variant_destruct_00884af0, self); }
inline void variant_construct_string(Word self, Word a1) { callVia<u32>(k3_00884FC0, game::exe::fn::other::variant_construct_string_00884fc0, self, {a1}); }
inline void MissionLuaHost_CallNamedThreadSafe(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { callVia<u32>(k3_00887E50, game::exe::fn::menu::callLua, self, {a1, a2, a3, a4, a5}); }
inline EventRecord* WarningEventRecord_Construct(Word self, Word a1, Word a2) { return callVia<EventRecord*>(k3_0096DC00, game::exe::fn::other::BSP_WarningEventRecord_Construct, self, {a1, a2}); }
inline void EventRecords_PushBack(Word self, Word a1) { callVia<u32>(k3_00975EA0, game::exe::fn::other::fn_975EA0, self, {a1}); }
inline void WarningChannel_Evaluate(Word self, Word a1, Word a2, Word a3) { callVia<u32>(k3_0097B8C0, game::exe::fn::script::BSP_WarningChannel_Evaluate, self, {a1, a2, a3}); }
inline Channel* WarningManager_ChannelIndex(Word self, Word a1) { return callVia<Channel*>(k3_00980150, game::exe::fn::mission::listenersOf, self, {a1}); }
}
}
