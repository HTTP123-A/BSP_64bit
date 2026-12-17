// xnetwork7bd240e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork7bd240e_types.h"

namespace game::xnetwork7bd240e {
constexpr u32 kTable_PlaneSquadron = game::exe::vtable::LeaveMapMessage;   // table of functions
constexpr u32 kTable_SessionMessage = game::exe::var::rdata::rdata_D08740;   // table of functions
constexpr u32 kTable_SessionMessage_ = game::exe::var::rdata::rdata_CFDB90;   // table of functions
constexpr u32 kTable_SessionMessage__ = game::exe::var::rdata::rdata_D086F4;   // table of functions
constexpr u32 kTable_SessionMessage___ = game::exe::var::planes::turnMessage;   // table of functions
constexpr u32 kText__1v = game::exe::var::rdata::rdata_D02E0C;   // " 1v"
constexpr u32 kText_pyv = game::exe::var::text::pyv;   // "pyv"
inline Ref<Object_12>& g_E188A8 = global<Ref<Object_12>>(game::exe::var::theGame);
inline u8& g_F87151 = global<u8>(game::exe::var::data::data_F87151);
inline float& g_F87574 = global<float>(game::exe::var::nowhere);
inline float& g_F87578 = global<float>(game::exe::var::data::data_F87578);
inline float& g_F8757C = global<float>(game::exe::var::data::data_F8757C);
inline s32& g_F876B0 = global<s32>(game::exe::var::stepNumber);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 BitCursor_ReadUnsignedByte(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428C70, game::exe::fn::other::BSP_BitCursor_ReadUnsignedByte, self, {a1, a2}); }
inline s32 BitCursor_ReadUnsignedDword(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428D10, game::exe::fn::other::BSP_BitCursor_ReadUnsignedDword, self, {a1, a2}); }
inline s32 BitCursor_ReadBoolean(Word self, Word a1) { return callVia<s32>(k3_00428D70, game::exe::fn::other::BSP_BitCursor_ReadBoolean, self, {a1}); }
inline s32 BitCursor_ReadNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004293F0, game::exe::fn::reader::float32, self, {a1, a2, a3, a4, a5}); }
inline s32 Matrix_ExtractNormalizedBasisAngles(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0042D2E0, game::exe::fn::matrix::extractNormalizedBasisAngles, self, edx_, {a1, a2}); }
inline Object_16* GameTuning_GetSingleton(Word self) { return callVia<Object_16*>(k3_0042E740, game::exe::fn::settings::tuning, self); }
inline s32 CommandTargetDescriptor_Init(Word self) { return callVia<s32>(k3_00721070, game::exe::fn::ai::BSP_CommandTargetDescriptor_Init, self); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 SessionMessage_ReadExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B4C0, game::exe::fn::message::readHeader, self, {a1}); }
inline s32 NetEntityCreateMessage_Destruct(Word self) { return callVia<s32>(k3_007668E0, game::exe::fn::other::BSP_NetEntityCreateMessage_Destruct, self); }
inline s32 NetEntityCreateMessage_ConstructForRead(Word self) { return callVia<s32>(k3_00766F60, game::exe::fn::other::BSP_NetEntityCreateMessage_ConstructForRead, self); }
inline s32 NetEntityCreateMessage_Construct(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00766FC0, game::exe::fn::other::BSP_NetEntityCreateMessage_Construct, self, {a1, a2, a3, a4}); }
inline s32 Session_SendMessageToHost(Word self, Word a1) { return callVia<s32>(k3_00779F90, game::exe::fn::network::BSP_Session_SendMessageToHost, self, {a1}); }
inline s32 PlaneStateRecord_Copy(Word self, Word a1) { return callVia<s32>(k3_007BAA80, game::exe::fn::planes::BSP_PlaneStateRecord_Copy, self, {a1}); }
inline SessionMessage* SessionMessage_PLANE_SYNC_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15, Word a16, Word a17, Word a18, Word a19, Word a20, Word a21, Word a22, Word a23, Word a24, Word a25) { return callVia<SessionMessage*>(k3_007BDD30, game::exe::fn::planes::BSP_SessionMessage_PLANE_SYNC_Construct, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25}); }
inline Object_10* PlaneStateRecord_GetOrCreate(Word a1) { return callVia<Object_10*>(k3_007C2810, game::exe::fn::planes::recordOf, 0, {a1}); }
inline u8 function_7D7A80(Word self) { return callVia<u8>(k3_007D7A80, game::exe::fn::shared::fn_7D7A80, self); }
inline s32 PlaneFlightController_WriteStateRecord(Word self, Word a1) { return callVia<s32>(k3_007D8330, game::exe::fn::render::BSP_PlaneFlightController_WriteStateRecord, self, {a1}); }
}
}
