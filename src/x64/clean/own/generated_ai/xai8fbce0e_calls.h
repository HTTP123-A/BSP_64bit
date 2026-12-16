// xai8fbce0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai8fbce0e_types.h"

namespace game::xai8fbce0e {
constexpr u32 kTable_RobotConfig = 0xD17DC0;   // table of functions
constexpr u32 kText_AimPeriodMax = 0xD17EBC;   // "AimPeriodMax"
constexpr u32 kText_AimPeriodMin = 0xD17ECC;   // "AimPeriodMin"
constexpr u32 kText_AngleErrBad = 0xD17E2C;   // "AngleErrBad"
constexpr u32 kText_AngleErrMin = 0xD17E38;   // "AngleErrMin"
constexpr u32 kText_AngleError = 0xD17EB0;   // "AngleError"
constexpr u32 kText_BulletThrowMul = 0xD17DF8;   // "BulletThrowMul"
constexpr u32 kText_DistErrBad = 0xD17E08;   // "DistErrBad"
constexpr u32 kText_DistErrMax = 0xD17E14;   // "DistErrMax"
constexpr u32 kText_DistErrMin = 0xD17E20;   // "DistErrMin"
constexpr u32 kText_EngineRoomWeight = 0xD17E7C;   // "EngineRoomWeight"
constexpr u32 kText_FueltankWeight = 0xD17E5C;   // "FueltankWeight"
constexpr u32 kText_GoodRatio = 0xD17E44;   // "GoodRatio"
constexpr u32 kText_MagazineWeight = 0xD17E6C;   // "MagazineWeight"
constexpr u32 kText_SectionTargetChance = 0xD17E90;   // "SectionTargetChance"
constexpr u32 kText_ShootRange = 0xD17EA4;   // "ShootRange"
inline Ref<Object_7>& g_E199A0 = global<Ref<Object_7>>(0xE199A0);
namespace exe {
inline float LuaObject_GetNumber(Word self) { return callFloat(0xB66270, self); }
inline float LuaReference_GetFloatOrDefault(Word self, Word a1) { return callFloatVia(k3_00B66330, 0xB66330, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline bool Gun_TargetInFireWindow(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<bool>(k3_0085A9A0, 0x85A9A0, self, {a1, a2, a3, a4}); }
inline s32 TurningGun_AimToRestAngles(Word self) { return callVia<s32>(k3_0085AD00, 0x85AD00, self); }
inline s32 GunBot_Attach(Word self, Word a1) { return callVia<s32>(k3_008FBC80, 0x8FBC80, self, {a1}); }
inline bool PartySlot_IsAiHeld(Word a1) { return call<bool>(0x927F10, 0, {a1}); }
}
}
