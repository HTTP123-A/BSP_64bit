// xplanes7d7a10e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes7d7a10e_types.h"

namespace game::xplanes7d7a10e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_CommandControllerBase = 0xCFD99C;   // table of functions
constexpr u32 kTable_MPlaneFighter = 0xD06920;   // table of functions
constexpr u32 kTable_MPlaneFighter_ = 0xD06908;   // table of functions
constexpr u32 kTable_MPlaneFighter__ = 0xD06900;   // table of functions
constexpr u32 kTable_MPlaneFighter___ = 0xD068FC;   // table of functions
constexpr u32 kTable_MPlaneFighter____ = 0xD068F4;   // table of functions
constexpr u32 kTable_MPlaneFighter_____ = 0xD068DC;   // table of functions
constexpr u32 kTable_MPlaneFighter______ = 0xD068D8;   // table of functions
constexpr u32 kTable_MPlaneFighter_______ = 0xD06898;   // table of functions
constexpr u32 kTable_PlaneActuatorBlock = 0xD0862C;   // table of functions
constexpr u32 kTable_PlaneFlightController = 0xD06848;   // table of functions
constexpr u32 kTable_PlaneFlightController_ = 0xD06844;   // table of functions
constexpr u32 kTable_PlaneNeighbours = 0xD06B88;   // table of functions
constexpr u32 kText_default = 0xCE4830;   // "default"
inline s32& g_F87330 = global<s32>(0xF87330);
inline s32& g_F87334 = global<s32>(0xF87334);
inline float& g_F87574 = global<float>(0xF87574);
inline float& g_F87578 = global<float>(0xF87578);
inline float& g_F8757C = global<float>(0xF8757C);
namespace exe {
inline s32 function_B78670(Word self, Word a1) { return callVia<s32>(k3_00B78670, 0xB78670, self, {a1}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline MPlaneFighter* operator_new(Word a1) { return call<MPlaneFighter*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline Vec3* function_4181A0(Word self, Word a1) { return callVia<Vec3*>(k3_004181A0, 0x4181A0, self, {a1}); }
inline Vec3* Vector3f_SetRandomUnitDirection(Word self) { return callVia<Vec3*>(k3_00439950, 0x439950, self); }
inline s32 RetainedReference_Assign(Word self, Word a1) { return call<s32>(0x4845D0, self, {a1}); }
inline s32 CallbackOwner_Destroy(Word self) { return call<s32>(0x695870, self); }
inline s32 FollowObserverMember_Destroy(Word self) { return callVia<s32>(k3_006CDD70, 0x6CDD70, self); }
inline s32 PlaneUnitInstance_Construct(Word self, Word a1, Word a2) { return call<s32>(0x7CFD20, self, {a1, a2}); }
inline MPlaneFighter* MPlaneFighter_Construct(Word self, Word a1) { return callVia<MPlaneFighter*>(k3_007DD9B0, 0x7DD9B0, self, {a1}); }
inline s32 PointEffect_Create(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5) { return callRegistersVia<s32>(k3_008689C0, 0x8689C0, self, edx_, {a1, a2, a3, a4, a5}); }
inline s32 TickSubnode_BaseCleanup(Word self) { return callVia<s32>(k3_00875B30, 0x875B30, self); }
inline s32 TickSubnode_Reparent(Word self, Word a1) { return call<s32>(0x876020, self, {a1}); }
inline s32 Unit_SetVehicleClass(Word self, Word a1) { return callVia<s32>(k3_009553D0, 0x9553D0, self, {a1}); }
}
}
