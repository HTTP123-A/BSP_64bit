// xweapons431f70_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons431f70_types.h"

namespace game::xweapons431f70 {
constexpr u32 kTable_GunShotCommand = 0xCFE4F8;   // table of functions
constexpr u32 kTable_bad_alloc_std = 0xD6923C;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline s32& g_E0B588 = global<s32>(0xE0B588);
inline Ref<Object_9>& g_E188A8 = global<Ref<Object_9>>(0xE188A8);
inline float& g_F876A4 = global<float>(0xF876A4);
inline Ref<Object_42>& g_F8D394 = global<Ref<Object_42>>(0xF8D394);
namespace exe {
inline s32 ModelNoteList_FindByName_placed(Word self, Word a1, Word a2, Word a3, Word a4, const void* arguments) { return callPlaced<s32>(0x71AAE0, {{&Cpu::ecx, self}}, {a1, a2, a3, a4}, arguments); }
inline s32 FoliageEntryNode_DrawBox(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AE0A50, 0xAE0A50, self, {a1, a2}); }
inline s32 FoliageEntryNode_DebugDraw(Word self, Word a1) { return call<s32>(0xAE15E0, self, {a1}); }
inline s32 FoliageEntry_DebugDrawQuadtree_Provisional(Word self) { return call<s32>(0xAE1670, self); }
inline s32 FoliageQuadNode_DebugDraw(Word self, Word a1) { return call<s32>(0xAE37F0, self, {a1}); }
inline s32 FoliageGroup_DebugDrawQuadtree(Word self) { return call<s32>(0xAE4040, self); }
inline s32 Transform_RefreshWorldMatrix(Word self) { return call<s32>(0xB6DB70, self); }
inline Object_28* operator_new(Word a1) { return call<Object_28*>(0xBF55BE, 0, {a1}); }
inline s32 exception(Word self, Word a1) { return call<s32>(0xBF6340, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline u32 EntityPose_GetWorldPositionRefreshed(Word self) { return call<u32>(0x427EB0, self); }
inline s32 STL_allocator_allocate(Word self) { return call<s32>(0x42BF40, self); }
inline s32 STL_xlen_throw() { return call<s32>(0x431F70, 0); }
inline s32 STL_NativeStringRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x432050, self, edx_, {a1, a2}); }
inline float Math_SubtractWrappedAngle(Word a1, Word a2) { return callFloat(0x438B10, 0, {a1, a2}); }
inline s32 STL_NativeStringRange_CopyBackward(Word a1, Word a2, Word a3) { return call<s32>(0x44BC50, 0, {a1, a2, a3}); }
inline s32 STL_NativeStringRange_Fill(Word a1, Word a2, Word a3) { return call<s32>(0x44C770, 0, {a1, a2, a3}); }
inline s32 STL_NativeStringRange_UninitializedCopy(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x44D0C0, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_NativeStringRange_CopyBackwardDispatch(Word a1, Word a2, Word a3) { return call<s32>(0x44D850, 0, {a1, a2, a3}); }
inline s32 STL_NativeStringRange_UninitializedFillN(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x44DB60, self, {a1, a2, a3}); }
inline s32 STL_TagDispatch(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x44F170, self, {a1, a2, a3}); }
inline s32 Lighting_DirectionFromAngles(Word self, Word a1, Word a2) { return call<s32>(0x4B4D80, self, {a1, a2}); }
inline s32 EntityHandleTable_Resolve(Word self) { return call<s32>(0x521E30, self); }
inline bool Unit_RoleIsAiHeld(Word self, Word a1) { return callVia<bool>(k3_00521E70, 0x521E70, self, {a1}); }
inline bool Gun_IsArtilleryKind(Word self) { return callVia<bool>(k3_005459B0, 0x5459B0, self); }
inline bool Gun_IsTorpedoClassLauncher(Word self) { return call<bool>(0x5459E0, self); }
inline Ref<GunPlatform>* TMPL_RefPtrArray_AtGrow(Word self, Word ebx_, Word a1) { return callWith<Ref<GunPlatform>*>(0x5472D0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline bool Gun_IsOperational(Word self) { return call<bool>(0x729F10, self); }
inline s32 Gun_ReleasePlayerControl(Word self) { return callVia<s32>(k3_00729F70, 0x729F70, self); }
inline s32 Gun_SetShotCommand(Word self, Word a1) { return callVia<s32>(k3_0072AC20, 0x72AC20, self, {a1}); }
inline float Gun_TorpedoSwimDepth(Word self) { return callFloat(0x72C970, self); }
inline u32 TorpedoShotCommand_Construct(Word self, Word a1, Word a2, Word a3) { return call<u32>(0x7311B0, self, {a1, a2, a3}); }
inline bool GunPlatform_AnglesInFireWindow(Word self, Word a1, Word a2) { return call<bool>(0x7F60A0, self, {a1, a2}); }
inline bool GunDevice_FunctionIs8Or9(Word self) { return call<bool>(0x80F750, self); }
inline s32 Gun_ApplyAimMessageIfFunction6(Word self, Word a1) { return call<s32>(0x84C500, self, {a1}); }
inline s32 Unit_SetGunAimRecord(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00859830, 0x859830, self, {a1, a2, a3, a4, a5}); }
inline float TurningGun_FilterHeadingToTraverse(Word self, Word ebx_, Word a1, Word a2) { return callWithFloat(0x85AB50, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline bool TurningGun_SetTargetAngles(Word self, Word a1, Word a2) { return call<bool>(0x85ABA0, self, {a1, a2}); }
inline bool UnitGunneryAi_TargetClassAllowed(Word self, Word a1, Word a2) { return callVia<bool>(k3_00862820, 0x862820, self, {a1, a2}); }
inline float function_8FB520() { return callFloat(0x8FB520, 0); }
inline bool PartySlot_IsAiHeld(Word a1) { return call<bool>(0x927F10, 0, {a1}); }
inline bool UnitInstance_IsLocalPlayerRole(Word self, Word a1) { return callVia<bool>(k3_00927F30, 0x927F30, self, {a1}); }
inline bool Unit_GunAimMessageAcceptsDevice(Word a1, Word a2) { return call<bool>(0x954210, 0, {a1, a2}); }
inline bool Gun_SolveGravityArc(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<bool>(0x955630, self, edx_, {a1, a2, a3, a4}); }
inline s32 Device_AimDirectionToLocalPair(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00955830, 0x955830, self, edx_, {a1, a2}); }
inline s32 Aim_ResolveRayToWorldPoint(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegisters<s32>(0x957740, self, edx_, {a1, a2, a3}); }
inline s32 function_957BD0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7) { return callRegistersVia<s32>(k3_00957BD0, 0x957BD0, self, edx_, {a1, a2, a3, a4, a5, a6, a7}); }
}
}
