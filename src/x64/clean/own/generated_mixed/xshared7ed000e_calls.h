// xshared7ed000e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared7ed000e_types.h"

namespace game::xshared7ed000e {
constexpr u32 kTable_Recon = game::exe::vtable::UnitReportA;   // table of functions
constexpr u32 kTable_ReconDetectionRecord = game::exe::vtable::Sighting;   // table of functions
constexpr u32 kTable_SessionMessage = game::exe::var::rdata::rdata_D08740;   // table of functions
inline u8& g_F87455 = global<u8>(game::exe::var::mission::rewritesCheckpoint);
inline s32& g_F87458 = global<s32>(game::exe::var::mission::whenDone);
inline float& g_F874CC = global<float>(game::exe::var::units::defaultColour);
inline float& g_F874D0 = global<float>(game::exe::var::data::data_F874D0);
inline float& g_F874D4 = global<float>(game::exe::var::data::data_F874D4);
inline float& g_F874D8 = global<float>(game::exe::var::data::data_F874D8);
inline u8& g_F874DC = global<u8>(game::exe::var::data::data_F874DC);
inline Ref<Object_8>& g_109CECC = global<Ref<Object_8>>(game::exe::var::mission::storage);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 ProfileManager_GetSingleton(Word self) { return callVia<s32>(k3_00425C20, game::exe::fn::mission::checkpoints, self); }
inline s32 BitCursor_WriteSignedDwordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429090, game::exe::fn::other::BSP_BitCursor_WriteSignedDwordBits, self, {a1, a2}); }
inline s32 ProfileManager_ClearCheckpointAndRewrite() { return callVia<s32>(k3_00437C70, game::exe::fn::mission::clearCheckpoint, 0); }
inline s32 ObserverLink_DestroyBase(Word self) { return callVia<s32>(k3_004B7EF0, game::exe::fn::mission::endLink, self); }
inline s32 SessionMessage_WriteExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B480, game::exe::fn::network::BSP_SessionMessage_WriteExtendedHeader, self, {a1}); }
inline s32 NetEntityCreateMessage_Destruct(Word self) { return callVia<s32>(k3_007668E0, game::exe::fn::other::BSP_NetEntityCreateMessage_Destruct, self); }
inline Object_10* function_7F8980(Word self, Word a1, Word a2) { return callVia<Object_10*>(k3_007F8980, game::exe::fn::save::fn_7F8980, self, {a1, a2}); }
inline s32 ReconList_Clear(Word self) { return callVia<s32>(k3_008042B0, game::exe::fn::other::BSP_ReconList_Clear, self); }
inline s32 EntityPath_Destruct(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::other::BSP_EntityPath_Destruct, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
}
}
