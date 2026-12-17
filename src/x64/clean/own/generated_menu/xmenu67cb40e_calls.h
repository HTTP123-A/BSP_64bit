// xmenu67cb40e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu67cb40e_types.h"

namespace game::xmenu67cb40e {
constexpr u32 kText_DeviceClass = game::exe::var::text::DeviceClass;   // "DeviceClass"
constexpr u32 kText_FE_unitlib_toggledesc = game::exe::var::text::FE_unitlib_toggledesc;   // "FE.unitlib_toggledesc"
constexpr u32 kText_FE_xbox_xsm_profilechanged = game::exe::var::text::FE_xbox_xsm_profilechanged;   // "FE_xbox.xsm_profilechanged"
constexpr u32 kText_GIUnitLib_ShowSelectedVehicle = game::exe::var::text::GIUnitLib_ShowSelectedVehicle;   // "GIUnitLib::ShowSelectedVehicle_"
constexpr u32 kText_Gun = game::exe::var::text::Gun;   // "Gun"
constexpr u32 kText_MaxHorzAngle = game::exe::var::text::MaxHorzAngle;   // "MaxHorzAngle"
constexpr u32 kText_MaxVertAngle = game::exe::var::text::MaxVertAngle;   // "MaxVertAngle"
constexpr u32 kText_Mesh = game::exe::var::scene::textMesh;   // "Mesh"
constexpr u32 kText_MinHorzAngle = game::exe::var::text::MinHorzAngle;   // "MinHorzAngle"
constexpr u32 kText_MinVertAngle = game::exe::var::text::MinVertAngle;   // "MinVertAngle"
constexpr u32 kText_Platforms = game::exe::var::text::Platforms;   // "Platforms"
constexpr u32 kText_RestAngles = game::exe::var::text::RestAngles;   // "RestAngles"
constexpr u32 kText_SCRIPTS_datatables_autoload_DeviceClasse = game::exe::var::text::SCRIPTS_datatables_autoload_DeviceClasse;   // "SCRIPTS/datatables/autoload/DeviceClasses.lua"
constexpr u32 kText_SCRIPTS_datatables_autoload_VehicleClass = game::exe::var::text::SCRIPTS_datatables_autoload_VehicleClass;   // "SCRIPTS/datatables/autoload/VehicleClasses.lua"
constexpr u32 kText_UnitLibGui = game::exe::var::text::UnitLibGui;   // "UnitLibGui"
constexpr u32 kText_VehicleClass = game::exe::var::text::VehicleClass;   // "VehicleClass"
constexpr u32 kText_Windows = game::exe::var::text::Windows;   // "Windows"
constexpr u32 kText_barrel = game::exe::var::text::barrel;   // "barrel"
constexpr u32 kText_globals_back = game::exe::var::text::globals_back;   // "globals.back"
constexpr u32 kText_press_start_Text = game::exe::var::text::press_start_Text;   // "press_start_Text"
constexpr u32 kText_slot = game::exe::var::text::slot;   // "slot"
inline u8& g_E08CC0 = global<u8>(game::exe::var::data::data_E08CC0);
inline Ref<FrontEnd>& g_E188A8 = global<Ref<FrontEnd>>(game::exe::var::theGame);
inline Ref<MoviePlayer>& g_E18D48 = global<Ref<MoviePlayer>>(game::exe::var::moviePlayer);
inline Ref<MainMenuCommandBar>& g_E1930C = global<Ref<MainMenuCommandBar>>(game::exe::var::helpBar);
inline u8& g_E1987C = global<u8>(game::exe::var::data::data_E1987C);
inline s32& g_E19880 = global<s32>(game::exe::var::data::acceptedInvite);
inline u8& g_E19884 = global<u8>(game::exe::var::data::data_E19884);
inline u8& g_E19885 = global<u8>(game::exe::var::data::data_E19885);
inline float& g_E19888 = global<float>(game::exe::var::data::data_E19888);
inline Ref<FrontEndManager>& g_E198AC = global<Ref<FrontEndManager>>(game::exe::var::menus::main);
inline Ref<Object_17>& g_E198BC = global<Ref<Object_17>>(game::exe::var::menu::destroyAttractValue);
inline s32& g_F889D8 = global<s32>(game::exe::var::data::antiAliasing);
inline u8& g_F88A04 = global<u8>(game::exe::var::data::waterQuality);
inline u8& g_F88A0C = global<u8>(game::exe::var::data::sceneOption1);
inline u8& g_F88A0D = global<u8>(game::exe::var::data::sceneOption2);
inline Ref<TRIV>& g_F8ABE8 = global<Ref<TRIV>>(game::exe::var::users);
inline Ref<Object_54>& g_F8BBF0 = global<Ref<Object_54>>(game::exe::var::data::waterRenderer);
inline Ref<InputBackend>& g_F8BBF4 = global<Ref<InputBackend>>(game::exe::var::inputDevices);
inline Ref<RenderResources>& g_F8D39C = global<Ref<RenderResources>>(game::exe::var::ship::updateSubmarine);
namespace exe {
inline bool XenonSystemManager_IsProfileChangePending(Word self) { return callVia<bool>(k3_00A3E3B0, game::exe::fn::other::BSP_XenonSystemManager_IsProfileChangePending, self); }
inline s32 XenonSystemManager_FindSlotForInvitee(Word self) { return callVia<s32>(k3_00A3E470, game::exe::fn::other::BSP_XenonSystemManager_FindSlotForInvitee, self); }
inline s32 TRIV_body(Word self) { return callVia<s32>(k3_00A3E500, game::exe::fn::other::TRIV_body_00a3e500, self); }
inline bool XenonSystemManager_HasSelectedUser(Word self) { return callVia<bool>(k3_00A3E510, game::exe::fn::other::BSP_XenonSystemManager_HasSelectedUser, self); }
inline bool function_A3E540(Word self) { return callVia<bool>(k3_00A3E540, game::exe::fn::save::fn_A3E540, self); }
inline s32 OnlineSignin_RequestUser(Word self, Word a1) { return callVia<s32>(k3_00A3F3D0, game::exe::fn::other::BSP_OnlineSignin_RequestUser, self, {a1}); }
inline s32 XenonSystemManager_ResetSignInState(Word self) { return callVia<s32>(k3_00A40020, game::exe::fn::other::BSP_XenonSystemManager_ResetSignInState, self); }
inline Object_29* DirectionalLight_CreateShadowOwner(Word self) { return callVia<Object_29*>(k3_00A8FD30, game::exe::fn::render::BSP_DirectionalLight_CreateShadowOwner, self); }
inline s32 GuiListbox_SetListener(Word self, Word a1) { return callVia<s32>(k3_00A9AC40, game::exe::fn::hud::BSP_GuiListbox_SetListener, self, {a1}); }
inline s32 GuiListbox_SelectIndex(Word self, Word a1) { return callVia<s32>(k3_00A9C7C0, game::exe::fn::listbox::selectRow, self, {a1}); }
inline s32 GuiListbox_GetSelectedIndex(Word self) { return callVia<s32>(k3_00A9C920, game::exe::fn::listbox::selectedRow, self); }
inline Object_15* GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<Object_15*>(game::exe::fn::weaponGroups::loadPage, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline Object_3* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<Object_3*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline s32 GuiMovie_Stop(Word self, Word eax_) { return callWith<s32>(game::exe::fn::menu::stopMovie, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 GuiText_PositionCursor(Word self, Word a1) { return callVia<s32>(k3_00AB9240, game::exe::fn::guiText::positionCursor, self, {a1}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setTextSource, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SceneRenderer_SetHdrParams(Word self, Word a1) { return callVia<s32>(k3_00B0E9B0, game::exe::fn::render::BSP_SceneRenderer_SetHdrParams, self, {a1}); }
inline s32 SceneRenderer_SetMotionBlurParams(Word self, Word a1) { return callVia<s32>(k3_00B0EA20, game::exe::fn::sceneRenderer::setMotionBlurParams, self, {a1}); }
inline s32 RenderResources_InitializeMembers_PartialEntry(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00B107F0, game::exe::fn::render::BSP_RenderResources_InitializeMembers_PartialEnt, self, {a1, a2, a3}); }
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, game::exe::fn::luaObject::construct, self); }
inline bool LuaObject_IsString(Word self) { return callVia<bool>(k3_00B660A0, game::exe::fn::script::BSP_LuaObject_IsString, self); }
inline u8 LuaObject_IsTable(Word self) { return callVia<u8>(k3_00B661B0, game::exe::fn::luaObject::isTable, self); }
inline float LuaObject_GetNumber(Word self) { return callFloatVia(k3_00B66270, game::exe::fn::scriptArgs::toNumber, self); }
inline LuaObject* LuaObject_GetInteger(Word self) { return callVia<LuaObject*>(k3_00B66290, game::exe::fn::scriptArgs::toInteger, self); }
inline s32 LuaObject_GetString(Word self) { return callVia<s32>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline u8 LuaObject_IsUnbound(Word a1) { return callVia<u8>(k3_00B66420, game::exe::fn::mission::pairsOver, 0, {a1}); }
inline bool LuaObject_IsInteger(Word self) { return callVia<bool>(k3_00B66A60, game::exe::fn::mission::isWhole, self); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, game::exe::fn::mission::firstPair, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67190, game::exe::fn::mission::nextPair, self, {a1, a2}); }
inline LuaObject* LuaObject_Assign(Word self, Word a1) { return callVia<LuaObject*>(k3_00B67690, game::exe::fn::mission::valueAssign, self, {a1}); }
inline LuaObject* LuaObject_Destruct(Word self, Word eax_) { return callWith<LuaObject*>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67720, game::exe::fn::lua::byIndex, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<LuaObject*>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline LuaObject* LuaObject_GetVector2(Word self, Word a1) { return callVia<LuaObject*>(k3_00B679F0, game::exe::fn::script::BSP_LuaObject_GetVector2, self, {a1}); }
inline s32 LuaStateOwner_RunScriptWithOverrides(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B69D40, game::exe::fn::mission::runFile, self, {a1, a2}); }
inline s32 Node_PropagateRootRegistration(Word self, Word eax_, Word a1) { return callWith<s32>(game::exe::fn::ship::initModel, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline s32 Node_SetParent(Word self, Word a1) { return callVia<s32>(k3_00B6E680, game::exe::fn::node::putBelow, self, {a1}); }
inline s32 Camera_SetRenderModeAndMask(Word self, Word a1) { return callVia<s32>(k3_00B6FDF0, game::exe::fn::render::BSP_Camera_SetRenderModeAndMask, self, {a1}); }
inline s32 Camera_SetClearFlags(Word self, Word a1) { return callVia<s32>(k3_00B6FE10, game::exe::fn::render::clearFlags, self, {a1}); }
inline Object_25* Scene_GetLightingOwner(Word self) { return callVia<Object_25*>(k3_00B72110, game::exe::fn::render::BSP_Scene_GetLightingOwner, self); }
inline s32 AmbientLight_SetAmbient(Word self, Word a1) { return callVia<s32>(k3_00B7AF20, game::exe::fn::render::BSP_AmbientLight_SetAmbient, self, {a1}); }
inline s32 DirectionalLight_SetShadowOwner(Word self, Word a1) { return callVia<s32>(k3_00B7BDF0, game::exe::fn::render::BSP_DirectionalLight_SetShadowOwner, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 FileBlock_Destroy(Word self) { return callVia<s32>(k3_00BDCB30, game::exe::fn::other::BSP_FileBlock_Destroy, self); }
inline s32 FileBlock_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BE0A30, game::exe::fn::other::BSP_FileBlock_Construct, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF67A7, game::exe::fn::other::memmove_s, 0, {a1, a2, a3, a4}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 Matrix_Multiply4x4(Word self, Word a1, Word a2) { return callVia<s32>(k3_00413920, game::exe::fn::ship::multiplied, self, {a1, a2}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline ProfileManager* ProfileManager_GetSingleton(Word self) { return callVia<ProfileManager*>(k3_00425C20, game::exe::fn::mission::checkpoints, self); }
inline MenuPromptScreen* MenuPromptScreen_GetSingleton(Word self) { return callVia<MenuPromptScreen*>(k3_00425D10, game::exe::fn::mission::promptScreen, self); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return callVia<s32>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline s32 NativeString_ConcatInt(Word self, Word a1, Word a2) { return callVia<s32>(k3_004263B0, game::exe::fn::other::BSP_NativeString_ConcatInt, self, {a1, a2}); }
inline bool AutoTest_Step(Word self, Word a1) { return callVia<bool>(k3_00427190, game::exe::fn::autoTest::step, self, {a1}); }
inline s32 Matrix_SetRotationXNegated(Word self, Word a1) { return callVia<s32>(k3_0042B450, game::exe::fn::other::BSP_Matrix_SetRotationXNegated, self, {a1}); }
inline Matrix* Matrix_SetRotationYNegated(Word self, Word a1) { return callVia<Matrix*>(k3_0042B490, game::exe::fn::other::BSP_Matrix_SetRotationYNegated, self, {a1}); }
inline s32 ProfileManager_RefreshCheckpointState(Word self) { return callVia<s32>(k3_004374F0, game::exe::fn::mission::refreshCheckpoint, self); }
inline s32 NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00469840, game::exe::fn::other::BSP_NativeString_Substring, self, {a1, a2, a3}); }
inline Vec3* function_4803A0(Word self, Word a1) { return callVia<Vec3*>(k3_004803A0, game::exe::fn::menu::fn_4803A0, self, {a1}); }
inline bool PressStartScreen_PollButtonEdge(Word self) { return callVia<bool>(k3_004B43B0, game::exe::fn::other::BSP_PressStartScreen_PollButtonEdge, self); }
inline s32 Light_SetBaseDiffuse(Word self, Word a1) { return callVia<s32>(k3_004B62E0, game::exe::fn::effects::lightColour, self, {a1}); }
inline s32 FrontEndScreen_Close(Word self) { return callVia<s32>(k3_004B6E50, game::exe::fn::other::BSP_FrontEndScreen_Close, self); }
inline PressStartScreen* InputBackend_GetDeviceByClassAndIndex_Provisional(Word self, Word a1, Word a2) { return callVia<PressStartScreen*>(k3_004BA6D0, game::exe::fn::menu::device, self, {a1, a2}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return callVia<GuiManager*>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline AutoTest* ProfileHintsOwner_GetSingleton(Word self) { return callVia<AutoTest*>(k3_004C1E90, game::exe::fn::mission::hintsOwner, self); }
inline bool InputAction_WasPressedThisFrame(Word a1) { return callVia<bool>(k3_004C43C0, game::exe::fn::input::actionPressed, 0, {a1}); }
inline bool InputManager_IsActionHeld(Word a1) { return callVia<bool>(k3_004C5090, game::exe::fn::camera::BSP_InputManager_IsActionHeld, 0, {a1}); }
inline s32 FrontEndManager_PushInterfaceRequest(Word self, Word a1, Word a2) { return callVia<s32>(k3_004CC460, game::exe::fn::screen::open, self, {a1, a2}); }
inline u8 FrontEnd_ActionEdgeOrRepeat(Word self, Word a1) { return callVia<u8>(k3_004D92B0, game::exe::fn::input::actionRepeats, self, {a1}); }
inline s32 FrontEndScreen_Register(Word self) { return callVia<s32>(k3_004F71D0, game::exe::fn::weaponGroups::beginScreen, self); }
inline s32 MoviePlayer_Stop(Word self) { return callVia<s32>(k3_004F8AC0, game::exe::fn::other::BSP_MoviePlayer_Stop, self); }
inline Vec3* Vector3f_AssignCross(Word self, Word edx_, Word a1) { return callRegistersVia<Vec3*>(k3_004FA230, game::exe::fn::other::BSP_Vector3f_AssignCross, self, edx_, {a1}); }
inline s32 FrontEndFrame_Select(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00518D60, game::exe::fn::app::BSP_FrontEndFrame_Select, self, edx_, {a1, a2}); }
inline s32 MenuPromptScreen_DismissAll(Word self) { return callVia<s32>(k3_00530650, game::exe::fn::hud::BSP_MenuPromptScreen_DismissAll, self); }
inline s32 MenuPromptScreen_Raise(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11) { return callVia<s32>(k3_00531B00, game::exe::fn::menuPromptScreen::raise, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11}); }
inline s32 MenuPromptScreen_DismissSlot(Word self, Word a1) { return callVia<s32>(k3_00532A20, game::exe::fn::menu::dismissPrompt, self, {a1}); }
inline s32 MainMenuCommandBar_SetHelpLine(Word self, Word a1) { return callVia<s32>(k3_0054A0C0, game::exe::fn::hud::BSP_MainMenuCommandBar_SetHelpLine, self, {a1}); }
inline s32 MainMenuCommandBar_Rebuild(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15) { return callVia<s32>(k3_0054B530, game::exe::fn::hud::BSP_MainMenuCommandBar_Rebuild, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15}); }
inline InputSettings* InputSettings_GetSingleton(Word self) { return callVia<InputSettings*>(k3_005547D0, game::exe::fn::mission::inputSettings, self); }
inline s32 MainMenu_StartTitleMusic(Word ebx_) { return callWith<s32>(game::exe::fn::mainMenu::startTitleMusic, {{&Cpu::ebx, ebx_}}, {}); }
inline bool PressStartScreen_DeviceButtonHeld(Word self) { return callVia<bool>(k3_0067C880, game::exe::fn::other::BSP_PressStartScreen_DeviceButtonHeld, self); }
inline s32 Game_RebindPrimaryInput() { return callVia<s32>(k3_0067C970, game::exe::fn::camera::BSP_Game_RebindPrimaryInput, 0); }
inline s32 PressStartScreen_ApplySignIn(Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_PressStartScreen_ApplySignIn, {{&Cpu::ebx, ebx_}}, {}); }
inline bool PressStartScreen_RunInviteFastPath(Word self) { return callVia<bool>(k3_0067CF50, game::exe::fn::other::BSP_PressStartScreen_RunInviteFastPath, self); }
inline s32 GuiText_SetSourceRange(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_0067D870, game::exe::fn::hud::BSP_GuiText_SetSourceRange, self, edx_, {a1, a2, a3, a4}); }
inline s32 DigitSpinner_StepDigit(Word self, Word a1) { return callVia<s32>(k3_0067DF40, game::exe::fn::other::BSP_DigitSpinner_StepDigit, self, {a1}); }
inline s32 UnitLibraryScreen_ResetSelection(Word self) { return callVia<s32>(k3_0067E580, game::exe::fn::other::BSP_UnitLibraryScreen_ResetSelection, self); }
inline s32 UnitLibraryScreen_ReleaseModelParts(Word self) { return callVia<s32>(k3_0067ED30, game::exe::fn::models::BSP_UnitLibraryScreen_ReleaseModelParts, self); }
inline s32 function_680CC0(Word self, Word a1) { return callVia<s32>(k3_00680CC0, game::exe::fn::other::fn_680CC0, self, {a1}); }
inline s32 function_680D30(Word self, Word a1) { return callVia<s32>(k3_00680D30, game::exe::fn::other::fn_680D30, self, {a1}); }
inline LuaObject* UnitLibraryScreen_LoadUnitModel(Word self) { return callVia<LuaObject*>(k3_00680DB0, game::exe::fn::models::BSP_UnitLibraryScreen_LoadUnitModel, self); }
inline s32 TitleScreen_Skip() { return callVia<s32>(k3_0068D8A0, game::exe::fn::other::BSP_TitleScreen_Skip, 0); }
inline s32 InputConfiguration_Load(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::inputConfiguration::load, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 InputSettings_LoadForCurrentProfile(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::camera::BSP_InputSettings_LoadForCurrentProfile, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 ModelGroups_SelectVisibleGroup(Word self, Word a1) { return callVia<s32>(k3_00710BB0, game::exe::fn::models::BSP_ModelGroups_SelectVisibleGroup, self, {a1}); }
inline ModelGroups* UnitPartInstance_Construct(Word self, Word a1, Word a2) { return callVia<ModelGroups*>(k3_007135C0, game::exe::fn::ship::makeModel, self, {a1, a2}); }
inline Object_38* GameResource_FindLastNamedPointGroup(Word self, Word a1, Word a2) { return callVia<Object_38*>(k3_00718000, game::exe::fn::files::BSP_GameResource_FindLastNamedPointGroup, self, {a1, a2}); }
inline GameResource* Resource_LoadWithGameFactory(Word self) { return callVia<GameResource*>(k3_007188A0, game::exe::fn::effect::load, self); }
inline s32* Model_FindNoteNode(Word self, Word a1) { return callVia<s32*>(k3_0071AD50, game::exe::fn::node::find, self, {a1}); }
inline s32 Matrix_OrthonormalizeBasisRows(Word self) { return callVia<s32>(k3_0085DC80, game::exe::fn::math::makeSquare, self); }
inline s32 Settings_ResetGameDefaults(Word self) { return callVia<s32>(k3_008D41C0, game::exe::fn::mission::resetGameSettings, self); }
inline s32 Settings_ResetAudioDefaults(Word self) { return callVia<s32>(k3_008D41F0, game::exe::fn::sound::BSP_Settings_ResetAudioDefaults, self); }
inline s32 Settings_SetXboxCompatibilityMode(Word self, Word a1) { return callVia<s32>(k3_008D44C0, game::exe::fn::mission::setXboxCompatible, self, {a1}); }
inline s32 Settings_ResetVideoDefaults(Word self, Word a1, Word a2) { return callVia<s32>(k3_008D4520, game::exe::fn::other::BSP_Settings_ResetVideoDefaults, self, {a1, a2}); }
inline s32 Settings_ResetControlDefaults(Word self) { return callVia<s32>(k3_008D4820, game::exe::fn::mission::resetControls, self); }
inline s32 Settings_ApplyAll(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::menu::applySettings, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 Simple3dScene_Init(Word self) { return callVia<s32>(k3_0093CCC0, game::exe::fn::app::BSP_Simple3dScene_Init, self); }
}
}
