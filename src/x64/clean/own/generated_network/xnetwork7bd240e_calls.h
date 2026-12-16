// xnetwork7bd240e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork7bd240e_types.h"

namespace game::xnetwork7bd240e {
constexpr u32 kTable_PlaneSquadron = 0xD02CE0;   // table of functions
constexpr u32 kTable_SessionMessage = 0xD08740;   // table of functions
constexpr u32 kTable_SessionMessage_ = 0xCFDB90;   // table of functions
constexpr u32 kTable_SessionMessage__ = 0xD086F4;   // table of functions
constexpr u32 kTable_SessionMessage___ = 0xD02F24;   // table of functions
constexpr u32 kText__1v = 0xD02E0C;   // " 1v"
constexpr u32 kText_pyv = 0xD0379C;   // "pyv"
inline Ref<Object_12>& g_E188A8 = global<Ref<Object_12>>(0xE188A8);
inline u8& g_F87151 = global<u8>(0xF87151);
inline float& g_F87574 = global<float>(0xF87574);
inline float& g_F87578 = global<float>(0xF87578);
inline float& g_F8757C = global<float>(0xF8757C);
inline s32& g_F876B0 = global<s32>(0xF876B0);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 BitCursor_ReadUnsignedByte(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428C70, 0x428C70, self, {a1, a2}); }
inline s32 BitCursor_ReadUnsignedDword(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428D10, 0x428D10, self, {a1, a2}); }
inline s32 BitCursor_ReadBoolean(Word self, Word a1) { return callVia<s32>(k3_00428D70, 0x428D70, self, {a1}); }
inline s32 BitCursor_ReadNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4293F0, self, {a1, a2, a3, a4, a5}); }
inline s32 Matrix_ExtractNormalizedBasisAngles(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x42D2E0, self, edx_, {a1, a2}); }
inline Object_16* GameTuning_GetSingleton(Word self) { return call<Object_16*>(0x42E740, self); }
inline s32 CommandTargetDescriptor_Init(Word self) { return callVia<s32>(k3_00721070, 0x721070, self); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 SessionMessage_ReadExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B4C0, 0x75B4C0, self, {a1}); }
inline s32 NetEntityCreateMessage_Destruct(Word self) { return callVia<s32>(k3_007668E0, 0x7668E0, self); }
inline s32 NetEntityCreateMessage_ConstructForRead(Word self) { return callVia<s32>(k3_00766F60, 0x766F60, self); }
inline s32 NetEntityCreateMessage_Construct(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x766FC0, self, {a1, a2, a3, a4}); }
inline s32 Session_SendMessageToHost(Word self, Word a1) { return callVia<s32>(k3_00779F90, 0x779F90, self, {a1}); }
inline s32 PlaneStateRecord_Copy(Word self, Word a1) { return callVia<s32>(k3_007BAA80, 0x7BAA80, self, {a1}); }
inline SessionMessage* SessionMessage_PLANE_SYNC_Construct(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15, Word a16, Word a17, Word a18, Word a19, Word a20, Word a21, Word a22, Word a23, Word a24, Word a25) { return call<SessionMessage*>(0x7BDD30, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15, a16, a17, a18, a19, a20, a21, a22, a23, a24, a25}); }
inline Object_10* PlaneStateRecord_GetOrCreate(Word a1) { return callVia<Object_10*>(k3_007C2810, 0x7C2810, 0, {a1}); }
inline u8 function_7D7A80(Word self) { return callVia<u8>(k3_007D7A80, 0x7D7A80, self); }
inline s32 PlaneFlightController_WriteStateRecord(Word self, Word a1) { return call<s32>(0x7D8330, self, {a1}); }
}
}
