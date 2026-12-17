// xmenu639230y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu639230y_types.h"

namespace game::xmenu639230y {
constexpr u32 kText_ingame_selector_aaflak = game::exe::var::text::ingame_selector_aaflak;   // "ingame.selector_aaflak"
constexpr u32 kText_ingame_selector_aagun = game::exe::var::text::ingame_selector_aagun;   // "ingame.selector_aagun"
constexpr u32 kText_ingame_selector_atrillery = game::exe::var::text::ingame_selector_atrillery;   // "ingame.selector_atrillery"
constexpr u32 kText_ingame_selector_depthcharge = game::exe::var::text::ingame_selector_depthcharge;   // "ingame.selector_depthcharge"
constexpr u32 kText_ingame_selector_machinegun = game::exe::var::text::ingame_selector_machinegun;   // "ingame.selector_machinegun"
constexpr u32 kText_ingame_selector_noweapon = game::exe::var::text::ingame_selector_noweapon;   // "ingame.selector_noweapon"
constexpr u32 kText_ingame_selector_torpedo = game::exe::var::text::ingame_selector_torpedo;   // "ingame.selector_torpedo"
constexpr u32 kText_x_ingame_selector_bomb = game::exe::var::text::x_ingame_selector_bomb;   // "x |ingame.selector_bomb"
constexpr u32 kText_x_ingame_selector_depthcharge = game::exe::var::text::x_ingame_selector_depthcharge;   // "x |ingame.selector_depthcharge"
constexpr u32 kText_x_ingame_selector_rocket = game::exe::var::text::x_ingame_selector_rocket;   // "x |ingame.selector_rocket"
constexpr u32 kText_x_ingame_selector_torpedo = game::exe::var::text::x_ingame_selector_torpedo;   // "x |ingame.selector_torpedo"
inline Ref<Object_8>& g_E188A8 = global<Ref<Object_8>>(game::exe::var::theGame);
inline Ref<Unit>& g_E188D8 = global<Ref<Unit>>(game::exe::var::playerObject);
inline Ref<Object_12>& g_E198C4 = global<Ref<Object_12>>(game::exe::var::view);
inline float& g_F88A00 = global<float>(game::exe::var::data::alpha);
inline Ref<GameplayModifiers>& g_F88C30 = global<Ref<GameplayModifiers>>(game::exe::var::modifiers);
namespace exe {
inline s32 GuiWidget_SetLocalXYAndBounds(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA7D00, game::exe::fn::hud::BSP_GuiWidget_SetLocalXYAndBounds, self, {a1, a2}); }
inline InGameHudTicker* GuiTimedEntry_GetOrCreate(Word self, Word ebx_, Word a1) { return callWith<InGameHudTicker*>(game::exe::fn::hud::BSP_GuiTimedEntry_GetOrCreate, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 GuiWidget_DeleteTimedEntry(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::hud::BSP_GuiWidget_DeleteTimedEntry, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setTextSource, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 GuiText_SetEllipsizedSource(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::hud::BSP_GuiText_SetEllipsizedSource, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline s32 InGameHudTicker_SetRange(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AC2F20, game::exe::fn::hud::BSP_InGameHudTicker_SetRange, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, game::exe::fn::other::BSP_NativeString_DestroyStorage, self); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, game::exe::fn::other::BSP_NativeString_AssignCString, self, {a1}); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline Object_24* GameSettings_GetSingleton(Word self) { return callVia<Object_24*>(k3_00424C40, game::exe::fn::settings::get, self); }
inline s32 NativeString_AssignHeader(Word self, Word a1) { return callVia<s32>(k3_00425F40, game::exe::fn::other::BSP_NativeString_AssignHeader, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline String* NativeString_ConcatInt(Word self, Word a1, Word a2) { return callVia<String*>(k3_004263B0, game::exe::fn::other::BSP_NativeString_ConcatInt, self, {a1, a2}); }
inline bool NativeString_NotEqualCaseInsensitive(Word self, Word a1) { return callVia<bool>(k3_00449AF0, game::exe::fn::other::BSP_NativeString_NotEqualCaseInsensitive, self, {a1}); }
inline float GameplayModifiers_PowerupMultiplier(Word self, Word a1, Word a2) { return callFloatVia(k3_00470440, game::exe::fn::sea::scatterModifier, self, {a1, a2}); }
inline s32 HudMarker_ClampToScreenMargins(Word self, Word edx_) { return callRegistersVia<s32>(k3_00638B90, game::exe::fn::hud::clamp, self, edx_); }
inline Unit* InGameHudRootScreen_GetSelectedListUnit(Word self) { return callVia<Unit*>(k3_00644A60, game::exe::fn::hud::BSP_InGameHudRootScreen_GetSelectedListUnit, self); }
inline s32 InGameHudRootScreen_RebuildUnitLists(Word self) { return callVia<s32>(k3_00648290, game::exe::fn::hud::BSP_InGameHudRootScreen_RebuildUnitLists, self); }
inline s32 Hud_PayloadIconFrame(Word a1) { return callVia<s32>(k3_00653200, game::exe::fn::weapons::BSP_Hud_PayloadIconFrame, 0, {a1}); }
inline float AirField_HealthFraction(Word self) { return callFloatVia(k3_006D2560, game::exe::fn::planes::BSP_AirField_HealthFraction, self); }
inline s32 WeaponDirector_CurrentCommand(Word self) { return callVia<s32>(k3_0071BE40, game::exe::fn::director::currentOrder, self); }
inline bool WeaponController_HasGeneralBombOrdnance(Word self, Word a1) { return callVia<bool>(k3_007B9320, game::exe::fn::armedPlane::carriesBombs, self, {a1}); }
inline bool WeaponController_HasTorpedoOrdnance(Word self, Word a1) { return callVia<bool>(k3_007B93F0, game::exe::fn::armedPlane::carriesTorpedo, self, {a1}); }
inline bool WeaponController_HasRocketKind33(Word self, Word a1) { return callVia<bool>(k3_007B9400, game::exe::fn::armedPlane::carriesRocket, self, {a1}); }
inline bool WeaponController_HasDepthChargeOrdnance(Word self, Word a1) { return callVia<bool>(k3_007B94F0, game::exe::fn::armedPlane::carriesDepthCharge, self, {a1}); }
inline s32 Unit_CountRemainingOrdnanceRounds(Word self) { return callVia<s32>(k3_007C1DB0, game::exe::fn::other::BSP_Unit_CountRemainingOrdnanceRounds, self); }
inline s32 Plane_RocketRoundCount(Word self) { return callVia<s32>(k3_007C1DE0, game::exe::fn::weapons::BSP_Plane_RocketRoundCount, self); }
inline s32 Unit_TorpedoStockTotal(Word self) { return callVia<s32>(k3_00815850, game::exe::fn::weapons::BSP_Unit_TorpedoStockTotal, self); }
inline float UnitInstance_GetHealth(Word self) { return callFloatVia(k3_00923BE0, game::exe::fn::entity::health, self); }
inline u8 UnitInstance_IsLocalPlayerRole(Word self, Word a1) { return callVia<u8>(k3_00927F30, game::exe::fn::unit::isLocalPlayersRole, self, {a1}); }
inline float function_939F70(Word self) { return callFloatVia(k3_00939F70, game::exe::fn::shared::fn_939F70, self); }
inline float function_939F80(Word self) { return callFloatVia(k3_00939F80, game::exe::fn::shared::fn_939F80, self); }
inline float function_939FB0(Word self) { return callFloatVia(k3_00939FB0, game::exe::fn::menu::fn_939FB0, self); }
inline float function_939FC0(Word self) { return callFloatVia(k3_00939FC0, game::exe::fn::menu::fn_939FC0, self); }
}
}
