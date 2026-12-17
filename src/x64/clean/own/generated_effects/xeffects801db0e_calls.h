// xeffects801db0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffects801db0e_types.h"

namespace game::xeffects801db0e {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
constexpr u32 kImport_InterlockedIncrement = game::exe::var::imports::interlockedIncrement;   // import
constexpr u32 kTable_CommandControllerBase = game::exe::var::rdata::rdata_CFD99C;   // table of functions
constexpr u32 kTable_RainModel = game::exe::var::rdata::rdata_D08D58;   // table of functions
constexpr u32 kTable_ShipExplosionFailureTask = game::exe::var::rdata::rdata_D094A4;   // table of functions
constexpr u32 kTable_UnitPoseHistoryRing = game::exe::var::rdata::rdata_D09480;   // table of functions
constexpr u32 kText_Explosion = game::exe::var::text::Explosion;   // "Explosion"
constexpr u32 kText_v = game::exe::var::script::textV;   // "`&v"
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
inline Ref<Object_32>& g_E188A8 = global<Ref<Object_32>>(game::exe::var::theGame);
inline u8& g_F87152 = global<u8>(game::exe::var::showsAll);
inline float& g_F87470 = global<float>(game::exe::var::data::data_F87470);
inline float& g_F876A4 = global<float>(game::exe::var::gameTime);
inline Ref<WarningManager>& g_F8A0C4 = global<Ref<WarningManager>>(game::exe::var::missionEvents);
namespace exe {
inline s32 GeneratedModel_Construct(Word self, Word a1) { return callVia<s32>(k3_00B75030, game::exe::fn::effects::generatedModel, self, {a1}); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return callVia<s32>(k3_004142E0, game::exe::fn::ship::showImpact, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 CriticalSection_DestroyOwned(Word self) { return callVia<s32>(k3_0041CC80, game::exe::fn::effects::endLock, self); }
inline s32 LiveEffectReferences_Append(Word self, Word a1) { return callVia<s32>(k3_0074D780, game::exe::fn::planes::appendEffect, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 Mit_PoolAllocator_532_2_Free(Word self, Word a1) { return callVia<s32>(k3_008007A0, game::exe::fn::other::Mit_PoolAllocator_532_2_Free, self, {a1}); }
inline u32 function_801A50(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<u32>(k3_00801A50, game::exe::fn::effects::fn_801A50, self, {a1, a2, a3, a4, a5}); }
inline s32 RainModel_Destruct(Word self) { return callVia<s32>(k3_00801B70, game::exe::fn::models::BSP_RainModel_Destruct, self); }
inline u32 STL_Vector_InsertN(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<u32>(k3_00801E20, game::exe::fn::other::STL_Vector_InsertN_00801E20, self, {a1, a2, a3, a4}); }
inline s32 EffectGroup_SetScalar(Word self, Word a1) { return callVia<s32>(k3_00815370, game::exe::fn::other::BSP_EffectGroup_SetScalar, self, {a1}); }
inline s32 STL_CopyRefPtr(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00817E00, game::exe::fn::other::STL_CopyRefPtr_00817E00, 0, {a1, a2, a3}); }
inline s32 STL_DestroyRangeRefPtrPair(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0081C980, game::exe::fn::other::STL_DestroyRangeRefPtrPair_0081C980, self, edx_, {a1, a2}); }
inline s32 PointEffect_StopChildren(Word self) { return callVia<s32>(k3_00867B10, game::exe::fn::pointEffect::stopAllParts, self); }
inline Ref<Object_33>* PointEffect_CreateFromPosition(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<Ref<Object_33>*>(k3_008685E0, game::exe::fn::effect::startAtPlace, self, edx_, {a1, a2, a3, a4}); }
inline Object_16* EffectHandle_Acquire(Word self, Word edx_, Word a1) { return callRegistersVia<Object_16*>(k3_00870CD0, game::exe::fn::units::effectByName, self, edx_, {a1}); }
inline s32 TickSubnode_BaseCleanup(Word self) { return callVia<s32>(k3_00875B30, game::exe::fn::other::BSP_TickSubnode_BaseCleanup, self); }
inline s32 TickSubnode_Reparent(Word self, Word a1) { return callVia<s32>(k3_00876020, game::exe::fn::step::move, self, {a1}); }
inline s32 WarningManager_FireFailure(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00982C50, game::exe::fn::other::BSP_WarningManager_FireFailure, self, {a1, a2, a3}); }
}
}
