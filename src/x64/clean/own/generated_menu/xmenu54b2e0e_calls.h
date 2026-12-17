// xmenu54b2e0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu54b2e0e_types.h"

namespace game::xmenu54b2e0e {
constexpr u32 kFunction_RefCountedPointerSlot_Destroy = game::exe::fn::other::BSP_RefCountedPointerSlot_Destroy_00524180;
constexpr u32 kFunction_RefCountedPointerSlot_Destroy_ = game::exe::fn::other::BSP_RefCountedPointerSlot_Destroy_004c3810;
constexpr u32 kTable_HudHintsScreen = game::exe::var::rdata::hudHintsScreenVtable;   // table of functions
constexpr u32 kTable_MainMenuCommandBar = game::exe::var::rdata::rdata_CEDFF4;   // table of functions
constexpr u32 kText_BASICPLANE = game::exe::var::text::BASICPLANE;   // "BASICPLANE"
constexpr u32 kText_BASICPLANE2 = game::exe::var::text::BASICPLANE2;   // "BASICPLANE2"
constexpr u32 kText_BASICPLANE3 = game::exe::var::text::BASICPLANE3;   // "BASICPLANE3"
constexpr u32 kText_BASICSHIP = game::exe::var::text::BASICSHIP;   // "BASICSHIP"
constexpr u32 kText_BASICSHIP2 = game::exe::var::text::BASICSHIP2;   // "BASICSHIP2"
constexpr u32 kText_BASICSUB = game::exe::var::text::BASICSUB;   // "BASICSUB"
constexpr u32 kText_BASICSUB2 = game::exe::var::text::BASICSUB2;   // "BASICSUB2"
constexpr u32 kText_button_FrameBox = game::exe::var::text::button_FrameBox;   // "button_FrameBox"
constexpr u32 kText_globals_change = game::exe::var::text::globals_change;   // "globals.change"
constexpr u32 kText_globals_navigate = game::exe::var::text::globals_navigate;   // "globals.navigate"
constexpr u32 kText_globals_scroll_menu = game::exe::var::text::globals_scroll_menu;   // "globals.scroll_menu"
constexpr u32 kText_hints_1_Icon = game::exe::var::text::hints_1_Icon;   // "hints_1_Icon"
constexpr u32 kText_hints_2_Icon = game::exe::var::text::hints_2_Icon;   // "hints_2_Icon"
constexpr u32 kText_hints_FrameBox = game::exe::var::text::hints_FrameBox;   // "hints_FrameBox"
constexpr u32 kText_hints_button_Text = game::exe::var::text::hints_button_Text;   // "hints_button_Text"
constexpr u32 kText_hints_description_Text = game::exe::var::text::hints_description_Text;   // "hints_description_Text"
constexpr u32 kText_hints_normal_Group = game::exe::var::text::hints_normal_Group;   // "hints_normal_Group"
constexpr u32 kText_hints_pause_Group = game::exe::var::text::hints_pause_Group;   // "hints_pause_Group"
constexpr u32 kText_hints_title_Text = game::exe::var::text::hints_title_Text;   // "hints_title_Text"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline Ref<Object_43>& g_E198C4 = global<Ref<Object_43>>(game::exe::var::view);
inline u8& g_F88A30 = global<u8>(game::exe::var::data::gamepadPresent);
namespace exe {
inline s32 InputAction_Reset(Word self) { return callVia<s32>(k3_00A91E20, game::exe::fn::camera::BSP_InputAction_Reset, self); }
inline s32 InputManager_SetContextLevel(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A933F0, game::exe::fn::input::setContext, self, {a1, a2}); }
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return callVia<s32>(k3_00AA31F0, game::exe::fn::gui::removePage, self, {a1}); }
inline Object_12* GuiWidget_GetSize(Word self) { return callVia<Object_12*>(k3_00AA6740, game::exe::fn::hud::BSP_GuiWidget_GetSize, self); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<GuiWidget*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline s32 GuiText_ConfigureShadow(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00AB6C30, game::exe::fn::menu::setShadow, self, {a1, a2, a3, a4}); }
inline s32 TextContext_ClearGlyphChildren(Word self) { return callVia<s32>(k3_00AB80C0, game::exe::fn::menu::removeButtons, self); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setTextSource, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 GuiText_SetEllipsizedSource(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::hud::BSP_GuiText_SetEllipsizedSource, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setText, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 Matrix_InvertOrthogonalScaledAffine(Word self, Word edx_) { return callRegistersVia<s32>(k3_00B63B30, game::exe::fn::cameraInput::inverseOfPose, self, edx_); }
inline s32 Matrix_BuildLookAt(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00B63F10, game::exe::fn::cameraInput::lookAt, self, edx_, {a1, a2, a3, a4}); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return callVia<s32>(k3_00B6DB70, game::exe::fn::node::refreshWorld, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline CameraMover* operator_new(Word a1) { return call<CameraMover*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::other::fn_BF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return callVia<s32>(k3_004134F0, game::exe::fn::other::BSP_Matrix_Copy4x4X87, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_AssignCString(Word self, Word a1) { return callVia<s32>(k3_0041E350, game::exe::fn::other::BSP_NativeString_AssignCString, self, {a1}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, game::exe::fn::nativeString::equalsCStringInsensitive, self, {a1}); }
inline s32 SceneNode_InvalidateSubtreePose(Word self) { return callVia<s32>(k3_0042ED50, game::exe::fn::entity::forgetWorld, self); }
inline s32 STL_NativeStringRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00432050, game::exe::fn::other::STL_NativeStringRange_Destroy_00432050, self, edx_, {a1, a2}); }
inline BSP* CameraMover_ConstructBase(Word self) { return callVia<BSP*>(k3_00432750, game::exe::fn::camera::BSP_CameraMover_ConstructBase, self); }
inline s32 STL_CheckedNativeStringVector_Append(Word self, Word a1) { return callVia<s32>(k3_00450540, game::exe::fn::other::STL_CheckedNativeStringVector_Append_00450540, self, {a1}); }
inline s32 Game_SetCameraMover(Word self, Word a1) { return callVia<s32>(k3_004BC410, game::exe::fn::camera::BSP_Game_SetCameraMover, self, {a1}); }
inline Object_26* Game_GetEffectiveGameMode(Word self) { return callVia<Object_26*>(k3_004BCA50, game::exe::fn::session::gameMode, self); }
inline InputManager* InputManager_GetSingleton(Word self) { return callVia<InputManager*>(k3_004BEC00, game::exe::fn::input::get, self); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline bool InputAction_WasPressedThisFrame(Word a1) { return callVia<bool>(k3_004C43C0, game::exe::fn::input::actionPressed, 0, {a1}); }
inline s32 Game_SetCinematicMode(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_004CD0F0, game::exe::fn::session::setCinematic, self, {a1, a2, a3}); }
inline s32 PooledStringList_ClearStorage(Word self) { return callVia<s32>(k3_004D05E0, game::exe::fn::other::BSP_PooledStringList_ClearStorage, self); }
inline s32 Game_SetHintPause(Word self, Word a1) { return callVia<s32>(k3_004D94F0, game::exe::fn::game::setHintPause, self, {a1}); }
inline s32 Game_SetGuiLayersVisible(Word self, Word a1) { return callVia<s32>(k3_004D9830, game::exe::fn::hud::BSP_Game_SetGuiLayersVisible, self, {a1}); }
inline AwardTracker* AwardTracker_GetSingleton(Word self) { return callVia<AwardTracker*>(k3_004E1CA0, game::exe::fn::hud::awards, self); }
inline s32 FrontEndScreen_Destruct(Word self) { return callVia<s32>(k3_004F71A0, game::exe::fn::weaponGroups::endScreen, self); }
inline s32 FrontEndScreen_CommitVisibility(Word self) { return callVia<s32>(k3_004F83B0, game::exe::fn::screen::commitVisibility, self); }
inline String* NativeString_ConstructByte(Word self, Word a1) { return callVia<String*>(k3_00531030, game::exe::fn::other::BSP_NativeString_ConstructByte, self, {a1}); }
inline s32 MainMenuCommandBar_HideGlyphWidgets(Word self) { return callVia<s32>(k3_005495A0, game::exe::fn::hud::BSP_MainMenuCommandBar_HideGlyphWidgets, self); }
inline s32 MainMenuCommandBar_HideAlternateWidgets(Word self) { return callVia<s32>(k3_005495E0, game::exe::fn::hud::BSP_MainMenuCommandBar_HideAlternateWidgets, self); }
inline String* NativeString_ConcatChar(Word self, Word a1, Word a2) { return callVia<String*>(k3_0054AC10, game::exe::fn::other::BSP_NativeString_ConcatChar_0054ac10, self, {a1, a2}); }
inline s32 TMPL_ByteVector_InsertN(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_0054AED0, game::exe::fn::other::TMPL_ByteVector_InsertN_0054aed0, self, {a1, a2, a3, a4}); }
inline Object_1* TMPL_ByteVector_Insert(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_1*>(k3_0054B2E0, game::exe::fn::other::TMPL_ByteVector_Insert_0054b2e0, self, {a1, a2, a3, a4}); }
inline s32 function_54B470(Word self, Word a1) { return callVia<s32>(k3_0054B470, game::exe::fn::other::fn_54B470, self, {a1}); }
inline Object_24* function_54ED40(Word self, Word a1) { return callVia<Object_24*>(k3_0054ED40, game::exe::fn::menu::fn_54ED40, self, {a1}); }
inline bool function_6529E0(Word self) { return callVia<bool>(k3_006529E0, game::exe::fn::shared::fn_6529E0, self); }
inline s32 AwardTracker_FinishActiveHint(Word self) { return callVia<s32>(k3_0068E420, game::exe::fn::other::BSP_AwardTracker_FinishActiveHint, self); }
inline s32 AwardTracker_CopyActiveHintName(Word self, Word a1) { return callVia<s32>(k3_0068E5B0, game::exe::fn::awardTracker::copyActiveHintName, self, {a1}); }
inline s32 AwardTracker_TriggerHint(Word self, Word a1, Word a2) { return callVia<s32>(k3_00690FD0, game::exe::fn::awardTracker::triggerHint, self, {a1, a2}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline bool Observer_IsPairRegistered(Word self, Word edx_) { return callRegistersVia<bool>(k3_00694AF0, game::exe::fn::entity::isWatching, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 EntityPlaceAndCommit(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00923870, game::exe::fn::entity::enterScene, self, {a1, a2, a3}); }
inline s32 EntityRegistry_FindEntityByName(Word self, Word a1) { return callVia<s32>(k3_00925A90, game::exe::fn::other::BSP_EntityRegistry_FindEntityByName, self, {a1}); }
}
}
