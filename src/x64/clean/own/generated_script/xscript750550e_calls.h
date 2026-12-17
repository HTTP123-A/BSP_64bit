// xscript750550e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript750550e_types.h"

namespace game::xscript750550e {
constexpr u32 kTable_SquadOrdnanceTrigger = game::exe::var::rdata::rdata_D005C0;   // table of functions
constexpr u32 kText_CarrierEscort = game::exe::var::text::CarrierEscort;   // "CarrierEscort"
constexpr u32 kText_DeckCamera = game::exe::var::text::DeckCamera;   // "DeckCamera"
constexpr u32 kText_HorzAngle = game::exe::var::text::HorzAngle;   // "HorzAngle"
constexpr u32 kText_MaxLandingPlanesOnBoard = game::exe::var::text::MaxLandingPlanesOnBoard;   // "MaxLandingPlanesOnBoard"
constexpr u32 kText_Position = game::exe::var::text::Position;   // "Position"
constexpr u32 kText_RunwayLength = game::exe::var::text::RunwayLength;   // "RunwayLength"
constexpr u32 kText_RunwayWidth = game::exe::var::text::RunwayWidth;   // "RunwayWidth"
constexpr u32 kText_VertAngle = game::exe::var::text::VertAngle;   // "VertAngle"
constexpr u32 kText_thisTable = game::exe::var::text::thisTable;   // "thisTable"
inline s32& g_E188A8 = global<s32>(game::exe::var::theGame);
namespace exe {
inline s32 Matrix_BuildRotationX(Word self, Word edx_) { return callRegistersVia<s32>(k3_00B64640, game::exe::fn::ship::moveRamps, self, edx_); }
inline s32 Matrix_BuildRotationY(Word self, Word edx_) { return callRegistersVia<s32>(k3_00B646E0, game::exe::fn::matrix::buildRotationY, self, edx_); }
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, game::exe::fn::luaObject::construct, self); }
inline bool LuaObject_IsNil(Word self) { return callVia<bool>(k3_00B65FB0, game::exe::fn::planes::luaIsNil, self); }
inline float LuaObject_GetNumber(Word self) { return callFloatVia(k3_00B66270, game::exe::fn::scriptArgs::toNumber, self); }
inline s32 LuaObject_GetInteger(Word self) { return callVia<s32>(k3_00B66290, game::exe::fn::scriptArgs::toInteger, self); }
inline bool LuaReference_GetBooleanOrDefault(Word self, Word a1) { return callVia<bool>(k3_00B662F0, game::exe::fn::script::BSP_LuaReference_GetBooleanOrDefault, self, {a1}); }
inline s32 LuaObject_Assign(Word self, Word a1) { return callVia<s32>(k3_00B67690, game::exe::fn::mission::valueAssign, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<LuaObject*>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline s32 LuaObject_GetVector3(Word self, Word a1) { return callVia<s32>(k3_00B67A80, game::exe::fn::script::BSP_LuaObject_GetVector3, self, {a1}); }
inline s32 LuaObject_GetByNativeString(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B68100, game::exe::fn::units::valueAtString, self, {a1, a2}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline s32 Matrix_Multiply4x4(Word self, Word a1, Word a2) { return callVia<s32>(k3_00413920, game::exe::fn::ship::multiplied, self, {a1, a2}); }
inline GameplaySettings* GameSettings_GetSingleton(Word self) { return callVia<GameplaySettings*>(k3_00424C40, game::exe::fn::settings::get, self); }
inline s32 NativeString_FromInt(Word self, Word a1) { return callVia<s32>(k3_004260B0, game::exe::fn::other::BSP_NativeString_FromInt, self, {a1}); }
inline s32 ProximityTrigger_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<s32>(k3_0074FEE0, game::exe::fn::other::BSP_ProximityTrigger_Construct, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 LineOfSightTrigger_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_007500E0, game::exe::fn::other::BSP_LineOfSightTrigger_Construct, self, {a1, a2}); }
inline s32 ShipClass_ReadLuaFields(Word self, Word a1) { return callVia<s32>(k3_00831840, game::exe::fn::ships::BSP_ShipClass_ReadLuaFields, self, {a1}); }
inline Object_10* GameplaySettings_GetShipTuningBlock(Word self) { return callVia<Object_10*>(k3_00837DE0, game::exe::fn::ships::BSP_GameplaySettings_GetShipTuningBlock, self); }
}
}
