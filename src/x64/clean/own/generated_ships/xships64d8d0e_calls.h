// xships64d8d0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships64d8d0e_types.h"

namespace game::xships64d8d0e {
constexpr u32 kTable_HudSubmarineScreen = 0xCF61D4;   // table of functions
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline Ref<Object_9>& g_E198C4 = global<Ref<Object_9>>(0xE198C4);
inline Ref<RenderService>& g_F8D39C = global<Ref<RenderService>>(0xF8D39C);
namespace exe {
inline s32 function_AA85B0(Word self, Word a1) { return callVia<s32>(k3_00AA85B0, 0xAA85B0, self, {a1}); }
inline s32 RenderService_SetSightBlur(Word self, Word a1, Word a2) { return call<s32>(0xB0CF80, self, {a1, a2}); }
inline s32 operator_new(Word a1) { return call<s32>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline Object_12* GameSettings_GetSingleton(Word self) { return call<Object_12*>(0x424C40, self); }
inline s32 CameraMover_SetTargetAndMode(Word self, Word a1, Word a2) { return callVia<s32>(k3_00432E60, 0x432E60, self, {a1, a2}); }
inline s32 Game_SetCameraMover(Word self, Word a1) { return call<s32>(0x4BC410, self, {a1}); }
inline Object_15* InputManager_GetSingleton(Word self) { return call<Object_15*>(0x4BEC00, self); }
inline s32 function_4D6790(Word self, Word a1) { return call<s32>(0x4D6790, self, {a1}); }
inline s32 FrontEndScreen_Construct(Word self) { return call<s32>(0x4F7180, self); }
inline s32 FrontEndScreen_Register(Word self) { return call<s32>(0x4F71D0, self); }
inline s32 HudBinoculars_BindUnit(Word self, Word a1) { return call<s32>(0x51E730, self, {a1}); }
inline s32 HudBinoculars_Reset(Word self) { return call<s32>(0x51E8E0, self); }
inline s32 Direction_ToPitchYaw(Word self, Word edx_, Word a1) { return callRegisters<s32>(0x521370, self, edx_, {a1}); }
inline s32 HudWeaponGroupScreen_Release(Word self) { return call<s32>(0x5470C0, self); }
inline s32 HudWeaponGroupScreen_BindUnit(Word self, Word a1, Word a2) { return call<s32>(0x549260, self, {a1, a2}); }
inline BSP* ShipCaptainCamera_Construct(Word self) { return callVia<BSP*>(k3_0064B650, 0x64B650, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline bool Observer_IsPairRegistered(Word self, Word edx_) { return callRegisters<bool>(0x694AF0, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline s32 UnitInstance_SendRoleTransfer(Word self, Word a1, Word a2) { return callVia<s32>(k3_0077C470, 0x77C470, self, {a1, a2}); }
inline s32 EntityPlaceAndCommit(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x923870, self, {a1, a2, a3}); }
}
}
