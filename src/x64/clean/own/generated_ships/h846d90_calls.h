#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h846d90_types.h"

namespace game::h846d90 {
constexpr u32 kTable_SessionMessageA9 = 0xCF6500;   // table of functions
constexpr u32 kTable_SessionMessageRoot = 0xCE4974;   // table of functions
inline Ref<WarningManager>& g_F8A0C4 = global<Ref<WarningManager>>(0xF8A0C4);
namespace exe {
inline s32 LegacySboString_AssignSubstring(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00408120, 0x408120, self, {a1, a2, a3}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 SessionOwner_BroadcastMessage(Word self, Word a1, Word a2) { return callVia<s32>(k3_0077C7B0, 0x77C7B0, self, {a1, a2}); }
inline s32 Shipyard_CountAvailableOfClass(Word self, Word a1) { return call<s32>(0x844610, self, {a1}); }
inline s32 Shipyard_FindFreeLiveHangar(Word self) { return callVia<s32>(k3_00844CE0, 0x844CE0, self); }
inline s32 Shipyard_CreateLaunchedUnit(Word self, Word a1) { return call<s32>(0x844FC0, self, {a1}); }
inline s32 WarningManager_DispatchStockChannel(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x984EB0, self, {a1, a2, a3}); }
}
}
