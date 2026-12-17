// xsave8d64a0y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsave8d64a0y_types.h"

namespace game::xsave8d64a0y {
constexpr u32 kImport_GetDesktopWindow = game::exe::var::mission::desktop;   // import
constexpr u32 kImport_GetWindowRect = game::exe::var::mission::importGetWindowRect;   // import
constexpr u32 kImport_RegCloseKey = game::exe::var::mission::closeKey;   // import
constexpr u32 kImport_RegOpenKeyExA = game::exe::var::mission::importRegOpenKeyExA;   // import
constexpr u32 kImport_RegQueryValueExA = game::exe::var::mission::importRegQueryValueExA;   // import
constexpr u32 kText_Antialias = game::exe::var::text::Antialias_D15EDC;   // "Antialias"
constexpr u32 kText_ClanText = game::exe::var::text::ClanText;   // "ClanText"
constexpr u32 kText_Clouds = game::exe::var::text::Clouds_D15ED4;   // "Clouds"
constexpr u32 kText_CockpitMode = game::exe::var::text::CockpitMode;   // "CockpitMode"
constexpr u32 kText_Destop_size_d_d = game::exe::var::text::Destop_size_d_d;   // "Destop size=%d %d"
constexpr u32 kText_DownloadedContent = game::exe::var::text::DownloadedContent;   // "DownloadedContent"
constexpr u32 kText_Firewall = game::exe::var::text::Firewall_D15E7C;   // "Firewall"
constexpr u32 kText_Foliage = game::exe::var::text::Foliage_D15ECC;   // "Foliage"
constexpr u32 kText_Fullscreen = game::exe::var::text::Fullscreen_D15F10;   // "Fullscreen"
constexpr u32 kText_HardwareReported = game::exe::var::text::HardwareReported_D15C80;   // "HardwareReported"
constexpr u32 kText_HiResShadow = game::exe::var::text::HiResShadow;   // "HiResShadow"
constexpr u32 kText_Language = game::exe::var::text::Language;   // "Language"
constexpr u32 kText_MotionBlur = game::exe::var::text::MotionBlur;   // "MotionBlur"
constexpr u32 kText_NoLOD = game::exe::var::text::NoLOD;   // "NoLOD"
constexpr u32 kText_ObjectDetail = game::exe::var::text::ObjectDetail_D15E98;   // "ObjectDetail"
constexpr u32 kText_Options = game::exe::var::text::Options_D15D50;   // "Options"
constexpr u32 kText_Options_unknown_token_s = game::exe::var::text::Options_unknown_token_s;   // "Options: unknown token %s"
constexpr u32 kText_Reflection = game::exe::var::text::Reflection_D15EB8;   // "Reflection"
constexpr u32 kText_Resolution = game::exe::var::text::Resolution;   // "Resolution"
constexpr u32 kText_SOFTWARE_Eidos_Battlestations_Pacific = game::exe::var::text::SOFTWARE_Eidos_Battlestations_Pacific;   // "SOFTWARE\Eidos\Battlestations Pacific"
constexpr u32 kText_ShaderModel = game::exe::var::text::ShaderModel_D15EE8;   // "ShaderModel"
constexpr u32 kText_Shadow = game::exe::var::text::Shadow_D15EC4;   // "Shadow"
constexpr u32 kText_ShowSafeArea = game::exe::var::text::ShowSafeArea;   // "ShowSafeArea"
constexpr u32 kText_SoundEnabled = game::exe::var::text::SoundEnabled_D15E88;   // "SoundEnabled"
constexpr u32 kText_TargetIndicator = game::exe::var::text::TargetIndicator;   // "TargetIndicator"
constexpr u32 kText_TextureDetail = game::exe::var::text::TextureDetail_D15EA8;   // "TextureDetail"
constexpr u32 kText_VSync = game::exe::var::text::VSync;   // "VSync"
constexpr u32 kText_XboxCompatibilityMode = game::exe::var::text::XboxCompatibilityMode;   // "XboxCompatibilityMode"
constexpr u32 kText_cameraShake = game::exe::var::text::cameraShake;   // "cameraShake"
constexpr u32 kText_english = game::exe::var::text::english;   // "english"
constexpr u32 kText_french = game::exe::var::text::french;   // "french"
constexpr u32 kText_gamma = game::exe::var::text::gamma;   // "gamma"
constexpr u32 kText_german = game::exe::var::text::german;   // "german"
constexpr u32 kText_hints = game::exe::var::text::hints;   // "hints"
constexpr u32 kText_imperial = game::exe::var::text::imperial;   // "imperial"
constexpr u32 kText_invertCameraY = game::exe::var::text::invertCameraY;   // "invertCameraY"
constexpr u32 kText_invertPlaneY = game::exe::var::text::invertPlaneY;   // "invertPlaneY"
constexpr u32 kText_italian = game::exe::var::text::italian;   // "italian"
constexpr u32 kText_keyboardSetup = game::exe::var::text::keyboardSetup;   // "keyboardSetup"
constexpr u32 kText_language = game::exe::var::text::language;   // "language"
constexpr u32 kText_markerAlpha = game::exe::var::text::markerAlpha;   // "markerAlpha"
constexpr u32 kText_masterVolume = game::exe::var::text::masterVolume;   // "masterVolume"
constexpr u32 kText_musicVol = game::exe::var::text::musicVol;   // "musicVol"
constexpr u32 kText_oldFilmEffect = game::exe::var::text::oldFilmEffect;   // "oldFilmEffect"
constexpr u32 kText_rt = game::exe::var::text::rt;   // "rt"
constexpr u32 kText_rumbleOff = game::exe::var::text::rumbleOff;   // "rumbleOff"
constexpr u32 kText_sfxVol = game::exe::var::text::sfxVol;   // "sfxVol"
constexpr u32 kText_spanish = game::exe::var::text::spanish;   // "spanish"
constexpr u32 kText_speechVol = game::exe::var::text::speechVol;   // "speechVol"
constexpr u32 kText_subtitle = game::exe::var::text::subtitle;   // "subtitle"
constexpr u32 kText_swapMapSticks = game::exe::var::text::swapMapSticks;   // "swapMapSticks"
constexpr u32 kText_swapSticks = game::exe::var::text::swapSticks;   // "swapSticks"
constexpr u32 kText_waterDrops = game::exe::var::text::waterDrops;   // "waterDrops"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline Ref<Object_13>& g_F8895C = global<Ref<Object_13>>(game::exe::var::mission::screenSizes);
inline s32& g_F88960 = global<s32>(game::exe::var::data::data_F88960);
inline Ref<Ref<Settings>>& g_F88968 = global<Ref<Ref<Settings>>>(game::exe::var::mission::antialiasList);
inline s32& g_F8896C = global<s32>(game::exe::var::data::data_F8896C);
inline Ref<D3D9Renderer>& g_F8D394 = global<Ref<D3D9Renderer>>(game::exe::var::mission::renderer);
namespace exe {
inline s32 function_4254B0_2(Word eax_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2}); }
inline s32 D3D9Renderer_GetResolutionVector(Word self) { return callVia<s32>(k3_00B1FFF0, game::exe::fn::render::BSP_D3D9Renderer_GetResolutionVector, self); }
inline s32 D3D9Renderer_GetAntialiasVector(Word self) { return callVia<s32>(k3_00B20000, game::exe::fn::render::BSP_D3D9Renderer_GetAntialiasVector, self); }
inline Settings* D3D9Renderer_GetSettingsShaderCeiling(Word self) { return callVia<Settings*>(k3_00B200B0, game::exe::fn::mission::highestShaderModel, self); }
inline s32 D3D9Renderer_SelectShaderModelNoOp(Word a1) { return callVia<s32>(k3_00B200C0, game::exe::fn::render::BSP_D3D9Renderer_SelectShaderModelNoOp, 0, {a1}); }
inline s32 D3D9Renderer_RebuildAntialiasSamples(Word self, Word a1) { return callVia<s32>(k3_00B295C0, game::exe::fn::mission::listAntialias, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline bool TaggedValue_Equals(Word self, Word a1) { return callVia<bool>(k3_00BD5680, game::exe::fn::taggedValue::equals, self, {a1}); }
inline Object_15* MemoryStream_CreateFromBacking(Word self) { return callVia<Object_15*>(k3_00BEF6D0, game::exe::fn::files::BSP_MemoryStream_CreateFromBacking, self); }
inline s32 function_BF8081(Word a1) { return call<s32>(game::exe::fn::mission::closeFile, 0, {a1}); }
inline Settings* fopen(Word a1, Word a2) { return call<Settings*>(game::exe::fn::mission::openFile, 0, {a1, a2}); }
inline s32 unmatched(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::mission::readFromFile, 0, {a1, a2, a3, a4}); }
inline s32 function_BFB636(Word a1) { return call<s32>(game::exe::fn::mission::placeInFile, 0, {a1}); }
inline s32 function_BFB72B(Word a1, Word a2, Word a3) { return call<s32>(game::exe::fn::mission::seekFile, 0, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 CString_CompareInsensitive(Word self, Word edx_) { return callRegistersVia<s32>(k3_00438E10, game::exe::fn::cString::compareInsensitive, self, edx_); }
inline bool SceneTokenizer_MatchAndConsumeKeyword(Word self, Word a1) { return callVia<bool>(k3_00467CC0, game::exe::fn::other::BSP_SceneTokenizer_MatchAndConsumeKeyword, self, {a1}); }
inline InputSettings* InputSettings_GetSingleton(Word self) { return callVia<InputSettings*>(k3_005547D0, game::exe::fn::mission::inputSettings, self); }
inline s32 InputSettings_WriteKeyboardArchive(Word self, Word a1) { return callVia<s32>(k3_006A51C0, game::exe::fn::mission::writeKeyboard, self, {a1}); }
inline MemoryStream* MemoryBacking_Construct(Word self, Word a1) { return callVia<MemoryStream*>(k3_008D43C0, game::exe::fn::other::BSP_MemoryBacking_Construct, self, {a1}); }
inline s32 IntPairVector_FindFirst(Word self, Word a1) { return callVia<s32>(k3_008D46C0, game::exe::fn::other::BSP_IntPairVector_FindFirst, self, {a1}); }
inline s32 NativeIntVector_Assign(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::other::BSP_NativeIntVector_Assign, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 NativeIntPairVector_Assign(Word self, Word a1) { return callVia<s32>(k3_008D4EA0, game::exe::fn::other::BSP_NativeIntPairVector_Assign, self, {a1}); }
inline s32 Settings_BuildOptionsPath(Word a1) { return callVia<s32>(k3_008D5150, game::exe::fn::mission::optionsPath, 0, {a1}); }
inline s32 GameSettings_SelectLanguageByName(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::other::BSP_GameSettings_SelectLanguageByName, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 Settings_WriteOptionsText(Word self, Word edi_) { return callWith<s32>(game::exe::fn::mission::writeOptionsText, {{&Cpu::ecx, self}, {&Cpu::edi, edi_}}, {}); }
inline s32 GameSettings_BuildLanguageTable() { return callVia<s32>(k3_008D7BC0, game::exe::fn::other::BSP_GameSettings_BuildLanguageTable, 0); }
inline s32 SceneTokenizer_ConsumeToken(Word self) { return callVia<s32>(k3_008D8960, game::exe::fn::other::BSP_SceneTokenizer_ConsumeToken, self); }
inline CString* SceneTokenizer_PeekToken(Word self) { return callVia<CString*>(k3_008D8A70, game::exe::fn::other::BSP_SceneTokenizer_PeekToken, self); }
inline s32 SceneTokenizer_ReadNonemptyString(Word self, Word a1) { return callVia<s32>(k3_008D99F0, game::exe::fn::other::BSP_SceneTokenizer_ReadNonemptyString, self, {a1}); }
inline bool SceneTokenizer_ReadBool(Word self, Word a1) { return callVia<bool>(k3_008D9A80, game::exe::fn::other::BSP_SceneTokenizer_ReadBool, self, {a1}); }
inline Settings* SceneTokenizer_ReadInt(Word self, Word a1) { return callVia<Settings*>(k3_008D9AD0, game::exe::fn::other::BSP_SceneTokenizer_ReadInt, self, {a1}); }
inline s32 SceneTokenizer_Destroy(Word self) { return callVia<s32>(k3_008D9C30, game::exe::fn::other::BSP_SceneTokenizer_Destroy, self); }
inline s32 SceneTokenizer_ConstructFromStream(Word self, Word a1, Word a2) { return callVia<s32>(k3_008D9F20, game::exe::fn::files::BSP_SceneTokenizer_ConstructFromStream, self, {a1, a2}); }
}
}
