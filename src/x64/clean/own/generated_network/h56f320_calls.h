#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h56f320_types.h"

namespace game::h56f320 {
constexpr u32 kText_globals_no_server_found = game::exe::var::text::globals_no_server_found;   // "globals.no_server_found"
constexpr u32 kText_gui_radarshots = game::exe::var::text::gui_radarshots;   // "gui/radarshots/"
constexpr u32 kText_scn = game::exe::var::text::scn;   // ".scn"
inline s32& g_E086C0 = global<s32>(game::exe::var::data::data_E086C0);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline Ref<Missions>& g_E198AC = global<Ref<Missions>>(game::exe::var::menus::main);
namespace exe {
inline Vec3* GuiWidget_GetResolvedPosition(Word self, Word a1) { return callVia<Vec3*>(k3_00AA6750, game::exe::fn::widget::place, self, {a1}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word text, Word resolve) { return callVia<s32>(k3_00ABBE50, game::exe::fn::widget::setText, self, {text, resolve}); }
inline s32 strstr(Word a1, Word a2) { return callVia<s32>(k3_00BF9440, game::exe::fn::other::strstr, 0, {a1, a2}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline String* NativeString_ConstructPrefixedHeader(Word self, Word prefix, Word text) { return callRegistersVia<String*>(k3_0043C130, game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, self, prefix, {text}); }
inline s32 NativeString_ReverseFindHeader(Word self, Word a1, Word a2) { return callVia<s32>(k3_00467CF0, game::exe::fn::other::BSP_NativeString_ReverseFindHeader, self, {a1, a2}); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return callVia<String*>(k3_00469840, game::exe::fn::other::BSP_NativeString_Substring, self, {a1, a2, a3}); }
inline s32 FrontEndScreen_Register(Word self) { return callVia<s32>(k3_004F71D0, game::exe::fn::weaponGroups::beginScreen, self); }
inline s32 MultiSessionBrowserScreen_BuildCreateOptions(Word self) { return callVia<s32>(k3_005684D0, game::exe::fn::network::BSP_MultiSessionBrowserScreen_BuildCreateOptions, self); }
inline s32 MultiSessionBrowserScreen_BuildFilterRows(Word self) { return callVia<s32>(k3_0056D9A0, game::exe::fn::network::BSP_MultiSessionBrowserScreen_BuildFilterRows, self); }
}
}
