// xscript851580e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript851580e_types.h"

namespace game::xscript851580e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_LuaReader = 0xCE44FC;   // table of functions
constexpr u32 kText_AirReloadTime = 0xD0C24C;   // "AirReloadTime"
constexpr u32 kText_AirRunOutTime = 0xD0C25C;   // "AirRunOutTime"
constexpr u32 kText_Armor = 0xCFD8F4;   // "Armor"
constexpr u32 kText_DownSpeed = 0xD0C28C;   // "DownSpeed"
constexpr u32 kText_ExplosionEfx = 0xCE44AC;   // "ExplosionEfx"
constexpr u32 kText_FakeExplosionGroup = 0xD0BE70;   // "FakeExplosionGroup"
constexpr u32 kText_HPBlack = 0xD0BE94;   // "HPBlack"
constexpr u32 kText_Height = 0xCE9524;   // "Height"
constexpr u32 kText_Mesh = 0xCE5FD0;   // "Mesh"
constexpr u32 kText_ObjectExplosion = 0xD0BE84;   // "ObjectExplosion"
constexpr u32 kText_PeriscopeDepth = 0xD0C2E8;   // "PeriscopeDepth"
constexpr u32 kText_PeriscopeMoveRange = 0xD0C2B0;   // "PeriscopeMoveRange"
constexpr u32 kText_PeriscopeWave = 0xD0C2F8;   // "PeriscopeWave"
constexpr u32 kText_SwimDepth1 = 0xD0C2DC;   // "SwimDepth1"
constexpr u32 kText_SwimDepth2 = 0xD0C2D0;   // "SwimDepth2"
constexpr u32 kText_SwimDepth3 = 0xD0C2C4;   // "SwimDepth3"
constexpr u32 kText_UpDownAccel = 0xD0C280;   // "UpDownAccel"
constexpr u32 kText_UpDownRotation = 0xD0C270;   // "UpDownRotation"
constexpr u32 kText_UpDownStopTime = 0xD0C2A0;   // "UpDownStopTime"
constexpr u32 kText_UpSpeed = 0xD0C298;   // "UpSpeed"
inline s32& g_CE2220 = global<s32>(0xCE2220);
namespace exe {
inline s32 LuaObject_GetInteger(Word self) { return call<s32>(0xB66290, self); }
inline float LuaReference_GetFloatOrDefault(Word self, Word a1) { return callFloatVia(k3_00B66330, 0xB66330, self, {a1}); }
inline bool LuaObject_IsInteger(Word self) { return call<bool>(0xB66A60, self); }
inline s32 LuaObject_CopyConstruct(Word self, Word a1) { return call<s32>(0xB66FA0, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaReference* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaReference*>(0xB67800, self, {a1, a2}); }
inline s32 LuaReader_ReadField(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBD6830, self, {a1, a2, a3, a4}); }
inline s32 LuaReader_ReadFieldOrDefault(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<s32>(0xBD68D0, self, {a1, a2, a3, a4, a5, a6}); }
inline GameplaySettings* GameSettings_GetSingleton(Word self) { return call<GameplaySettings*>(0x424C40, self); }
inline s32 LuaObjectVector_Tidy(Word self) { return call<s32>(0x441210, self); }
inline s32 LuaReader_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4425C0, self, {a1, a2, a3, a4, a5}); }
inline s32 ShipClass_ReadLuaFields(Word self, Word a1) { return call<s32>(0x831840, self, {a1}); }
inline Object_10* GameplaySettings_GetShipTuningBlock(Word self) { return call<Object_10*>(0x837DE0, self); }
inline Ref<Object_7>* EffectHandle_Acquire(Word self, Word edx_, Word a1) { return callRegistersVia<Ref<Object_7>*>(k3_00870CD0, 0x870CD0, self, edx_, {a1}); }
inline s32 GameplayEffect_FindIdByName(Word self, Word edi_) { return callWith<s32>(0x871A90, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {}); }
}
}
