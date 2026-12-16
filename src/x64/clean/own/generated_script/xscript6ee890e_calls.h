// xscript6ee890e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript6ee890e_types.h"

namespace game::xscript6ee890e {
constexpr u32 kText_AirFieldRepairTime = 0xCFAF10;   // "AirFieldRepairTime"
constexpr u32 kText_CB0 = 0xCFAEB0;   // "CB0"
constexpr u32 kText_CB2 = 0xCFAE98;   // "CB2"
constexpr u32 kText_CB3 = 0xCFAE9C;   // "CB3"
constexpr u32 kText_CameraDistance = 0xCFAED8;   // "CameraDistance"
constexpr u32 kText_CapturePostDamage = 0xCFAEE8;   // "CapturePostDamage"
constexpr u32 kText_InferiorRepairTime = 0xCFAF40;   // "InferiorRepairTime"
constexpr u32 kText_InferiorRepairTimeSingle = 0xCFAF24;   // "InferiorRepairTimeSingle"
constexpr u32 kText_MaxCameraAngle = 0xCFAEB8;   // "MaxCameraAngle"
constexpr u32 kText_MinCameraAngle = 0xCFAEC8;   // "MinCameraAngle"
constexpr u32 kText_RadarStation = 0xCFAEA0;   // "RadarStation"
constexpr u32 kText_RepairTime = 0xCFAF54;   // "RepairTime"
constexpr u32 kText_ShipYardRepairTime = 0xCFAEFC;   // "ShipYardRepairTime"
constexpr u32 kText_SubType = 0xCFA9D0;   // "SubType"
inline Ref<GameSingleton>& g_E188A8 = global<Ref<GameSingleton>>(0xE188A8);
namespace exe {
inline bool LuaObject_IsNumber(Word self) { return call<bool>(0xB66050, self); }
inline u8 LuaObject_IsString(Word self) { return call<u8>(0xB660A0, self); }
inline float LuaObject_GetNumber(Word self) { return callFloat(0xB66270, self); }
inline s32 LuaObject_GetString(Word self) { return call<s32>(0xB662B0, self); }
inline float LuaReference_GetFloatOrDefault(Word self, Word a1) { return callFloatVia(k3_00B66330, 0xB66330, self, {a1}); }
inline s32 LuaReference_GetIntegerOrDefault(Word self, Word a1) { return callVia<s32>(k3_00B66380, 0xB66380, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaReference* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaReference*>(0xB67800, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline u8 NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<u8>(k3_00425850, 0x425850, self, {a1}); }
inline Object_12* GameSingleton_00e19a64_GetOrCreate(Word self) { return call<Object_12*>(0x4C1D10, self); }
inline Object_7* MissionLuaVariant_AllocateLinkRecord() { return call<Object_7*>(0x6EDEA0, 0); }
inline s32 MissionLuaVariantMap_DestroySubtree(Word self, Word a1) { return callVia<s32>(k3_006EE890, 0x6EE890, self, {a1}); }
inline s32 StructureClass_ReadLuaFields(Word self, Word a1) { return call<s32>(0x749210, self, {a1}); }
inline s32 variant_destruct(Word self) { return callVia<s32>(k3_00884AF0, 0x884AF0, self); }
}
}
