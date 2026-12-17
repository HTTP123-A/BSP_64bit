// xnetworka49220e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetworka49220e_types.h"

namespace game::xnetworka49220e {
constexpr u32 kImport_CloseHandle = game::exe::var::imports::closeHandle;   // import
constexpr u32 kImport_GetTickCount = game::exe::var::import::kernel32_GetTickCount;   // import
inline Ref<Object_10>& g_F8A2FC = global<Ref<Object_10>>(game::exe::var::networkSession);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(game::exe::var::users);
inline Ref<Platform>& g_109CF04 = global<Ref<Platform>>(game::exe::var::application);
namespace exe {
inline bool XenonSystemManager_HasSelectedUser(Word self) { return callVia<bool>(k3_00A3E510, game::exe::fn::other::BSP_XenonSystemManager_HasSelectedUser, self); }
inline s32 XenonSystemManager_GetSlotState8C(Word self, Word a1) { return callVia<s32>(k3_00A3E530, game::exe::fn::other::BSP_XenonSystemManager_GetSlotState8C, self, {a1}); }
inline s32 XenonSystemManager_GetActiveUserSlot(Word self) { return callVia<s32>(k3_00A3EAC0, game::exe::fn::other::BSP_XenonSystemManager_GetActiveUserSlot, self); }
inline s32 XenonSystemManager_GetSelectedSignInState(Word self) { return callVia<s32>(k3_00A3EAD0, game::exe::fn::other::BSP_XenonSystemManager_GetSelectedSignInState, self); }
inline bool XenonSystemManager_GetCommunicationPrivilege(Word self, Word a1) { return callVia<bool>(k3_00A3EB30, game::exe::fn::other::BSP_XenonSystemManager_GetCommunicationPrivilege, self, {a1}); }
inline s32 XLiveVoice_ApplyMuteListToRemoteTalkers(Word self) { return callVia<s32>(k3_00A48F60, game::exe::fn::sound::BSP_XLiveVoice_ApplyMuteListToRemoteTalkers, self); }
inline s32 XLiveVoice_UnregisterAllRemoteTalkers(Word self) { return callVia<s32>(k3_00A49070, game::exe::fn::sound::BSP_XLiveVoice_UnregisterAllRemoteTalkers, self); }
inline s32 XLiveVoice_ApplyTalkerPriority(Word self, Word a1) { return callVia<s32>(k3_00A49110, game::exe::fn::sound::BSP_XLiveVoice_ApplyTalkerPriority, self, {a1}); }
inline s32 XLiveVoice_Shutdown(Word self) { return callVia<s32>(k3_00A49270, game::exe::fn::sound::BSP_XLiveVoice_Shutdown, self); }
inline s32 XLiveVoice_RegisterActiveLocalTalker(Word self) { return callVia<s32>(k3_00A492D0, game::exe::fn::sound::BSP_XLiveVoice_RegisterActiveLocalTalker, self); }
inline s32 XLiveVoice_FindRemoteTalker(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A49340, game::exe::fn::sound::BSP_XLiveVoice_FindRemoteTalker, self, {a1, a2, a3}); }
inline s32 XNotifyGetNext(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00A4D5AE, game::exe::fn::other::XNotifyGetNext, 0, {a1, a2, a3, a4}); }
inline s32 XNotifyCreateListener(Word a1, Word a2) { return callVia<s32>(k3_00A4D5B4, game::exe::fn::other::XNotifyCreateListener, 0, {a1, a2}); }
inline s32 XHVCreateEngine(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A4D5F0, game::exe::fn::planes::XHVCreateEngine, 0, {a1, a2, a3}); }
inline s32 Platform_GetWindow_Provisional(Word self) { return callVia<s32>(k3_00BEC230, game::exe::fn::application::window, self); }
inline Object_2* operator_new(Word a1) { return call<Object_2*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
}
}
