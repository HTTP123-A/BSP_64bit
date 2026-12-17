// xscript700e40e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript700e40e_types.h"

namespace game::xscript700e40e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kText_DummyTargetVehicleClass = game::exe::var::text::DummyTargetVehicleClass;   // "DummyTargetVehicleClass"
constexpr u32 kText_ExplosionEfx = game::exe::var::text::ExplosionEfx;   // "ExplosionEfx"
constexpr u32 kText_OpenAfterTime = game::exe::var::text::OpenAfterTime;   // "OpenAfterTime"
constexpr u32 kText_OpenAtFallingSpeed = game::exe::var::text::OpenAtFallingSpeed;   // "OpenAtFallingSpeed"
constexpr u32 kText_OpenTime = game::exe::var::text::OpenTime;   // "OpenTime"
constexpr u32 kText_SlowingFactor = game::exe::var::text::SlowingFactor;   // "SlowingFactor"
inline float& g_F8758C = global<float>(game::exe::var::data::data_F8758C);
inline float& g_F87590 = global<float>(game::exe::var::data::data_F87590);
inline float& g_F87594 = global<float>(game::exe::var::data::data_F87594);
namespace exe {
inline s32 LuaTable_ReadNumberOrDefault_placed(Word self, Word edx_, const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_LuaTable_ReadNumberOrDefault, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {}, arguments); }
inline s32 LuaObject_ReadNumberFieldOr_placed(Word self, Word edx_, const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_LuaObject_ReadNumberFieldOr_00700290, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {}, arguments); }
inline s32 LuaObject_ReadNumberField_placed(Word self, Word edx_, const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_LuaObject_ReadNumberField_00700330, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {}, arguments); }
inline s32 LuaObject_ReadNumberField_placed_7003B0(Word self, Word edx_, const void* arguments) { return callPlaced<s32>(game::exe::fn::script::BSP_LuaObject_ReadNumberField_007003b0, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {}, arguments); }
inline LuaObject* LuaObject_GetInteger(Word self) { return callVia<LuaObject*>(k3_00B66290, game::exe::fn::scriptArgs::toInteger, self); }
inline s32 LuaObject_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00B66FA0, game::exe::fn::luaObject::copyConstruct, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline s32 SceneNode_InvalidateSubtreePose(Word self) { return callVia<s32>(k3_0042ED50, game::exe::fn::entity::forgetWorld, self); }
inline s32 BombClass_ReadLuaFields(Word self, Word a1) { return callVia<s32>(k3_006E1BE0, game::exe::fn::weapons::BSP_BombClass_ReadLuaFields, self, {a1}); }
inline s32 Matrix_OrthonormalizeFromRowYThenZ(Word self) { return callVia<s32>(k3_0085DAD0, game::exe::fn::other::BSP_Matrix_OrthonormalizeFromRowYThenZ, self); }
inline Ref<Object_4>* EffectHandle_Acquire(Word self, Word edx_, Word a1) { return callRegistersVia<Ref<Object_4>*>(k3_00870CD0, game::exe::fn::units::effectByName, self, edx_, {a1}); }
inline s32 VehicleClass_ReadLuaFields(Word self, Word a1) { return callVia<s32>(k3_00960230, game::exe::fn::script::BSP_VehicleClass_ReadLuaFields, self, {a1}); }
inline s32 VehicleClass_GetOrCreate(Word self, Word edx_, Word ebx_) { return callWith<s32>(game::exe::fn::unitClass::byNumber, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {}); }
}
}
