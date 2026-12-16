// xai9ac7c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9ac7c0e_types.h"

namespace game::xai9ac7c0e {
inline u8& g_E17BF2 = global<u8>(0xE17BF2);
inline u32& g_F876B0 = global<u32>(0xF876B0);
inline float& g_F8A3F8 = global<float>(0xF8A3F8);
inline float& g_F8A3FC = global<float>(0xF8A3FC);
inline float& g_F8A400 = global<float>(0xF8A400);
inline float& g_F8A404 = global<float>(0xF8A404);
inline u8& g_F8A408 = global<u8>(0xF8A408);
inline float& g_F8A40C = global<float>(0xF8A40C);
inline float& g_F8A410 = global<float>(0xF8A410);
inline float& g_F8A414 = global<float>(0xF8A414);
inline float& g_F8A418 = global<float>(0xF8A418);
inline u8& g_F8A41C = global<u8>(0xF8A41C);
namespace exe {
inline float BotApproachKamikaze_DistanceToAimPoint(Word self) { return callFloatVia(k3_009AC0B0, 0x9AC0B0, self); }
inline s32 BotStateFollow_Exit(Word self) { return callVia<s32>(k3_009BDE40, 0x9BDE40, self); }
inline s32 BotStateFollow_Enter_Provisional(Word self) { return callVia<s32>(k3_009BED80, 0x9BED80, self); }
inline s32 BotStateFollow_Tick(Word self, Word a1) { return call<s32>(0x9C1FD0, self, {a1}); }
inline s32 PilotBot_CommandPitchFromAltitude(Word self, Word a1, Word a2) { return callVia<s32>(k3_009FB800, 0x9FB800, self, {a1, a2}); }
inline float Bot_FlyToPointHeading(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callFloat(0x9FD570, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 Matrix_BuildOrthogonalScaledAffineInverse(Word self, Word edx_) { return callRegisters<s32>(0xB63D50, self, edx_); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 BotStateRegistry_Destroy(Word self) { return callVia<s32>(k3_004116D0, 0x4116D0, self); }
inline s32 Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return call<s32>(0x4142E0, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Math_MaxFloatByRef(Word self, Word edx_) { return callFloatRegisters(0x415550, self, edx_); }
inline Object_2* DebugFeatureOwner_GetSingleton(Word self) { return call<Object_2*>(0x51F460, self); }
inline s32 CallbackOwner_Destroy(Word self) { return call<s32>(0x695870, self); }
inline s32 FollowObserverMember_Destroy(Word self) { return callVia<s32>(k3_006CDD70, 0x6CDD70, self); }
inline s32 LandSharedState_Destroy(Word self, Word ebx_) { return callWith<s32>(0x7B45F0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 LandMoveToState_Destroy(Word self) { return call<s32>(0x7B65E0, self); }
inline s32 Unit_RequestOrdnanceRelease(Word self) { return callVia<s32>(k3_007BBBA0, 0x7BBBA0, self); }
inline float PlaneClass_LevelFlightSpeed(Word self) { return callFloatVia(k3_007C47F0, 0x7C47F0, self); }
template <class... A> s32 PlaneSquadron_AssignFormationIndices(Word self, A... a) { return callVia<s32>(k3_007ED260, 0x7ED260, self, {Word(a)...}); }
inline s32 DebugDraw_WireSphereMarker(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegisters<s32>(0x860BE0, self, edx_, {a1, a2, a3}); }
}
}
