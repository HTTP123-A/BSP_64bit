// xscene480c20e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene480c20e_types.h"

namespace game::xscene480c20e {
constexpr u32 kText_pGH = game::exe::var::text::pGH;   // "pGH"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
namespace exe {
inline s32 Node_PropagateRootRegistration(Word self, Word eax_, Word a1) { return callWith<s32>(game::exe::fn::ship::initModel, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline s32 SceneNode_SetVisibilityFactor(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B6DA70, game::exe::fn::node::setVisibility, self, {a1, a2}); }
inline s32 Node_SetParent(Word self, Word a1) { return callVia<s32>(k3_00B6E680, game::exe::fn::node::putBelow, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 function_415450(Word self) { return callVia<s32>(k3_00415450, game::exe::fn::shared::fn_415450, self); }
inline s32 ObserverLink_DestroyBase(Word self) { return callVia<s32>(k3_0047BEC0, game::exe::fn::other::BSP_ObserverLink_DestroyBase_0047BEC0, self); }
inline s32 function_47FE80(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0047FE80, game::exe::fn::scene::fn_47FE80, 0, {a1, a2, a3}); }
inline Object_14* UnitList_EraseNode(Word self, Word a1) { return callVia<Object_14*>(k3_004837D0, game::exe::fn::list::erase, self, {a1}); }
inline bool Game_IsAabbInView(Word self, Word a1) { return callVia<bool>(k3_004B48E0, game::exe::fn::scene::gameSees, self, {a1}); }
inline Object_23* UnitPartInstance_Construct(Word self, Word a1, Word a2) { return callVia<Object_23*>(k3_007135C0, game::exe::fn::ship::makeModel, self, {a1, a2}); }
inline s32 SoldierGlobals_LoadLua(Word self) { return callVia<s32>(k3_0084CB70, game::exe::fn::script::BSP_SoldierGlobals_LoadLua, self); }
inline s32 SceneNode_Disable(Word self, Word a1) { return callVia<s32>(k3_00922F80, game::exe::fn::planes::disableNode, self, {a1}); }
inline s32 MissionEntity_Kill(Word self, Word a1) { return callVia<s32>(k3_00926D90, game::exe::fn::entity::remove, self, {a1}); }
}
}
