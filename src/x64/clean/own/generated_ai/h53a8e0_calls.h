#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h53a8e0_types.h"

namespace game::h53a8e0 {
constexpr u32 kText_MAPPERMANENT = 0xCEDA00;   // "MAPPERMANENT"
inline Ref<Object_14>& g_E188A8 = global<Ref<Object_14>>(0xE188A8);
inline Ref<Object_17>& g_E188D8 = global<Ref<Object_17>>(0xE188D8);
namespace exe {
inline s32 GuiListbox_GetSelectedIndex(Word self) { return call<s32>(0xA9C920, self); }
inline s32 GuiManager_SetCursorPosition(Word self, Word a1, Word a2) { return call<s32>(0xAA1FA0, self, {a1, a2}); }
inline s32 GuiCurve_ClearPoints(Word self) { return call<s32>(0xABC920, self); }
inline s32 GuiCurve_AddPoint(Word self, Word a1, Word a2) { return call<s32>(0xABC970, self, {a1, a2}); }
inline s32 GuiCurve_RebuildControlPoints(Word self) { return callVia<s32>(k3_00ABCA10, 0xABCA10, self); }
inline Object_30* Material_GetDiffuseColor(Word self, Word a1) { return call<Object_30*>(0xB179F0, self, {a1}); }
inline s32 Matrix_BuildLookAt(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0xB63F10, self, edx_, {a1, a2, a3, a4}); }
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return call<s32>(0xB6DA70, self, {a1, a2}); }
inline s32 Camera_SetViewMatrix(Word self, Word a1) { return call<s32>(0xB71490, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD1510, self, {a1, a2, a3}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline Object_7* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return call<Object_7*>(0x413920, self, {a1, a2}); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return call<s32>(0x4142E0, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self) { return call<s32>(0x414DB0, self); }
inline s32 EntityPose_GetDerivedAffineInverse(Word self) { return call<s32>(0x414E10, self); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 Math_StepTowards(Word self, Word a1, Word a2) { return call<s32>(0x42AC60, self, {a1, a2}); }
inline s32 GlobalConfig_GetSingleton(Word self) { return call<s32>(0x432650, self); }
inline Vec3* Vector3f_TransformProjectPoint(Word self, Word edx_, Word a1, Word a2) { return callRegisters<Vec3*>(0x439820, self, edx_, {a1, a2}); }
inline s32 CommandTarget_FromEntity(Word self, Word a1, Word a2) { return callVia<s32>(k3_00465080, 0x465080, self, {a1, a2}); }
inline Object_19* InputManager_GetSingleton(Word self) { return call<Object_19*>(0x4BEC00, self); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline bool InputAction_WasPressedThisFrame(Word a1) { return call<bool>(0x4C43C0, 0, {a1}); }
inline AwardTracker* AwardTracker_GetSingleton(Word self) { return call<AwardTracker*>(0x4E1CA0, self); }
template <class... A> s32 HudFormationScreen_ShowFormationWidgets(Word self, A... a) { return callVia<s32>(k3_00533830, 0x533830, self, {Word(a)...}); }
template <class... A> s32 HudFormationScreen_RefreshOrderWidgets(Word self, A... a) { return callVia<s32>(k3_00533920, 0x533920, self, {Word(a)...}); }
inline Ref<Object_31>* function_533B80(Word self, Word a1) { return call<Ref<Object_31>*>(0x533B80, self, {a1}); }
inline bool Vec2f_Equal(Word self, Word a1) { return callVia<bool>(k3_00533D30, 0x533D30, self, {a1}); }
template <class... A> s32 SessionMessageFormation_Destruct(Word self, A... a) { return callVia<s32>(k3_005347C0, 0x5347C0, self, {Word(a)...}); }
inline s32 Hud_UnitOrderIcon(Word self) { return callVia<s32>(k3_00534870, 0x534870, self); }
template <class... A> s32 HudFormationScreen_RestoreUnitInputContexts(A... a) { return callVia<s32>(k3_00534C00, 0x534C00, 0, {Word(a)...}); }
inline bool InputAction_WasReleasedThisFrame(Word a1) { return call<bool>(0x535EE0, 0, {a1}); }
template <class... A> bool HudFormationScreen_DragPickNearestMember(Word self, A... a) { return call<bool>(0x535F50, self, {Word(a)...}); }
inline s32 HudFormationScreen_UpdateOrderLabels(Word self, Word a1) { return call<s32>(0x536A90, self, {a1}); }
inline s32* function_538910(Word self, Word a1) { return callVia<s32*>(k3_00538910, 0x538910, self, {a1}); }
inline s32* AwardTracker_CopyActiveHintName(Word self, Word a1) { return call<s32*>(0x68E5B0, self, {a1}); }
inline s32 AwardTracker_TriggerHint(Word self, Word a1, Word a2) { return call<s32>(0x690FD0, self, {a1, a2}); }
inline s32 UnitGroup_IndexOfMember(Word self, Word a1) { return callVia<s32>(k3_0070D030, 0x70D030, self, {a1}); }
inline s32 UnitGroup_MemberAt(Word self, Word a1) { return call<s32>(0x70D060, self, {a1}); }
inline Object_21* UnitGroup_MemberRecordAt(Word self, Word a1) { return callVia<Object_21*>(k3_0070D070, 0x70D070, self, {a1}); }
inline Object_26* UnitGroup_FindMemberRecord(Word self, Word a1) { return callVia<Object_26*>(k3_0070D080, 0x70D080, self, {a1}); }
inline s32 SessionMessage_FORMATION_SET_Construct(Word self, Word a1) { return callVia<s32>(k3_0077A080, 0x77A080, self, {a1}); }
inline s32 UnitGroup_BroadcastFormation(Word self, Word a1) { return call<s32>(0x77C880, self, {a1}); }
inline s32 Entity_IssueCommand(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077D600, 0x77D600, self, {a1, a2, a3}); }
}
}
