// xscript6c19d0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript6c19d0e_types.h"

namespace game::xscript6c19d0e {
constexpr u32 kText_Battlecruiser = game::exe::var::text::Battlecruiser;   // "Battlecruiser"
constexpr u32 kText_HideAmmo = game::exe::var::text::HideAmmo;   // "HideAmmo"
constexpr u32 kText_LaunchSpeed = game::exe::var::text::LaunchSpeed;   // "LaunchSpeed"
constexpr u32 kText_MarkerClasses_nil = game::exe::var::rdata::rdata_CF8F54;   // "MarkerClasses=nil\n"
constexpr u32 kText_RepeatTime = game::exe::var::text::RepeatTime;   // "RepeatTime"
inline Ref<Object_4>& g_E188A8 = global<Ref<Object_4>>(game::exe::var::theGame);
namespace exe {
inline u8 LuaObject_IsNil(Word self) { return callVia<u8>(k3_00B65FB0, game::exe::fn::planes::luaIsNil, self); }
inline u8 LuaObject_GetBoolean(Word self) { return callVia<u8>(k3_00B66250, game::exe::fn::mission::yesNo, self); }
inline float LuaObject_GetNumber(Word self) { return callFloatVia(k3_00B66270, game::exe::fn::scriptArgs::toNumber, self); }
inline bool LuaReference_GetBooleanOrDefault(Word self, Word a1) { return callVia<bool>(k3_00B662F0, game::exe::fn::script::BSP_LuaReference_GetBooleanOrDefault, self, {a1}); }
inline float LuaReference_GetFloatOrDefault(Word self, Word a1) { return callFloatVia(k3_00B66330, game::exe::fn::luaReference::getFloatOrDefault, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaReference* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaReference*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline GameplaySettings* GameSettings_GetSingleton(Word self) { return callVia<GameplaySettings*>(k3_00424C40, game::exe::fn::settings::get, self); }
inline s32 LuaMachine_RunString(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_006B8AD0, game::exe::fn::script::BSP_LuaMachine_RunString, self, {a1, a2, a3, a4}); }
inline s32 AirOps_ResetSlotsToDeck(Word self) { return callVia<s32>(k3_006BD360, game::exe::fn::other::BSP_AirOps_ResetSlotsToDeck, self); }
inline s32 GunClass_ReadLuaFields(Word self, Word a1) { return callVia<s32>(k3_007327B0, game::exe::fn::weapons::BSP_GunClass_ReadLuaFields, self, {a1}); }
inline s32 ShipClass_ReadLuaFields(Word self, Word a1) { return callVia<s32>(k3_00831840, game::exe::fn::ships::BSP_ShipClass_ReadLuaFields, self, {a1}); }
inline Object_9* GameplaySettings_GetShipTuningBlock(Word self) { return callVia<Object_9*>(k3_00837DE0, game::exe::fn::ships::BSP_GameplaySettings_GetShipTuningBlock, self); }
}
}
