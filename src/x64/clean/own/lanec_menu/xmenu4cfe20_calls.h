// xmenu4cfe20_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu4cfe20_types.h"

namespace game::xmenu4cfe20 {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kTable_Session = game::exe::var::rdata::rdata_D0385C;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_deque_T_too_long = game::exe::var::text::deque_T_too_long;   // "deque<T> too long"
inline s32& g_CE221C = global<s32>(game::exe::var::imports::interlockedIncrement);
inline Ref<Object_48>& g_1090AB0 = global<Ref<Object_48>>(game::exe::var::timer);
namespace exe {
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline s32 BitCursor_ReadUnsignedWord(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428CB0, game::exe::fn::other::BSP_BitCursor_ReadUnsignedWord, self, {a1, a2}); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, game::exe::fn::other::BSP_NativeString_LessCaseInsensitive, 0, {a1, a2}); }
inline s32 TMPL_RefPtrRange_Release(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_004CE580, game::exe::fn::other::TMPL_RefPtrRange_Release_004ce580, self, edx_, {a1, a2}); }
inline s32 TMPL_RefPtrRange_Release_4CE5C0(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_004CE5C0, game::exe::fn::other::TMPL_RefPtrRange_Release_004ce5c0, self, edx_, {a1, a2}); }
inline s32 TMPL_RefPtrRange_Release_4CE600(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_004CE600, game::exe::fn::other::TMPL_RefPtrRange_Release_004ce600, self, edx_, {a1, a2}); }
inline s32 STL_Tree_Lbound_StrKeyCI_N24(Word self, Word a1) { return callVia<s32>(k3_0069CE30, game::exe::fn::other::STL_Tree_Lbound_StrKeyCI_N24_0069ce30, self, {a1}); }
inline Object_22* SessionMessage_CreateFromBitStream(Word self) { return callVia<Object_22*>(k3_00768530, game::exe::fn::files::BSP_SessionMessage_CreateFromBitStream, self); }
inline s32 NetworkPacketStatistics_AccumulatePacket(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::network::BSP_NetworkPacketStatistics_AccumulatePacket, self, {a1, a2, a3, a4}); }
inline s32 SettingsRecord30_Assign(Word self, Word a1) { return callVia<s32>(k3_00839490, game::exe::fn::other::BSP_SettingsRecord30_Assign, self, {a1}); }
inline s32 STL_RefPtrRange_Copy(Word a1, Word a2, Word a3) { return callVia<s32>(k3_008F8F30, game::exe::fn::other::STL_RefPtrRange_Copy_008F8F30, 0, {a1, a2, a3}); }
inline s32 STL_RefPtrRange_Copy_8F8F90(Word a1, Word a2, Word a3) { return callVia<s32>(k3_008F8F90, game::exe::fn::other::STL_RefPtrRange_Copy_008F8F90, 0, {a1, a2, a3}); }
inline s32 STL_RefPtrRange_CopyBackward(Word a1, Word a2, Word a3) { return callVia<s32>(k3_008F8FF0, game::exe::fn::other::STL_RefPtrRange_CopyBackward_008F8FF0, 0, {a1, a2, a3}); }
inline s32 STL_RefPtrRange_CopyBackward_8F9060(Word a1, Word a2, Word a3) { return callVia<s32>(k3_008F9060, game::exe::fn::other::STL_RefPtrRange_CopyBackward_008F9060, 0, {a1, a2, a3}); }
inline s32 STL_RefPtrRange_Copy_8F9420(Word a1, Word a2, Word a3) { return callVia<s32>(k3_008F9420, game::exe::fn::other::STL_RefPtrRange_Copy_008F9420, 0, {a1, a2, a3}); }
inline s32 STL_RefPtrRange_CopyBackward_8F9610(Word a1, Word a2, Word a3) { return callVia<s32>(k3_008F9610, game::exe::fn::other::STL_RefPtrRange_CopyBackward_008F9610, 0, {a1, a2, a3}); }
inline s32 ShipClass_DestructBase(Word self) { return callVia<s32>(k3_00963600, game::exe::fn::ships::BSP_ShipClass_DestructBase_00963600, self); }
}
}
