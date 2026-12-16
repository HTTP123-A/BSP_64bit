// xweapons6e39e0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons6e39e0_types.h"

namespace game::xweapons6e39e0 {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kTable_SessionMessageRoot = 0xCE4974;   // table of functions
constexpr u32 kTable_WarningManager = 0xCF938C;   // table of functions
constexpr u32 kText_bberror = 0xCF9D64;   // "bberror"
constexpr u32 kText_bbv = 0xCF9D6C;   // "bbv"
constexpr u32 kText_bullet = 0xCF9D70;   // "_bullet"
constexpr u32 kText_bulletBase = 0xCF936C;   // "_bulletBase"
constexpr u32 kText_collOwner = 0xCF9D58;   // "collOwner"
constexpr u32 kText_flyTime = 0xCF9D08;   // "flyTime"
constexpr u32 kText_hitAnything = 0xCF9D1C;   // "hitAnything"
constexpr u32 kText_hitDamageMul = 0xCF9CEC;   // "hitDamageMul"
constexpr u32 kText_id = 0xCF16BC;   // "id"
constexpr u32 kText_owner = 0xCF9620;   // "owner"
constexpr u32 kText_ownerTime = 0xCF9D4C;   // "ownerTime"
constexpr u32 kText_ownerType = 0xCF9D40;   // "ownerType"
constexpr u32 kText_partyIndex = 0xCF9D34;   // "partyIndex"
constexpr u32 kText_penetration = 0xCF9CFC;   // "penetration"
constexpr u32 kText_playerIndex = 0xCF9D28;   // "playerIndex"
constexpr u32 kText_tracers = 0xCF9CE4;   // "tracers"
constexpr u32 kText_underWater = 0xCF9D10;   // "underWater"
inline s32& g_CE2220 = global<s32>(0xCE2220);
inline u8& g_E0AF20 = global<u8>(0xE0AF20);
inline Ref<Object_4>& g_E188A8 = global<Ref<Object_4>>(0xE188A8);
inline Ref<Object_27>& g_E188D8 = global<Ref<Object_27>>(0xE188D8);
inline float& g_F876A4 = global<float>(0xF876A4);
inline Ref<WarningManager>& g_F8A0C4 = global<Ref<WarningManager>>(0xF8A0C4);
namespace exe {
inline s32 LuaReader_Construct_placed(Word self, const void* arguments) { return callPlaced<s32>(0x4425C0, {{&Cpu::ecx, self}}, {}, arguments); }
inline float PilotBot_ThrowMul(Word self, Word a1) { return callFloatVia(k3_00999B70, 0x999B70, self, {a1}); }
inline s32 Node_PropagateRootRegistration(Word self, Word eax_, Word a1) { return callWith<s32>(0xB6D890, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1}); }
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 LuaReader_LeaveKeyThunk(Word self) { return call<s32>(0xBD7A20, self); }
inline s32 LuaReader_EnterKey(Word self, Word a1, Word a2) { return call<s32>(0xBD8E20, self, {a1, a2}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline float Math_TangentX87Float(Word a1) { return callFloat(0x412E20, 0, {a1}); }
inline Object_37* Vector3f_TransformAffinePoint(Word self, Word a1, Word a2) { return call<Object_37*>(0x4142E0, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 BitCursor_ReadBoolean(Word self, Word a1) { return callVia<s32>(k3_00428D70, 0x428D70, self, {a1}); }
inline s32 BitCursor_ReadWordBits(Word self, Word a1, Word a2) { return call<s32>(0x428E30, self, {a1, a2}); }
inline s32 Matrix_ExtractNormalizedBasisAngles(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x42D2E0, self, edx_, {a1, a2}); }
inline s32 function_440490(Word self, Word a1) { return callVia<s32>(k3_00440490, 0x440490, self, {a1}); }
inline s32 RefPtrSlot_Release(Word self) { return call<s32>(0x440A30, self); }
inline s32 LuaReader_DestroyStackInstance(Word self) { return callVia<s32>(k3_00441A20, 0x441A20, self); }
inline PointEffect* PointEffect_SetWorldPoint(Word self, Word a1) { return call<PointEffect*>(0x4842C0, self, {a1}); }
inline s32 RetainedReference_Assign(Word self, Word a1) { return call<s32>(0x4845D0, self, {a1}); }
inline PointEffect* PointEffect_SetWorldMatrix(Word self, Word a1) { return call<PointEffect*>(0x53D9C0, self, {a1}); }
inline u32 BombProjectile_SetVisible(Word self, Word a1) { return callVia<u32>(k3_006E0B40, 0x6E0B40, self, {a1}); }
inline s32 ObserverMember9348_CopyConstruct(Word self, Word a1) { return call<s32>(0x6E6670, self, {a1}); }
inline s32 SaveWriter_WriteObserverRef9348(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8) { return call<s32>(0x6E6810, self, {a1, a2, a3, a4, a5, a6, a7, a8}); }
inline PointEffect* Projectile_BindOwner(Word self, Word a1) { return call<PointEffect*>(0x6E6BB0, self, {a1}); }
inline s32 BulletBase_ReadState(Word self, Word a1) { return call<s32>(0x6E7850, self, {a1}); }
inline s32 Gun_Destruct(Word self) { return call<s32>(0x72D950, self); }
inline s32 SessionMessage_ReadExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B4C0, 0x75B4C0, self, {a1}); }
inline s32 MParatrooper_SetLandingPos(Word self, Word a1) { return callVia<s32>(k3_007AB230, 0x7AB230, self, {a1}); }
inline PointEffect* Matrix_OrthonormalizeBasisRows(Word self) { return call<PointEffect*>(0x85DC80, self); }
inline PointEffect* Effect_UpdateChildren(Word self, Word a1, Word a2) { return call<PointEffect*>(0x867790, self, {a1, a2}); }
inline s32 PointEffect_StopChildren(Word self) { return call<s32>(0x867B10, self); }
inline s32 PointEffect_CreateFromMatrix(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x868420, self, edx_, {a1, a2, a3, a4}); }
inline s32 PointEffect_CreateWithParentMatrix(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5) { return callRegisters<s32>(0x8687C0, self, edx_, {a1, a2, a3, a4, a5}); }
inline s32 MissionScoring_RecordDropInterval(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0090E670, 0x90E670, self, {a1, a2, a3}); }
inline Object_21* EntityAncestor(Word self, Word a1) { return callVia<Object_21*>(k3_00923810, 0x923810, self, {a1}); }
inline s32 Entity_InheritRaceAndActivate(Word self) { return callVia<s32>(k3_00923840, 0x923840, self); }
inline s32 SEntity_GetSavedEntityLuaData(Word self, Word a1) { return callVia<s32>(k3_009238A0, 0x9238A0, self, {a1}); }
inline bool PartySlot_IsAiHeld(Word a1) { return call<bool>(0x927F10, 0, {a1}); }
inline PointEffect* Owner_RegisterProjectile(Word self, Word a1) { return call<PointEffect*>(0x9555A0, self, {a1}); }
inline s32 WarningManager_DispatchAmmoTypeChannel(Word self, Word a1) { return callVia<s32>(k3_00984BA0, 0x984BA0, self, {a1}); }
}
}
