#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h984300_types.h"

namespace game::h984300 {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_PartyRecord = 0xD1AF24;   // table of functions
constexpr u32 kTable_PartyObserver = 0xCF938C;   // table of functions
constexpr u32 kText_command = 0xD186C4;   // "command"
inline Ref<Game>& g_game = global<Ref<Game>>(0xE188A8);
namespace exe {
inline void free_BF65AC(Word a1) { call(0xBF65AC, 0, {a1}); }
inline void free(Word a1) { call(0xBF6989, 0, {a1}); }
inline void NativeString_Resize(Word self, Word a1, Word a2) { call<u32>(0x41DD40, self, {a1, a2}); }
inline void NativeString_Assign(Word self, Word a1) { callVia<u32>(k3_0041E870, 0x41E870, self, {a1}); }
inline void NativeString_CopyConstruct(Word self, Word a1) { callVia<u32>(k3_00426060, 0x426060, self, {a1}); }
inline Entity* CommandTarget_ResolveObject(Word self) { return callVia<Entity*>(k3_00521EA0, 0x521EA0, self); }
inline void LuaVariantVector_Resize(Word self, Word a1) { callVia<u32>(k3_006B88E0, 0x6B88E0, self, {a1}); }
inline void ObserverMember9348_Destruct(Word self) { call(0x6E0860, self); }
inline void ObserverMember9348_Construct(Word self, Word a1) { callVia<u32>(k3_006E0E00, 0x6E0E00, self, {a1}); }
inline void LuaVariantVector_PushBack(Word self, Word a1) { callVia<u32>(k3_006EDF00, 0x6EDF00, self, {a1}); }
inline void variant_construct_entity(Word self, Word a1) { callVia<u32>(k3_00884A90, 0x884A90, self, {a1}); }
inline void variant_destruct(Word self) { callVia<u32>(k3_00884AF0, 0x884AF0, self); }
inline void variant_construct_string(Word self, Word a1) { call(0x884FC0, self, {a1}); }
inline void MissionLuaHost_CallNamedThreadSafe(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { call(0x887E50, self, {a1, a2, a3, a4, a5}); }
inline EventRecord* WarningEventRecord_Construct(Word self, Word a1, Word a2) { return callVia<EventRecord*>(k3_0096DC00, 0x96DC00, self, {a1, a2}); }
inline void EventRecords_PushBack(Word self, Word a1) { call(0x975EA0, self, {a1}); }
inline void WarningChannel_Evaluate(Word self, Word a1, Word a2, Word a3) { call<u32>(0x97B8C0, self, {a1, a2, a3}); }
inline Channel* WarningManager_ChannelIndex(Word self, Word a1) { return call<Channel*>(0x980150, self, {a1}); }
}
}
