// xnetwork8e0f40e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork8e0f40e_types.h"

namespace game::xnetwork8e0f40e {
constexpr u32 kFunction___except_handler3 = 0xBFB8F0;
constexpr u32 kImport_RaiseException = 0xCE2280;   // import
constexpr u32 kTable_SessionMessage55 = 0xD16124;   // table of functions
constexpr u32 kTable_SessionMessageRoot = 0xCE4974;   // table of functions
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 BitCursor_ReadUnsignedByte(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428C70, 0x428C70, self, {a1, a2}); }
inline s32 BitCursor_ReadUnsignedDword(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428D10, 0x428D10, self, {a1, a2}); }
inline s32 BitCursor_ReadSignedDword(Word self, Word a1, Word a2) { return call<s32>(0x428D30, self, {a1, a2}); }
inline s32 BitCursor_ReadWordBits(Word self, Word a1, Word a2) { return call<s32>(0x428E30, self, {a1, a2}); }
inline s32 BitCursor_WriteByteBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428FF0, 0x428FF0, self, {a1, a2}); }
inline s32 BitCursor_WriteUnsignedDwordBits(Word self, Word a1, Word a2) { return call<s32>(0x429070, self, {a1, a2}); }
inline s32 BitCursor_WriteSignedDwordBits(Word self, Word a1, Word a2) { return call<s32>(0x429090, self, {a1, a2}); }
inline s32 BitCursor_WriteWordBits(Word self, Word a1, Word a2) { return call<s32>(0x429120, self, {a1, a2}); }
inline s32 BitCursor_ReadNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4293F0, self, {a1, a2, a3, a4, a5}); }
inline s32 BitCursor_WriteNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4295C0, self, {a1, a2, a3, a4, a5}); }
inline s32 BitCursor_WriteOwnedString(Word self, Word a1) { return callVia<s32>(k3_00429AC0, 0x429AC0, self, {a1}); }
inline s32 BitCursor_ReadOwnedString(Word self, Word a1) { return call<s32>(0x429F20, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline Object_8* STL_PointerList_AllocateSentinel() { return call<Object_8*>(0x8DB560, 0); }
inline s32 STL_PointerList_Destroy(Word self) { return call<s32>(0x8DB580, self); }
inline Object_10* STL_List_BuyNode4(Word a1, Word a2, Word a3) { return call<Object_10*>(0x8DB6A0, 0, {a1, a2, a3}); }
inline s32 SessionMessage56_Construct(Word self) { return callVia<s32>(k3_008DC6A0, 0x8DC6A0, self); }
inline s32 SessionMessage57_Construct(Word self) { return callVia<s32>(k3_008DC840, 0x8DC840, self); }
inline s32 SessionMessage58_Construct(Word self) { return callVia<s32>(k3_008DCA00, 0x8DCA00, self); }
inline s32 SessionMessage59_Construct(Word self) { return callVia<s32>(k3_008DCBC0, 0x8DCBC0, self); }
inline s32 SessionMessage60_Construct(Word self) { return callVia<s32>(k3_008DCD40, 0x8DCD40, self); }
inline s32 SessionMessage61_Construct(Word self) { return callVia<s32>(k3_008DCEC0, 0x8DCEC0, self); }
inline s32 SessionMessage62_Construct(Word self) { return callVia<s32>(k3_008DD040, 0x8DD040, self); }
inline s32 STL_List_CheckedSizeAdd(Word self, Word a1) { return call<s32>(0x8DE2A0, self, {a1}); }
inline s32 STL_Receive28Range_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x8DE660, self, edx_, {a1, a2}); }
inline s32 SessionMessage55_Construct(Word self) { return callVia<s32>(k3_008E0170, 0x8E0170, self); }
inline s32 function_8E09C0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_008E09C0, 0x8E09C0, 0, {a1, a2, a3}); }
inline s32 function_8E0CD0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x8E0CD0, self, edx_, {a1, a2, a3, a4}); }
}
}
