// xai536800e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xai536800e_types.h"

namespace game::xai536800e {
constexpr u32 kTable_BriefingScreen = 0xCEB0FC;   // table of functions
constexpr u32 kTable_HudFormationScreen = 0xCED6FC;   // table of functions
constexpr u32 kTable_HudFormationScreen_ = 0xCED6F8;   // table of functions
constexpr u32 kTable_HudFormationScreen__ = 0xCED6E0;   // table of functions
constexpr u32 kTable_HudFormationScreen___ = 0xCED6CC;   // table of functions
constexpr u32 kTable_ObservedOwnerBase = 0xCF5C20;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_FORMATIONPERMANENT = 0xCED9CC;   // "FORMATIONPERMANENT"
constexpr u32 kText_icon_Icon = 0xCED9C0;   // "icon_Icon"
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline s32& g_E08694 = global<s32>(0xE08694);
inline s32* const table_E08884 = &global<s32>(0xE08884);
inline float& g_E08890 = global<float>(0xE08890);
inline float& g_E08894 = global<float>(0xE08894);
inline Ref<Object_43>& g_E188A8 = global<Ref<Object_43>>(0xE188A8);
inline Ref<Object_26>& g_E188D8 = global<Ref<Object_26>>(0xE188D8);
inline Ref<InGameInterface>& g_E198C4 = global<Ref<InGameInterface>>(0xE198C4);
namespace exe {
inline Object_10* GuiListbox_ClearRows(Word self) { return call<Object_10*>(0xA9BEC0, self); }
inline s32 GuiListbox_SelectRow(Word self, Word a1) { return call<s32>(0xA9C740, self, {a1}); }
inline s32 GuiListbox_InsertRow(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xA9D750, self, {a1, a2, a3}); }
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return call<s32>(0xAA31F0, self, {a1}); }
inline GuiWidget* GuiWidget_CreateWithSceneNode(Word self, Word edx_, Word a1) { return callRegisters<GuiWidget*>(0xAA6640, self, edx_, {a1}); }
inline s32 GuiWidget_SetLocalZAndBounds(Word self, Word a1) { return call<s32>(0xAA7D40, self, {a1}); }
inline Object_34* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<Object_34*>(0xAA7E00, self, {a1, a2}); }
inline s32 GuiWidget_AttachChild(Word self, Word a1, Word a2) { return call<s32>(0xAAA5A0, self, {a1, a2}); }
inline GuiWidget* GuiWidget_CloneSubtree(Word self, Word a1) { return call<GuiWidget*>(0xAAB4C0, self, {a1}); }
inline s32 GuiCurve_ClearPoints(Word self) { return call<s32>(0xABC920, self); }
inline s32 GuiCurve_AddPoint(Word self, Word a1, Word a2) { return call<s32>(0xABC970, self, {a1, a2}); }
inline s32 GuiCurve_RebuildControlPoints(Word self) { return call<s32>(0xABCA10, self); }
inline s32 GuiCurve_SetTexture(Word self, Word a1) { return call<s32>(0xABDD80, self, {a1}); }
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return call<s32>(0xB6DA70, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline Object_10* memmove_s(Word a1, Word a2, Word a3, Word a4) { return call<Object_10*>(0xBF67A7, 0, {a1, a2, a3, a4}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return call<s32>(0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return call<s32>(0x411700, self, {a1}); }
inline UnitGroup* AvoidZoneManager_GroupForLayerOrBelow(Word self, Word a1) { return call<UnitGroup*>(0x4120D0, self, {a1}); }
inline float Vector2f_LengthWithCutoff(Word self) { return callFloat(0x414C60, self); }
inline UnitGroup* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<UnitGroup*>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline u8 AvoidZone_SegmentHit(Word self, Word a1, Word a2, Word a3, Word a4) { return call<u8>(0x416DD0, self, {a1, a2, a3, a4}); }
inline AvoidZone* AvoidZoneGroup_ZoneContainingPoint(Word self, Word a1) { return call<AvoidZone*>(0x4178F0, self, {a1}); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloat(0x419010, 0, {a1, a2, a3, a4, a5}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline u8 AvoidZoneGroup_SegmentHitThunk(Word self, Word a1, Word a2, Word a3) { return call<u8>(0x41B4E0, self, {a1, a2, a3}); }
inline s32 NativeString_Assign(Word self, Word a1) { return call<s32>(0x41E870, self, {a1}); }
inline AvoidZoneManager* AvoidZoneManager_GetSingleton(Word self) { return call<AvoidZoneManager*>(0x4218E0, self); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline AwardTracker* AwardTracker_GetSingleton(Word self) { return call<AwardTracker*>(0x4E1CA0, self); }
inline s32 FrontEndScreen_Destruct(Word self) { return call<s32>(0x4F71A0, self); }
template <class... A> s32 HudFormationScreen_HideAllWidgets(Word self, A... a) { return call<s32>(0x533A30, self, {Word(a)...}); }
inline s32 function_535110(Word self) { return call<s32>(0x535110, self); }
inline s32 function_5356E0(Word self, Word a1) { return call<s32>(0x5356E0, self, {a1}); }
inline s32 function_538360(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x538360, self, {a1, a2, a3, a4, a5}); }
inline Object_17* function_538680(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_17*>(0x538680, self, {a1, a2, a3, a4}); }
inline Ref<Object_9>* function_538910(Word self, Word a1) { return call<Ref<Object_9>*>(0x538910, self, {a1}); }
inline s32 function_5389D0(Word self, Word a1) { return call<s32>(0x5389D0, self, {a1}); }
inline s32 HudFormationScreen_AddMemberMarker(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x538D60, self, {a1, a2, a3}); }
inline s32 HudHintsScreen_Dismiss(Word self) { return call<s32>(0x54E610, self); }
inline s32 function_5A0B80(Word self) { return call<s32>(0x5A0B80, self); }
inline Object_9* HudMap_CreateUnitMarkerModel(Word self, Word a1, Word a2, Word a3) { return call<Object_9*>(0x5A6AD0, self, {a1, a2, a3}); }
inline s32 Hud_PayloadIconFrame(Word a1) { return call<s32>(0x653200, 0, {a1}); }
inline s32 SupportSites_Collect(Word self, Word edx_, Word a1) { return callRegisters<s32>(0x66E510, self, edx_, {a1}); }
inline s32 InGameInterface_CollapseOverlays(Word self, Word a1, Word a2) { return call<s32>(0x68AB80, self, {a1, a2}); }
inline s32 AwardTracker_FinishActiveHint(Word self) { return call<s32>(0x68E420, self); }
inline s32 AwardTracker_TriggerHint(Word self, Word a1, Word a2) { return call<s32>(0x690FD0, self, {a1, a2}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline s32 CallbackOwner_Destroy(Word self) { return call<s32>(0x695870, self); }
inline UnitGroup* Entity_ForwardXZNormalized(Word self, Word a1) { return call<UnitGroup*>(0x6AC260, self, {a1}); }
inline Observer* UnitGroup_MemberAt(Word self, Word a1) { return call<Observer*>(0x70D060, self, {a1}); }
inline s32 UnitInstance_SendRoleTransfer(Word self, Word a1, Word a2) { return call<s32>(0x77C470, self, {a1, a2}); }
inline s32 Simple3dScene_Destruct(Word self) { return call<s32>(0x93CC80, self); }
inline bool Unit_HasWeaponGroup(Word self, Word a1) { return call<bool>(0x9542B0, self, {a1}); }
}
}
