// xscene7030d0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene7030d0e_types.h"

namespace game::xscene7030d0e {
constexpr u32 kFunction_MessageResourceReference_CopyConstruct = game::exe::fn::files::BSP_MessageResourceReference_CopyConstruct;
constexpr u32 kFunction_RefCountedPointerSlot_Destroy = game::exe::fn::other::BSP_RefCountedPointerSlot_Destroy_004c3810;
constexpr u32 kTable_FishSchoolModel = game::exe::var::rdata::rdata_CFD3A8;   // table of functions
constexpr u32 kText_Scripts_datatables_Messages_lua = game::exe::var::text::Scripts_datatables_Messages_lua;   // "Scripts/datatables/Messages.lua"
constexpr u32 kText_up = game::exe::var::text::up;   // " up"
inline Ref<Object_17>& g_E188A8 = global<Ref<Object_17>>(game::exe::var::theGame);
namespace exe {
inline s32 Model_Destroy(Word self) { return callVia<s32>(k3_00B750C0, game::exe::fn::effects::endModel, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::other::fn_BF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 function_BF9A96(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<s32>(game::exe::fn::other::fn_BF9A96, 0, {a1, a2, a3, a4, a5, a6}); }
inline s32 STL_NativeStringRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00432050, game::exe::fn::other::STL_NativeStringRange_Destroy_00432050, self, edx_, {a1, a2}); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, game::exe::fn::other::BSP_NativeString_LessCaseInsensitive, 0, {a1, a2}); }
inline Object_19* RawTreeNode_Allocate18() { return callVia<Object_19*>(k3_004C26B0, game::exe::fn::other::BSP_RawTreeNode_Allocate18_004c26b0, 0); }
inline s32 RawStringTree_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004D1A50, game::exe::fn::rawStringTree::eraseRange, self, {a1, a2, a3, a4, a5}); }
inline s32 function_701FC0(Word self) { return callVia<s32>(k3_00701FC0, game::exe::fn::other::fn_701FC0, self); }
inline s32 MessageLoad_InitRecord(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_007021C0, game::exe::fn::app::BSP_MessageLoad_InitRecord_007021c0, 0, {a1, a2, a3, a4}); }
inline s32 MessageRecordMap_LowerBound(Word self, Word a1) { return callVia<s32>(k3_00702300, game::exe::fn::other::BSP_MessageRecordMap_LowerBound, self, {a1}); }
inline Object_20* function_702480() { return callVia<Object_20*>(k3_00702480, game::exe::fn::other::fn_702480, 0); }
inline s32 MessageTimedKey_Destroy(Word self) { return callVia<s32>(k3_007029B0, game::exe::fn::other::BSP_MessageTimedKey_Destroy, self); }
inline s32 MessageTimedKeys_Destroy(Word self) { return callVia<s32>(k3_00703B90, game::exe::fn::other::BSP_MessageTimedKeys_Destroy, self); }
inline s32 STL_MessageTimedKeys_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00703C20, game::exe::fn::other::STL_MessageTimedKeys_CopyConstruct_00703c20, self, {a1}); }
inline String* MessageRecord_Construct(Word self) { return callVia<String*>(k3_00703FF0, game::exe::fn::other::BSP_MessageRecord_Construct, self); }
inline s32 MessageRecord_Destroy(Word self) { return callVia<s32>(k3_00704060, game::exe::fn::other::BSP_MessageRecord_Destroy, self); }
inline s32 MessageRecordPair_Destroy(Word self) { return callVia<s32>(k3_00704120, game::exe::fn::other::BSP_MessageRecordPair_Destroy, self); }
inline MessageRecord* MessageRecord_CopyConstruct(Word self, Word a1) { return callVia<MessageRecord*>(k3_007042B0, game::exe::fn::other::BSP_MessageRecord_CopyConstruct, self, {a1}); }
inline MessageRecordPair* MessageRecordPair_CopyConstruct(Word self, Word a1, Word a2) { return callVia<MessageRecordPair*>(k3_007044A0, game::exe::fn::other::BSP_MessageRecordPair_CopyConstruct, self, {a1, a2}); }
inline Object_11* STL_MessageRecordMap_InsertHint(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_11*>(k3_00705A20, game::exe::fn::other::STL_MessageRecordMap_InsertHint_00705a20, self, {a1, a2, a3, a4}); }
inline s32 function_705D30(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00705D30, game::exe::fn::other::fn_705D30, self, {a1, a2, a3, a4, a5}); }
inline s32 MessageManager_LoadActorsAndMessages(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00706160, game::exe::fn::other::BSP_MessageManager_LoadActorsAndMessages, self, {a1, a2, a3, a4}); }
}
}
