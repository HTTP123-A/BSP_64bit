// xmission7211b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmission7211b0e_types.h"

namespace game::xmission7211b0e {
constexpr u32 kTable_SessionMessage = game::exe::var::rdata::rdata_CFDB90;   // table of functions
constexpr u32 kTable_ShotCommandBase = game::exe::var::rdata::rdata_CFE2B8;   // table of functions
inline Ref<Object_19>& g_E198C4 = global<Ref<Object_19>>(game::exe::var::view);
inline Ref<Object_7>& g_E19A70 = global<Ref<Object_7>>(game::exe::var::data::data_E19A70);
inline float& g_F87574 = global<float>(game::exe::var::nowhere);
inline float& g_F87578 = global<float>(game::exe::var::data::data_F87578);
inline float& g_F8757C = global<float>(game::exe::var::data::data_F8757C);
inline float& g_F876A4 = global<float>(game::exe::var::gameTime);
inline s32& g_F89A0C = global<s32>(game::exe::var::planes::lowNumbers);
inline s32& g_F89A10 = global<s32>(game::exe::var::data::endOfFirstUnits);
inline Ref<Object_12>& g_F89A54 = global<Ref<Object_12>>(game::exe::var::data::firstUnitTable);
inline s32& g_F89A60 = global<s32>(game::exe::var::planes::highNumbers);
inline Ref<Object_12>& g_F89AA8 = global<Ref<Object_12>>(game::exe::var::data::secondUnitTable);
namespace exe {
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 BitCursor_ReadUnsignedDword(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428D10, game::exe::fn::other::BSP_BitCursor_ReadUnsignedDword, self, {a1, a2}); }
inline s32 BitCursor_ReadBoolean(Word self, Word a1) { return callVia<s32>(k3_00428D70, game::exe::fn::other::BSP_BitCursor_ReadBoolean, self, {a1}); }
inline s32 BitCursor_ReadWordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428E30, game::exe::fn::reader::bits, self, {a1, a2}); }
inline s32 BitCursor_WriteUnsignedDwordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429070, game::exe::fn::other::BSP_BitCursor_WriteUnsignedDwordBits, self, {a1, a2}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return callVia<s32>(k3_004290B0, game::exe::fn::other::BSP_BitCursor_WriteBoolean, self, {a1}); }
inline s32 BitCursor_ReadNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004293F0, game::exe::fn::reader::float32, self, {a1, a2, a3, a4, a5}); }
inline s32 CommandTarget_FromEntity(Word self, Word a1, Word a2) { return callVia<s32>(k3_00465080, game::exe::fn::planes::targetOfUnit, self, {a1, a2}); }
inline s32 function_5BCAB0(Word self) { return callVia<s32>(k3_005BCAB0, game::exe::fn::menu::hideCountdown, self); }
inline s32 LuaVariantVector_Resize(Word self, Word a1) { return callVia<s32>(k3_006B88E0, game::exe::fn::script::BSP_LuaVariantVector_Resize, self, {a1}); }
inline s32 WeaponDirector_SetFlags1CC(Word self, Word a1) { return callVia<s32>(k3_0071C0A0, game::exe::fn::weapons::BSP_WeaponDirector_SetFlags1CC, self, {a1}); }
inline s32 WeaponDirector_SetOverrideCommand(Word self, Word a1, Word a2) { return callVia<s32>(k3_0071E7F0, game::exe::fn::weapons::BSP_WeaponDirector_SetOverrideCommand, self, {a1, a2}); }
inline s32 WeaponDirector_ClearAllCommandSlots(Word self) { return callVia<s32>(k3_00720CA0, game::exe::fn::weapons::BSP_WeaponDirector_ClearAllCommandSlots, self); }
inline s32 CommandTargetDescriptor_Build(Word self, Word a1, Word a2) { return callVia<s32>(k3_00721090, game::exe::fn::ai::BSP_CommandTargetDescriptor_Build, self, {a1, a2}); }
inline s32 CommandTargetDescriptor_Write(Word self, Word a1) { return callVia<s32>(k3_00721100, game::exe::fn::ai::BSP_CommandTargetDescriptor_Write, self, {a1}); }
inline s32 CommandTargetDescriptor_Read(Word self, Word a1) { return callVia<s32>(k3_007211B0, game::exe::fn::ai::BSP_CommandTargetDescriptor_Read, self, {a1}); }
inline CommandRecord* CommandRecord_Build(Word self, Word a1, Word a2, Word a3) { return callVia<CommandRecord*>(k3_00721760, game::exe::fn::other::BSP_CommandRecord_Build, self, {a1, a2, a3}); }
inline CommandTarget* CommandTargetDescriptor_ToTarget(Word self, Word a1) { return callVia<CommandTarget*>(k3_007217C0, game::exe::fn::ai::BSP_CommandTargetDescriptor_ToTarget, self, {a1}); }
inline s32 CommandControllerStateMessage_Apply(Word self, Word a1) { return callVia<s32>(k3_00721890, game::exe::fn::director::applyBase, self, {a1}); }
}
}
