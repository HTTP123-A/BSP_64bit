// xscript6fb550e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript6fb550e_types.h"

namespace game::xscript6fb550e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kText_DiveMaxDepth = game::exe::var::text::DiveMaxDepth;   // "DiveMaxDepth"
constexpr u32 kText_DiveMinDepth = game::exe::var::text::DiveMinDepth;   // "DiveMinDepth"
constexpr u32 kText_DiveSpeed = game::exe::var::text::DiveSpeed;   // "DiveSpeed"
constexpr u32 kText_HeavyCruiser = game::exe::var::text::HeavyCruiser;   // "HeavyCruiser"
constexpr u32 kText_MaxFall = game::exe::var::text::MaxFall;   // "MaxFall"
constexpr u32 kText_MaxWaterHitVel = game::exe::var::text::MaxWaterHitVel;   // "MaxWaterHitVel"
constexpr u32 kText_V0RandomFactor = game::exe::var::text::V0RandomFactor;   // "V0RandomFactor"
constexpr u32 kText_WaterSplashEfx = game::exe::var::text::WaterSplashEfx;   // "WaterSplashEfx"
namespace exe {
inline float LuaObject_GetNumber(Word self) { return callFloatVia(k3_00B66270, game::exe::fn::scriptArgs::toNumber, self); }
inline bool LuaReference_GetBooleanOrDefault(Word self, Word a1) { return callVia<bool>(k3_00B662F0, game::exe::fn::script::BSP_LuaReference_GetBooleanOrDefault, self, {a1}); }
inline float LuaReference_GetFloatOrDefault(Word self, Word a1) { return callFloatVia(k3_00B66330, game::exe::fn::luaReference::getFloatOrDefault, self, {a1}); }
inline s32 LuaReference_GetIntegerOrDefault(Word self, Word a1) { return callVia<s32>(k3_00B66380, game::exe::fn::luaReference::getIntegerOrDefault, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaReference* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaReference*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline GameplaySettings* GameSettings_GetSingleton(Word self) { return callVia<GameplaySettings*>(k3_00424C40, game::exe::fn::settings::get, self); }
inline s32 BombClass_ReadLuaFields(Word self, Word a1) { return callVia<s32>(k3_006E1BE0, game::exe::fn::weapons::BSP_BombClass_ReadLuaFields, self, {a1}); }
inline s32 ShipClass_ReadLuaFields(Word self, Word a1) { return callVia<s32>(k3_00831840, game::exe::fn::ships::BSP_ShipClass_ReadLuaFields, self, {a1}); }
inline Object_5* GameplaySettings_GetShipTuningBlock(Word self) { return callVia<Object_5*>(k3_00837DE0, game::exe::fn::ships::BSP_GameplaySettings_GetShipTuningBlock, self); }
inline Ref<Object_8>* EffectHandle_Acquire(Word self, Word edx_, Word a1) { return callRegistersVia<Ref<Object_8>*>(k3_00870CD0, game::exe::fn::units::effectByName, self, edx_, {a1}); }
}
}
