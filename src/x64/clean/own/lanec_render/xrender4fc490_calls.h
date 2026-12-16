// xrender4fc490_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xrender4fc490_types.h"

namespace game::xrender4fc490 {
constexpr u32 kTable_bad_alloc_std = 0xD6923C;   // table of functions
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline u8& g_E17BF2 = global<u8>(0xE17BF2);
inline Ref<Object_29>& g_E188A8 = global<Ref<Object_29>>(0xE188A8);
namespace exe {
inline s32 BotTask_SetOwner25C(Word self, Word a1) { return callVia<s32>(k3_0099B650, 0x99B650, self, {a1}); }
inline s32 BotApproachTargetRef_Update(Word self, Word a1) { return call<s32>(0x9FADA0, self, {a1}); }
inline Object_2* operator_new(Word a1) { return call<Object_2*>(0xBF55BE, 0, {a1}); }
inline s32 exception(Word self, Word a1) { return call<s32>(0xBF6340, self, {a1}); }
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF67A7, 0, {a1, a2, a3, a4}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 memchr(Word a1, Word a2, Word a3) { return call<s32>(0xBFA700, 0, {a1, a2, a3}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline float Vector2f_LengthWithCutoff(Word self) { return callFloatVia(k3_00414C60, 0x414C60, self); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline Object_30* EntityPose_GetWorldPositionRefreshed(Word self) { return call<Object_30*>(0x427EB0, self); }
inline s32 function_4FC490(Word a1, Word a2, Word a3) { return call<s32>(0x4FC490, 0, {a1, a2, a3}); }
inline s32 STL_CheckedDwordVector_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4FCBE0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_4FDCA0(Word self) { return call<s32>(0x4FDCA0, self); }
inline bool TMPL_DwordVector_ConstructN(Word self, Word a1) { return callVia<bool>(k3_00505750, 0x505750, self, {a1}); }
inline bool Gun_IsArtilleryKind(Word self) { return callVia<bool>(k3_005459B0, 0x5459B0, self); }
inline bool Unit_IsRoleOpenToSlot(Word self, Word a1, Word a2) { return callVia<bool>(k3_0059BBD0, 0x59BBD0, self, {a1, a2}); }
inline s32 STL_MoveDwords(Word a1, Word a2, Word a3) { return call<s32>(0x710700, 0, {a1, a2, a3}); }
inline s32 UnitPartCollisionShape_CopyConstruct(Word a1, Word a2) { return callVia<s32>(k3_00711020, 0x711020, 0, {a1, a2}); }
inline s32 STL_CheckedDwordVector_CopyConstruct(Word self, Word a1) { return call<s32>(0x712040, self, {a1}); }
inline s32 STL_Vector_Assign(Word self, Word a1) { return call<s32>(0x712100, self, {a1}); }
inline bool Gun_IsAntiAirKind(Word self) { return callVia<bool>(k3_00728A90, 0x728A90, self); }
inline bool WeaponController_HasGeneralBombOrdnance(Word self, Word a1) { return callVia<bool>(k3_007B9320, 0x7B9320, self, {a1}); }
inline float Weapon_DropFallTime(Word self, Word a1) { return callFloatVia(k3_007BCC80, 0x7BCC80, self, {a1}); }
inline bool Submarine_IsShallowEnoughToEngage(Word self) { return callVia<bool>(k3_008527E0, 0x8527E0, self); }
}
}
