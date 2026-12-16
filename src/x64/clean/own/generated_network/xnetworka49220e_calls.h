// xnetworka49220e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetworka49220e_types.h"

namespace game::xnetworka49220e {
constexpr u32 kImport_CloseHandle = 0xCE225C;   // import
constexpr u32 kImport_GetTickCount = 0xCE22AC;   // import
inline Ref<Object_10>& g_F8A2FC = global<Ref<Object_10>>(0xF8A2FC);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(0xF8ABE8);
inline Ref<Platform>& g_109CF04 = global<Ref<Platform>>(0x109CF04);
namespace exe {
inline bool XenonSystemManager_HasSelectedUser(Word self) { return callVia<bool>(k3_00A3E510, 0xA3E510, self); }
inline s32 XenonSystemManager_GetSlotState8C(Word self, Word a1) { return callVia<s32>(k3_00A3E530, 0xA3E530, self, {a1}); }
inline s32 XenonSystemManager_GetActiveUserSlot(Word self) { return callVia<s32>(k3_00A3EAC0, 0xA3EAC0, self); }
inline s32 XenonSystemManager_GetSelectedSignInState(Word self) { return callVia<s32>(k3_00A3EAD0, 0xA3EAD0, self); }
inline bool XenonSystemManager_GetCommunicationPrivilege(Word self, Word a1) { return callVia<bool>(k3_00A3EB30, 0xA3EB30, self, {a1}); }
inline s32 XLiveVoice_ApplyMuteListToRemoteTalkers(Word self) { return callVia<s32>(k3_00A48F60, 0xA48F60, self); }
inline s32 XLiveVoice_UnregisterAllRemoteTalkers(Word self) { return callVia<s32>(k3_00A49070, 0xA49070, self); }
inline s32 XLiveVoice_ApplyTalkerPriority(Word self, Word a1) { return callVia<s32>(k3_00A49110, 0xA49110, self, {a1}); }
inline s32 XLiveVoice_Shutdown(Word self) { return callVia<s32>(k3_00A49270, 0xA49270, self); }
inline s32 XLiveVoice_RegisterActiveLocalTalker(Word self) { return callVia<s32>(k3_00A492D0, 0xA492D0, self); }
inline s32 XLiveVoice_FindRemoteTalker(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A49340, 0xA49340, self, {a1, a2, a3}); }
inline s32 XNotifyGetNext(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xA4D5AE, 0, {a1, a2, a3, a4}); }
inline s32 XNotifyCreateListener(Word a1, Word a2) { return call<s32>(0xA4D5B4, 0, {a1, a2}); }
inline s32 XHVCreateEngine(Word a1, Word a2, Word a3) { return call<s32>(0xA4D5F0, 0, {a1, a2, a3}); }
inline s32 Platform_GetWindow_Provisional(Word self) { return call<s32>(0xBEC230, self); }
inline Object_2* operator_new(Word a1) { return call<Object_2*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
}
}
