#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h5d43c0_types.h"

namespace game::h5d43c0 {
constexpr u32 kFunction_PromptResult_LeaveMultiMenu = 0x5D3410;
constexpr u32 kFunction_PromptResult_SetQuitFlag = 0x5D3430;
constexpr u32 kFunction_PromptResult_Surrender = 0x5D36B0;
constexpr u32 kText_globals_areyousureexit = 0xCF1DF4;   // "|.\n|globals.areyousureexit"
constexpr u32 kText_globals_areyousurequit = 0xCF1E40;   // "globals.areyousurequit"
constexpr u32 kText_globals_exitprogram = 0xCF1E28;   // "globals.exitprogram|.\n|"
constexpr u32 kText_globals_quit = 0xCF1E58;   // "globals.quit|.\n|"
constexpr u32 kText_globals_willendsession = 0xCF1E10;   // "globals.willendsession"
constexpr u32 kText_globals_willendsession_ = 0xCE7B80;   // "globals.willendsession|.\n|"
constexpr u32 kText_ingame_pause_surrender_yesno = 0xCF1E6C;   // "ingame.pause_surrender_yesno"
inline Ref<u8>& g_E0889C = global<Ref<u8>>(0xE0889C);
inline s32& g_E088A0 = global<s32>(0xE088A0);
inline s32& g_E088A4 = global<s32>(0xE088A4);
inline s32& g_E088A8 = global<s32>(0xE088A8);
inline s32& g_E088AC = global<s32>(0xE088AC);
inline s32& g_E088B0 = global<s32>(0xE088B0);
inline s32& g_E088B4 = global<s32>(0xE088B4);
inline s32& g_E088B8 = global<s32>(0xE088B8);
inline s32& g_E088BC = global<s32>(0xE088BC);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline u8& g_E19549 = global<u8>(0xE19549);
inline u8& g_E1954A = global<u8>(0xE1954A);
inline s32& g_E19550 = global<s32>(0xE19550);
inline s32& g_E19650 = global<s32>(0xE19650);
inline Ref<MultiMenu>& g_E198B4 = global<Ref<MultiMenu>>(0xE198B4);
inline Ref<Object_12>& g_E198B8 = global<Ref<Object_12>>(0xE198B8);
inline Ref<Object_4>& g_E198C4 = global<Ref<Object_4>>(0xE198C4);
namespace exe {
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, 0x41DD20, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline bool NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<bool>(k3_00425850, 0x425850, self, {a1}); }
inline MenuPromptScreen* MenuPromptScreen_GetSingleton(Word self) { return call<MenuPromptScreen*>(0x425D10, self); }
inline s32 NativeString_Append(Word self, Word a1) { return callVia<s32>(k3_00425E10, 0x425E10, self, {a1}); }
inline bool Game_SessionLocalSideCheck(Word self) { return callVia<bool>(k3_004BB8A0, 0x4BB8A0, self); }
inline s32 Game_TogglePauseMenu(Word self) { return callVia<s32>(k3_004DB030, 0x4DB030, self); }
inline s32 FrontEndPrompt_FocusLastNavigation(Word self) { return call<s32>(0x530C20, self); }
inline s32 MenuPromptScreen_Raise(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11) { return callVia<s32>(k3_00531B00, 0x531B00, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11}); }
inline s32 HudPauseMultiScreen_BuildMenuRows(Word self, Word edx_) { return callRegisters<s32>(0x5D39A0, self, edx_); }
inline s32 HudPauseScreen_ShowPage(Word self, Word a1, Word a2) { return callVia<s32>(k3_005FD890, 0x5FD890, self, {a1, a2}); }
inline s32 HudPauseScreen_BuildHintList(Word self) { return callVia<s32>(k3_00601200, 0x601200, self); }
inline s32 MultiMenu_PushRequestInterfaceLogged(Word self, Word a1) { return callVia<s32>(k3_00688AD0, 0x688AD0, self, {a1}); }
inline s32 Session_RequestPlayerSurrender(Word self, Word a1, Word a2) { return callVia<s32>(k3_00771F20, 0x771F20, self, {a1, a2}); }
}
}
