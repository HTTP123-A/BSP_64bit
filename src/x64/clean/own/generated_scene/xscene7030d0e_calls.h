// xscene7030d0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene7030d0e_types.h"

namespace game::xscene7030d0e {
constexpr u32 kFunction_MessageResourceReference_CopyConstruct = 0x5B7DC0;
constexpr u32 kFunction_RefCountedPointerSlot_Destroy = 0x4C3810;
constexpr u32 kTable_FishSchoolModel = 0xCFD3A8;   // table of functions
constexpr u32 kText_Scripts_datatables_Messages_lua = 0xCFD370;   // "Scripts/datatables/Messages.lua"
constexpr u32 kText_up = 0xCFD3A4;   // " up"
inline Ref<Object_17>& g_E188A8 = global<Ref<Object_17>>(0xE188A8);
namespace exe {
inline s32 Model_Destroy(Word self) { return call<s32>(0xB750C0, self); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 function_BF9A96(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<s32>(0xBF9A96, 0, {a1, a2, a3, a4, a5, a6}); }
inline s32 STL_NativeStringRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x432050, self, edx_, {a1, a2}); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, 0x443D00, 0, {a1, a2}); }
inline Object_19* RawTreeNode_Allocate18() { return call<Object_19*>(0x4C26B0, 0); }
inline s32 RawStringTree_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4D1A50, self, {a1, a2, a3, a4, a5}); }
inline s32 function_701FC0(Word self) { return call<s32>(0x701FC0, self); }
inline s32 MessageLoad_InitRecord(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_007021C0, 0x7021C0, 0, {a1, a2, a3, a4}); }
inline s32 MessageRecordMap_LowerBound(Word self, Word a1) { return call<s32>(0x702300, self, {a1}); }
inline Object_20* function_702480() { return call<Object_20*>(0x702480, 0); }
inline s32 MessageTimedKey_Destroy(Word self) { return call<s32>(0x7029B0, self); }
inline s32 MessageTimedKeys_Destroy(Word self) { return callVia<s32>(k3_00703B90, 0x703B90, self); }
inline s32 STL_MessageTimedKeys_CopyConstruct(Word self, Word a1) { return call<s32>(0x703C20, self, {a1}); }
inline String* MessageRecord_Construct(Word self) { return call<String*>(0x703FF0, self); }
inline s32 MessageRecord_Destroy(Word self) { return callVia<s32>(k3_00704060, 0x704060, self); }
inline s32 MessageRecordPair_Destroy(Word self) { return callVia<s32>(k3_00704120, 0x704120, self); }
inline MessageRecord* MessageRecord_CopyConstruct(Word self, Word a1) { return callVia<MessageRecord*>(k3_007042B0, 0x7042B0, self, {a1}); }
inline MessageRecordPair* MessageRecordPair_CopyConstruct(Word self, Word a1, Word a2) { return callVia<MessageRecordPair*>(k3_007044A0, 0x7044A0, self, {a1, a2}); }
inline Object_11* STL_MessageRecordMap_InsertHint(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_11*>(0x705A20, self, {a1, a2, a3, a4}); }
inline s32 function_705D30(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x705D30, self, {a1, a2, a3, a4, a5}); }
inline s32 MessageManager_LoadActorsAndMessages(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x706160, self, {a1, a2, a3, a4}); }
}
}
