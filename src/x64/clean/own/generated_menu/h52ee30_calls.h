#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h52ee30_types.h"

namespace game::h52ee30 {
constexpr u32 kText_FE_main_credits = game::exe::var::text::FE_main_credits;   // "FE.main_credits"
constexpr u32 kText_Icon = game::exe::var::text::Icon;   // "_Icon"
constexpr u32 kText_globals_back = game::exe::var::text::globals_back;   // "globals.back"
inline Ref<MainMenuCommandBar>& g_E1930C = global<Ref<MainMenuCommandBar>>(game::exe::var::helpBar);
inline Ref<Object_4>& g_E198AC = global<Ref<Object_4>>(game::exe::var::menus::main);
namespace exe {
inline s32 SoundStream_RequestFadeIn(Word self) { return callVia<s32>(k3_00A85C20, game::exe::fn::files::BSP_SoundStream_RequestFadeIn, self); }
inline s32 SoundStream_Start(Word self, Word a1) { return callVia<s32>(k3_00A867B0, game::exe::fn::files::BSP_SoundStream_Start, self, {a1}); }
inline s32 SoundStream_RequestStop(Word self) { return callVia<s32>(k3_00A86F40, game::exe::fn::files::BSP_SoundStream_RequestStop, self); }
inline SoundStream* SoundStream_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<SoundStream*>(k3_00A877D0, game::exe::fn::files::BSP_SoundStream_Construct, self, {a1, a2, a3}); }
inline s32 function_AA33A0(Word self, Word a1) { return callVia<s32>(k3_00AA33A0, game::exe::fn::menu::fn_AA33A0, self, {a1}); }
inline Object_10* GuiWidget_GetSize(Word self) { return callVia<Object_10*>(k3_00AA6740, game::exe::fn::hud::BSP_GuiWidget_GetSize, self); }
inline float* GuiWidget_GetResolvedPosition(Word self, Word a1) { return callVia<float*>(k3_00AA6750, game::exe::fn::widget::place, self, {a1}); }
inline s32 GuiWidget_SetLocalY(Word self, Word a1) { return callVia<s32>(k3_00AA78F0, game::exe::fn::hud::BSP_GuiWidget_SetLocalY, self, {a1}); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<GuiWidget*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return callVia<s32>(k3_00AA8240, game::exe::fn::widget::setPlace, self, {a1}); }
inline GuiText* GuiWidget_CloneSubtree(Word self, Word a1) { return callVia<GuiText*>(k3_00AAB4C0, game::exe::fn::widget::clone, self, {a1}); }
inline s32 GuiText_SubmitUtf16(Word self, Word a1) { return callVia<s32>(k3_00AB6AB0, game::exe::fn::hud::BSP_GuiText_SubmitUtf16, self, {a1}); }
inline float TextContext_GetNormalizedTextHeight(Word self) { return callFloatVia(k3_00AB6BD0, game::exe::fn::hud::BSP_TextContext_GetNormalizedTextHeight, self); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setTextSource, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BD1510, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, self, {a1, a2, a3}); }
inline s32 strstr(Word a1, Word a2) { return callVia<s32>(k3_00BF9440, game::exe::fn::other::strstr, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 NativeString_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00426060, game::exe::fn::other::BSP_NativeString_CopyConstruct, self, {a1}); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return callVia<s32>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline s32 GuiManager_GetOrCreate(Word self) { return callVia<s32>(k3_004C12B0, game::exe::fn::gui::managerOf, self); }
inline s32 WideString_ConstructFromCString(Word self, Word a1) { return callVia<s32>(k3_004C5E60, game::exe::fn::other::BSP_WideString_ConstructFromCString, self, {a1}); }
inline s32 FrontEndFrame_SetTitle(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::frontEndFrame::setTitle, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
template <class... A> s32 CreditsScreen_FormatWide(A... a) { return callVia<s32>(k3_0052D1E0, game::exe::fn::other::BSP_CreditsScreen_FormatWide, 0, {Word(a)...}); }
inline Object_11* function_52D290(Word self, Word a1) { return callVia<Object_11*>(k3_0052D290, game::exe::fn::menu::fn_52D290, self, {a1}); }
inline s32 WideString_ConstructFromWide(Word self, Word a1) { return callVia<s32>(k3_0052E0F0, game::exe::fn::other::BSP_WideString_ConstructFromWide_0052e0f0, self, {a1}); }
inline s32 CreditsScreen_PushWidget(Word self, Word a1) { return callVia<s32>(k3_0052ED20, game::exe::fn::hud::BSP_CreditsScreen_PushWidget, self, {a1}); }
inline s32 MainMenuCommandBar_Rebuild(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15) { return callVia<s32>(k3_0054B530, game::exe::fn::hud::BSP_MainMenuCommandBar_Rebuild, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15}); }
}
}
