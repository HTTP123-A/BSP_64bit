// xscene71d2a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene71d2a0e_types.h"

namespace game::xscene71d2a0e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kTable_DirectorPathObject = game::exe::var::rdata::rdata_CFDB24;   // table of functions
constexpr u32 kTable_DirectorPathObject_ = game::exe::var::rdata::rdata_CFDB10;   // table of functions
constexpr u32 kTable_RefHolderDB04 = game::exe::var::rdata::rdata_CFDB04;   // table of functions
constexpr u32 kTable_SessionMessage95 = game::exe::var::rdata::rdata_CFDA14;   // table of functions
constexpr u32 kText_followMode = game::exe::var::text::followMode;   // "followMode"
constexpr u32 kText_startMode = game::exe::var::text::startMode;   // "startMode"
inline u16& g_E19B98 = global<u16>(game::exe::var::data::data_E19B98);
inline u16& g_E19B9A = global<u16>(game::exe::var::data::data_E19B9A);
inline s32& g_E19B9C = global<s32>(game::exe::var::data::data_E19B9C);
inline float& g_E19BA0 = global<float>(game::exe::var::data::data_E19BA0);
inline float& g_E19BA4 = global<float>(game::exe::var::data::data_E19BA4);
inline float& g_E19BA8 = global<float>(game::exe::var::data::data_E19BA8);
inline float& g_E19BAC = global<float>(game::exe::var::data::data_E19BAC);
inline u8& g_E19BB0 = global<u8>(game::exe::var::data::data_E19BB0);
inline float& g_F87574 = global<float>(game::exe::var::nowhere);
inline float& g_F87578 = global<float>(game::exe::var::data::data_F87578);
inline float& g_F8757C = global<float>(game::exe::var::data::data_F8757C);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 STL_CheckedVector12_Size(Word self) { return callVia<s32>(k3_00415290, game::exe::fn::other::STL_CheckedVector12_Size_00415290, self); }
inline s32 STL_Vector12_MoveForward(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00419330, game::exe::fn::other::STL_Vector12_MoveForward_00419330, 0, {a1, a2, a3}); }
inline s32 STL_Vector12_MoveForwardDispatch(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0041C4D0, game::exe::fn::other::STL_Vector12_MoveForwardDispatch_0041C4D0, 0, {a1, a2, a3}); }
inline bool STL_Vector12_Buy(Word self, Word a1) { return callVia<bool>(k3_00420540, game::exe::fn::other::STL_Vector12_Buy_00420540, self, {a1}); }
inline s32 function_585E70(Word self) { return callVia<s32>(k3_00585E70, game::exe::fn::scene::fn_585E70, self); }
inline s32 function_71F0B0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0071F0B0, game::exe::fn::other::fn_71F0B0, self, {a1, a2, a3}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077C2A0, game::exe::fn::message::sendToHost, self, {a1, a2, a3}); }
}
}
