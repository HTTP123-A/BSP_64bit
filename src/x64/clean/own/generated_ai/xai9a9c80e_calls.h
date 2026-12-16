// xai9a9c80e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai9a9c80e_types.h"

namespace game::xai9a9c80e {
constexpr u32 kTable_BotTaskDogfight = 0xD1F9B0;   // table of functions
constexpr u32 kTable_BotTaskDogfight_ = 0xD1F9AC;   // table of functions
constexpr u32 kTable_BotTaskDogfight__ = 0xD1F9A8;   // table of functions
constexpr u32 kText_autoaim = 0xD1FA18;   // "_autoaim"
constexpr u32 kText_follow = 0xD1FA2C;   // "_follow"
constexpr u32 kText_goaway = 0xD1FA24;   // "_goaway"
constexpr u32 kText_state_moveTo = 0xD1F720;   // "_state_moveTo"
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
namespace exe {
inline s32 BotTask_ConstructBaseFromStream(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0099C8B0, 0x99C8B0, self, {a1, a2, a3}); }
inline s32 BotTask_SaveBase(Word self, Word a1) { return callVia<s32>(k3_0099D060, 0x99D060, self, {a1}); }
inline s32 BotTask_DescribeAvoidFlags(Word self, Word a1) { return callVia<s32>(k3_009A1A90, 0x9A1A90, self, {a1}); }
inline s32 BotTaskDogfight_SetTarget(Word self, Word a1) { return callVia<s32>(k3_009A7650, 0x9A7650, self, {a1}); }
inline s32 BotTaskDogfight_ConstructApproachBlockFromStream(Word self, Word a1, Word a2) { return callVia<s32>(k3_009A9670, 0x9A9670, self, {a1, a2}); }
inline s32 BotTaskDogfight_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_009A9810, 0x9A9810, self, {a1, a2}); }
inline s32 BotTaskDogfight_SwitchState(Word self, Word a1) { return callVia<s32>(k3_009A9D50, 0x9A9D50, self, {a1}); }
inline s32 BotApproachDogfight_Save(Word self, Word a1) { return callVia<s32>(k3_009AA410, 0x9AA410, self, {a1}); }
inline s32 BotApproach_SaveAltitudeLeg(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_009BEAA0, 0x9BEAA0, self, {a1, a2, a3}); }
inline s32 BotApproach_BindToTask(Word self, Word a1) { return callVia<s32>(k3_009F9980, 0x9F9980, self, {a1}); }
inline s32 Matrix_BuildOrthogonalScaledAffineInverse(Word self, Word edx_) { return callRegisters<s32>(0xB63D50, self, edx_); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 ArchiveWriterRef_Open(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xBD5010, self, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 BotStateRegistry_ReadCurrent(Word self, Word a1, Word a2) { return callVia<s32>(k3_00411170, 0x411170, self, {a1, a2}); }
inline s32 BotStateRegistry_NameOrUndefined(Word self, Word a1) { return callVia<s32>(k3_00411430, 0x411430, self, {a1}); }
inline s32 BotStateRegistry_WriteCurrent(Word self, Word a1, Word a2) { return callVia<s32>(k3_00411450, 0x411450, self, {a1, a2}); }
inline Object_10* Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return call<Object_10*>(0x4142E0, self, {a1, a2}); }
inline Object_10* EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<Object_10*>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Math_MaxFloatByRef(Word self, Word edx_) { return callFloatRegisters(0x415550, self, edx_); }
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloat(0x419010, 0, {a1, a2, a3, a4, a5}); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloat(0x42B2F0, self); }
template <class... A> s32 FormatString256(A... a) { return call<s32>(0x4B8490, 0, {Word(a)...}); }
inline EntityPose* CommandTarget_ResolveObject(Word self) { return callVia<EntityPose*>(k3_00521EA0, 0x521EA0, self); }
inline s32 WeaponDirector_CurrentCommand(Word self) { return callVia<s32>(k3_0071BE40, 0x71BE40, self); }
inline u8 Game_PointOutsideMapBounds(Word self, Word a1) { return callVia<u8>(k3_0071C4F0, 0x71C4F0, self, {a1}); }
inline CommandTarget* EntityCommand_ActiveTargetDescriptor(Word self) { return callVia<CommandTarget*>(k3_0071EB60, 0x71EB60, self); }
inline s32 STL_String_AppendPtrCount(Word self, Word a1, Word a2) { return call<s32>(0x7B7CC0, self, {a1, a2}); }
inline s32 BotTask_BuildDebugString(Word a1, Word a2, Word a3) { return call<s32>(0x7B7E70, 0, {a1, a2, a3}); }
inline EntityPose* Unit_FindGunTarget(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callVia<EntityPose*>(k3_007B96F0, 0x7B96F0, self, {a1, a2, a3, a4, a5, a6, a7}); }
inline s32 Plane_NeighboursClearTarget(Word self) { return callVia<s32>(k3_007B9740, 0x7B9740, self); }
inline bool Unit_PilotTargetIs(Word self, Word a1) { return callVia<bool>(k3_007BBC10, 0x7BBC10, self, {a1}); }
inline float PlaneClass_LevelFlightSpeed(Word self) { return callFloatVia(k3_007C47F0, 0x7C47F0, self); }
inline float PlaneClass_StallRangeSpeed(Word self) { return callFloatVia(k3_007C4830, 0x7C4830, self); }
}
}
