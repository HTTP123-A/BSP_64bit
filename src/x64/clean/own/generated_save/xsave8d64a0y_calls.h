// xsave8d64a0y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsave8d64a0y_types.h"

namespace game::xsave8d64a0y {
constexpr u32 kImport_GetDesktopWindow = 0xCE2360;   // import
constexpr u32 kImport_GetWindowRect = 0xCE235C;   // import
constexpr u32 kImport_RegCloseKey = 0xCE2008;   // import
constexpr u32 kImport_RegOpenKeyExA = 0xCE2010;   // import
constexpr u32 kImport_RegQueryValueExA = 0xCE200C;   // import
constexpr u32 kText_Antialias = 0xD15EDC;   // "Antialias"
constexpr u32 kText_ClanText = 0xD15C10;   // "ClanText"
constexpr u32 kText_Clouds = 0xD15ED4;   // "Clouds"
constexpr u32 kText_CockpitMode = 0xD15C1C;   // "CockpitMode"
constexpr u32 kText_Destop_size_d_d = 0xD15E4C;   // "Destop size=%d %d"
constexpr u32 kText_DownloadedContent = 0xD15BFC;   // "DownloadedContent"
constexpr u32 kText_Firewall = 0xD15E7C;   // "Firewall"
constexpr u32 kText_Foliage = 0xD15ECC;   // "Foliage"
constexpr u32 kText_Fullscreen = 0xD15F10;   // "Fullscreen"
constexpr u32 kText_HardwareReported = 0xD15C80;   // "HardwareReported"
constexpr u32 kText_HiResShadow = 0xD15F04;   // "HiResShadow"
constexpr u32 kText_Language = 0xD15F1C;   // "Language"
constexpr u32 kText_MotionBlur = 0xCE8FEC;   // "MotionBlur"
constexpr u32 kText_NoLOD = 0xD15EFC;   // "NoLOD"
constexpr u32 kText_ObjectDetail = 0xD15E98;   // "ObjectDetail"
constexpr u32 kText_Options = 0xD15D50;   // "Options"
constexpr u32 kText_Options_unknown_token_s = 0xD15E60;   // "Options: unknown token %s"
constexpr u32 kText_Reflection = 0xD15EB8;   // "Reflection"
constexpr u32 kText_Resolution = 0xCF3A78;   // "Resolution"
constexpr u32 kText_SOFTWARE_Eidos_Battlestations_Pacific = 0xD15E24;   // "SOFTWARE\Eidos\Battlestations Pacific"
constexpr u32 kText_ShaderModel = 0xD15EE8;   // "ShaderModel"
constexpr u32 kText_Shadow = 0xD15EC4;   // "Shadow"
constexpr u32 kText_ShowSafeArea = 0xD15C28;   // "ShowSafeArea"
constexpr u32 kText_SoundEnabled = 0xD15E88;   // "SoundEnabled"
constexpr u32 kText_TargetIndicator = 0xD15D1C;   // "TargetIndicator"
constexpr u32 kText_TextureDetail = 0xD15EA8;   // "TextureDetail"
constexpr u32 kText_VSync = 0xD15EF4;   // "VSync"
constexpr u32 kText_XboxCompatibilityMode = 0xD15C38;   // "XboxCompatibilityMode"
constexpr u32 kText_cameraShake = 0xD15D2C;   // "cameraShake"
constexpr u32 kText_english = 0xD15B14;   // "english"
constexpr u32 kText_french = 0xCE432C;   // "french"
constexpr u32 kText_gamma = 0xD15C5C;   // "gamma"
constexpr u32 kText_german = 0xCE4308;   // "german"
constexpr u32 kText_hints = 0xCF1568;   // "hints"
constexpr u32 kText_imperial = 0xD15D44;   // "imperial"
constexpr u32 kText_invertCameraY = 0xD15CC4;   // "invertCameraY"
constexpr u32 kText_invertPlaneY = 0xD15CB4;   // "invertPlaneY"
constexpr u32 kText_italian = 0xCE4324;   // "italian"
constexpr u32 kText_keyboardSetup = 0xD15C94;   // "keyboardSetup"
constexpr u32 kText_language = 0xD15E18;   // "language"
constexpr u32 kText_markerAlpha = 0xD15C50;   // "markerAlpha"
constexpr u32 kText_masterVolume = 0xD15D0C;   // "masterVolume"
constexpr u32 kText_musicVol = 0xD15D00;   // "musicVol"
constexpr u32 kText_oldFilmEffect = 0xD15C64;   // "oldFilmEffect"
constexpr u32 kText_rt = 0xD15F28;   // "rt"
constexpr u32 kText_rumbleOff = 0xD15CE0;   // "rumbleOff"
constexpr u32 kText_sfxVol = 0xD15CF8;   // "sfxVol"
constexpr u32 kText_spanish = 0xCE431C;   // "spanish"
constexpr u32 kText_speechVol = 0xD15CEC;   // "speechVol"
constexpr u32 kText_subtitle = 0xD15D38;   // "subtitle"
constexpr u32 kText_swapMapSticks = 0xD15CA4;   // "swapMapSticks"
constexpr u32 kText_swapSticks = 0xD15CD4;   // "swapSticks"
constexpr u32 kText_waterDrops = 0xD15C74;   // "waterDrops"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline Ref<Object_13>& g_F8895C = global<Ref<Object_13>>(0xF8895C);
inline s32& g_F88960 = global<s32>(0xF88960);
inline Ref<Ref<Settings>>& g_F88968 = global<Ref<Ref<Settings>>>(0xF88968);
inline s32& g_F8896C = global<s32>(0xF8896C);
inline Ref<D3D9Renderer>& g_F8D394 = global<Ref<D3D9Renderer>>(0xF8D394);
namespace exe {
inline s32 function_4254B0_2(Word eax_, Word a1, Word a2) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1, a2}); }
inline s32 D3D9Renderer_GetResolutionVector(Word self) { return call<s32>(0xB1FFF0, self); }
inline s32 D3D9Renderer_GetAntialiasVector(Word self) { return call<s32>(0xB20000, self); }
inline Settings* D3D9Renderer_GetSettingsShaderCeiling(Word self) { return call<Settings*>(0xB200B0, self); }
inline s32 D3D9Renderer_SelectShaderModelNoOp(Word a1) { return call<s32>(0xB200C0, 0, {a1}); }
inline s32 D3D9Renderer_RebuildAntialiasSamples(Word self, Word a1) { return callVia<s32>(k3_00B295C0, 0xB295C0, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline bool TaggedValue_Equals(Word self, Word a1) { return callVia<bool>(k3_00BD5680, 0xBD5680, self, {a1}); }
inline Object_15* MemoryStream_CreateFromBacking(Word self) { return callVia<Object_15*>(k3_00BEF6D0, 0xBEF6D0, self); }
inline s32 function_BF8081(Word a1) { return call<s32>(0xBF8081, 0, {a1}); }
inline Settings* fopen(Word a1, Word a2) { return call<Settings*>(0xBF838E, 0, {a1, a2}); }
inline s32 unmatched(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBFB483, 0, {a1, a2, a3, a4}); }
inline s32 function_BFB636(Word a1) { return call<s32>(0xBFB636, 0, {a1}); }
inline s32 function_BFB72B(Word a1, Word a2, Word a3) { return call<s32>(0xBFB72B, 0, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 CString_CompareInsensitive(Word self, Word edx_) { return callRegistersVia<s32>(k3_00438E10, 0x438E10, self, edx_); }
inline bool SceneTokenizer_MatchAndConsumeKeyword(Word self, Word a1) { return callVia<bool>(k3_00467CC0, 0x467CC0, self, {a1}); }
inline InputSettings* InputSettings_GetSingleton(Word self) { return call<InputSettings*>(0x5547D0, self); }
inline s32 InputSettings_WriteKeyboardArchive(Word self, Word a1) { return call<s32>(0x6A51C0, self, {a1}); }
inline MemoryStream* MemoryBacking_Construct(Word self, Word a1) { return callVia<MemoryStream*>(k3_008D43C0, 0x8D43C0, self, {a1}); }
inline s32 IntPairVector_FindFirst(Word self, Word a1) { return callVia<s32>(k3_008D46C0, 0x8D46C0, self, {a1}); }
inline s32 NativeIntVector_Assign(Word self, Word ebx_, Word a1) { return callWith<s32>(0x8D4DF0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 NativeIntPairVector_Assign(Word self, Word a1) { return callVia<s32>(k3_008D4EA0, 0x8D4EA0, self, {a1}); }
inline s32 Settings_BuildOptionsPath(Word a1) { return call<s32>(0x8D5150, 0, {a1}); }
inline s32 GameSettings_SelectLanguageByName(Word self, Word ebx_, Word a1) { return callWith<s32>(0x8D56C0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 Settings_WriteOptionsText(Word self, Word edi_) { return callWith<s32>(0x8D6170, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {}); }
inline s32 GameSettings_BuildLanguageTable() { return call<s32>(0x8D7BC0, 0); }
inline s32 SceneTokenizer_ConsumeToken(Word self) { return callVia<s32>(k3_008D8960, 0x8D8960, self); }
inline CString* SceneTokenizer_PeekToken(Word self) { return call<CString*>(0x8D8A70, self); }
inline s32 SceneTokenizer_ReadNonemptyString(Word self, Word a1) { return call<s32>(0x8D99F0, self, {a1}); }
inline bool SceneTokenizer_ReadBool(Word self, Word a1) { return call<bool>(0x8D9A80, self, {a1}); }
inline Settings* SceneTokenizer_ReadInt(Word self, Word a1) { return call<Settings*>(0x8D9AD0, self, {a1}); }
inline s32 SceneTokenizer_Destroy(Word self) { return callVia<s32>(k3_008D9C30, 0x8D9C30, self); }
inline s32 SceneTokenizer_ConstructFromStream(Word self, Word a1, Word a2) { return call<s32>(0x8D9F20, self, {a1, a2}); }
}
}
