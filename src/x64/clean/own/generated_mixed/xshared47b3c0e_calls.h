// xshared47b3c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared47b3c0e_types.h"

namespace game::xshared47b3c0e {
constexpr u32 kTable_NamedClassBase = game::exe::vtable::NamedClass;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
constexpr u32 kText_GamePath = game::exe::var::text::GamePath;   // "GamePath"
constexpr u32 kText_VehicleClass = game::exe::var::text::VehicleClass;   // "VehicleClass"
inline s32& g_E188A8 = global<s32>(game::exe::var::theGame);
inline s32& g_F87544 = global<s32>(game::exe::var::deleteSingleton::at2);
namespace exe {
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B677E0, game::exe::fn::scriptArgs::argument, self, {a1, a2}); }
inline s32 LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline s32 LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<s32>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline Object_4* VehicleVisualClass_ConstructFromVehicleClass(Word self, Word a1) { return callVia<Object_4*>(k3_0047A800, game::exe::fn::other::BSP_VehicleVisualClass_ConstructFromVehicleClass, self, {a1}); }
inline Ref<Object_4>* VehicleVisualClassRegistry_Index(Word self, Word a1) { return callVia<Ref<Object_4>*>(k3_0047B0C0, game::exe::fn::other::BSP_VehicleVisualClassRegistry_Index, self, {a1}); }
inline s32 VehicleVisualClassRegistry_GetSingleton(Word self) { return callVia<s32>(k3_0047B2F0, game::exe::fn::app::BSP_VehicleVisualClassRegistry_GetSingleton, self); }
inline s32 function_485410() { return callVia<s32>(k3_00485410, game::exe::fn::other::fn_485410, 0); }
inline s32 World_BorderZoneAtPoint(Word self, Word a1, Word a2) { return callVia<s32>(k3_004C74C0, game::exe::fn::other::BSP_World_BorderZoneAtPoint, self, {a1, a2}); }
inline s32 SceneNode_Enable(Word self, Word a1) { return callVia<s32>(k3_00922F30, game::exe::fn::planes::enableNode, self, {a1}); }
}
}
