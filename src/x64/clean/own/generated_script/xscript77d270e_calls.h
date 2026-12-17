// xscript77d270e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript77d270e_types.h"

namespace game::xscript77d270e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_WarningManager = game::exe::var::rdata::rdata_CE37FC;   // table of functions
constexpr u32 kText_LastBanto = game::exe::var::text::LastBanto;   // "LastBanto"
constexpr u32 kText_ResourceUsage = game::exe::var::text::ResourceUsage;   // "ResourceUsage"
inline Ref<Object_6>& g_E188A8 = global<Ref<Object_6>>(game::exe::var::theGame);
namespace exe {
inline s32 LuaObject_SetObject(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B675D0, game::exe::fn::mission::setValueAtName, self, {a1, a2}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline bool PropertyMap_EraseByName(Word self, Word ebx_, Word a1) { return callWith<bool>(game::exe::fn::other::BSP_PropertyMap_EraseByName, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline float ScenePropertyBag_GetFloatOrDefault(Word self, Word a1, Word a2) { return callFloatVia(k3_0048F5D0, game::exe::fn::other::BSP_ScenePropertyBag_GetFloatOrDefault, self, {a1, a2}); }
inline Object_8* MissionEntityLock_Get(Word self) { return callVia<Object_8*>(k3_004C1570, game::exe::fn::unitLife::unitsLock, self); }
inline s32 Unit_LuaThisTableEntry(Word self, Word a1) { return callVia<s32>(k3_0077CD80, game::exe::fn::script::BSP_Unit_LuaThisTableEntry, self, {a1}); }
inline s32 Recon_MarkSlotDirty(Word self) { return callVia<s32>(k3_00803BA0, game::exe::fn::other::BSP_Recon_MarkSlotDirty, self); }
inline s32 lua_key_copy(Word self, Word a1) { return callVia<s32>(k3_00884EF0, game::exe::fn::script::lua_key_copy_00884ef0, self, {a1}); }
inline s32 variant_copy_construct(Word self, Word a1) { return callVia<s32>(k3_00886DA0, game::exe::fn::other::variant_copy_construct_00886da0, self, {a1}); }
inline LuaObject* MissionEntity_LuaSelfObject(Word self, Word a1) { return callVia<LuaObject*>(k3_00927B40, game::exe::fn::scriptArgs::thisTableOf, self, {a1}); }
inline s32 MissionEntity_CreateLuaSelfTable(Word self) { return callVia<s32>(k3_00928A00, game::exe::fn::script::BSP_MissionEntity_CreateLuaSelfTable, self); }
inline s32 MissionEntity_OnKilledLua(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::script::BSP_MissionEntity_OnKilledLua, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
}
}
