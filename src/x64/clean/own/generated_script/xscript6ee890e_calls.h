// xscript6ee890e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript6ee890e_types.h"

namespace game::xscript6ee890e {
constexpr u32 kText_AirFieldRepairTime = game::exe::var::text::AirFieldRepairTime;   // "AirFieldRepairTime"
constexpr u32 kText_CB0 = game::exe::var::text::CB0;   // "CB0"
constexpr u32 kText_CB2 = game::exe::var::text::CB2;   // "CB2"
constexpr u32 kText_CB3 = game::exe::var::text::CB3;   // "CB3"
constexpr u32 kText_CameraDistance = game::exe::var::text::CameraDistance;   // "CameraDistance"
constexpr u32 kText_CapturePostDamage = game::exe::var::text::CapturePostDamage;   // "CapturePostDamage"
constexpr u32 kText_InferiorRepairTime = game::exe::var::text::InferiorRepairTime;   // "InferiorRepairTime"
constexpr u32 kText_InferiorRepairTimeSingle = game::exe::var::text::InferiorRepairTimeSingle;   // "InferiorRepairTimeSingle"
constexpr u32 kText_MaxCameraAngle = game::exe::var::text::MaxCameraAngle;   // "MaxCameraAngle"
constexpr u32 kText_MinCameraAngle = game::exe::var::text::MinCameraAngle;   // "MinCameraAngle"
constexpr u32 kText_RadarStation = game::exe::var::text::RadarStation;   // "RadarStation"
constexpr u32 kText_RepairTime = game::exe::var::text::RepairTime;   // "RepairTime"
constexpr u32 kText_ShipYardRepairTime = game::exe::var::text::ShipYardRepairTime;   // "ShipYardRepairTime"
constexpr u32 kText_SubType = game::exe::var::text::SubType;   // "SubType"
inline Ref<GameSingleton>& g_E188A8 = global<Ref<GameSingleton>>(game::exe::var::theGame);
namespace exe {
inline bool LuaObject_IsNumber(Word self) { return callVia<bool>(k3_00B66050, game::exe::fn::script::BSP_LuaObject_IsNumber, self); }
inline u8 LuaObject_IsString(Word self) { return callVia<u8>(k3_00B660A0, game::exe::fn::script::BSP_LuaObject_IsString, self); }
inline float LuaObject_GetNumber(Word self) { return callFloatVia(k3_00B66270, game::exe::fn::scriptArgs::toNumber, self); }
inline s32 LuaObject_GetString(Word self) { return callVia<s32>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline float LuaReference_GetFloatOrDefault(Word self, Word a1) { return callFloatVia(k3_00B66330, game::exe::fn::luaReference::getFloatOrDefault, self, {a1}); }
inline s32 LuaReference_GetIntegerOrDefault(Word self, Word a1) { return callVia<s32>(k3_00B66380, game::exe::fn::luaReference::getIntegerOrDefault, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaReference* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaReference*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline u8 NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<u8>(k3_00425850, game::exe::fn::nativeString::equalsCStringInsensitive, self, {a1}); }
inline Object_12* GameSingleton_00e19a64_GetOrCreate(Word self) { return callVia<Object_12*>(k3_004C1D10, game::exe::fn::app::BSP_GameSingleton_00e19a64_GetOrCreate, self); }
inline Object_7* MissionLuaVariant_AllocateLinkRecord() { return callVia<Object_7*>(k3_006EDEA0, game::exe::fn::script::BSP_MissionLuaVariant_AllocateLinkRecord, 0); }
inline s32 MissionLuaVariantMap_DestroySubtree(Word self, Word a1) { return callVia<s32>(k3_006EE890, game::exe::fn::script::BSP_MissionLuaVariantMap_DestroySubtree, self, {a1}); }
inline s32 StructureClass_ReadLuaFields(Word self, Word a1) { return callVia<s32>(k3_00749210, game::exe::fn::script::BSP_StructureClass_ReadLuaFields, self, {a1}); }
inline s32 variant_destruct(Word self) { return callVia<s32>(k3_00884AF0, game::exe::fn::other::variant_destruct_00884af0, self); }
}
}
