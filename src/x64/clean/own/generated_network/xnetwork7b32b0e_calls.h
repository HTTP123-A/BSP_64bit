// xnetwork7b32b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork7b32b0e_types.h"

namespace game::xnetwork7b32b0e {
constexpr u32 kTable_SessionMessage = game::exe::var::rdata::rdata_D0377C;   // table of functions
constexpr u32 kTable_SessionMessage101 = game::exe::var::rdata::rdata_D02CF4;   // table of functions
constexpr u32 kTable_SessionMessage102 = game::exe::var::rdata::rdata_D02F94;   // table of functions
constexpr u32 kTable_SessionMessage103 = game::exe::var::rdata::rdata_D02D08;   // table of functions
constexpr u32 kTable_SessionMessage_ = game::exe::var::rdata::rdata_D02E34;   // table of functions
constexpr u32 kText_NetPath = game::exe::var::text::NetPath;   // "NetPath"
constexpr u32 kText_v = game::exe::var::rdata::rdata_D03540;   // " -v"
namespace exe {
inline NetPath* operator_new(Word a1) { return call<NetPath*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline Object_5* UnitList_EraseNode(Word self, Word a1) { return callVia<Object_5*>(k3_004837D0, game::exe::fn::list::erase, self, {a1}); }
inline s32 UnitList_PushBack(Word self, Word a1) { return callVia<s32>(k3_00484540, game::exe::fn::list::append, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 NetEntityCreateMessage_Destruct(Word self) { return callVia<s32>(k3_007668E0, game::exe::fn::other::BSP_NetEntityCreateMessage_Destruct, self); }
inline s32 Entity_SendMessageToPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00779FC0, game::exe::fn::network::BSP_Entity_SendMessageToPeer, self, {a1, a2}); }
inline s32 UnitOwnerEntity_ActivateAndRegister(Word self) { return callVia<s32>(k3_0077F0E0, game::exe::fn::unitOwnerEntity::activateAndRegister, self); }
inline s32 SessionMessage_PATH_CREATE_Construct(Word self, Word a1) { return callVia<s32>(k3_007B2950, game::exe::fn::network::BSP_SessionMessage_PATH_CREATE_Construct, self, {a1}); }
inline s32 NetPath_Construct(Word self, Word a1) { return callVia<s32>(k3_007B3200, game::exe::fn::other::BSP_NetPath_Construct, self, {a1}); }
inline s32 ScenePath_LoadSourceHolder(Word self, Word a1) { return callVia<s32>(k3_007B34F0, game::exe::fn::other::BSP_ScenePath_LoadSourceHolder, self, {a1}); }
inline s32 GameEntity_RegisterInParentEntityList(Word self) { return callVia<s32>(k3_00928560, game::exe::fn::entity::enterWorld, self); }
inline s32 game_entity_unlink_from_parent_list(Word self) { return callVia<s32>(k3_00928570, game::exe::fn::entity::leaveWorld, self); }
}
}
