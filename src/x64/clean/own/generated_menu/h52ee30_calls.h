#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h52ee30_types.h"

namespace game::h52ee30 {
constexpr u32 kText_FE_main_credits = 0xCED1C8;   // "FE.main_credits"
constexpr u32 kText_Icon = 0xCED1BC;   // "_Icon"
constexpr u32 kText_globals_back = 0xCEB3A8;   // "globals.back"
inline Ref<MainMenuCommandBar>& g_E1930C = global<Ref<MainMenuCommandBar>>(0xE1930C);
inline Ref<Object_4>& g_E198AC = global<Ref<Object_4>>(0xE198AC);
namespace exe {
inline s32 SoundStream_RequestFadeIn(Word self) { return callVia<s32>(k3_00A85C20, 0xA85C20, self); }
inline s32 SoundStream_Start(Word self, Word a1) { return callVia<s32>(k3_00A867B0, 0xA867B0, self, {a1}); }
inline s32 SoundStream_RequestStop(Word self) { return call<s32>(0xA86F40, self); }
inline SoundStream* SoundStream_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<SoundStream*>(k3_00A877D0, 0xA877D0, self, {a1, a2, a3}); }
inline s32 function_AA33A0(Word self, Word a1) { return callVia<s32>(k3_00AA33A0, 0xAA33A0, self, {a1}); }
inline Object_10* GuiWidget_GetSize(Word self) { return call<Object_10*>(0xAA6740, self); }
inline float* GuiWidget_GetResolvedPosition(Word self, Word a1) { return call<float*>(0xAA6750, self, {a1}); }
inline s32 GuiWidget_SetLocalY(Word self, Word a1) { return call<s32>(0xAA78F0, self, {a1}); }
inline GuiWidget* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<GuiWidget*>(0xAA7E00, self, {a1, a2}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return call<s32>(0xAA8240, self, {a1}); }
inline GuiText* GuiWidget_CloneSubtree(Word self, Word a1) { return call<GuiText*>(0xAAB4C0, self, {a1}); }
inline s32 GuiText_SubmitUtf16(Word self, Word a1) { return call<s32>(0xAB6AB0, self, {a1}); }
inline float TextContext_GetNormalizedTextHeight(Word self) { return callFloat(0xAB6BD0, self); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0xABAED0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD1510, self, {a1, a2, a3}); }
inline s32 strstr(Word a1, Word a2) { return call<s32>(0xBF9440, 0, {a1, a2}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 NativeString_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00426060, 0x426060, self, {a1}); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return call<s32>(0x4261A0, self, {a1, a2}); }
inline s32 GuiManager_GetOrCreate(Word self) { return call<s32>(0x4C12B0, self); }
inline s32 WideString_ConstructFromCString(Word self, Word a1) { return call<s32>(0x4C5E60, self, {a1}); }
inline s32 FrontEndFrame_SetTitle(Word self, Word ebx_) { return callWith<s32>(0x5189B0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
template <class... A> s32 CreditsScreen_FormatWide(A... a) { return callVia<s32>(k3_0052D1E0, 0x52D1E0, 0, {Word(a)...}); }
inline Object_11* function_52D290(Word self, Word a1) { return callVia<Object_11*>(k3_0052D290, 0x52D290, self, {a1}); }
inline s32 WideString_ConstructFromWide(Word self, Word a1) { return callVia<s32>(k3_0052E0F0, 0x52E0F0, self, {a1}); }
inline s32 CreditsScreen_PushWidget(Word self, Word a1) { return call<s32>(0x52ED20, self, {a1}); }
inline s32 MainMenuCommandBar_Rebuild(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15) { return call<s32>(0x54B530, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15}); }
}
}
