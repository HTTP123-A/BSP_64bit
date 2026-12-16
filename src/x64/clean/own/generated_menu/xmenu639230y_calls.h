// xmenu639230y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu639230y_types.h"

namespace game::xmenu639230y {
constexpr u32 kText_ingame_selector_aaflak = 0xCF5B20;   // "ingame.selector_aaflak"
constexpr u32 kText_ingame_selector_aagun = 0xCF5B38;   // "ingame.selector_aagun"
constexpr u32 kText_ingame_selector_atrillery = 0xCF5B04;   // "ingame.selector_atrillery"
constexpr u32 kText_ingame_selector_depthcharge = 0xCF5AE8;   // "ingame.selector_depthcharge"
constexpr u32 kText_ingame_selector_machinegun = 0xCF5B50;   // "ingame.selector_machinegun"
constexpr u32 kText_ingame_selector_noweapon = 0xCF5BDC;   // "ingame.selector_noweapon"
constexpr u32 kText_ingame_selector_torpedo = 0xCF5AD0;   // "ingame.selector_torpedo"
constexpr u32 kText_x_ingame_selector_bomb = 0xCF5BC4;   // "x |ingame.selector_bomb"
constexpr u32 kText_x_ingame_selector_depthcharge = 0xCF5B88;   // "x |ingame.selector_depthcharge"
constexpr u32 kText_x_ingame_selector_rocket = 0xCF5B6C;   // "x |ingame.selector_rocket"
constexpr u32 kText_x_ingame_selector_torpedo = 0xCF5BA8;   // "x |ingame.selector_torpedo"
inline Ref<Object_8>& g_E188A8 = global<Ref<Object_8>>(0xE188A8);
inline Ref<Unit>& g_E188D8 = global<Ref<Unit>>(0xE188D8);
inline Ref<Object_12>& g_E198C4 = global<Ref<Object_12>>(0xE198C4);
inline float& g_F88A00 = global<float>(0xF88A00);
inline Ref<GameplayModifiers>& g_F88C30 = global<Ref<GameplayModifiers>>(0xF88C30);
namespace exe {
inline s32 GuiWidget_SetLocalXYAndBounds(Word self, Word a1, Word a2) { return call<s32>(0xAA7D00, self, {a1, a2}); }
inline InGameHudTicker* GuiTimedEntry_GetOrCreate(Word self, Word ebx_, Word a1) { return callWith<InGameHudTicker*>(0xAA8B00, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 GuiWidget_DeleteTimedEntry(Word self, Word ebx_, Word a1) { return callWith<s32>(0xAA8B80, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABAED0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 GuiText_SetEllipsizedSource(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<s32>(0xABB000, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline s32 InGameHudTicker_SetRange(Word self, Word a1, Word a2) { return call<s32>(0xAC2F20, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, 0x41DD20, self); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, 0x41E350, self, {a1}); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, 0x41E870, self, {a1}); }
inline Object_24* GameSettings_GetSingleton(Word self) { return call<Object_24*>(0x424C40, self); }
inline s32 NativeString_AssignHeader(Word self, Word a1) { return callVia<s32>(k3_00425F40, 0x425F40, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline String* NativeString_ConcatInt(Word self, Word a1, Word a2) { return call<String*>(0x4263B0, self, {a1, a2}); }
inline bool NativeString_NotEqualCaseInsensitive(Word self, Word a1) { return callVia<bool>(k3_00449AF0, 0x449AF0, self, {a1}); }
inline float GameplayModifiers_PowerupMultiplier(Word self, Word a1, Word a2) { return callFloatVia(k3_00470440, 0x470440, self, {a1, a2}); }
inline s32 HudMarker_ClampToScreenMargins(Word self, Word edx_) { return callRegisters<s32>(0x638B90, self, edx_); }
inline Unit* InGameHudRootScreen_GetSelectedListUnit(Word self) { return callVia<Unit*>(k3_00644A60, 0x644A60, self); }
inline s32 InGameHudRootScreen_RebuildUnitLists(Word self) { return call<s32>(0x648290, self); }
inline s32 Hud_PayloadIconFrame(Word a1) { return call<s32>(0x653200, 0, {a1}); }
inline float AirField_HealthFraction(Word self) { return callFloatVia(k3_006D2560, 0x6D2560, self); }
inline s32 WeaponDirector_CurrentCommand(Word self) { return callVia<s32>(k3_0071BE40, 0x71BE40, self); }
inline bool WeaponController_HasGeneralBombOrdnance(Word self, Word a1) { return callVia<bool>(k3_007B9320, 0x7B9320, self, {a1}); }
inline bool WeaponController_HasTorpedoOrdnance(Word self, Word a1) { return call<bool>(0x7B93F0, self, {a1}); }
inline bool WeaponController_HasRocketKind33(Word self, Word a1) { return call<bool>(0x7B9400, self, {a1}); }
inline bool WeaponController_HasDepthChargeOrdnance(Word self, Word a1) { return call<bool>(0x7B94F0, self, {a1}); }
inline s32 Unit_CountRemainingOrdnanceRounds(Word self) { return callVia<s32>(k3_007C1DB0, 0x7C1DB0, self); }
inline s32 Plane_RocketRoundCount(Word self) { return callVia<s32>(k3_007C1DE0, 0x7C1DE0, self); }
inline s32 Unit_TorpedoStockTotal(Word self) { return call<s32>(0x815850, self); }
inline float UnitInstance_GetHealth(Word self) { return callFloat(0x923BE0, self); }
inline u8 UnitInstance_IsLocalPlayerRole(Word self, Word a1) { return callVia<u8>(k3_00927F30, 0x927F30, self, {a1}); }
inline float function_939F70(Word self) { return callFloatVia(k3_00939F70, 0x939F70, self); }
inline float function_939F80(Word self) { return callFloatVia(k3_00939F80, 0x939F80, self); }
inline float function_939FB0(Word self) { return callFloatVia(k3_00939FB0, 0x939FB0, self); }
inline float function_939FC0(Word self) { return callFloatVia(k3_00939FC0, 0x939FC0, self); }
}
}
