// xshared700430e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared700430e_types.h"

namespace game::xshared700430e {
constexpr u32 kTable_DummyTargetVehicle = 0xCFCD60;   // table of functions
constexpr u32 kTable_DummyTargetVehicle_ = 0xCFCD48;   // table of functions
constexpr u32 kTable_DummyTargetVehicle__ = 0xCFCD40;   // table of functions
constexpr u32 kTable_DummyTargetVehicle___ = 0xCFCD3C;   // table of functions
constexpr u32 kTable_DummyTargetVehicle____ = 0xCFCD34;   // table of functions
constexpr u32 kTable_DummyTargetVehicle_____ = 0xCFCD1C;   // table of functions
constexpr u32 kTable_DummyTargetVehicle______ = 0xCFCD18;   // table of functions
constexpr u32 kTable_FlakProjectile = 0xCFD5D0;   // table of functions
constexpr u32 kTable_FlakProjectile_ = 0xCFD5B8;   // table of functions
constexpr u32 kTable_FlakProjectile__ = 0xCFD5B0;   // table of functions
constexpr u32 kTable_FlakProjectile___ = 0xCFD570;   // table of functions
constexpr u32 kTable_FlakProjectile____ = 0xCFD554;   // table of functions
constexpr u32 kTable_SessionMessage104 = 0xCFDE64;   // table of functions
constexpr u32 kText_destroyed = 0xCE44D0;   // "destroyed"
constexpr u32 kText_r = 0xCFDBFC;   // "`{r"
namespace exe {
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline s32 LegacySboString_AssignSubstring(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00408120, 0x408120, self, {a1, a2, a3}); }
inline s32 HitRecord_Destroy(Word self) { return callVia<s32>(k3_004704B0, 0x4704B0, self); }
inline s32 Bullet_Destruct(Word self, Word ebx_) { return callWith<s32>(0x6E7DE0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline Object_7* STL_CheckedWordVector_InsertOne(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_7*>(0x7263B0, self, {a1, a2, a3, a4}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x77C2A0, self, {a1, a2, a3}); }
inline s32 UnitTickableEntity_Destruct(Word self) { return callVia<s32>(k3_0087A410, 0x87A410, self); }
inline s32 UnitGameObject_Destruct(Word self) { return callVia<s32>(k3_00959940, 0x959940, self); }
}
}
