// xmenuaafee0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenuaafee0e_types.h"

namespace game::xmenuaafee0e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kText_AutoRotate = game::exe::var::text::AutoRotate;   // "AutoRotate"
constexpr u32 kText_DelayedTextureLoad = game::exe::var::text::DelayedTextureLoad;   // "DelayedTextureLoad"
constexpr u32 kText_DynamicVB = game::exe::var::text::DynamicVB;   // "DynamicVB"
constexpr u32 kText_Error = game::exe::var::text::Error;   // "Error"
constexpr u32 kText_GuiDefault_mshd = game::exe::var::text::GuiDefault_mshd;   // "GuiDefault.mshd"
constexpr u32 kText_HasTexture = game::exe::var::text::HasTexture;   // "HasTexture"
constexpr u32 kText_Movie_file_not_found_on_installed_locati = game::exe::var::text::filmFileNotFound;   // "Movie file not found on installed location!\nPlease, Insert 'Battlestations: Pacific' CD in the Drive !"
constexpr u32 kText_PartialDisplayRatio = game::exe::var::text::PartialDisplayRatio;   // "PartialDisplayRatio"
constexpr u32 kText_PartialDisplayType = game::exe::var::text::PartialDisplayType;   // "PartialDisplayType"
constexpr u32 kText_Pivot = game::exe::var::text::Pivot;   // "Pivot"
constexpr u32 kText_ShaderName = game::exe::var::text::ShaderName;   // "ShaderName"
constexpr u32 kText_Size = game::exe::var::text::Size;   // "Size"
constexpr u32 kText_States = game::exe::var::text::States;   // "States"
constexpr u32 kText_SubtitlesNormal_Text = game::exe::var::text::SubtitlesNormal_Text;   // "SubtitlesNormal_Text"
constexpr u32 kText_SubtitlesWideScreen_Text = game::exe::var::text::SubtitlesWideScreen_Text;   // "SubtitlesWideScreen_Text"
constexpr u32 kText_Texture = game::exe::var::text::Texture;   // "Texture"
constexpr u32 kText_UV_LURB = game::exe::var::text::UV_LURB;   // "UV_LURB"
constexpr u32 kText_extratitles = game::exe::var::text::extratitles;   // "extratitles"
constexpr u32 kText_interface_textures_common_transparent_tg = game::exe::var::text::interface_textures_common_transparent_tg;   // "interface/textures/common/transparent.tga"
constexpr u32 kText_mws = game::exe::var::text::mws;   // ".mws"
constexpr u32 kText_subtitles = game::exe::var::text::subtitles;   // "subtitles"
inline s32& g_CE2348 = global<s32>(game::exe::var::import::user32_MessageBoxA);
inline Ref<Object_33>& g_F8D394 = global<Ref<Object_33>>(game::exe::var::mission::renderer);
inline Ref<Object_34>& g_109CEEC = global<Ref<Object_34>>(game::exe::var::mission::fileSystem);
inline Ref<Object_10>& g_109CF04 = global<Ref<Object_10>>(game::exe::var::application);
namespace exe {
inline s32 MovieDecoder_SetVolumeImmediate(Word self, Word a1) { return callVia<s32>(k3_00A4CBD0, game::exe::fn::other::BSP_MovieDecoder_SetVolumeImmediate, self, {a1}); }
inline Object_13* GuiWidget_GetSize(Word self) { return callVia<Object_13*>(k3_00AA6740, game::exe::fn::hud::BSP_GuiWidget_GetSize, self); }
inline Object_12* GuiWidget_GetLocalPosition(Word self) { return callVia<Object_12*>(k3_00AA67F0, game::exe::fn::hud::BSP_GuiWidget_GetLocalPosition, self); }
inline char* GuiWidget_SetLocalXYAndBounds(Word self, Word a1, Word a2) { return callVia<char*>(k3_00AA7D00, game::exe::fn::hud::BSP_GuiWidget_SetLocalXYAndBounds, self, {a1, a2}); }
inline GuiText* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<GuiText*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline s32 GuiWidget_ReadPropertiesAndChildren(Word self, Word a1) { return callVia<s32>(k3_00AAA710, game::exe::fn::menu::readWidget, self, {a1}); }
inline s32 GuiWidget_DescribeProperties(Word self, Word a1) { return callVia<s32>(k3_00AAAED0, game::exe::fn::menu::writeWidget, self, {a1}); }
inline GuiText* GuiWidget_CloneSubtree(Word self, Word a1) { return callVia<GuiText*>(k3_00AAB4C0, game::exe::fn::widget::clone, self, {a1}); }
inline s32 GuiMovie_BindVideoTextures(Word self) { return callVia<s32>(k3_00AAC820, game::exe::fn::render::BSP_GuiMovie_BindVideoTextures, self); }
inline s32 function_AAE130(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00AAE130, game::exe::fn::menu::fn_AAE130, 0, {a1, a2, a3}); }
inline s32 STL_inst(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00AAF120, game::exe::fn::other::STL_inst_00aaf120, self, edx_, {a1, a2}); }
inline s32 function_AAF580(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00AAF580, game::exe::fn::menu::fn_AAF580, self, {a1, a2, a3, a4, a5}); }
inline s32 function_AAF620(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00AAF620, game::exe::fn::menu::fn_AAF620, self, {a1, a2, a3, a4, a5}); }
inline s32 function_AAF820(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00AAF820, game::exe::fn::menu::fn_AAF820, self, {a1, a2, a3, a4}); }
inline s32 function_AAFB20(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00AAFB20, game::exe::fn::menu::fn_AAFB20, self, {a1, a2, a3, a4}); }
inline s32 GuiMovie_ClearSubtitles(Word self) { return callVia<s32>(k3_00AB00C0, game::exe::fn::guiMovie::clearSubtitles, self); }
inline s32 GuiMovie_ResizeSubtitles(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_00AB0220, game::exe::fn::hud::BSP_GuiMovie_ResizeSubtitles, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 GuiMovie_ResizeExtratitles(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10) { return callVia<s32>(k3_00AB0350, game::exe::fn::hud::BSP_GuiMovie_ResizeExtratitles, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10}); }
inline s32 GuiMovie_LoadSubtitles(Word self, Word a1) { return callVia<s32>(k3_00AB0520, game::exe::fn::hud::BSP_GuiMovie_LoadSubtitles, self, {a1}); }
inline Object_26* GuiIcon_NativeSizeFromTexture(Word self, Word edx_, Word a1) { return callRegistersVia<Object_26*>(k3_00AB17B0, game::exe::fn::render::BSP_GuiIcon_NativeSizeFromTexture, self, edx_, {a1}); }
inline Object_20* GuiIcon_StateTextureSize(Word self, Word a1, Word a2) { return callVia<Object_20*>(k3_00AB27A0, game::exe::fn::render::BSP_GuiIcon_StateTextureSize, self, {a1, a2}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setTextSource, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setText, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline u8 LuaObject_IsNil(Word self) { return callVia<u8>(k3_00B65FB0, game::exe::fn::planes::luaIsNil, self); }
inline float LuaObject_GetNumber(Word self) { return callFloatVia(k3_00B66270, game::exe::fn::scriptArgs::toNumber, self); }
inline u32 LuaObject_GetString(Word self) { return callVia<u32>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline bool LuaReference_GetBooleanOrDefault(Word self, Word a1) { return callVia<bool>(k3_00B662F0, game::exe::fn::script::BSP_LuaReference_GetBooleanOrDefault, self, {a1}); }
inline float LuaReference_GetFloatOrDefault(Word self, Word a1) { return callFloatVia(k3_00B66330, game::exe::fn::luaReference::getFloatOrDefault, self, {a1}); }
inline s32 LuaStateOwner_Close(Word self) { return callVia<s32>(k3_00B669A0, game::exe::fn::mission::endScripts, self); }
inline s32 LuaStateOwner_Construct(Word self) { return callVia<s32>(k3_00B66BD0, game::exe::fn::mission::constructScripts, self); }
inline char* LuaObject_Destruct(Word self, Word eax_) { return callWith<char*>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByIndex(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67720, game::exe::fn::lua::byIndex, self, {a1, a2}); }
inline char* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<char*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<LuaObject*>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline s32 LuaStateOwner_RunScriptWithOverrides(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B69D40, game::exe::fn::mission::runFile, self, {a1, a2}); }
inline s32 LuaStateOwner_Open(Word self, Word a1) { return callVia<s32>(k3_00B6A020, game::exe::fn::mission::openScripts, self, {a1}); }
inline char* SizedStoragePool_AllocateBlock(Word self, Word a1, Word a2) { return callVia<char*>(k3_00BD1120, game::exe::fn::other::BSP_SizedStoragePool_AllocateBlock, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline bool TaggedValue_Equals(Word self, Word a1) { return callVia<bool>(k3_00BD5680, game::exe::fn::taggedValue::equals, self, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return callVia<s32>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return callVia<String*>(k3_00469840, game::exe::fn::other::BSP_NativeString_Substring, self, {a1, a2, a3}); }
}
}
