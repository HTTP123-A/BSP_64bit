// xmenu4b7a80e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu4b7a80e_types.h"

namespace game::xmenu4b7a80e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kText_collectgarbage_collect = 0xCE4DE0;   // "collectgarbage("collect")"
constexpr u32 kText_s_04d = 0xCE756C;   // "%s%04d"
inline s32& g_E08210 = global<s32>(0xE08210);
inline s32& g_E188B8 = global<s32>(0xE188B8);
inline s32& g_E1899C = global<s32>(0xE1899C);
inline s32& g_E18D80 = global<s32>(0xE18D80);
inline s32& g_E19610 = global<s32>(0xE19610);
inline Ref<MultiMenu>& g_E198B4 = global<Ref<MultiMenu>>(0xE198B4);
inline Ref<Object_6>& g_E198B8 = global<Ref<Object_6>>(0xE198B8);
inline Ref<Object_20>& g_F8A2FC = global<Ref<Object_20>>(0xF8A2FC);
inline Ref<Object_9>& g_F8BBF4 = global<Ref<Object_9>>(0xF8BBF4);
namespace exe {
inline s32 SingletonLifetime_Register(Word self, Word a1) { return callVia<s32>(k3_00BD0C30, 0xBD0C30, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 function_BF94C6(Word a1) { return call<s32>(0xBF94C6, 0, {a1}); }
inline SingletonLifetime* SingletonLifetime_GetManager() { return call<SingletonLifetime*>(0x415350, 0); }
inline s32 CutscenePlayer_Destruct(Word self) { return callVia<s32>(k3_0045D930, 0x45D930, self); }
template <class... A> s32 FormatString512(A... a) { return call<s32>(0x4B7F70, 0, {Word(a)...}); }
inline s32 FrontEndFrame_Construct(Word self) { return call<s32>(0x517D10, self); }
inline MultiMenu* MultiMenu_Construct(Word self) { return callVia<MultiMenu*>(k3_006887E0, 0x6887E0, self); }
inline s32 MultiMenu_PushRequestInterfaceLogged(Word self, Word a1) { return callVia<s32>(k3_00688AD0, 0x688AD0, self, {a1}); }
inline s32 MultiMenu_PopRequestInterfaceUpTo(Word self, Word a1) { return callVia<s32>(k3_00688B20, 0x688B20, self, {a1}); }
inline Object_6* OptionsMenu_Construct(Word self) { return call<Object_6*>(0x689800, self); }
inline s32 LuaMachine_RunString(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_006B8AD0, 0x6B8AD0, self, {a1, a2, a3, a4}); }
}
}
