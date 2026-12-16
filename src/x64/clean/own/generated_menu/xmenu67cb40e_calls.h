// xmenu67cb40e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu67cb40e_types.h"

namespace game::xmenu67cb40e {
constexpr u32 kText_DeviceClass = 0xCE44BC;   // "DeviceClass"
constexpr u32 kText_FE_unitlib_toggledesc = 0xCF6E00;   // "FE.unitlib_toggledesc"
constexpr u32 kText_FE_xbox_xsm_profilechanged = 0xCE7C38;   // "FE_xbox.xsm_profilechanged"
constexpr u32 kText_GIUnitLib_ShowSelectedVehicle = 0xCF70CC;   // "GIUnitLib::ShowSelectedVehicle_"
constexpr u32 kText_Gun = 0xCEB730;   // "Gun"
constexpr u32 kText_MaxHorzAngle = 0xCEB6F4;   // "MaxHorzAngle"
constexpr u32 kText_MaxVertAngle = 0xCEB6D4;   // "MaxVertAngle"
constexpr u32 kText_Mesh = 0xCE5FD0;   // "Mesh"
constexpr u32 kText_MinHorzAngle = 0xCEB704;   // "MinHorzAngle"
constexpr u32 kText_MinVertAngle = 0xCEB6E4;   // "MinVertAngle"
constexpr u32 kText_Platforms = 0xCEB734;   // "Platforms"
constexpr u32 kText_RestAngles = 0xCEB71C;   // "RestAngles"
constexpr u32 kText_SCRIPTS_datatables_autoload_DeviceClasse = 0xCEB5B8;   // "SCRIPTS/datatables/autoload/DeviceClasses.lua"
constexpr u32 kText_SCRIPTS_datatables_autoload_VehicleClass = 0xCEB5E8;   // "SCRIPTS/datatables/autoload/VehicleClasses.lua"
constexpr u32 kText_UnitLibGui = 0xCF6E78;   // "UnitLibGui"
constexpr u32 kText_VehicleClass = 0xCE5880;   // "VehicleClass"
constexpr u32 kText_Windows = 0xCEB714;   // "Windows"
constexpr u32 kText_barrel = 0xCF70C4;   // "barrel"
constexpr u32 kText_globals_back = 0xCEB3A8;   // "globals.back"
constexpr u32 kText_press_start_Text = 0xCF6DC4;   // "press_start_Text"
constexpr u32 kText_slot = 0xCEB728;   // "slot"
inline u8& g_E08CC0 = global<u8>(0xE08CC0);
inline Ref<FrontEnd>& g_E188A8 = global<Ref<FrontEnd>>(0xE188A8);
inline Ref<MoviePlayer>& g_E18D48 = global<Ref<MoviePlayer>>(0xE18D48);
inline Ref<MainMenuCommandBar>& g_E1930C = global<Ref<MainMenuCommandBar>>(0xE1930C);
inline u8& g_E1987C = global<u8>(0xE1987C);
inline s32& g_E19880 = global<s32>(0xE19880);
inline u8& g_E19884 = global<u8>(0xE19884);
inline u8& g_E19885 = global<u8>(0xE19885);
inline float& g_E19888 = global<float>(0xE19888);
inline Ref<FrontEndManager>& g_E198AC = global<Ref<FrontEndManager>>(0xE198AC);
inline Ref<Object_17>& g_E198BC = global<Ref<Object_17>>(0xE198BC);
inline s32& g_F889D8 = global<s32>(0xF889D8);
inline u8& g_F88A04 = global<u8>(0xF88A04);
inline u8& g_F88A0C = global<u8>(0xF88A0C);
inline u8& g_F88A0D = global<u8>(0xF88A0D);
inline Ref<TRIV>& g_F8ABE8 = global<Ref<TRIV>>(0xF8ABE8);
inline Ref<Object_54>& g_F8BBF0 = global<Ref<Object_54>>(0xF8BBF0);
inline Ref<InputBackend>& g_F8BBF4 = global<Ref<InputBackend>>(0xF8BBF4);
inline Ref<RenderResources>& g_F8D39C = global<Ref<RenderResources>>(0xF8D39C);
namespace exe {
inline bool XenonSystemManager_IsProfileChangePending(Word self) { return callVia<bool>(k3_00A3E3B0, 0xA3E3B0, self); }
inline s32 XenonSystemManager_FindSlotForInvitee(Word self) { return callVia<s32>(k3_00A3E470, 0xA3E470, self); }
inline s32 TRIV_body(Word self) { return call<s32>(0xA3E500, self); }
inline bool XenonSystemManager_HasSelectedUser(Word self) { return callVia<bool>(k3_00A3E510, 0xA3E510, self); }
inline bool function_A3E540(Word self) { return callVia<bool>(k3_00A3E540, 0xA3E540, self); }
inline s32 OnlineSignin_RequestUser(Word self, Word a1) { return callVia<s32>(k3_00A3F3D0, 0xA3F3D0, self, {a1}); }
inline s32 XenonSystemManager_ResetSignInState(Word self) { return callVia<s32>(k3_00A40020, 0xA40020, self); }
inline Object_29* DirectionalLight_CreateShadowOwner(Word self) { return callVia<Object_29*>(k3_00A8FD30, 0xA8FD30, self); }
inline s32 GuiListbox_SetListener(Word self, Word a1) { return callVia<s32>(k3_00A9AC40, 0xA9AC40, self, {a1}); }
inline s32 GuiListbox_SelectIndex(Word self, Word a1) { return call<s32>(0xA9C7C0, self, {a1}); }
inline s32 GuiListbox_GetSelectedIndex(Word self) { return call<s32>(0xA9C920, self); }
inline Object_15* GuiManager_LoadPage(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<Object_15*>(0xAA5840, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline Object_3* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<Object_3*>(0xAA7E00, self, {a1, a2}); }
inline s32 GuiMovie_Stop(Word self, Word eax_) { return callWith<s32>(0xAAC870, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 GuiText_PositionCursor(Word self, Word a1) { return callVia<s32>(k3_00AB9240, 0xAB9240, self, {a1}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABAED0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SceneRenderer_SetHdrParams(Word self, Word a1) { return callVia<s32>(k3_00B0E9B0, 0xB0E9B0, self, {a1}); }
inline s32 SceneRenderer_SetMotionBlurParams(Word self, Word a1) { return callVia<s32>(k3_00B0EA20, 0xB0EA20, self, {a1}); }
inline s32 RenderResources_InitializeMembers_PartialEntry(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xB107F0, self, {a1, a2, a3}); }
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, 0xB65F50, self); }
inline bool LuaObject_IsString(Word self) { return call<bool>(0xB660A0, self); }
inline u8 LuaObject_IsTable(Word self) { return call<u8>(0xB661B0, self); }
inline float LuaObject_GetNumber(Word self) { return callFloat(0xB66270, self); }
inline LuaObject* LuaObject_GetInteger(Word self) { return call<LuaObject*>(0xB66290, self); }
inline s32 LuaObject_GetString(Word self) { return call<s32>(0xB662B0, self); }
inline u8 LuaObject_IsUnbound(Word a1) { return callVia<u8>(k3_00B66420, 0xB66420, 0, {a1}); }
inline bool LuaObject_IsInteger(Word self) { return call<bool>(0xB66A60, self); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, 0xB67080, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return call<s32>(0xB67190, self, {a1, a2}); }
inline LuaObject* LuaObject_Assign(Word self, Word a1) { return call<LuaObject*>(0xB67690, self, {a1}); }
inline LuaObject* LuaObject_Destruct(Word self, Word eax_) { return callWith<LuaObject*>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67720, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return call<LuaObject*>(0xB67980, self, {a1}); }
inline LuaObject* LuaObject_GetVector2(Word self, Word a1) { return call<LuaObject*>(0xB679F0, self, {a1}); }
inline s32 LuaStateOwner_RunScriptWithOverrides(Word self, Word a1, Word a2) { return call<s32>(0xB69D40, self, {a1, a2}); }
inline s32 Node_PropagateRootRegistration(Word self, Word eax_, Word a1) { return callWith<s32>(0xB6D890, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline s32 Node_SetParent(Word self, Word a1) { return call<s32>(0xB6E680, self, {a1}); }
inline s32 Camera_SetRenderModeAndMask(Word self, Word a1) { return call<s32>(0xB6FDF0, self, {a1}); }
inline s32 Camera_SetClearFlags(Word self, Word a1) { return callVia<s32>(k3_00B6FE10, 0xB6FE10, self, {a1}); }
inline Object_25* Scene_GetLightingOwner(Word self) { return call<Object_25*>(0xB72110, self); }
inline s32 AmbientLight_SetAmbient(Word self, Word a1) { return callVia<s32>(k3_00B7AF20, 0xB7AF20, self, {a1}); }
inline s32 DirectionalLight_SetShadowOwner(Word self, Word a1) { return call<s32>(0xB7BDF0, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 FileBlock_Destroy(Word self) { return callVia<s32>(k3_00BDCB30, 0xBDCB30, self); }
inline s32 FileBlock_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BE0A30, 0xBE0A30, self, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF67A7, 0, {a1, a2, a3, a4}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 Matrix_Multiply4x4(Word self, Word a1, Word a2) { return call<s32>(0x413920, self, {a1, a2}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline ProfileManager* ProfileManager_GetSingleton(Word self) { return call<ProfileManager*>(0x425C20, self); }
inline MenuPromptScreen* MenuPromptScreen_GetSingleton(Word self) { return call<MenuPromptScreen*>(0x425D10, self); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return call<s32>(0x4261A0, self, {a1, a2}); }
inline s32 NativeString_ConcatInt(Word self, Word a1, Word a2) { return call<s32>(0x4263B0, self, {a1, a2}); }
inline bool AutoTest_Step(Word self, Word a1) { return call<bool>(0x427190, self, {a1}); }
inline s32 Matrix_SetRotationXNegated(Word self, Word a1) { return callVia<s32>(k3_0042B450, 0x42B450, self, {a1}); }
inline Matrix* Matrix_SetRotationYNegated(Word self, Word a1) { return callVia<Matrix*>(k3_0042B490, 0x42B490, self, {a1}); }
inline s32 ProfileManager_RefreshCheckpointState(Word self) { return callVia<s32>(k3_004374F0, 0x4374F0, self); }
inline s32 NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x469840, self, {a1, a2, a3}); }
inline Vec3* function_4803A0(Word self, Word a1) { return call<Vec3*>(0x4803A0, self, {a1}); }
inline bool PressStartScreen_PollButtonEdge(Word self) { return call<bool>(0x4B43B0, self); }
inline s32 Light_SetBaseDiffuse(Word self, Word a1) { return call<s32>(0x4B62E0, self, {a1}); }
inline s32 FrontEndScreen_Close(Word self) { return call<s32>(0x4B6E50, self); }
inline PressStartScreen* InputBackend_GetDeviceByClassAndIndex_Provisional(Word self, Word a1, Word a2) { return call<PressStartScreen*>(0x4BA6D0, self, {a1, a2}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline AutoTest* ProfileHintsOwner_GetSingleton(Word self) { return call<AutoTest*>(0x4C1E90, self); }
inline bool InputAction_WasPressedThisFrame(Word a1) { return call<bool>(0x4C43C0, 0, {a1}); }
inline bool InputManager_IsActionHeld(Word a1) { return call<bool>(0x4C5090, 0, {a1}); }
inline s32 FrontEndManager_PushInterfaceRequest(Word self, Word a1, Word a2) { return callVia<s32>(k3_004CC460, 0x4CC460, self, {a1, a2}); }
inline u8 FrontEnd_ActionEdgeOrRepeat(Word self, Word a1) { return call<u8>(0x4D92B0, self, {a1}); }
inline s32 FrontEndScreen_Register(Word self) { return call<s32>(0x4F71D0, self); }
inline s32 MoviePlayer_Stop(Word self) { return call<s32>(0x4F8AC0, self); }
inline Vec3* Vector3f_AssignCross(Word self, Word edx_, Word a1) { return callRegisters<Vec3*>(0x4FA230, self, edx_, {a1}); }
inline s32 FrontEndFrame_Select(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x518D60, self, edx_, {a1, a2}); }
inline s32 MenuPromptScreen_DismissAll(Word self) { return call<s32>(0x530650, self); }
inline s32 MenuPromptScreen_Raise(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11) { return callVia<s32>(k3_00531B00, 0x531B00, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11}); }
inline s32 MenuPromptScreen_DismissSlot(Word self, Word a1) { return call<s32>(0x532A20, self, {a1}); }
inline s32 MainMenuCommandBar_SetHelpLine(Word self, Word a1) { return call<s32>(0x54A0C0, self, {a1}); }
inline s32 MainMenuCommandBar_Rebuild(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15) { return call<s32>(0x54B530, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15}); }
inline InputSettings* InputSettings_GetSingleton(Word self) { return call<InputSettings*>(0x5547D0, self); }
inline s32 MainMenu_StartTitleMusic(Word ebx_) { return callWith<s32>(0x5884A0, {{&Cpu::ebx, ebx_}}, {}); }
inline bool PressStartScreen_DeviceButtonHeld(Word self) { return call<bool>(0x67C880, self); }
inline s32 Game_RebindPrimaryInput() { return call<s32>(0x67C970, 0); }
inline s32 PressStartScreen_ApplySignIn(Word ebx_) { return callWith<s32>(0x67CC60, {{&Cpu::ebx, ebx_}}, {}); }
inline bool PressStartScreen_RunInviteFastPath(Word self) { return call<bool>(0x67CF50, self); }
inline s32 GuiText_SetSourceRange(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_0067D870, 0x67D870, self, edx_, {a1, a2, a3, a4}); }
inline s32 DigitSpinner_StepDigit(Word self, Word a1) { return call<s32>(0x67DF40, self, {a1}); }
inline s32 UnitLibraryScreen_ResetSelection(Word self) { return callVia<s32>(k3_0067E580, 0x67E580, self); }
inline s32 UnitLibraryScreen_ReleaseModelParts(Word self) { return callVia<s32>(k3_0067ED30, 0x67ED30, self); }
inline s32 function_680CC0(Word self, Word a1) { return call<s32>(0x680CC0, self, {a1}); }
inline s32 function_680D30(Word self, Word a1) { return call<s32>(0x680D30, self, {a1}); }
inline LuaObject* UnitLibraryScreen_LoadUnitModel(Word self) { return call<LuaObject*>(0x680DB0, self); }
inline s32 TitleScreen_Skip() { return call<s32>(0x68D8A0, 0); }
inline s32 InputConfiguration_Load(Word self, Word ebx_) { return callWith<s32>(0x698A10, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 InputSettings_LoadForCurrentProfile(Word self, Word ebx_) { return callWith<s32>(0x6AC030, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 ModelGroups_SelectVisibleGroup(Word self, Word a1) { return call<s32>(0x710BB0, self, {a1}); }
inline ModelGroups* UnitPartInstance_Construct(Word self, Word a1, Word a2) { return call<ModelGroups*>(0x7135C0, self, {a1, a2}); }
inline Object_38* GameResource_FindLastNamedPointGroup(Word self, Word a1, Word a2) { return call<Object_38*>(0x718000, self, {a1, a2}); }
inline GameResource* Resource_LoadWithGameFactory(Word self) { return callVia<GameResource*>(k3_007188A0, 0x7188A0, self); }
inline s32* Model_FindNoteNode(Word self, Word a1) { return call<s32*>(0x71AD50, self, {a1}); }
inline s32 Matrix_OrthonormalizeBasisRows(Word self) { return call<s32>(0x85DC80, self); }
inline s32 Settings_ResetGameDefaults(Word self) { return callVia<s32>(k3_008D41C0, 0x8D41C0, self); }
inline s32 Settings_ResetAudioDefaults(Word self) { return callVia<s32>(k3_008D41F0, 0x8D41F0, self); }
inline s32 Settings_SetXboxCompatibilityMode(Word self, Word a1) { return callVia<s32>(k3_008D44C0, 0x8D44C0, self, {a1}); }
inline s32 Settings_ResetVideoDefaults(Word self, Word a1, Word a2) { return callVia<s32>(k3_008D4520, 0x8D4520, self, {a1, a2}); }
inline s32 Settings_ResetControlDefaults(Word self) { return callVia<s32>(k3_008D4820, 0x8D4820, self); }
inline s32 Settings_ApplyAll(Word self, Word ebx_) { return callWith<s32>(0x8D5B50, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 Simple3dScene_Init(Word self) { return call<s32>(0x93CCC0, self); }
}
}
