#pragma once
#include "h672660_types.h"

namespace game::h672660 {
constexpr u32 kTable_HudSupportManagerScreen = 0xCF6B44;   // table of functions
constexpr u32 kTable_HudSupportManagerScreen_ = 0xCF6544;   // table of functions
constexpr u32 kTable_ObserverHandle = 0xCE74FC;   // table of functions
constexpr u32 kTable_TargetObserver = 0xCE3C8C;   // table of functions
inline s32& g_CE2220 = global<s32>(0xCE2220);
namespace exe {
inline s32 GuiManager_RemoveAndDestroyPage(Word self, Word a1) { return call<s32>(0xAA31F0, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline GuiManager* GuiManager_GetOrCreate(Word self) { return call<GuiManager*>(0x4C12B0, self); }
inline s32 FrontEndScreen_Destruct(Word self) { return call<s32>(0x4F71A0, self); }
inline s32 STL_MissionScalarTree_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x58B000, self, {a1, a2, a3, a4, a5}); }
inline s32 function_654650(Word self) { return call<s32>(0x654650, self); }
inline s32 function_659850(Word self, Word a1) { return call<s32>(0x659850, self, {a1}); }
inline s32 function_663370(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x663370, self, {a1, a2, a3, a4, a5}); }
inline s32 function_6641B0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x6641B0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_6647B0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x6647B0, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_List_ClearNested(Word self) { return call<s32>(0x665210, self); }
inline s32 function_66DBC0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x66DBC0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_66FDD0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x66FDD0, self, {a1, a2, a3, a4, a5}); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline s32 CallbackOwner_Destroy(Word self) { return call<s32>(0x695870, self); }
}
}
