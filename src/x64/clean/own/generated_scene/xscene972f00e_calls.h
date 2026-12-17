// xscene972f00e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene972f00e_types.h"

namespace game::xscene972f00e {
constexpr u32 kTable_EntityKilledSubscription = game::exe::var::rdata::rdata_D1B7D0;   // table of functions
constexpr u32 kTable_EntityWarning = game::exe::vtable::Observer;   // table of functions
constexpr u32 kTable_EntityWarning_ = game::exe::var::rdata::rdata_D1B218;   // table of functions
constexpr u32 kTable_EntityWarning__ = game::exe::var::rdata::rdata_D1B254;   // table of functions
constexpr u32 kTable_HitSubscription = game::exe::var::rdata::rdata_D1B73C;   // table of functions
constexpr u32 kTable_KillSubscription = game::exe::var::rdata::rdata_D1B670;   // table of functions
constexpr u32 kTable_KillSubscription_ = game::exe::var::rdata::subscriptionVtable;   // table of functions
constexpr u32 kText_callback = game::exe::var::text::callback;   // "callback"
constexpr u32 kText_entity = game::exe::var::text::entity;   // "entity"
constexpr u32 kText_killReason = game::exe::var::text::killReason;   // "killReason"
inline float& g_F876A4 = global<float>(game::exe::var::gameTime);
inline Ref<WarningManager>& g_F8A0C4 = global<Ref<WarningManager>>(game::exe::var::missionEvents);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline Object_13* RawTreeNode_Allocate18() { return callVia<Object_13*>(k3_004C26B0, game::exe::fn::other::BSP_RawTreeNode_Allocate18_004c26b0, 0); }
inline s32 RawStringTree_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004D1A50, game::exe::fn::rawStringTree::eraseRange, self, {a1, a2, a3, a4, a5}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline u8* STL_UnsignedByteMap_Subscript(Word self, Word a1) { return callVia<u8*>(k3_0077EDF0, game::exe::fn::role::toBeShown, self, {a1}); }
inline s32 PowerupRandomNameMap_LookupOrInsert(Word self, Word a1) { return callVia<s32>(k3_008EC460, game::exe::fn::mission::variantsOf, self, {a1}); }
inline Object_12* function_96BA00() { return callVia<Object_12*>(k3_0096BA00, game::exe::fn::other::fn_96BA00, 0); }
inline s32 WarningManager_Withdraw(Word self, Word a1) { return callVia<s32>(k3_0096CE70, game::exe::fn::render::BSP_WarningManager_Withdraw, self, {a1}); }
inline s32 ArchiveReader_LoadStringSet(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00970FF0, game::exe::fn::files::BSP_ArchiveReader_LoadStringSet, self, edx_, {a1, a2}); }
inline s32 function_971840(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00971840, game::exe::fn::other::fn_971840, self, {a1, a2, a3, a4, a5}); }
inline s32 ArchiveReader_LoadEntitySet(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_009721C0, game::exe::fn::saved::loadEntities, self, edx_, {a1, a2}); }
inline s32 Warning_ConstructBase(Word self) { return callVia<s32>(k3_00973A90, game::exe::fn::other::BSP_Warning_ConstructBase, self); }
inline EntityWarning* EntityWarning_ConstructBase(Word self, Word a1, Word a2) { return callVia<EntityWarning*>(k3_00973BA0, game::exe::fn::mission::makeUnitWarning, self, {a1, a2}); }
inline s32 Warning_AddMessage(Word self, Word a1) { return callVia<s32>(k3_00976B00, game::exe::fn::mission::addClip, self, {a1}); }
inline String* WarningMessageTable_PickVariant(Word self, Word a1) { return callVia<String*>(k3_00979B50, game::exe::fn::mission::pickVariant, self, {a1}); }
}
}
