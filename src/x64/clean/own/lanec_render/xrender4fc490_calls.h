// xrender4fc490_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrender4fc490_types.h"

namespace game::xrender4fc490 {
constexpr u32 kTable_bad_alloc_std = game::exe::var::rdata::rdata_D6923C;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline u8& g_E17BF2 = global<u8>(game::exe::var::ai::squadronsStayValue);
inline Ref<Object_29>& g_E188A8 = global<Ref<Object_29>>(game::exe::var::theGame);
namespace exe {
inline s32 BotTask_SetOwner25C(Word self, Word a1) { return callVia<s32>(k3_0099B650, game::exe::fn::ai::BSP_BotTask_SetOwner25C, self, {a1}); }
inline s32 BotApproachTargetRef_Update(Word self, Word a1) { return callVia<s32>(k3_009FADA0, game::exe::fn::ai::BSP_BotApproachTargetRef_Update, self, {a1}); }
inline Object_2* operator_new(Word a1) { return call<Object_2*>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 exception(Word self, Word a1) { return call<s32>(game::exe::fn::other::exception, self, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF67A7, game::exe::fn::other::memmove_s, 0, {a1, a2, a3, a4}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 memchr(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BFA700, game::exe::fn::other::memchr, 0, {a1, a2, a3}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline float Vector2f_LengthWithCutoff(Word self) { return callFloatVia(k3_00414C60, game::exe::fn::other::BSP_Vector2f_LengthWithCutoff, self); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline Object_30* EntityPose_GetWorldPositionRefreshed(Word self) { return callVia<Object_30*>(k3_00427EB0, game::exe::fn::entity::worldPosition, self); }
inline s32 function_4FC490(Word a1, Word a2, Word a3) { return callVia<s32>(k3_004FC490, game::exe::fn::scene::fn_4FC490, 0, {a1, a2, a3}); }
inline s32 STL_CheckedDwordVector_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004FCBE0, game::exe::fn::other::STL_CheckedDwordVector_EraseRange_004fcbe0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_4FDCA0(Word self) { return callVia<s32>(k3_004FDCA0, game::exe::fn::scene::fn_4FDCA0, self); }
inline bool TMPL_DwordVector_ConstructN(Word self, Word a1) { return callVia<bool>(k3_00505750, game::exe::fn::other::TMPL_DwordVector_ConstructN_00505750, self, {a1}); }
inline bool Gun_IsArtilleryKind(Word self) { return callVia<bool>(k3_005459B0, game::exe::fn::gun::isArtillery, self); }
inline bool Unit_IsRoleOpenToSlot(Word self, Word a1, Word a2) { return callVia<bool>(k3_0059BBD0, game::exe::fn::unit::roleOpenToSlot, self, {a1, a2}); }
inline s32 STL_MoveDwords(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00710700, game::exe::fn::other::STL_MoveDwords_00710700, 0, {a1, a2, a3}); }
inline s32 UnitPartCollisionShape_CopyConstruct(Word a1, Word a2) { return callVia<s32>(k3_00711020, game::exe::fn::other::BSP_UnitPartCollisionShape_CopyConstruct, 0, {a1, a2}); }
inline s32 STL_CheckedDwordVector_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00712040, game::exe::fn::other::STL_CheckedDwordVector_CopyConstruct_00712040, self, {a1}); }
inline s32 STL_Vector_Assign(Word self, Word a1) { return callVia<s32>(k3_00712100, game::exe::fn::other::STL_Vector_Assign_00712100, self, {a1}); }
inline bool Gun_IsAntiAirKind(Word self) { return callVia<bool>(k3_00728A90, game::exe::fn::gun::isAntiAir, self); }
inline bool WeaponController_HasGeneralBombOrdnance(Word self, Word a1) { return callVia<bool>(k3_007B9320, game::exe::fn::armedPlane::carriesBombs, self, {a1}); }
inline float Weapon_DropFallTime(Word self, Word a1) { return callFloatVia(k3_007BCC80, game::exe::fn::weapon::dropFallTime, self, {a1}); }
inline bool Submarine_IsShallowEnoughToEngage(Word self) { return callVia<bool>(k3_008527E0, game::exe::fn::submarine::tubesCanFire, self); }
}
}
