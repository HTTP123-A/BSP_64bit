#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "ha40110_types.h"

namespace game::ha40110 {
inline u32& g_onSystemUi = global<u32>(0xF8ABEC);
inline u32& g_onStorageChange = global<u32>(0xF8ABF0);
inline Ref<Object>& g_F8A2FC = global<Ref<Object>>(0xF8A2FC);
constexpr u32 kEmptyText = 0xF8ABF4, kEmptyWideText = 0xF8ABF8;
constexpr u32 kText_NotifyGet = 0xD24248;   // " ...   NotifyGet %x %x"
constexpr u32 kText_ConnectionChanged = 0xD2422C;   // "XN_LIVE_CONNECTIONCHANGED"
constexpr u32 kText_LinkStateChanged = 0xD24204;   // "__ONLINE__ XN_LIVE_LINK_STATE_CHANGED"
constexpr u32 kText_ContentInstalled = 0xD241E0;   // "DLC: downloaded content installed"
constexpr u32 kText_setup_exe = 0xD241D4;   // "\\setup.exe"
constexpr u32 kText_update_exe = 0xD241C8;   // "update.exe"
namespace exe {
template <class... A> s32 log(A... words) { return call<s32>(0x4254B0, 0, {Word(words)...}); }
inline u32 XNotifyCreateListener(Word a1, Word a2) { return call<u32>(0xA4D5B4, 0, {a1, a2}); }
inline s32 XNotifyGetNext(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xA4D5AE, 0, {a1, a2, a3, a4}); }
inline s32 XInviteGetAcceptedInfo(Word a1, Word a2) { return call<s32>(0xA4D5A8, 0, {a1, a2}); }
inline s32 XLiveUpdateSystem(Word a1) { return call<s32>(0xA4D5A2, 0, {a1}); }
inline s32 XLiveManager_PollSigninDebounce_Provisional(Word self) { return call<s32>(0xA3F3E0, self); }
inline s32 XLiveManager_ToggleSigninDebounce_Provisional(Word self) { return callVia<s32>(k3_00A3F440, 0xA3F440, self); }
inline s32 XLiveManager_RefreshProfileName_Provisional(Word self, Word a1) { return callVia<s32>(k3_00A3E600, 0xA3E600, self, {a1}); }
inline s32 XLiveSystem_GetTitleUpdatePath(Word self, Word a1) { return call<s32>(0xA3FF20, self, {a1}); }
inline s32 XLiveSystem_GetSystemUpdatePath(Word self, Word a1) { return callVia<s32>(k3_00A3FDE0, 0xA3FDE0, self, {a1}); }
inline s32 XLiveSystem_LaunchUpdate(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A3E560, 0xA3E560, self, {a1, a2}); }
inline s32 XLiveSystem_PumpAchievements(Word self, Word a1) { return call<s32>(0xA3FA70, self, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 WideString_ConstructFromCString(Word self, Word a1) { return call<s32>(0x4C5E60, self, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline s32 Sleep(Word milliseconds) { return call<s32>(imported(0xCE2230), 0, {milliseconds}); }
inline s32 exit(Word code) { return call<s32>(0xBFBDBB, 0, {code}); }
}
}
