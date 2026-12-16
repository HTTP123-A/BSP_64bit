// xmenu651800f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu651800f_types.h"

namespace game::xmenu651800f {
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline Ref<Object_20>& g_E198C4 = global<Ref<Object_20>>(0xE198C4);
inline s32& g_F8D39C = global<s32>(0xF8D39C);
namespace exe {
inline s32 InputAction_Reset(Word self) { return callVia<s32>(k3_00A91E20, 0xA91E20, self); }
inline s32 RenderService_SetSightBlur(Word self, Word a1, Word a2) { return call<s32>(0xB0CF80, self, {a1, a2}); }
inline s32 RenderService_InvalidateListenerRoot(Word self) { return callVia<s32>(k3_00B0D180, 0xB0D180, self); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 Math_ClampInPlace(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00415690, 0x415690, self, edx_, {a1}); }
inline Object_15* EntityPose_GetWorldPositionRefreshed(Word self) { return call<Object_15*>(0x427EB0, self); }
inline s32 SubmarineCamera_SelectMode(Word self, Word a1) { return call<s32>(0x42CB70, self, {a1}); }
inline s32 function_440490(Word self, Word a1) { return callVia<s32>(k3_00440490, 0x440490, self, {a1}); }
inline s32 RefPtrSlot_Release(Word self) { return call<s32>(0x440A30, self); }
inline SessionMessage161* SessionMessage7B_Construct(Word self, Word a1) { return callVia<SessionMessage161*>(k3_00464710, 0x464710, self, {a1}); }
inline s32 RetainedReference_Assign(Word self, Word a1) { return call<s32>(0x4845D0, self, {a1}); }
inline InputAction* InputManager_GetSingleton(Word self) { return call<InputAction*>(0x4BEC00, self); }
inline bool InputAction_WasPressedThisFrame(Word a1) { return call<bool>(0x4C43C0, 0, {a1}); }
inline s32 Game_SetViewFov(Word self, Word a1, Word a2) { return callVia<s32>(k3_004DC940, 0x4DC940, self, {a1, a2}); }
inline s32 HudBinoculars_StepInputAxes(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callRegistersVia<s32>(k3_0051EAA0, 0x51EAA0, self, edx_, {a1, a2, a3, a4, a5, a6}); }
inline bool InputAction_IsReleasedPositive(Word self, Word a1) { return call<bool>(0x534E90, self, {a1}); }
inline s32 HudWeaponGroupScreen_StepGroup(Word self, Word a1, Word a2) { return call<s32>(0x548410, self, {a1, a2}); }
inline s32 HudWeaponGroupScreen_Update(Word self) { return call<s32>(0x5484F0, self); }
inline SessionMessage161* SessionMessage161_Construct(Word self, Word a1) { return callVia<SessionMessage161*>(k3_00650310, 0x650310, self, {a1}); }
inline s32 HudUnitView_UpdateLensEffect(Word self, Word a1) { return callVia<s32>(k3_006515B0, 0x6515B0, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x77C2A0, self, {a1, a2, a3}); }
inline s32 UnitInstance_SendRoleTransfer(Word self, Word a1, Word a2) { return callVia<s32>(k3_0077C470, 0x77C470, self, {a1, a2}); }
inline s32 UnitInstance_IssueOrder(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x816A40, self, {a1, a2, a3}); }
inline bool Submarine_IsAboveDeckGunDepth(Word self) { return callVia<bool>(k3_008527A0, 0x8527A0, self); }
inline bool Submarine_IsShallowEnoughToEngage(Word self) { return callVia<bool>(k3_008527E0, 0x8527E0, self); }
inline u8 Entity_IsAboveDepthChargeDepth(Word self) { return call<u8>(0x852820, self); }
inline s32 PointEffect_StopChildren(Word self) { return call<s32>(0x867B10, self); }
inline Ref<Object_17>* PointEffect_CreateFromPosition(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<Ref<Object_17>*>(k3_008685E0, 0x8685E0, self, edx_, {a1, a2, a3, a4}); }
inline s32 PointEffect_CreateWithParentMatrix(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5) { return callRegisters<s32>(0x8687C0, self, edx_, {a1, a2, a3, a4, a5}); }
inline bool UnitInstance_IsLocalPlayerRole(Word self, Word a1) { return callVia<bool>(k3_00927F30, 0x927F30, self, {a1}); }
inline bool ship_spectate_last_catapulted(Word self) { return callVia<bool>(k3_009539E0, 0x9539E0, self); }
}
}
