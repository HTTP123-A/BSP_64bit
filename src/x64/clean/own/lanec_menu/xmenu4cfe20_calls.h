// xmenu4cfe20_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu4cfe20_types.h"

namespace game::xmenu4cfe20 {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kTable_Session = 0xD0385C;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_deque_T_too_long = 0xCE78A0;   // "deque<T> too long"
inline s32& g_CE221C = global<s32>(0xCE221C);
inline Ref<Object_48>& g_1090AB0 = global<Ref<Object_48>>(0x1090AB0);
namespace exe {
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline s32 BitCursor_ReadUnsignedWord(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428CB0, 0x428CB0, self, {a1, a2}); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, 0x443D00, 0, {a1, a2}); }
inline s32 TMPL_RefPtrRange_Release(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x4CE580, self, edx_, {a1, a2}); }
inline s32 TMPL_RefPtrRange_Release_4CE5C0(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x4CE5C0, self, edx_, {a1, a2}); }
inline s32 TMPL_RefPtrRange_Release_4CE600(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x4CE600, self, edx_, {a1, a2}); }
inline s32 STL_Tree_Lbound_StrKeyCI_N24(Word self, Word a1) { return call<s32>(0x69CE30, self, {a1}); }
inline Object_22* SessionMessage_CreateFromBitStream(Word self) { return call<Object_22*>(0x768530, self); }
inline s32 NetworkPacketStatistics_AccumulatePacket(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x787850, self, {a1, a2, a3, a4}); }
inline s32 SettingsRecord30_Assign(Word self, Word a1) { return callVia<s32>(k3_00839490, 0x839490, self, {a1}); }
inline s32 STL_RefPtrRange_Copy(Word a1, Word a2, Word a3) { return call<s32>(0x8F8F30, 0, {a1, a2, a3}); }
inline s32 STL_RefPtrRange_Copy_8F8F90(Word a1, Word a2, Word a3) { return call<s32>(0x8F8F90, 0, {a1, a2, a3}); }
inline s32 STL_RefPtrRange_CopyBackward(Word a1, Word a2, Word a3) { return call<s32>(0x8F8FF0, 0, {a1, a2, a3}); }
inline s32 STL_RefPtrRange_CopyBackward_8F9060(Word a1, Word a2, Word a3) { return call<s32>(0x8F9060, 0, {a1, a2, a3}); }
inline s32 STL_RefPtrRange_Copy_8F9420(Word a1, Word a2, Word a3) { return call<s32>(0x8F9420, 0, {a1, a2, a3}); }
inline s32 STL_RefPtrRange_CopyBackward_8F9610(Word a1, Word a2, Word a3) { return call<s32>(0x8F9610, 0, {a1, a2, a3}); }
inline s32 ShipClass_DestructBase(Word self) { return callVia<s32>(k3_00963600, 0x963600, self); }
}
}
