// xnetwork562e60e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork562e60e_types.h"

namespace game::xnetwork562e60e {
constexpr u32 kTable_BriefingScreen = 0xCEB0FC;   // table of functions
constexpr u32 kTable_BriefingScreen_ = 0xCEB110;   // table of functions
constexpr u32 kTable_LeaderboardsScreen = 0xCEE9CC;   // table of functions
constexpr u32 kTable_LeaderboardsScreen_ = 0xCEE998;   // table of functions
constexpr u32 kText__4V = 0xCEE9B8;   // " 4V"
inline Ref<Object_9>& g_E19468 = global<Ref<Object_9>>(0xE19468);
inline s32& g_E1946C = global<s32>(0xE1946C);
namespace exe {
inline s32 GuiListbox_SetListener(Word self, Word a1) { return callVia<s32>(k3_00A9AC40, 0xA9AC40, self, {a1}); }
inline s32 GuiListbox_ClearRows(Word self) { return callVia<s32>(k3_00A9BEC0, 0xA9BEC0, self); }
inline u32 GuiListbox_GetSelectedIndex(Word self) { return call<u32>(0xA9C920, self); }
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return call<s32>(0xAA31F0, self, {a1}); }
inline s32 GuiText_SetEllipsizedSource(Word self, Word ebx_, Word a1, Word a2, Word a3) { return callWith<s32>(0xABB000, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 function_4B5800(Word self) { return call<s32>(0x4B5800, self); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline s32 function_4CC7A0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_004CC7A0, 0x4CC7A0, 0, {a1, a2, a3}); }
inline s32 function_4CE1E0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_004CE1E0, 0x4CE1E0, 0, {a1, a2, a3}); }
inline s32 function_4D0B80(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_004D0B80, 0x4D0B80, self, edx_, {a1, a2}); }
inline bool function_4D19C0(Word self, Word a1) { return callVia<bool>(k3_004D19C0, 0x4D19C0, self, {a1}); }
inline s32 function_4D4580(Word self, Word a1, Word a2) { return callVia<s32>(k3_004D4580, 0x4D4580, self, {a1, a2}); }
inline s32 function_4D6790(Word self, Word a1) { return call<s32>(0x4D6790, self, {a1}); }
inline s32 STL_LocalisedEntryVector_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4D6EA0, self, {a1, a2, a3, a4, a5}); }
inline s32 FrontEndScreen_Construct(Word self) { return call<s32>(0x4F7180, self); }
inline s32 FrontEndScreen_Destruct(Word self) { return call<s32>(0x4F71A0, self); }
inline LeaderboardRow* function_561250(Word self) { return callVia<LeaderboardRow*>(k3_00561250, 0x561250, self); }
inline s32 LeaderboardRow_Destroy(Word self) { return callVia<s32>(k3_005617C0, 0x5617C0, self); }
inline s32 LeaderboardRow_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00562490, 0x562490, self, {a1}); }
inline s32 LeaderboardRow_Assign(Word self, Word a1) { return callVia<s32>(k3_005625A0, 0x5625A0, self, {a1}); }
inline LeaderboardRow* function_562B10(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<LeaderboardRow*>(0x562B10, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_562BA0() { return callVia<s32>(k3_00562BA0, 0x562BA0, 0); }
inline s32 function_562C50(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00562C50, 0x562C50, 0, {a1, a2, a3}); }
inline s32 function_562C80(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x562C80, self, edx_, {a1, a2, a3, a4}); }
inline s32 TMPL_LeaderboardRow_CopyBackward(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00562E60, 0x562E60, 0, {a1, a2, a3}); }
inline LeaderboardRow* function_562EE0(Word self, Word a1, Word a2, Word a3) { return callVia<LeaderboardRow*>(k3_00562EE0, 0x562EE0, self, {a1, a2, a3}); }
inline s32 function_562F20(Word a1, Word a2) { return callVia<s32>(k3_00562F20, 0x562F20, 0, {a1, a2}); }
inline s32 function_563040(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x563040, self, {a1, a2, a3}); }
inline LeaderboardRow* function_563070(Word self, Word a1, Word a2, Word a3) { return call<LeaderboardRow*>(0x563070, self, {a1, a2, a3}); }
inline s32 function_563500(Word self) { return callVia<s32>(k3_00563500, 0x563500, self); }
inline s32 MultiMenu_SetLimboState(Word self, Word a1) { return call<s32>(0x5635F0, self, {a1}); }
inline s32 GuiScroller_Construct(Word self) { return callVia<s32>(k3_00683610, 0x683610, self); }
}
}
