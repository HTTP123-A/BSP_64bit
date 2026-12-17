// xai9fa350e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9fa350e_types.h"

namespace game::xai9fa350e {
constexpr u32 kTable_BotPathLegLock = game::exe::var::rdata::rdata_D21C7C;   // table of functions
constexpr u32 kTable_BotPathLegManager = game::exe::var::rdata::rdata_D21C80;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
constexpr u32 kText_bullpos = game::exe::var::text::bullpos;   // "bullpos"
constexpr u32 kText_error = game::exe::var::text::error;   // "error"
constexpr u32 kText_precision = game::exe::var::text::precision;   // "precision"
constexpr u32 kText_projtime = game::exe::var::text::projtime;   // "projtime"
constexpr u32 kText_vehicle = game::exe::var::text::vehicle;   // "vehicle"
inline float& g_F87574 = global<float>(game::exe::var::nowhere);
inline float& g_F87578 = global<float>(game::exe::var::data::data_F87578);
inline float& g_F8757C = global<float>(game::exe::var::data::data_F8757C);
inline s32& g_F8A720 = global<s32>(game::exe::var::data::data_F8A720);
inline s32& g_F8A724 = global<s32>(game::exe::var::data::data_F8A724);
namespace exe {
inline Object_11* BotApproachTargetRef_PickBodyFrameAimOffset(Word self) { return callVia<Object_11*>(k3_009FA260, game::exe::fn::ai::BSP_BotApproachTargetRef_PickBodyFrameAimOffset, self); }
inline s32 BotTaskGun_ReseedAimWander(Word self) { return callVia<s32>(k3_009FA620, game::exe::fn::weapons::BSP_BotTaskGun_ReseedAimWander, self); }
inline s32 CriticalSection_Create() { return callVia<s32>(k3_00BD1860, game::exe::fn::effects::newLock, 0); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {a1, a2}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 ArchiveWriterRef_Destroy(Word self) { return callVia<s32>(k3_004107B0, game::exe::fn::files::BSP_ArchiveWriterRef_Destroy, self); }
inline float Math_TangentX87Float(Word a1) { return callFloatVia(k3_00412E20, game::exe::fn::other::BSP_Math_TangentX87Float, 0, {a1}); }
inline Object_11* Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return callVia<Object_11*>(k3_004142E0, game::exe::fn::ship::showImpact, self, {a1, a2}); }
inline float Vector2f_LengthWithCutoff(Word self) { return callFloatVia(k3_00414C60, game::exe::fn::other::BSP_Vector2f_LengthWithCutoff, self); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Vector2f_ReciprocalLength(Word self) { return callFloatVia(k3_00419260, game::exe::fn::other::BSP_Vector2f_ReciprocalLength, self); }
inline float Vector3f_Length(Word self) { return callFloatVia(k3_00419440, game::exe::fn::other::BSP_Vector3f_Length, self); }
inline s32 CriticalSection_DestroyOwned(Word self) { return callVia<s32>(k3_0041CC80, game::exe::fn::effects::endLock, self); }
inline Object_11* Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<Object_11*>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
}
}
