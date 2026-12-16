// xeffects822560e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffects822560e_types.h"

namespace game::xeffects822560e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_Node = 0xD0C8C8;   // table of functions
constexpr u32 kTable_RainDescriptor = 0xD0D3AC;   // table of functions
constexpr u32 kText_PeriszkopSullyesztoDolog = 0xD0C1C4;   // "PeriszkopSullyesztoDolog:"
constexpr u32 kText_raindrop_tga = 0xD0D3B0;   // "raindrop.tga"
inline Ref<Object_8>& g_E188A8 = global<Ref<Object_8>>(0xE188A8);
inline float& g_F87574 = global<float>(0xF87574);
inline float& g_F87578 = global<float>(0xF87578);
inline float& g_F8757C = global<float>(0xF8757C);
namespace exe {
inline s32 Transform_RefreshWorldMatrix(Word self) { return call<s32>(0xB6DB70, self); }
inline s32 GeneratedModel_Construct(Word self, Word a1) { return call<s32>(0xB75030, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline s32 Explosion_NotifyBlastSites(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428800, 0x428800, self, {a1, a2}); }
inline s32 Geometry_NormalizeVectorWithFloor(Word self) { return call<s32>(0x42B260, self); }
inline float Vector3_LengthFloatThreshold(Word self) { return callFloat(0x42B2F0, self); }
inline s32 HitRecord_SetShot(Word self, Word a1) { return call<s32>(0x470350, self, {a1}); }
inline s32 HitRecord_Destroy(Word self) { return callVia<s32>(k3_004704B0, 0x4704B0, self); }
inline s32 NativeNode_SetHierarchyMask(Word self, Word a1) { return callVia<s32>(k3_007099C0, 0x7099C0, self, {a1}); }
inline s32 ShipUnit_StopWreckEffects(Word self) { return call<s32>(0x818970, self); }
inline u32 function_81DBD0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<u32>(k3_0081DBD0, 0x81DBD0, self, {a1, a2, a3, a4, a5}); }
inline u32 STL_Vector_InsertN(Word self, Word a1, Word a2, Word a3, Word a4) { return call<u32>(0x81E8C0, self, {a1, a2, a3, a4}); }
inline u32 function_822560(Word self, Word a1, Word a2, Word a3) { return callVia<u32>(k3_00822560, 0x822560, self, {a1, a2, a3}); }
inline s32 Matrix_RotateBasisAboutAxis(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_0085E880, 0x85E880, self, edx_, {a1, a2}); }
inline s32 PointEffect_StopChildren(Word self) { return call<s32>(0x867B10, self); }
inline s32 Explosion_GatherHitRecords(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<s32>(0x904470, 0, {a1, a2, a3, a4, a5, a6}); }
inline s32 DeferredEntityEventQueue_Push(Word self, Word edx_) { return callRegistersVia<s32>(k3_00926E80, 0x926E80, self, edx_); }
inline s32 UnitController_ClearHullShapeFields(Word self) { return callVia<s32>(k3_0092BD30, 0x92BD30, self); }
inline s32 Unit_ReleaseEffects(Word self) { return call<s32>(0x95D400, self); }
}
}
