// xai9fa350e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9fa350e_types.h"

namespace game::xai9fa350e {
constexpr u32 kTable_BotPathLegLock = 0xD21C7C;   // table of functions
constexpr u32 kTable_BotPathLegManager = 0xD21C80;   // table of functions
constexpr u32 kText_A = 0xCE3818;   // "@$A"
constexpr u32 kText_bullpos = 0xD21CA0;   // "bullpos"
constexpr u32 kText_error = 0xD21C98;   // "error"
constexpr u32 kText_precision = 0xD21CA8;   // "precision"
constexpr u32 kText_projtime = 0xD21C8C;   // "projtime"
constexpr u32 kText_vehicle = 0xD21C84;   // "vehicle"
inline float& g_F87574 = global<float>(0xF87574);
inline float& g_F87578 = global<float>(0xF87578);
inline float& g_F8757C = global<float>(0xF8757C);
inline s32& g_F8A720 = global<s32>(0xF8A720);
inline s32& g_F8A724 = global<s32>(0xF8A724);
namespace exe {
inline Object_11* BotApproachTargetRef_PickBodyFrameAimOffset(Word self) { return callVia<Object_11*>(k3_009FA260, 0x9FA260, self); }
inline s32 BotTaskGun_ReseedAimWander(Word self) { return callVia<s32>(k3_009FA620, 0x9FA620, self); }
inline s32 CriticalSection_Create() { return callVia<s32>(k3_00BD1860, 0xBD1860, 0); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 ArchiveWriterRef_Destroy(Word self) { return callVia<s32>(k3_004107B0, 0x4107B0, self); }
inline float Math_TangentX87Float(Word a1) { return callFloat(0x412E20, 0, {a1}); }
inline Object_11* Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return call<Object_11*>(0x4142E0, self, {a1, a2}); }
inline float Vector2f_LengthWithCutoff(Word self) { return callFloatVia(k3_00414C60, 0x414C60, self); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Vector2f_ReciprocalLength(Word self) { return callFloat(0x419260, self); }
inline float Vector3f_Length(Word self) { return callFloat(0x419440, self); }
inline s32 CriticalSection_DestroyOwned(Word self) { return callVia<s32>(k3_0041CC80, 0x41CC80, self); }
inline Object_11* Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<Object_11*>(0x6952A0, self, edx_); }
}
}
