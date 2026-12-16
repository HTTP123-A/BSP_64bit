// xmenuaafee0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenuaafee0e_types.h"

namespace game::xmenuaafee0e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kText_AutoRotate = 0xD5C3E8;   // "AutoRotate"
constexpr u32 kText_DelayedTextureLoad = 0xD5C3F4;   // "DelayedTextureLoad"
constexpr u32 kText_DynamicVB = 0xD5C43C;   // "DynamicVB"
constexpr u32 kText_Error = 0xCF9044;   // "Error"
constexpr u32 kText_GuiDefault_mshd = 0xD5C3D8;   // "GuiDefault.mshd"
constexpr u32 kText_HasTexture = 0xD5C430;   // "HasTexture"
constexpr u32 kText_Movie_file_not_found_on_installed_locati = 0xD5C338;   // "Movie file not found on installed location!\nPlease, Insert 'Battlestations: Pacific' CD in the Drive !"
constexpr u32 kText_PartialDisplayRatio = 0xD5C408;   // "PartialDisplayRatio"
constexpr u32 kText_PartialDisplayType = 0xD5C41C;   // "PartialDisplayType"
constexpr u32 kText_Pivot = 0xD5C228;   // "Pivot"
constexpr u32 kText_ShaderName = 0xD5C3CC;   // "ShaderName"
constexpr u32 kText_Size = 0xCFF278;   // "Size"
constexpr u32 kText_States = 0xD5C3C4;   // "States"
constexpr u32 kText_SubtitlesNormal_Text = 0xD5C2FC;   // "SubtitlesNormal_Text"
constexpr u32 kText_SubtitlesWideScreen_Text = 0xD5C314;   // "SubtitlesWideScreen_Text"
constexpr u32 kText_Texture = 0xCE5FEC;   // "Texture"
constexpr u32 kText_UV_LURB = 0xD5C3BC;   // "UV_LURB"
constexpr u32 kText_extratitles = 0xD5C2F0;   // "extratitles"
constexpr u32 kText_interface_textures_common_transparent_tg = 0xD5C058;   // "interface/textures/common/transparent.tga"
constexpr u32 kText_mws = 0xD5C330;   // ".mws"
constexpr u32 kText_subtitles = 0xCFD348;   // "subtitles"
inline s32& g_CE2348 = global<s32>(0xCE2348);
inline Ref<Object_33>& g_F8D394 = global<Ref<Object_33>>(0xF8D394);
inline Ref<Object_34>& g_109CEEC = global<Ref<Object_34>>(0x109CEEC);
inline Ref<Object_10>& g_109CF04 = global<Ref<Object_10>>(0x109CF04);
namespace exe {
inline s32 MovieDecoder_SetVolumeImmediate(Word self, Word a1) { return callVia<s32>(k3_00A4CBD0, 0xA4CBD0, self, {a1}); }
inline Object_13* GuiWidget_GetSize(Word self) { return call<Object_13*>(0xAA6740, self); }
inline Object_12* GuiWidget_GetLocalPosition(Word self) { return call<Object_12*>(0xAA67F0, self); }
inline char* GuiWidget_SetLocalXYAndBounds(Word self, Word a1, Word a2) { return call<char*>(0xAA7D00, self, {a1, a2}); }
inline GuiText* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<GuiText*>(0xAA7E00, self, {a1, a2}); }
inline s32 GuiWidget_ReadPropertiesAndChildren(Word self, Word a1) { return call<s32>(0xAAA710, self, {a1}); }
inline s32 GuiWidget_DescribeProperties(Word self, Word a1) { return call<s32>(0xAAAED0, self, {a1}); }
inline GuiText* GuiWidget_CloneSubtree(Word self, Word a1) { return call<GuiText*>(0xAAB4C0, self, {a1}); }
inline s32 GuiMovie_BindVideoTextures(Word self) { return call<s32>(0xAAC820, self); }
inline s32 function_AAE130(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00AAE130, 0xAAE130, 0, {a1, a2, a3}); }
inline s32 STL_inst(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0xAAF120, self, edx_, {a1, a2}); }
inline s32 function_AAF580(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00AAF580, 0xAAF580, self, {a1, a2, a3, a4, a5}); }
inline s32 function_AAF620(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00AAF620, 0xAAF620, self, {a1, a2, a3, a4, a5}); }
inline s32 function_AAF820(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00AAF820, 0xAAF820, self, {a1, a2, a3, a4}); }
inline s32 function_AAFB20(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00AAFB20, 0xAAFB20, self, {a1, a2, a3, a4}); }
inline s32 GuiMovie_ClearSubtitles(Word self) { return call<s32>(0xAB00C0, self); }
inline s32 GuiMovie_ResizeSubtitles(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_00AB0220, 0xAB0220, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 GuiMovie_ResizeExtratitles(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10) { return callVia<s32>(k3_00AB0350, 0xAB0350, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10}); }
inline s32 GuiMovie_LoadSubtitles(Word self, Word a1) { return call<s32>(0xAB0520, self, {a1}); }
inline Object_26* GuiIcon_NativeSizeFromTexture(Word self, Word edx_, Word a1) { return callRegisters<Object_26*>(0xAB17B0, self, edx_, {a1}); }
inline Object_20* GuiIcon_StateTextureSize(Word self, Word a1, Word a2) { return call<Object_20*>(0xAB27A0, self, {a1, a2}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABAED0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABBE50, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline u8 LuaObject_IsNil(Word self) { return call<u8>(0xB65FB0, self); }
inline float LuaObject_GetNumber(Word self) { return callFloat(0xB66270, self); }
inline u32 LuaObject_GetString(Word self) { return call<u32>(0xB662B0, self); }
inline bool LuaReference_GetBooleanOrDefault(Word self, Word a1) { return callVia<bool>(k3_00B662F0, 0xB662F0, self, {a1}); }
inline float LuaReference_GetFloatOrDefault(Word self, Word a1) { return callFloatVia(k3_00B66330, 0xB66330, self, {a1}); }
inline s32 LuaStateOwner_Close(Word self) { return call<s32>(0xB669A0, self); }
inline s32 LuaStateOwner_Construct(Word self) { return call<s32>(0xB66BD0, self); }
inline char* LuaObject_Destruct(Word self, Word eax_) { return callWith<char*>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67720, self, {a1, a2}); }
inline char* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<char*>(0xB67800, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return call<LuaObject*>(0xB67980, self, {a1}); }
inline s32 LuaStateOwner_RunScriptWithOverrides(Word self, Word a1, Word a2) { return call<s32>(0xB69D40, self, {a1, a2}); }
inline s32 LuaStateOwner_Open(Word self, Word a1) { return call<s32>(0xB6A020, self, {a1}); }
inline char* SizedStoragePool_AllocateBlock(Word self, Word a1, Word a2) { return call<char*>(0xBD1120, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline bool TaggedValue_Equals(Word self, Word a1) { return callVia<bool>(k3_00BD5680, 0xBD5680, self, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return call<s32>(0x4261A0, self, {a1, a2}); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return call<String*>(0x469840, self, {a1, a2, a3}); }
}
}
