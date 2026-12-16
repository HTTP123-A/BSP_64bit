// xships6ff730e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships6ff730e_types.h"

namespace game::xships6ff730e {
constexpr u32 kTable_DummySubmarine = 0xCFCB2C;   // table of functions
constexpr u32 kTable_DummySubmarine_ = 0xCFCB24;   // table of functions
constexpr u32 kTable_DummySubmarine__ = 0xCFCB20;   // table of functions
constexpr u32 kTable_DummySubmarine___ = 0xCFCB18;   // table of functions
constexpr u32 kTable_DummySubmarine____ = 0xCFCAD8;   // table of functions
constexpr u32 kTable_DummySubmarine_____ = 0xCFCAC0;   // table of functions
constexpr u32 kTable_FrontEndManager = 0xCE3CF0;   // table of functions
namespace exe {
inline s32 TargetObserver_Destruct(Word self) { return callVia<s32>(k3_0042BCA0, 0x42BCA0, self); }
inline s32 BombProjectile_SetVisible(Word self, Word a1) { return callVia<s32>(k3_006E0B40, 0x6E0B40, self, {a1}); }
inline s32 Dummy2D_Destruct(Word self) { return callVia<s32>(k3_006FE8B0, 0x6FE8B0, self); }
inline s32 Dummy2D_Construct(Word self, Word a1) { return call<s32>(0x6FF3F0, self, {a1}); }
inline s32 NetEntity_ReadReplicationState(Word self) { return call<s32>(0x77FAD0, self); }
inline BSP* EntityAncestor(Word self, Word a1) { return callVia<BSP*>(k3_00923810, 0x923810, self, {a1}); }
}
}
