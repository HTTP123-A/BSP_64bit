// xeffects4b2030e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xeffects4b2030e_types.h"

namespace game::xeffects4b2030e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_Wreck = 0xCE71A8;   // table of functions
constexpr u32 kTable_WreckClass = 0xCE72CC;   // table of functions
constexpr u32 kTable_Wreck_ = 0xCE7190;   // table of functions
constexpr u32 kTable_Wreck__ = 0xCE7188;   // table of functions
constexpr u32 kText_A = 0xCE3818;   // "@$A"
constexpr u32 kText_Duration = 0xCE7340;   // "Duration"
constexpr u32 kText_Fire = 0xCE7310;   // "Fire"
constexpr u32 kText_Smoke = 0xCE72E4;   // "Smoke"
constexpr u32 kText_WreckClass = 0xCE7350;   // "WreckClass"
constexpr u32 kText__0_K = 0xCE734C;   // "0<K"
constexpr u32 kText_state = 0xCE7324;   // "state"
constexpr u32 kText_timeLeft = 0xCE7318;   // "timeLeft"
constexpr u32 kText_wreck = 0xCE732C;   // "_wreck"
inline s32& g_CE221C = global<s32>(0xCE221C);
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline s32& g_E187F8 = global<s32>(0xE187F8);
inline s32& g_E188A8 = global<s32>(0xE188A8);
inline s32& g_F8765C = global<s32>(0xF8765C);
namespace exe {
inline s32 LuaReader_Construct_placed(Word self, const void* arguments) { return callPlaced<s32>(0x4425C0, {{&Cpu::ecx, self}}, {}, arguments); }
inline Ref<PointEffect>* PointEffect_CreateWithParentMatrix_placed(Word self, Word edx_, const void* arguments) { return callPlaced<Ref<PointEffect>*>(0x8687C0, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}}, {}, arguments); }
inline s32 Matrix_BuildOrthogonalScaledAffineInverse(Word self, Word edx_) { return callRegisters<s32>(0xB63D50, self, edx_); }
inline Ref<NamedClassBase>* LuaObject_Destruct(Word self, Word eax_) { return callWith<Ref<NamedClassBase>*>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_GetByName(Word self, Word a1, Word a2) { return call<s32>(0xB67800, self, {a1, a2}); }
inline s32 LuaStateOwner_GetGlobals(Word self, Word a1) { return call<s32>(0xB67980, self, {a1}); }
inline s32 LuaObject_GetByNativeString(Word self, Word a1, Word a2) { return call<s32>(0xB68100, self, {a1, a2}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 LuaReader_ReadField(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBD6830, self, {a1, a2, a3, a4}); }
inline s32 LuaReader_LeaveKeyThunk(Word self) { return call<s32>(0xBD7A20, self); }
inline s32 LuaReader_EnterKey(Word self, Word a1, Word a2) { return call<s32>(0xBD8E20, self, {a1, a2}); }
inline ClassEntity37* operator_new(Word a1) { return call<ClassEntity37*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 SceneNode_InvalidateSubtreePose(Word self) { return call<s32>(0x42ED50, self); }
inline Vec3* Vector3f_TransformProjectPoint(Word self, Word edx_, Word a1, Word a2) { return callRegisters<Vec3*>(0x439820, self, edx_, {a1, a2}); }
inline s32 LuaReader_DestroyStackInstance(Word self) { return callVia<s32>(k3_00441A20, 0x441A20, self); }
inline s32 ClassEntity_SetClass(Word self, Word a1) { return callVia<s32>(k3_0047B9E0, 0x47B9E0, self, {a1}); }
inline s32 ClassEntity37_DestructBase(Word self, Word ebx_) { return callWith<s32>(0x487380, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 NamedClassBase_Construct(Word self) { return callVia<s32>(k3_00489E60, 0x489E60, self); }
inline s32 ClassEntity37_ConstructBase(Word self) { return call<s32>(0x489F30, self); }
inline s32 ClassEntity37_SEntityInitBase(Word self) { return callVia<s32>(k3_0048DBD0, 0x48DBD0, self); }
inline s32 function_4B1B70(Word self) { return call<s32>(0x4B1B70, self); }
inline Object_21* function_4B1DD0() { return call<Object_21*>(0x4B1DD0, 0); }
inline s32 Wreck_PlaceOnSurface(Word self) { return callVia<s32>(k3_004B2760, 0x4B2760, self); }
inline s32 function_4B29B0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4B29B0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_4B2DD0(Word self, Word a1) { return call<s32>(0x4B2DD0, self, {a1}); }
inline s32 function_4B3170(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4B3170, self, {a1, a2, a3, a4, a5}); }
inline Ref<NamedClassBase>* function_4B39B0(Word self, Word a1) { return call<Ref<NamedClassBase>*>(0x4B39B0, self, {a1}); }
inline Object_25* WreckClassRegistry_GetSingleton(Word self) { return call<Object_25*>(0x4B3C50, self); }
inline NamedClassBase* WreckClass_GetOrCreate(Word self) { return callVia<NamedClassBase*>(k3_004B3D20, 0x4B3D20, self); }
inline s32 Matrix_OrthonormalizeFromRowYThenZ(Word self) { return call<s32>(0x85DAD0, self); }
inline s32 PointEffect_StopChildren(Word self) { return call<s32>(0x867B10, self); }
inline float Landscape_ForwardLocalHeight(Word self, Word a1, Word a2) { return callFloatVia(k3_0087FA20, 0x87FA20, self, {a1, a2}); }
inline Vec3* Landscape_ForwardLocalNormal(Word self, Word a1, Word a2, Word a3) { return callVia<Vec3*>(k3_0087FB90, 0x87FB90, self, {a1, a2, a3}); }
inline Object_16* ScenePropertyBag_Find(Word self, Word a1) { return callVia<Object_16*>(k3_008F2260, 0x8F2260, self, {a1}); }
inline EntityPose* World_LandscapeAt(Word self, Word a1) { return call<EntityPose*>(0x9039D0, self, {a1}); }
inline s32 SEntity_GetSavedEntityLuaData(Word self, Word a1) { return callVia<s32>(k3_009238A0, 0x9238A0, self, {a1}); }
inline s32 SEntity_PushPending(Word self) { return callVia<s32>(k3_00926BE0, 0x926BE0, self); }
}
}
