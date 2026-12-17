// xai8fbce0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai8fbce0e_types.h"

namespace game::xai8fbce0e {
constexpr u32 kTable_RobotConfig = game::exe::var::rdata::rdata_D17DC0;   // table of functions
constexpr u32 kText_AimPeriodMax = game::exe::var::text::AimPeriodMax;   // "AimPeriodMax"
constexpr u32 kText_AimPeriodMin = game::exe::var::text::AimPeriodMin;   // "AimPeriodMin"
constexpr u32 kText_AngleErrBad = game::exe::var::text::AngleErrBad;   // "AngleErrBad"
constexpr u32 kText_AngleErrMin = game::exe::var::text::AngleErrMin;   // "AngleErrMin"
constexpr u32 kText_AngleError = game::exe::var::text::AngleError;   // "AngleError"
constexpr u32 kText_BulletThrowMul = game::exe::var::text::BulletThrowMul;   // "BulletThrowMul"
constexpr u32 kText_DistErrBad = game::exe::var::text::DistErrBad;   // "DistErrBad"
constexpr u32 kText_DistErrMax = game::exe::var::text::DistErrMax;   // "DistErrMax"
constexpr u32 kText_DistErrMin = game::exe::var::text::DistErrMin;   // "DistErrMin"
constexpr u32 kText_EngineRoomWeight = game::exe::var::text::EngineRoomWeight;   // "EngineRoomWeight"
constexpr u32 kText_FueltankWeight = game::exe::var::text::FueltankWeight;   // "FueltankWeight"
constexpr u32 kText_GoodRatio = game::exe::var::text::GoodRatio;   // "GoodRatio"
constexpr u32 kText_MagazineWeight = game::exe::var::text::MagazineWeight;   // "MagazineWeight"
constexpr u32 kText_SectionTargetChance = game::exe::var::text::SectionTargetChance;   // "SectionTargetChance"
constexpr u32 kText_ShootRange = game::exe::var::text::ShootRange;   // "ShootRange"
inline Ref<Object_7>& g_E199A0 = global<Ref<Object_7>>(game::exe::var::skills::spot);
namespace exe {
inline float LuaObject_GetNumber(Word self) { return callFloatVia(k3_00B66270, game::exe::fn::scriptArgs::toNumber, self); }
inline float LuaReference_GetFloatOrDefault(Word self, Word a1) { return callFloatVia(k3_00B66330, game::exe::fn::luaReference::getFloatOrDefault, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline bool Gun_TargetInFireWindow(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<bool>(k3_0085A9A0, game::exe::fn::weapons::BSP_Gun_TargetInFireWindow, self, {a1, a2, a3, a4}); }
inline s32 TurningGun_AimToRestAngles(Word self) { return callVia<s32>(k3_0085AD00, game::exe::fn::weapons::BSP_TurningGun_AimToRestAngles, self); }
inline s32 GunBot_Attach(Word self, Word a1) { return callVia<s32>(k3_008FBC80, game::exe::fn::weapons::BSP_GunBot_Attach, self, {a1}); }
inline bool PartySlot_IsAiHeld(Word a1) { return call<bool>(game::exe::fn::entity::isComputerPlayer, 0, {a1}); }
}
}
