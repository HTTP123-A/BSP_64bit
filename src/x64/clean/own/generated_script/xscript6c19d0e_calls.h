// xscript6c19d0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript6c19d0e_types.h"

namespace game::xscript6c19d0e {
constexpr u32 kText_Battlecruiser = 0xCF92F0;   // "Battlecruiser"
constexpr u32 kText_HideAmmo = 0xCF9300;   // "HideAmmo"
constexpr u32 kText_LaunchSpeed = 0xCF9318;   // "LaunchSpeed"
constexpr u32 kText_MarkerClasses_nil = 0xCF8F54;   // "MarkerClasses=nil\n"
constexpr u32 kText_RepeatTime = 0xCF930C;   // "RepeatTime"
inline Ref<Object_4>& g_E188A8 = global<Ref<Object_4>>(0xE188A8);
namespace exe {
inline u8 LuaObject_IsNil(Word self) { return call<u8>(0xB65FB0, self); }
inline u8 LuaObject_GetBoolean(Word self) { return call<u8>(0xB66250, self); }
inline float LuaObject_GetNumber(Word self) { return callFloat(0xB66270, self); }
inline bool LuaReference_GetBooleanOrDefault(Word self, Word a1) { return callVia<bool>(k3_00B662F0, 0xB662F0, self, {a1}); }
inline float LuaReference_GetFloatOrDefault(Word self, Word a1) { return callFloatVia(k3_00B66330, 0xB66330, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaReference* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaReference*>(0xB67800, self, {a1, a2}); }
inline GameplaySettings* GameSettings_GetSingleton(Word self) { return call<GameplaySettings*>(0x424C40, self); }
inline s32 LuaMachine_RunString(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_006B8AD0, 0x6B8AD0, self, {a1, a2, a3, a4}); }
inline s32 AirOps_ResetSlotsToDeck(Word self) { return callVia<s32>(k3_006BD360, 0x6BD360, self); }
inline s32 GunClass_ReadLuaFields(Word self, Word a1) { return call<s32>(0x7327B0, self, {a1}); }
inline s32 ShipClass_ReadLuaFields(Word self, Word a1) { return call<s32>(0x831840, self, {a1}); }
inline Object_9* GameplaySettings_GetShipTuningBlock(Word self) { return call<Object_9*>(0x837DE0, self); }
}
}
