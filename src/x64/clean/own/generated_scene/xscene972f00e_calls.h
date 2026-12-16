// xscene972f00e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene972f00e_types.h"

namespace game::xscene972f00e {
constexpr u32 kTable_EntityKilledSubscription = 0xD1B7D0;   // table of functions
constexpr u32 kTable_EntityWarning = 0xCE3CD4;   // table of functions
constexpr u32 kTable_EntityWarning_ = 0xD1B218;   // table of functions
constexpr u32 kTable_EntityWarning__ = 0xD1B254;   // table of functions
constexpr u32 kTable_HitSubscription = 0xD1B73C;   // table of functions
constexpr u32 kTable_KillSubscription = 0xD1B670;   // table of functions
constexpr u32 kTable_KillSubscription_ = 0xD1AF88;   // table of functions
constexpr u32 kText_callback = 0xCE49C0;   // "callback"
constexpr u32 kText_entity = 0xCE5818;   // "entity"
constexpr u32 kText_killReason = 0xD1B200;   // "killReason"
inline float& g_F876A4 = global<float>(0xF876A4);
inline Ref<WarningManager>& g_F8A0C4 = global<Ref<WarningManager>>(0xF8A0C4);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline Object_13* RawTreeNode_Allocate18() { return call<Object_13*>(0x4C26B0, 0); }
inline s32 RawStringTree_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4D1A50, self, {a1, a2, a3, a4, a5}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline u8* STL_UnsignedByteMap_Subscript(Word self, Word a1) { return call<u8*>(0x77EDF0, self, {a1}); }
inline s32 PowerupRandomNameMap_LookupOrInsert(Word self, Word a1) { return callVia<s32>(k3_008EC460, 0x8EC460, self, {a1}); }
inline Object_12* function_96BA00() { return call<Object_12*>(0x96BA00, 0); }
inline s32 WarningManager_Withdraw(Word self, Word a1) { return callVia<s32>(k3_0096CE70, 0x96CE70, self, {a1}); }
inline s32 ArchiveReader_LoadStringSet(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x970FF0, self, edx_, {a1, a2}); }
inline s32 function_971840(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x971840, self, {a1, a2, a3, a4, a5}); }
inline s32 ArchiveReader_LoadEntitySet(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x9721C0, self, edx_, {a1, a2}); }
inline s32 Warning_ConstructBase(Word self) { return callVia<s32>(k3_00973A90, 0x973A90, self); }
inline EntityWarning* EntityWarning_ConstructBase(Word self, Word a1, Word a2) { return callVia<EntityWarning*>(k3_00973BA0, 0x973BA0, self, {a1, a2}); }
inline s32 Warning_AddMessage(Word self, Word a1) { return call<s32>(0x976B00, self, {a1}); }
inline String* WarningMessageTable_PickVariant(Word self, Word a1) { return call<String*>(0x979B50, self, {a1}); }
}
}
