// xlayout6e8320_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xlayout6e8320_types.h"

namespace game::xlayout6e8320 {
constexpr u32 kImport_xlive_5254 = game::exe::var::import::xlive_ordinal_5254;   // import
constexpr u32 kTable_BulletClass = game::exe::var::rdata::rdata_CFA138;   // table of functions
constexpr u32 kTable_LogicalTextureBase = game::exe::vtable::EffectsCounted;   // table of functions
constexpr u32 kTable_bad_alloc_std = game::exe::var::rdata::rdata_D6923C;   // table of functions
inline u8& g_E17BF2 = global<u8>(game::exe::var::ai::squadronsStayValue);
inline Ref<Object_17>& g_E188A8 = global<Ref<Object_17>>(game::exe::var::theGame);
namespace exe {
inline s32 BotApproachTargetRef_Update(Word self, Word a1) { return callVia<s32>(k3_009FADA0, game::exe::fn::ai::BSP_BotApproachTargetRef_Update, self, {a1}); }
inline float Vector2f_LengthWithCutoff(Word self) { return callFloatVia(k3_00414C60, game::exe::fn::other::BSP_Vector2f_LengthWithCutoff, self); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float AvoidZoneLayer_SampleBilinear(Word self, Word a1, Word a2) { return callFloatVia(k3_0041BC20, game::exe::fn::planes::groundForPilots, self, {a1, a2}); }
inline bool WeaponController_HasTorpedoOrdnance(Word self, Word a1) { return callVia<bool>(k3_007B93F0, game::exe::fn::armedPlane::carriesTorpedo, self, {a1}); }
inline bool PlaneNeighbours_LineOfSightClear(Word self, Word a1, Word a2) { return callVia<bool>(k3_007DF360, game::exe::fn::planes::BSP_PlaneNeighbours_LineOfSightClear, self, {a1, a2}); }
inline bool World_SegmentBlockedByGround(Word self, Word a1, Word a2) { return callVia<bool>(k3_00903BC0, game::exe::fn::planes::groundBetween, self, {a1, a2}); }
}
}
