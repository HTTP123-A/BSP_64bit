// xscript6fb550e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript6fb550e_types.h"

namespace game::xscript6fb550e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kText_DiveMaxDepth = 0xCFBC88;   // "DiveMaxDepth"
constexpr u32 kText_DiveMinDepth = 0xCFBC98;   // "DiveMinDepth"
constexpr u32 kText_DiveSpeed = 0xCFBCA8;   // "DiveSpeed"
constexpr u32 kText_HeavyCruiser = 0xCEB14C;   // "HeavyCruiser"
constexpr u32 kText_MaxFall = 0xCFBCC4;   // "MaxFall"
constexpr u32 kText_MaxWaterHitVel = 0xCFBCCC;   // "MaxWaterHitVel"
constexpr u32 kText_V0RandomFactor = 0xCFBCB4;   // "V0RandomFactor"
constexpr u32 kText_WaterSplashEfx = 0xCE6BF0;   // "WaterSplashEfx"
namespace exe {
inline float LuaObject_GetNumber(Word self) { return callFloat(0xB66270, self); }
inline bool LuaReference_GetBooleanOrDefault(Word self, Word a1) { return callVia<bool>(k3_00B662F0, 0xB662F0, self, {a1}); }
inline float LuaReference_GetFloatOrDefault(Word self, Word a1) { return callFloatVia(k3_00B66330, 0xB66330, self, {a1}); }
inline s32 LuaReference_GetIntegerOrDefault(Word self, Word a1) { return callVia<s32>(k3_00B66380, 0xB66380, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaReference* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaReference*>(0xB67800, self, {a1, a2}); }
inline GameplaySettings* GameSettings_GetSingleton(Word self) { return call<GameplaySettings*>(0x424C40, self); }
inline s32 BombClass_ReadLuaFields(Word self, Word a1) { return callVia<s32>(k3_006E1BE0, 0x6E1BE0, self, {a1}); }
inline s32 ShipClass_ReadLuaFields(Word self, Word a1) { return call<s32>(0x831840, self, {a1}); }
inline Object_5* GameplaySettings_GetShipTuningBlock(Word self) { return call<Object_5*>(0x837DE0, self); }
inline Ref<Object_8>* EffectHandle_Acquire(Word self, Word edx_, Word a1) { return callRegistersVia<Ref<Object_8>*>(k3_00870CD0, 0x870CD0, self, edx_, {a1}); }
}
}
