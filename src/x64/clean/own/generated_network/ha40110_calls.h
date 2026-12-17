#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "ha40110_types.h"

namespace game::ha40110 {
inline u32& g_onSystemUi = global<u32>(game::exe::var::data::data_F8ABEC);
inline u32& g_onStorageChange = global<u32>(game::exe::var::data::data_F8ABF0);
inline Ref<Object>& g_F8A2FC = global<Ref<Object>>(game::exe::var::networkSession);
constexpr u32 kEmptyText = game::exe::var::data::data_F8ABF4, kEmptyWideText = game::exe::var::data::data_F8ABF8;
constexpr u32 kText_NotifyGet = game::exe::var::text::NotifyGet_x_x;   // " ...   NotifyGet %x %x"
constexpr u32 kText_ConnectionChanged = game::exe::var::text::XN_LIVE_CONNECTIONCHANGED;   // "XN_LIVE_CONNECTIONCHANGED"
constexpr u32 kText_LinkStateChanged = game::exe::var::text::ONLINE_XN_LIVE_LINK_STATE_CHANGED;   // "__ONLINE__ XN_LIVE_LINK_STATE_CHANGED"
constexpr u32 kText_ContentInstalled = game::exe::var::text::DLC_downloaded_content_installed;   // "DLC: downloaded content installed"
constexpr u32 kText_setup_exe = game::exe::var::text::setup_exe;   // "\\setup.exe"
constexpr u32 kText_update_exe = game::exe::var::text::update_exe;   // "update.exe"
namespace exe {
template <class... A> s32 log(A... words) { return call<s32>(game::exe::fn::planes::complain, 0, {Word(words)...}); }
inline u32 XNotifyCreateListener(Word a1, Word a2) { return callVia<u32>(k3_00A4D5B4, game::exe::fn::other::XNotifyCreateListener, 0, {a1, a2}); }
inline s32 XNotifyGetNext(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00A4D5AE, game::exe::fn::other::XNotifyGetNext, 0, {a1, a2, a3, a4}); }
inline s32 XInviteGetAcceptedInfo(Word a1, Word a2) { return callVia<s32>(k3_00A4D5A8, game::exe::fn::other::XInviteGetAcceptedInfo, 0, {a1, a2}); }
inline s32 XLiveUpdateSystem(Word a1) { return callVia<s32>(k3_00A4D5A2, game::exe::fn::network::XLiveUpdateSystem, 0, {a1}); }
inline s32 XLiveManager_PollSigninDebounce_Provisional(Word self) { return callVia<s32>(k3_00A3F3E0, game::exe::fn::network::BSP_XLiveManager_PollSigninDebounce_Provisional, self); }
inline s32 XLiveManager_ToggleSigninDebounce_Provisional(Word self) { return callVia<s32>(k3_00A3F440, game::exe::fn::network::BSP_XLiveManager_ToggleSigninDebounce_Provisiona, self); }
inline s32 XLiveManager_RefreshProfileName_Provisional(Word self, Word a1) { return callVia<s32>(k3_00A3E600, game::exe::fn::network::BSP_XLiveManager_RefreshProfileName_Provisional, self, {a1}); }
inline s32 XLiveSystem_GetTitleUpdatePath(Word self, Word a1) { return callVia<s32>(k3_00A3FF20, game::exe::fn::network::BSP_XLiveSystem_GetTitleUpdatePath, self, {a1}); }
inline s32 XLiveSystem_GetSystemUpdatePath(Word self, Word a1) { return callVia<s32>(k3_00A3FDE0, game::exe::fn::network::BSP_XLiveSystem_GetSystemUpdatePath, self, {a1}); }
inline s32 XLiveSystem_LaunchUpdate(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A3E560, game::exe::fn::network::BSP_XLiveSystem_LaunchUpdate, self, {a1, a2}); }
inline s32 XLiveSystem_PumpAchievements(Word self, Word a1) { return callVia<s32>(k3_00A3FA70, game::exe::fn::network::BSP_XLiveSystem_PumpAchievements, self, {a1}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 WideString_ConstructFromCString(Word self, Word a1) { return callVia<s32>(k3_004C5E60, game::exe::fn::other::BSP_WideString_ConstructFromCString, self, {a1}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline s32 Sleep(Word milliseconds) { return call<s32>(imported(s32(game::exe::var::import::kernel32_Sleep)), 0, {milliseconds}); }
inline s32 exit(Word code) { return call<s32>(game::exe::fn::other::fn_BFBDBB, 0, {code}); }
}
}
