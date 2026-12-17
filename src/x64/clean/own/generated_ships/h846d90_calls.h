#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h846d90_types.h"

namespace game::h846d90 {
constexpr u32 kTable_SessionMessageA9 = game::exe::var::rdata::rdata_CF6500;   // table of functions
constexpr u32 kTable_SessionMessageRoot = game::exe::vtable::Message;   // table of functions
inline Ref<WarningManager>& g_F8A0C4 = global<Ref<WarningManager>>(game::exe::var::missionEvents);
namespace exe {
inline s32 LegacySboString_AssignSubstring(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00408120, game::exe::fn::other::BSP_LegacySboString_AssignSubstring, self, {a1, a2, a3}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 SessionOwner_BroadcastMessage(Word self, Word a1, Word a2) { return callVia<s32>(k3_0077C7B0, game::exe::fn::unit::sendToOthers, self, {a1, a2}); }
inline s32 Shipyard_CountAvailableOfClass(Word self, Word a1) { return callVia<s32>(k3_00844610, game::exe::fn::ships::BSP_Shipyard_CountAvailableOfClass, self, {a1}); }
inline s32 Shipyard_FindFreeLiveHangar(Word self) { return callVia<s32>(k3_00844CE0, game::exe::fn::ships::BSP_Shipyard_FindFreeLiveHangar, self); }
inline s32 Shipyard_CreateLaunchedUnit(Word self, Word a1) { return callVia<s32>(k3_00844FC0, game::exe::fn::ships::BSP_Shipyard_CreateLaunchedUnit, self, {a1}); }
inline s32 WarningManager_DispatchStockChannel(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00984EB0, game::exe::fn::planes::warnOfStock, self, {a1, a2, a3}); }
}
}
