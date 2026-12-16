// xscript750550e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript750550e_types.h"

namespace game::xscript750550e {
constexpr u32 kTable_SquadOrdnanceTrigger = 0xD005C0;   // table of functions
constexpr u32 kText_CarrierEscort = 0xD01918;   // "CarrierEscort"
constexpr u32 kText_DeckCamera = 0xD018F4;   // "DeckCamera"
constexpr u32 kText_HorzAngle = 0xD018E8;   // "HorzAngle"
constexpr u32 kText_MaxLandingPlanesOnBoard = 0xD01900;   // "MaxLandingPlanesOnBoard"
constexpr u32 kText_Position = 0xCE68B4;   // "Position"
constexpr u32 kText_RunwayLength = 0xCF8AD8;   // "RunwayLength"
constexpr u32 kText_RunwayWidth = 0xCF8AE8;   // "RunwayWidth"
constexpr u32 kText_VertAngle = 0xD018DC;   // "VertAngle"
constexpr u32 kText_thisTable = 0xCE7494;   // "thisTable"
inline s32& g_E188A8 = global<s32>(0xE188A8);
namespace exe {
inline s32 Matrix_BuildRotationX(Word self, Word edx_) { return callRegisters<s32>(0xB64640, self, edx_); }
inline s32 Matrix_BuildRotationY(Word self, Word edx_) { return callRegisters<s32>(0xB646E0, self, edx_); }
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, 0xB65F50, self); }
inline bool LuaObject_IsNil(Word self) { return call<bool>(0xB65FB0, self); }
inline float LuaObject_GetNumber(Word self) { return callFloat(0xB66270, self); }
inline s32 LuaObject_GetInteger(Word self) { return call<s32>(0xB66290, self); }
inline bool LuaReference_GetBooleanOrDefault(Word self, Word a1) { return callVia<bool>(k3_00B662F0, 0xB662F0, self, {a1}); }
inline s32 LuaObject_Assign(Word self, Word a1) { return call<s32>(0xB67690, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return call<LuaObject*>(0xB67980, self, {a1}); }
inline s32 LuaObject_GetVector3(Word self, Word a1) { return call<s32>(0xB67A80, self, {a1}); }
inline s32 LuaObject_GetByNativeString(Word self, Word a1, Word a2) { return call<s32>(0xB68100, self, {a1, a2}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline s32 Matrix_Multiply4x4(Word self, Word a1, Word a2) { return call<s32>(0x413920, self, {a1, a2}); }
inline GameplaySettings* GameSettings_GetSingleton(Word self) { return call<GameplaySettings*>(0x424C40, self); }
inline s32 NativeString_FromInt(Word self, Word a1) { return call<s32>(0x4260B0, self, {a1}); }
inline s32 ProximityTrigger_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<s32>(k3_0074FEE0, 0x74FEE0, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 LineOfSightTrigger_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_007500E0, 0x7500E0, self, {a1, a2}); }
inline s32 ShipClass_ReadLuaFields(Word self, Word a1) { return call<s32>(0x831840, self, {a1}); }
inline Object_10* GameplaySettings_GetShipTuningBlock(Word self) { return call<Object_10*>(0x837DE0, self); }
}
}
