// xnetwork7b32b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork7b32b0e_types.h"

namespace game::xnetwork7b32b0e {
constexpr u32 kTable_SessionMessage = 0xD0377C;   // table of functions
constexpr u32 kTable_SessionMessage101 = 0xD02CF4;   // table of functions
constexpr u32 kTable_SessionMessage102 = 0xD02F94;   // table of functions
constexpr u32 kTable_SessionMessage103 = 0xD02D08;   // table of functions
constexpr u32 kTable_SessionMessage_ = 0xD02E34;   // table of functions
constexpr u32 kText_NetPath = 0xD05660;   // "NetPath"
constexpr u32 kText_v = 0xD03540;   // " -v"
namespace exe {
inline NetPath* operator_new(Word a1) { return call<NetPath*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline Object_5* UnitList_EraseNode(Word self, Word a1) { return callVia<Object_5*>(k3_004837D0, 0x4837D0, self, {a1}); }
inline s32 UnitList_PushBack(Word self, Word a1) { return call<s32>(0x484540, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 NetEntityCreateMessage_Destruct(Word self) { return callVia<s32>(k3_007668E0, 0x7668E0, self); }
inline s32 Entity_SendMessageToPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00779FC0, 0x779FC0, self, {a1, a2}); }
inline s32 UnitOwnerEntity_ActivateAndRegister(Word self) { return callVia<s32>(k3_0077F0E0, 0x77F0E0, self); }
inline s32 SessionMessage_PATH_CREATE_Construct(Word self, Word a1) { return callVia<s32>(k3_007B2950, 0x7B2950, self, {a1}); }
inline s32 NetPath_Construct(Word self, Word a1) { return callVia<s32>(k3_007B3200, 0x7B3200, self, {a1}); }
inline s32 ScenePath_LoadSourceHolder(Word self, Word a1) { return callVia<s32>(k3_007B34F0, 0x7B34F0, self, {a1}); }
inline s32 GameEntity_RegisterInParentEntityList(Word self) { return call<s32>(0x928560, self); }
inline s32 game_entity_unlink_from_parent_list(Word self) { return call<s32>(0x928570, self); }
}
}
