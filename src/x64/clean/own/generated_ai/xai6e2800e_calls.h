// xai6e2800e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai6e2800e_types.h"

namespace game::xai6e2800e {
constexpr u32 kTable_DummyTargetClass = game::exe::var::rdata::rdata_CFA5CC;   // table of functions
constexpr u32 kTable_DummyTargetVehicle = game::exe::var::rdata::rdata_CFCD60;   // table of functions
constexpr u32 kTable_DummyTargetVehicle_ = game::exe::var::rdata::rdata_CFCD48;   // table of functions
constexpr u32 kTable_DummyTargetVehicle__ = game::exe::var::rdata::rdata_CFCD40;   // table of functions
constexpr u32 kTable_DummyTargetVehicle___ = game::exe::var::rdata::rdata_CFCD3C;   // table of functions
constexpr u32 kTable_DummyTargetVehicle____ = game::exe::var::rdata::rdata_CFCD34;   // table of functions
constexpr u32 kTable_DummyTargetVehicle_____ = game::exe::var::rdata::rdata_CFCD1C;   // table of functions
constexpr u32 kTable_DummyTargetVehicle______ = game::exe::var::rdata::rdata_CFCD18;   // table of functions
constexpr u32 kText_dummyid = game::exe::var::text::dummyid;   // "dummyid"
inline float& g_F87574 = global<float>(game::exe::var::nowhere);
inline float& g_F87578 = global<float>(game::exe::var::data::data_F87578);
inline float& g_F8757C = global<float>(game::exe::var::data::data_F8757C);
namespace exe {
inline s32 LuaObject_SetNativeStringInteger(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67460, game::exe::fn::scriptArgs::setField, self, {a1, a2}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return callVia<s32>(k3_004142E0, game::exe::fn::ship::showImpact, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 BombProjectile_SetVisible(Word self, Word a1) { return callVia<s32>(k3_006E0B40, game::exe::fn::shot::setVisible, self, {a1}); }
inline s32 BombProjectile_Activate(Word self) { return callVia<s32>(k3_006E2E10, game::exe::fn::bomb::activate, self); }
inline s32 BulletClass_Construct(Word self) { return callVia<s32>(k3_006E8320, game::exe::fn::shotClass::makeBullet, self); }
inline s32 Dummy2D_Activate(Word self) { return callVia<s32>(k3_006FF570, game::exe::fn::other::BSP_Dummy2D_Activate, self); }
inline s32 EntityOrder_ApplyFireTargetOrderAlt(Word self, Word a1) { return callVia<s32>(k3_00744A90, game::exe::fn::ai::BSP_EntityOrder_ApplyFireTargetOrderAlt, self, {a1}); }
inline BSP* EntityAncestor(Word self, Word a1) { return callVia<BSP*>(k3_00923810, game::exe::fn::entity::ancestor, self, {a1}); }
inline s32 MissionEntity_Kill(Word self, Word a1) { return callVia<s32>(k3_00926D90, game::exe::fn::entity::remove, self, {a1}); }
inline LuaObject* MissionEntity_LuaSelfObject(Word self, Word a1) { return callVia<LuaObject*>(k3_00927B40, game::exe::fn::scriptArgs::thisTableOf, self, {a1}); }
inline s32 UnitGameObject_TickAdvance(Word self, Word a1) { return callVia<s32>(k3_00953CC0, game::exe::fn::ship::stepShip, self, {a1}); }
inline s32 UnitInstance_InitializeSceneBindings(Word self) { return callVia<s32>(k3_00955420, game::exe::fn::units::initializeScene, self); }
inline s32 UnitGameObject_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_0095CC90, game::exe::fn::unitLife::constructBuilding, self, {a1, a2}); }
}
}
