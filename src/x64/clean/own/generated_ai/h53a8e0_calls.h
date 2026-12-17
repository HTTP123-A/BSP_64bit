#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h53a8e0_types.h"

namespace game::h53a8e0 {
constexpr u32 kText_MAPPERMANENT = game::exe::var::text::MAPPERMANENT;   // "MAPPERMANENT"
inline Ref<Object_14>& g_E188A8 = global<Ref<Object_14>>(game::exe::var::theGame);
inline Ref<Object_17>& g_E188D8 = global<Ref<Object_17>>(game::exe::var::playerObject);
namespace exe {
inline s32 GuiListbox_GetSelectedIndex(Word self) { return callVia<s32>(k3_00A9C920, game::exe::fn::listbox::selectedRow, self); }
inline s32 GuiManager_SetCursorPosition(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AA1FA0, game::exe::fn::hud::BSP_GuiManager_SetCursorPosition, self, {a1, a2}); }
inline s32 GuiCurve_ClearPoints(Word self) { return callVia<s32>(k3_00ABC920, game::exe::fn::hud::BSP_GuiCurve_ClearPoints, self); }
inline s32 GuiCurve_AddPoint(Word self, Word a1, Word a2) { return callVia<s32>(k3_00ABC970, game::exe::fn::hud::BSP_GuiCurve_AddPoint, self, {a1, a2}); }
inline s32 GuiCurve_RebuildControlPoints(Word self) { return callVia<s32>(k3_00ABCA10, game::exe::fn::hud::BSP_GuiCurve_RebuildControlPoints, self); }
inline Object_30* Material_GetDiffuseColor(Word self, Word a1) { return callVia<Object_30*>(k3_00B179F0, game::exe::fn::menu::materialColour, self, {a1}); }
inline s32 Matrix_BuildLookAt(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00B63F10, game::exe::fn::cameraInput::lookAt, self, edx_, {a1, a2, a3, a4}); }
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B6DA70, game::exe::fn::node::setVisibility, self, {a1, a2}); }
inline s32 Camera_SetViewMatrix(Word self, Word a1) { return callVia<s32>(k3_00B71490, game::exe::fn::render::setView, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BD1510, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, self, {a1, a2, a3}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline Object_7* Matrix_Multiply4x4(Word self, Word a1, Word a2) { return callVia<Object_7*>(k3_00413920, game::exe::fn::ship::multiplied, self, {a1, a2}); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return callVia<s32>(k3_004142E0, game::exe::fn::ship::showImpact, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self) { return callVia<s32>(k3_00414DB0, game::exe::fn::entity::refreshWorld, self); }
inline s32 EntityPose_GetDerivedAffineInverse(Word self) { return callVia<s32>(k3_00414E10, game::exe::fn::entity::inverseOf, self); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 Math_StepTowards(Word self, Word a1, Word a2) { return callVia<s32>(k3_0042AC60, game::exe::fn::math::stepTowards, self, {a1, a2}); }
inline s32 GlobalConfig_GetSingleton(Word self) { return callVia<s32>(k3_00432650, game::exe::fn::score::settings, self); }
inline Vec3* Vector3f_TransformProjectPoint(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<Vec3*>(k3_00439820, game::exe::fn::other::BSP_Vector3f_TransformProjectPoint, self, edx_, {a1, a2}); }
inline s32 CommandTarget_FromEntity(Word self, Word a1, Word a2) { return callVia<s32>(k3_00465080, game::exe::fn::planes::targetOfUnit, self, {a1, a2}); }
inline Object_19* InputManager_GetSingleton(Word self) { return callVia<Object_19*>(k3_004BEC00, game::exe::fn::input::get, self); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline bool InputAction_WasPressedThisFrame(Word a1) { return callVia<bool>(k3_004C43C0, game::exe::fn::input::actionPressed, 0, {a1}); }
inline AwardTracker* AwardTracker_GetSingleton(Word self) { return callVia<AwardTracker*>(k3_004E1CA0, game::exe::fn::hud::awards, self); }
template <class... A> s32 HudFormationScreen_ShowFormationWidgets(Word self, A... a) { return callVia<s32>(k3_00533830, game::exe::fn::ai::BSP_HudFormationScreen_ShowFormationWidgets, self, {Word(a)...}); }
template <class... A> s32 HudFormationScreen_RefreshOrderWidgets(Word self, A... a) { return callVia<s32>(k3_00533920, game::exe::fn::ai::BSP_HudFormationScreen_RefreshOrderWidgets, self, {Word(a)...}); }
inline Ref<Object_31>* function_533B80(Word self, Word a1) { return callVia<Ref<Object_31>*>(k3_00533B80, game::exe::fn::AI::fn_533B80, self, {a1}); }
inline bool Vec2f_Equal(Word self, Word a1) { return callVia<bool>(k3_00533D30, game::exe::fn::other::BSP_Vec2f_Equal, self, {a1}); }
template <class... A> s32 SessionMessageFormation_Destruct(Word self, A... a) { return callVia<s32>(k3_005347C0, game::exe::fn::ai::BSP_SessionMessageFormation_Destruct, self, {Word(a)...}); }
inline s32 Hud_UnitOrderIcon(Word self) { return callVia<s32>(k3_00534870, game::exe::fn::hud::BSP_Hud_UnitOrderIcon, self); }
template <class... A> s32 HudFormationScreen_RestoreUnitInputContexts(A... a) { return callVia<s32>(k3_00534C00, game::exe::fn::ai::BSP_HudFormationScreen_RestoreUnitInputContexts, 0, {Word(a)...}); }
inline bool InputAction_WasReleasedThisFrame(Word a1) { return call<bool>(game::exe::fn::camera::BSP_InputAction_WasReleasedThisFrame, 0, {a1}); }
template <class... A> bool HudFormationScreen_DragPickNearestMember(Word self, A... a) { return callVia<bool>(k3_00535F50, game::exe::fn::ai::BSP_HudFormationScreen_DragPickNearestMember, self, {Word(a)...}); }
inline s32 HudFormationScreen_UpdateOrderLabels(Word self, Word a1) { return callVia<s32>(k3_00536A90, game::exe::fn::ai::BSP_HudFormationScreen_UpdateOrderLabels, self, {a1}); }
inline s32* function_538910(Word self, Word a1) { return callVia<s32*>(k3_00538910, game::exe::fn::AI::fn_538910, self, {a1}); }
inline s32* AwardTracker_CopyActiveHintName(Word self, Word a1) { return callVia<s32*>(k3_0068E5B0, game::exe::fn::awardTracker::copyActiveHintName, self, {a1}); }
inline s32 AwardTracker_TriggerHint(Word self, Word a1, Word a2) { return callVia<s32>(k3_00690FD0, game::exe::fn::awardTracker::triggerHint, self, {a1, a2}); }
inline s32 UnitGroup_IndexOfMember(Word self, Word a1) { return callVia<s32>(k3_0070D030, game::exe::fn::other::BSP_UnitGroup_IndexOfMember, self, {a1}); }
inline s32 UnitGroup_MemberAt(Word self, Word a1) { return callVia<s32>(k3_0070D060, game::exe::fn::unitGroup::memberAt, self, {a1}); }
inline Object_21* UnitGroup_MemberRecordAt(Word self, Word a1) { return callVia<Object_21*>(k3_0070D070, game::exe::fn::unitGroup::memberRecordAt, self, {a1}); }
inline Object_26* UnitGroup_FindMemberRecord(Word self, Word a1) { return callVia<Object_26*>(k3_0070D080, game::exe::fn::formation::stationOf, self, {a1}); }
inline s32 SessionMessage_FORMATION_SET_Construct(Word self, Word a1) { return callVia<s32>(k3_0077A080, game::exe::fn::sessionMessage::fORMATIONSETConstruct, self, {a1}); }
inline s32 UnitGroup_BroadcastFormation(Word self, Word a1) { return callVia<s32>(k3_0077C880, game::exe::fn::unitGroup::broadcastFormation, self, {a1}); }
inline s32 Entity_IssueCommand(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077D600, game::exe::fn::unit::orderGiven, self, {a1, a2, a3}); }
}
}
