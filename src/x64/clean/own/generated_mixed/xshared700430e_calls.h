// xshared700430e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared700430e_types.h"

namespace game::xshared700430e {
constexpr u32 kTable_DummyTargetVehicle = game::exe::var::rdata::rdata_CFCD60;   // table of functions
constexpr u32 kTable_DummyTargetVehicle_ = game::exe::var::rdata::rdata_CFCD48;   // table of functions
constexpr u32 kTable_DummyTargetVehicle__ = game::exe::var::rdata::rdata_CFCD40;   // table of functions
constexpr u32 kTable_DummyTargetVehicle___ = game::exe::var::rdata::rdata_CFCD3C;   // table of functions
constexpr u32 kTable_DummyTargetVehicle____ = game::exe::var::rdata::rdata_CFCD34;   // table of functions
constexpr u32 kTable_DummyTargetVehicle_____ = game::exe::var::rdata::rdata_CFCD1C;   // table of functions
constexpr u32 kTable_DummyTargetVehicle______ = game::exe::var::rdata::rdata_CFCD18;   // table of functions
constexpr u32 kTable_FlakProjectile = game::exe::vtable::FlakShell;   // table of functions
constexpr u32 kTable_FlakProjectile_ = game::exe::vtable::FlakShell_at10;   // table of functions
constexpr u32 kTable_FlakProjectile__ = game::exe::vtable::FlakShell_at24;   // table of functions
constexpr u32 kTable_FlakProjectile___ = game::exe::vtable::FlakShell_at170;   // table of functions
constexpr u32 kTable_FlakProjectile____ = game::exe::vtable::FlakShell_at244;   // table of functions
constexpr u32 kTable_SessionMessage104 = game::exe::var::rdata::rdata_CFDE64;   // table of functions
constexpr u32 kText_destroyed = game::exe::var::text::destroyed;   // "destroyed"
constexpr u32 kText_r = game::exe::var::rdata::rdata_CFDBFC;   // "`{r"
namespace exe {
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline s32 LegacySboString_AssignSubstring(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00408120, game::exe::fn::other::BSP_LegacySboString_AssignSubstring, self, {a1, a2, a3}); }
inline s32 HitRecord_Destroy(Word self) { return callVia<s32>(k3_004704B0, game::exe::fn::hit::letGo, self); }
inline s32 Bullet_Destruct(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::weapons::BSP_Bullet_Destruct, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline Object_7* STL_CheckedWordVector_InsertOne(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_7*>(k3_007263B0, game::exe::fn::other::STL_CheckedWordVector_InsertOne, self, {a1, a2, a3, a4}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077C2A0, game::exe::fn::message::sendToHost, self, {a1, a2, a3}); }
inline s32 UnitTickableEntity_Destruct(Word self) { return callVia<s32>(k3_0087A410, game::exe::fn::other::BSP_UnitTickableEntity_Destruct, self); }
inline s32 UnitGameObject_Destruct(Word self) { return callVia<s32>(k3_00959940, game::exe::fn::unitGameObject::destruct, self); }
}
}
