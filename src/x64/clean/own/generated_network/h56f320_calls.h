#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h56f320_types.h"

namespace game::h56f320 {
constexpr u32 kText_globals_no_server_found = 0xCEF040;   // "globals.no_server_found"
constexpr u32 kText_gui_radarshots = 0xCEF0A0;   // "gui/radarshots/"
constexpr u32 kText_scn = 0xCE7888;   // ".scn"
inline s32& g_E086C0 = global<s32>(0xE086C0);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline Ref<Missions>& g_E198AC = global<Ref<Missions>>(0xE198AC);
namespace exe {
inline Vec3* GuiWidget_GetResolvedPosition(Word self, Word a1) { return call<Vec3*>(0xAA6750, self, {a1}); }
inline s32 GuiText_SetLocalisedCString(Word self, Word text, Word resolve) { return call<s32>(0xABBE50, self, {text, resolve}); }
inline s32 strstr(Word a1, Word a2) { return call<s32>(0xBF9440, 0, {a1, a2}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline String* NativeString_ConstructPrefixedHeader(Word self, Word prefix, Word text) { return callRegisters<String*>(0x43C130, self, prefix, {text}); }
inline s32 NativeString_ReverseFindHeader(Word self, Word a1, Word a2) { return callVia<s32>(k3_00467CF0, 0x467CF0, self, {a1, a2}); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return call<String*>(0x469840, self, {a1, a2, a3}); }
inline s32 FrontEndScreen_Register(Word self) { return call<s32>(0x4F71D0, self); }
inline s32 MultiSessionBrowserScreen_BuildCreateOptions(Word self) { return call<s32>(0x5684D0, self); }
inline s32 MultiSessionBrowserScreen_BuildFilterRows(Word self) { return callVia<s32>(k3_0056D9A0, 0x56D9A0, self); }
}
}
