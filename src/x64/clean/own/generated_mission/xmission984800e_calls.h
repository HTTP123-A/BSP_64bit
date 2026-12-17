// xmission984800e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmission984800e_types.h"

namespace game::xmission984800e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_WarningManager = game::exe::var::rdata::rdata_CE37FC;   // table of functions
constexpr u32 kTable_WarningManager_ = game::exe::var::rdata::rdata_D1AF24;   // table of functions
constexpr u32 kTable_WarningManager__ = game::exe::vtable::TargetWatcher;   // table of functions
constexpr u32 kTable_WarningManager___ = game::exe::var::rdata::rdata_D1AF2C;   // table of functions
constexpr u32 kText_generate = game::exe::var::text::generate;   // "generate"
constexpr u32 kText_target = game::exe::var::text::target;   // "target"
inline Ref<Object_11>& g_E188A8 = global<Ref<Object_11>>(game::exe::var::theGame);
namespace exe {
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 NativeString_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00426060, game::exe::fn::other::BSP_NativeString_CopyConstruct, self, {a1}); }
inline s32 LuaVariantVector_Resize(Word self, Word a1) { return callVia<s32>(k3_006B88E0, game::exe::fn::script::BSP_LuaVariantVector_Resize, self, {a1}); }
inline s32 ObserverMember9348_Destruct(Word self) { return callVia<s32>(k3_006E0860, game::exe::fn::director::destructTargetWatcher, self); }
inline s32 ObserverMember9348_Construct(Word self, Word a1) { return callVia<s32>(k3_006E0E00, game::exe::fn::other::BSP_ObserverMember9348_Construct, self, {a1}); }
inline s32 LuaVariantVector_PushBack(Word self, Word a1) { return callVia<s32>(k3_006EDF00, game::exe::fn::luaVariantVector::pushBack, self, {a1}); }
inline s32 variant_construct_int(Word self, Word a1) { return callVia<s32>(k3_00884A00, game::exe::fn::other::variant_construct_int_00884a00, self, {a1}); }
inline s32 variant_construct_entity(Word self, Word a1) { return callVia<s32>(k3_00884A90, game::exe::fn::other::variant_construct_entity_00884a90, self, {a1}); }
inline s32 variant_destruct(Word self) { return callVia<s32>(k3_00884AF0, game::exe::fn::other::variant_destruct_00884af0, self); }
inline s32 variant_construct_string(Word self, Word a1) { return callVia<s32>(k3_00884FC0, game::exe::fn::other::variant_construct_string_00884fc0, self, {a1}); }
inline s32 MissionLuaHost_CallNamedThreadSafe(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00887E50, game::exe::fn::menu::callLua, self, {a1, a2, a3, a4, a5}); }
inline WarningEventRecord* WarningEventRecord_Construct(Word self, Word a1, Word a2) { return callVia<WarningEventRecord*>(k3_0096DC00, game::exe::fn::other::BSP_WarningEventRecord_Construct, self, {a1, a2}); }
inline s32 function_975EA0(Word self, Word a1) { return callVia<s32>(k3_00975EA0, game::exe::fn::other::fn_975EA0, self, {a1}); }
inline s32 WarningChannel_Evaluate(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0097B8C0, game::exe::fn::script::BSP_WarningChannel_Evaluate, 0, {a1, a2, a3}); }
inline Object_7* WarningManager_ChannelIndex(Word self, Word a1) { return callVia<Object_7*>(k3_00980150, game::exe::fn::mission::listenersOf, self, {a1}); }
}
}
