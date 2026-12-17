// xai536800e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai536800e_types.h"

namespace game::xai536800e {
constexpr u32 kTable_BriefingScreen = game::exe::vtable::ListListener;   // table of functions
constexpr u32 kTable_HudFormationScreen = game::exe::var::rdata::rdata_CED6FC;   // table of functions
constexpr u32 kTable_HudFormationScreen_ = game::exe::var::rdata::rdata_CED6F8;   // table of functions
constexpr u32 kTable_HudFormationScreen__ = game::exe::var::rdata::rdata_CED6E0;   // table of functions
constexpr u32 kTable_HudFormationScreen___ = game::exe::var::rdata::rdata_CED6CC;   // table of functions
constexpr u32 kTable_ObservedOwnerBase = game::exe::var::rdata::rdata_CF5C20;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_FORMATIONPERMANENT = game::exe::var::text::FORMATIONPERMANENT;   // "FORMATIONPERMANENT"
constexpr u32 kText_icon_Icon = game::exe::var::text::icon_Icon;   // "icon_Icon"
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline s32& g_E08694 = global<s32>(game::exe::var::data::data_E08694);
inline s32* const table_E08884 = &global<s32>(game::exe::var::data::sessionPictures);
inline float& g_E08890 = global<float>(game::exe::var::data::mapOriginX);
inline float& g_E08894 = global<float>(game::exe::var::data::mapOriginY);
inline Ref<Object_43>& g_E188A8 = global<Ref<Object_43>>(game::exe::var::theGame);
inline Ref<Object_26>& g_E188D8 = global<Ref<Object_26>>(game::exe::var::playerObject);
inline Ref<InGameInterface>& g_E198C4 = global<Ref<InGameInterface>>(game::exe::var::view);
namespace exe {
inline Object_10* GuiListbox_ClearRows(Word self) { return callVia<Object_10*>(k3_00A9BEC0, game::exe::fn::hud::BSP_GuiListbox_ClearRows, self); }
inline s32 GuiListbox_SelectRow(Word self, Word a1) { return callVia<s32>(k3_00A9C740, game::exe::fn::hud::BSP_GuiListbox_SelectRow, self, {a1}); }
inline s32 GuiListbox_InsertRow(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A9D750, game::exe::fn::guiListbox::insertRow, self, {a1, a2, a3}); }
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return callVia<s32>(k3_00AA31F0, game::exe::fn::gui::removePage, self, {a1}); }
inline GuiWidget* GuiWidget_CreateWithSceneNode(Word self, Word edx_, Word a1) { return callRegistersVia<GuiWidget*>(k3_00AA6640, game::exe::fn::guiWidget::createWithSceneNode, self, edx_, {a1}); }
inline s32 GuiWidget_SetLocalZAndBounds(Word self, Word a1) { return callVia<s32>(k3_00AA7D40, game::exe::fn::hud::BSP_GuiWidget_SetLocalZAndBounds, self, {a1}); }
inline Object_34* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<Object_34*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline s32 GuiWidget_AttachChild(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AAA5A0, game::exe::fn::menu::attach, self, {a1, a2}); }
inline GuiWidget* GuiWidget_CloneSubtree(Word self, Word a1) { return callVia<GuiWidget*>(k3_00AAB4C0, game::exe::fn::widget::clone, self, {a1}); }
inline s32 GuiCurve_ClearPoints(Word self) { return callVia<s32>(k3_00ABC920, game::exe::fn::hud::BSP_GuiCurve_ClearPoints, self); }
inline s32 GuiCurve_AddPoint(Word self, Word a1, Word a2) { return callVia<s32>(k3_00ABC970, game::exe::fn::hud::BSP_GuiCurve_AddPoint, self, {a1, a2}); }
inline s32 GuiCurve_RebuildControlPoints(Word self) { return callVia<s32>(k3_00ABCA10, game::exe::fn::hud::BSP_GuiCurve_RebuildControlPoints, self); }
inline s32 GuiCurve_SetTexture(Word self, Word a1) { return callVia<s32>(k3_00ABDD80, game::exe::fn::render::BSP_GuiCurve_SetTexture, self, {a1}); }
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B6DA70, game::exe::fn::node::setVisibility, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline Object_10* memmove_s(Word a1, Word a2, Word a3, Word a4) { return callVia<Object_10*>(k3_00BF67A7, game::exe::fn::other::memmove_s, 0, {a1, a2, a3, a4}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline UnitGroup* AvoidZoneManager_GroupForLayerOrBelow(Word self, Word a1) { return callVia<UnitGroup*>(k3_004120D0, game::exe::fn::zones::ofKind, self, {a1}); }
inline float Vector2f_LengthWithCutoff(Word self) { return callFloatVia(k3_00414C60, game::exe::fn::other::BSP_Vector2f_LengthWithCutoff, self); }
inline UnitGroup* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<UnitGroup*>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline u8 AvoidZone_SegmentHit(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<u8>(k3_00416DD0, game::exe::fn::ai::BSP_AvoidZone_SegmentHit, self, {a1, a2, a3, a4}); }
inline AvoidZone* AvoidZoneGroup_ZoneContainingPoint(Word self, Word a1) { return callVia<AvoidZone*>(k3_004178F0, game::exe::fn::avoidZoneGroup::zoneContainingPoint, self, {a1}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloatVia(k3_00419010, game::exe::fn::math::rampThroughTwo, 0, {a1, a2, a3, a4, a5}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline u8 AvoidZoneGroup_SegmentHitThunk(Word self, Word a1, Word a2, Word a3) { return callVia<u8>(k3_0041B4E0, game::exe::fn::avoidZoneGroup::segmentHitThunk, self, {a1, a2, a3}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline AvoidZoneManager* AvoidZoneManager_GetSingleton(Word self) { return callVia<AvoidZoneManager*>(k3_004218E0, game::exe::fn::zones::all, self); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline AwardTracker* AwardTracker_GetSingleton(Word self) { return callVia<AwardTracker*>(k3_004E1CA0, game::exe::fn::hud::awards, self); }
inline s32 FrontEndScreen_Destruct(Word self) { return callVia<s32>(k3_004F71A0, game::exe::fn::weaponGroups::endScreen, self); }
template <class... A> s32 HudFormationScreen_HideAllWidgets(Word self, A... a) { return callVia<s32>(k3_00533A30, game::exe::fn::ai::BSP_HudFormationScreen_HideAllWidgets, self, {Word(a)...}); }
inline s32 function_535110(Word self) { return callVia<s32>(k3_00535110, game::exe::fn::other::fn_535110, self); }
inline s32 function_5356E0(Word self, Word a1) { return callVia<s32>(k3_005356E0, game::exe::fn::other::fn_5356E0, self, {a1}); }
inline s32 function_538360(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00538360, game::exe::fn::other::fn_538360, self, {a1, a2, a3, a4, a5}); }
inline Object_17* function_538680(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_17*>(k3_00538680, game::exe::fn::other::fn_538680, self, {a1, a2, a3, a4}); }
inline Ref<Object_9>* function_538910(Word self, Word a1) { return callVia<Ref<Object_9>*>(k3_00538910, game::exe::fn::AI::fn_538910, self, {a1}); }
inline s32 function_5389D0(Word self, Word a1) { return callVia<s32>(k3_005389D0, game::exe::fn::other::fn_5389D0, self, {a1}); }
inline s32 HudFormationScreen_AddMemberMarker(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00538D60, game::exe::fn::ai::BSP_HudFormationScreen_AddMemberMarker, self, {a1, a2, a3}); }
inline s32 HudHintsScreen_Dismiss(Word self) { return callVia<s32>(k3_0054E610, game::exe::fn::hudHintsScreen::dismiss, self); }
inline s32 function_5A0B80(Word self) { return callVia<s32>(k3_005A0B80, game::exe::fn::other::fn_5A0B80, self); }
inline Object_9* HudMap_CreateUnitMarkerModel(Word self, Word a1, Word a2, Word a3) { return callVia<Object_9*>(k3_005A6AD0, game::exe::fn::models::BSP_HudMap_CreateUnitMarkerModel, self, {a1, a2, a3}); }
inline s32 Hud_PayloadIconFrame(Word a1) { return callVia<s32>(k3_00653200, game::exe::fn::weapons::BSP_Hud_PayloadIconFrame, 0, {a1}); }
inline s32 SupportSites_Collect(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_0066E510, game::exe::fn::other::BSP_SupportSites_Collect, self, edx_, {a1}); }
inline s32 InGameInterface_CollapseOverlays(Word self, Word a1, Word a2) { return callVia<s32>(k3_0068AB80, game::exe::fn::hud::collapseOverlays, self, {a1, a2}); }
inline s32 AwardTracker_FinishActiveHint(Word self) { return callVia<s32>(k3_0068E420, game::exe::fn::other::BSP_AwardTracker_FinishActiveHint, self); }
inline s32 AwardTracker_TriggerHint(Word self, Word a1, Word a2) { return callVia<s32>(k3_00690FD0, game::exe::fn::awardTracker::triggerHint, self, {a1, a2}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 CallbackOwner_Destroy(Word self) { return callVia<s32>(k3_00695870, game::exe::fn::observer::end, self); }
inline UnitGroup* Entity_ForwardXZNormalized(Word self, Word a1) { return callVia<UnitGroup*>(k3_006AC260, game::exe::fn::other::BSP_Entity_ForwardXZNormalized, self, {a1}); }
inline Observer* UnitGroup_MemberAt(Word self, Word a1) { return callVia<Observer*>(k3_0070D060, game::exe::fn::unitGroup::memberAt, self, {a1}); }
inline s32 UnitInstance_SendRoleTransfer(Word self, Word a1, Word a2) { return callVia<s32>(k3_0077C470, game::exe::fn::message::sendRole, self, {a1, a2}); }
inline s32 Simple3dScene_Destruct(Word self) { return callVia<s32>(k3_0093CC80, game::exe::fn::other::BSP_Simple3dScene_Destruct, self); }
inline bool Unit_HasWeaponGroup(Word self, Word a1) { return callVia<bool>(k3_009542B0, game::exe::fn::unit::hasWeaponGroup, self, {a1}); }
}
}
