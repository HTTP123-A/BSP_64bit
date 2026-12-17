// xscene718b30e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene718b30e_types.h"

namespace game::xscene718b30e {
constexpr u32 kTable_GameResourceInstance = game::exe::var::rdata::rdata_CFD8E0;   // table of functions
constexpr u32 kTable_ResourceItemZoneDesc = game::exe::var::rdata::rdata_CFD888;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline s32& g_E188DC = global<s32>(game::exe::var::shipUnit::controlledUnit);
namespace exe {
inline s32 ResourceItem_ConstructReferenceBase(Word self) { return callVia<s32>(k3_00B868B0, game::exe::fn::physics::startResource, self); }
inline s32 ResourceInstance_Destroy(Word self) { return callVia<s32>(k3_00B89DB0, game::exe::fn::files::BSP_ResourceInstance_Destroy, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline s32 ControlledListener_Publish(Word self) { return callVia<s32>(k3_004BCA80, game::exe::fn::shipUnit::endControl, self); }
inline s32 STL_LegacySboString_CompareSubstring(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_004BEB60, game::exe::fn::other::STL_LegacySboString_CompareSubstring_004beb60, self, {a1, a2, a3, a4}); }
inline Object_6* PartNamedRecord_CopyLegacyName(Word self, Word a1) { return callVia<Object_6*>(k3_00711C30, game::exe::fn::other::BSP_PartNamedRecord_CopyLegacyName, self, {a1}); }
inline s32 ZoneDescResourceParser_ReadItem(Word self, Word a1) { return callVia<s32>(k3_00719080, game::exe::fn::files::BSP_ZoneDescResourceParser_ReadItem, self, {a1}); }
}
}
