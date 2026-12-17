// xweapons952140e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons952140e_types.h"

namespace game::xweapons952140e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_WarningManager = game::exe::var::rdata::rdata_CE37FC;   // table of functions
constexpr u32 kTable_WarningManager_ = game::exe::var::rdata::rdata_D1AF24;   // table of functions
constexpr u32 kTable_WarningManager__ = game::exe::var::rdata::rdata_D1AF2C;   // table of functions
constexpr u32 kText_ammoType = game::exe::var::text::ammoType;   // "ammoType"
constexpr u32 kText_torpedo = game::exe::var::text::torpedo;   // "torpedo"
inline Ref<Object_6>& g_E188A8 = global<Ref<Object_6>>(game::exe::var::theGame);
inline float& g_F876A4 = global<float>(game::exe::var::gameTime);
namespace exe {
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, game::exe::fn::other::BSP_NativeString_DestroyStorage, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 STL_NativeStringRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00432050, game::exe::fn::other::STL_NativeStringRange_Destroy_00432050, self, edx_, {a1, a2}); }
inline s32 LuaVariantVector_Resize(Word self, Word a1) { return callVia<s32>(k3_006B88E0, game::exe::fn::script::BSP_LuaVariantVector_Resize, self, {a1}); }
inline s32 LuaVariantVector_PushBack(Word self, Word a1) { return callVia<s32>(k3_006EDF00, game::exe::fn::luaVariantVector::pushBack, self, {a1}); }
inline u8* STL_UnsignedByteMap_Subscript(Word self, Word a1) { return callVia<u8*>(k3_0077EDF0, game::exe::fn::role::toBeShown, self, {a1}); }
inline s32 PlaneSquadron_AmmoType(Word self) { return callVia<s32>(k3_007EDAD0, game::exe::fn::planes::ammunition, self); }
inline s32 variant_construct_int(Word self, Word a1) { return callVia<s32>(k3_00884A00, game::exe::fn::other::variant_construct_int_00884a00, self, {a1}); }
inline s32 variant_construct_entity(Word self, Word a1) { return callVia<s32>(k3_00884A90, game::exe::fn::other::variant_construct_entity_00884a90, self, {a1}); }
inline s32 variant_destruct(Word self) { return callVia<s32>(k3_00884AF0, game::exe::fn::other::variant_destruct_00884af0, self); }
inline s32 MissionLuaHost_CallNamedThreadSafe(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00887E50, game::exe::fn::menu::callLua, self, {a1, a2, a3, a4, a5}); }
inline bool Unit_IsCurrentPlayerUnit(Word self) { return callVia<bool>(k3_00965810, game::exe::fn::other::BSP_Unit_IsCurrentPlayerUnit, self); }
inline s32 EntityWarning_ConstructWithId(Word self, Word a1, Word a2) { return callVia<s32>(k3_00974150, game::exe::fn::other::BSP_EntityWarning_ConstructWithId, self, {a1, a2}); }
inline s32 function_975EA0(Word self, Word a1) { return callVia<s32>(k3_00975EA0, game::exe::fn::other::fn_975EA0, self, {a1}); }
inline s32 WarningManager_Report(Word self, Word a1) { return callVia<s32>(k3_009763E0, game::exe::fn::mission::reportWarning, self, {a1}); }
inline s32 WarningChannel_Evaluate(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0097B8C0, game::exe::fn::script::BSP_WarningChannel_Evaluate, 0, {a1, a2, a3}); }
inline Object_8* WarningManager_ChannelIndex(Word self, Word a1) { return callVia<Object_8*>(k3_00980150, game::exe::fn::mission::listenersOf, self, {a1}); }
}
}
