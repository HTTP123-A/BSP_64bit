#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h8d5b50_types.h"

namespace game::h8d5b50 {
constexpr u32 kText_FoliageGroup = 0xD15B28;   // "FoliageGroup"
constexpr u32 kText_Fonts = 0xCFEFA8;   // "Fonts\"
constexpr u32 kText_globals = 0xCF7774;   // "globals"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline s32& g_E198C4 = global<s32>(0xE198C4);
inline Ref<Object_10>& g_F88974 = global<Ref<Object_10>>(0xF88974);
inline u8& g_F88A3D = global<u8>(0xF88A3D);
inline s32& g_F88A40 = global<s32>(0xF88A40);
inline u8& g_F88A44 = global<u8>(0xF88A44);
inline u32& g_F88A48 = global<u32>(0xF88A48);
inline Ref<DownloadManager>& g_F8A304 = global<Ref<DownloadManager>>(0xF8A304);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(0xF8ABE8);
inline Ref<Object_19>& g_F8BBF0 = global<Ref<Object_19>>(0xF8BBF0);
inline Ref<Localization>& g_F8BC4C = global<Ref<Localization>>(0xF8BC4C);
inline Ref<Renderer>& g_F8D394 = global<Ref<Renderer>>(0xF8D394);
inline Ref<RenderService>& g_F8D39C = global<Ref<RenderService>>(0xF8D39C);
inline String& g_108FF24 = global<String>(0x108FF24);
inline Ref<Object_22>& g_109CF04 = global<Ref<Object_22>>(0x109CF04);
namespace exe {
inline s32 DownloadManager_Construct(Word self) { return callVia<s32>(k3_009955F0, 0x9955F0, self); }
inline bool XenonSystemManager_HasSelectedUser(Word self) { return callVia<bool>(k3_00A3E510, 0xA3E510, self); }
inline s32 function_A4D46A(Word a1) { return call<s32>(0xA4D46A, 0, {a1}); }
inline s32 GamepadForce_SetEnabled(Word self) { return callVia<s32>(k3_00A94C50, 0xA94C50, self); }
inline s32 Localization_ReloadTables(Word self, Word ebx_, Word a1) { return callWith<s32>(0xAA06D0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 Localization_SetLanguage(Word self, Word a1) { return callVia<s32>(k3_00AA09D0, 0xAA09D0, self, {a1}); }
inline s32 Localization_RegisterTableName(Word self, Word a1) { return callVia<s32>(k3_00AA0D30, 0xAA0D30, self, {a1}); }
inline s32 GuiManager_RelayoutAllPagesWideScreen(Word self) { return call<s32>(0xAA4EF0, self); }
inline s32 FontRegistry_ReloadPaths(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AC3610, 0xAC3610, self, {a1, a2}); }
inline s32 RenderService_SetFilmEffect(Word self, Word a1) { return callVia<s32>(k3_00B0D080, 0xB0D080, self, {a1}); }
inline s32 RenderService_SetMotionBlurAndSamples(Word self, Word a1, Word a2) { return call<s32>(0xB0D580, self, {a1, a2}); }
inline s32 RenderResources_ReleaseMembers(Word self) { return callVia<s32>(k3_00B0FC00, 0xB0FC00, self); }
inline s32 RenderResources_InitializeMembers_PartialEntry(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xB107F0, self, {a1, a2, a3}); }
inline s32 Renderer_SetTextureDetailBiasWord(Word self, Word a1) { return call<s32>(0xB1FFB0, self, {a1}); }
inline bool D3D9Renderer_ChangePresentationMode(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<bool>(0xB29E60, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return call<s32>(0xB6DA70, self, {a1, a2}); }
inline SceneNode* Scene_FindNodeByName(Word self, Word a1, Word a2) { return call<SceneNode*>(0xB72270, self, {a1, a2}); }
inline s32 CloudManager_SetEnabled(Word self, Word a1) { return call<s32>(0xBBCFE0, self, {a1}); }
inline CloudManager* Atmosphere_GetCloudManager(Word self) { return call<CloudManager*>(0xBBDDF0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 Win32_GetUserGeographyRegion() { return call<s32>(0x439100, 0); }
inline s32 DownloadManager_FilterKnownNames(Word self, Word a1) { return callVia<s32>(k3_0043EA80, 0x43EA80, self, {a1}); }
inline s32 function_4B46E0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_004B46E0, 0x4B46E0, self, {a1, a2, a3, a4}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline Object_9* function_4C1710(Word self) { return call<Object_9*>(0x4C1710, self); }
inline s32 Game_ApplyCameraDisplaySettings(Word self) { return callVia<s32>(k3_004DCDF0, 0x4DCDF0, self); }
inline FontRegistry* FontSystem_GetRegistry(Word self) { return call<FontRegistry*>(0x7371D0, self); }
inline s32 Settings_ApplyAudio(Word self) { return call<s32>(0x8D5430, self); }
}
}
