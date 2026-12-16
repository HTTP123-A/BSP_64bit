// xai6e2800e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai6e2800e_types.h"

namespace game::xai6e2800e {
constexpr u32 kTable_DummyTargetClass = 0xCFA5CC;   // table of functions
constexpr u32 kTable_DummyTargetVehicle = 0xCFCD60;   // table of functions
constexpr u32 kTable_DummyTargetVehicle_ = 0xCFCD48;   // table of functions
constexpr u32 kTable_DummyTargetVehicle__ = 0xCFCD40;   // table of functions
constexpr u32 kTable_DummyTargetVehicle___ = 0xCFCD3C;   // table of functions
constexpr u32 kTable_DummyTargetVehicle____ = 0xCFCD34;   // table of functions
constexpr u32 kTable_DummyTargetVehicle_____ = 0xCFCD1C;   // table of functions
constexpr u32 kTable_DummyTargetVehicle______ = 0xCFCD18;   // table of functions
constexpr u32 kText_dummyid = 0xCFCAB8;   // "dummyid"
inline float& g_F87574 = global<float>(0xF87574);
inline float& g_F87578 = global<float>(0xF87578);
inline float& g_F8757C = global<float>(0xF8757C);
namespace exe {
inline s32 LuaObject_SetNativeStringInteger(Word self, Word a1, Word a2) { return call<s32>(0xB67460, self, {a1, a2}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return call<s32>(0x4142E0, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline s32 BombProjectile_SetVisible(Word self, Word a1) { return callVia<s32>(k3_006E0B40, 0x6E0B40, self, {a1}); }
inline s32 BombProjectile_Activate(Word self) { return call<s32>(0x6E2E10, self); }
inline s32 BulletClass_Construct(Word self) { return call<s32>(0x6E8320, self); }
inline s32 Dummy2D_Activate(Word self) { return callVia<s32>(k3_006FF570, 0x6FF570, self); }
inline s32 EntityOrder_ApplyFireTargetOrderAlt(Word self, Word a1) { return callVia<s32>(k3_00744A90, 0x744A90, self, {a1}); }
inline BSP* EntityAncestor(Word self, Word a1) { return callVia<BSP*>(k3_00923810, 0x923810, self, {a1}); }
inline s32 MissionEntity_Kill(Word self, Word a1) { return callVia<s32>(k3_00926D90, 0x926D90, self, {a1}); }
inline LuaObject* MissionEntity_LuaSelfObject(Word self, Word a1) { return call<LuaObject*>(0x927B40, self, {a1}); }
inline s32 UnitGameObject_TickAdvance(Word self, Word a1) { return callVia<s32>(k3_00953CC0, 0x953CC0, self, {a1}); }
inline s32 UnitInstance_InitializeSceneBindings(Word self) { return call<s32>(0x955420, self); }
inline s32 UnitGameObject_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_0095CC90, 0x95CC90, self, {a1, a2}); }
}
}
