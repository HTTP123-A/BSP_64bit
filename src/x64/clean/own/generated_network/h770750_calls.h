#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h770750_types.h"

namespace game::h770750 {
constexpr u32 kTable_Session = 0xD03124;   // table of functions
constexpr u32 kText_notsurrender = 0xD03A5C;   // "notsurrender"
constexpr u32 kText_surrender = 0xD03A6C;   // "surrender"
inline s32& g_E188A8 = global<s32>(0xE188A8);
inline Ref<WarningManager>& g_F8A0C4 = global<Ref<WarningManager>>(0xF8A0C4);
namespace exe {
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 SessionTransport_BroadcastExcept(Word self, Word a1, Word a2) { return callVia<s32>(k3_00784790, 0x784790, self, {a1, a2}); }
inline s32 WarningManager_DispatchPlayerChannel(Word self, Word a1, Word a2) { return callVia<s32>(k3_00985920, 0x985920, self, {a1, a2}); }
}
}
