// xships6ff730e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships6ff730e_types.h"

namespace game::xships6ff730e {
constexpr u32 kTable_DummySubmarine = game::exe::var::rdata::rdata_CFCB2C;   // table of functions
constexpr u32 kTable_DummySubmarine_ = game::exe::var::rdata::rdata_CFCB24;   // table of functions
constexpr u32 kTable_DummySubmarine__ = game::exe::var::rdata::rdata_CFCB20;   // table of functions
constexpr u32 kTable_DummySubmarine___ = game::exe::var::rdata::rdata_CFCB18;   // table of functions
constexpr u32 kTable_DummySubmarine____ = game::exe::var::rdata::rdata_CFCAD8;   // table of functions
constexpr u32 kTable_DummySubmarine_____ = game::exe::var::rdata::rdata_CFCAC0;   // table of functions
constexpr u32 kTable_FrontEndManager = game::exe::vtable::EntityWatcherC;   // table of functions
namespace exe {
inline s32 TargetObserver_Destruct(Word self) { return callVia<s32>(k3_0042BCA0, game::exe::fn::ai::BSP_TargetObserver_Destruct, self); }
inline s32 BombProjectile_SetVisible(Word self, Word a1) { return callVia<s32>(k3_006E0B40, game::exe::fn::shot::setVisible, self, {a1}); }
inline s32 Dummy2D_Destruct(Word self) { return callVia<s32>(k3_006FE8B0, game::exe::fn::other::BSP_Dummy2D_Destruct, self); }
inline s32 Dummy2D_Construct(Word self, Word a1) { return callVia<s32>(k3_006FF3F0, game::exe::fn::other::BSP_Dummy2D_Construct, self, {a1}); }
inline s32 NetEntity_ReadReplicationState(Word self) { return callVia<s32>(k3_0077FAD0, game::exe::fn::entity::readState, self); }
inline BSP* EntityAncestor(Word self, Word a1) { return callVia<BSP*>(k3_00923810, game::exe::fn::entity::ancestor, self, {a1}); }
}
}
