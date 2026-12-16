// xmenuac0280e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenuac0280e_types.h"

namespace game::xmenuac0280e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_FontRegistry = 0xD5CA84;   // table of functions
constexpr u32 kText_A = 0xCE3818;   // "@$A"
constexpr u32 kText_ClockWise = 0xD5C8B8;   // "ClockWise"
constexpr u32 kText_GuiCam = 0xD5CB5C;   // "GuiCam_"
constexpr u32 kText_GuiDirectionalLight = 0xD5CB3C;   // "GuiDirectionalLight"
constexpr u32 kText_GuiLights = 0xD5CB50;   // "GuiLights"
constexpr u32 kText_Points = 0xCFD91C;   // "Points"
constexpr u32 kText_RimWidthPercent = 0xD5C890;   // "RimWidthPercent"
constexpr u32 kText_StartAngle = 0xD5C8C4;   // "StartAngle"
constexpr u32 kText_Texture = 0xCE5FEC;   // "Texture"
constexpr u32 kText_TextureAngle = 0xD5C8A8;   // "TextureAngle"
constexpr u32 kText_TextureMode = 0xD5C884;   // "TextureMode"
constexpr u32 kText_U0 = 0xD5C8A4;   // "U0"
constexpr u32 kText_U1 = 0xD5C8A0;   // "U1"
constexpr u32 kText_Value = 0xD5C8D0;   // "Value"
inline float& g_E13004 = global<float>(0xE13004);
inline s32& g_F8BF44 = global<s32>(0xF8BF44);
namespace exe {
inline Object_20* GuiManager_FindCameraStore(Word self, Word a1) { return callVia<Object_20*>(k3_00AA3280, 0xAA3280, self, {a1}); }
inline Object_20* GuiManager_CreateCameraStore(Word self, Word a1, Word a2, Word a3) { return callVia<Object_20*>(k3_00AA5070, 0xAA5070, self, {a1, a2, a3}); }
inline s32 GuiManager_RegisterPageByPriority(Word self, Word a1) { return callVia<s32>(k3_00AA52A0, 0xAA52A0, self, {a1}); }
inline Object_8* GuiWidget_GetSize(Word self) { return call<Object_8*>(0xAA6740, self); }
inline s32 GuiWidget_ReadPropertiesAndChildren(Word self, Word a1) { return call<s32>(0xAAA710, self, {a1}); }
inline s32 GuiWidget_DescribeProperties(Word self, Word a1) { return call<s32>(0xAAAED0, self, {a1}); }
inline float TextContext_GetNormalizedTextHeight(Word self) { return callFloat(0xAB6BD0, self); }
inline s32 GuiSection_SetTexture(Word self, Word a1) { return call<s32>(0xABF6F0, self, {a1}); }
inline Object_15* FontRegistry_AllocateListSentinel_Provisional() { return call<Object_15*>(0xAC3400, 0); }
inline s32 FontRegistry_ReplacePath(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AD51D0, 0xAD51D0, self, {a1, a2}); }
inline s32 Font_Destroy(Word self) { return callVia<s32>(k3_00AD53A0, 0xAD53A0, self); }
inline Object_29* Viewport_Construct(Word self) { return callVia<Object_29*>(k3_00B1F850, 0xB1F850, self); }
inline s32 Node_PropagateRootRegistration(Word self, Word eax_, Word a1) { return callWith<s32>(0xB6D890, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline s32 Camera_SetClearFlags(Word self, Word a1) { return callVia<s32>(k3_00B6FE10, 0xB6FE10, self, {a1}); }
inline s32 Camera_SetClearColorWord(Word self, Word a1) { return callVia<s32>(k3_00B6FE50, 0xB6FE50, self, {a1}); }
inline Camera* CameraPool_AllocateStaticRawSlot() { return call<Camera*>(0xB71930, 0); }
inline s32 Camera_SetSystemFogOwner(Word self, Word a1) { return call<s32>(0xB71940, self, {a1}); }
inline s32 Camera_SetViewport(Word self, Word a1) { return call<s32>(0xB71990, self, {a1}); }
inline Node* Camera_Construct(Word self, Word a1) { return call<Node*>(0xB71A80, self, {a1}); }
inline s32 Scene_SetSceneResource(Word self, Word a1) { return call<s32>(0xB723F0, self, {a1}); }
inline Scene* NativeScene_Construct(Word self, Word a1) { return call<Scene*>(0xB724E0, self, {a1}); }
inline s32 AmbientLight_SetAmbient(Word self, Word a1) { return callVia<s32>(k3_00B7AF20, 0xB7AF20, self, {a1}); }
inline s32 DirectionalLightPool_AllocateStaticSlot() { return call<s32>(0xB7BD40, 0); }
inline Light* DirectionalLight_Construct(Word self, Word a1) { return callVia<Light*>(k3_00B7C6B0, 0xB7C6B0, self, {a1}); }
inline Object_27* SceneResource_Construct(Word self, Word a1) { return callVia<Object_27*>(k3_00B83C50, 0xB83C50, self, {a1}); }
inline s32 SystemFogOwner_SetScalar68(Word self, Word a1) { return callVia<s32>(k3_00B84D00, 0xB84D00, self, {a1}); }
inline s32 SystemFogOwner_SetScalar78(Word self, Word a1) { return callVia<s32>(k3_00B84D40, 0xB84D40, self, {a1}); }
inline SystemFogOwner* SystemFogOwner_Construct(Word self) { return callVia<SystemFogOwner*>(k3_00B84E50, 0xB84E50, self); }
inline s32 Group_SetExplicitLocalSphere(Word self, Word a1) { return call<s32>(0xB8E6C0, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 function_4222C0(Word self, Word a1) { return call<s32>(0x4222C0, self, {a1}); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return call<s32>(0x4261A0, self, {a1, a2}); }
inline s32 Light_SetBaseDiffuse(Word self, Word a1) { return call<s32>(0x4B62E0, self, {a1}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
}
}
