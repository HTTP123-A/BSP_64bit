// xmission7211b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xmission7211b0e_types.h"

namespace game::xmission7211b0e {
constexpr u32 kTable_SessionMessage = 0xCFDB90;   // table of functions
constexpr u32 kTable_ShotCommandBase = 0xCFE2B8;   // table of functions
inline Ref<Object_19>& g_E198C4 = global<Ref<Object_19>>(0xE198C4);
inline Ref<Object_7>& g_E19A70 = global<Ref<Object_7>>(0xE19A70);
inline float& g_F87574 = global<float>(0xF87574);
inline float& g_F87578 = global<float>(0xF87578);
inline float& g_F8757C = global<float>(0xF8757C);
inline float& g_F876A4 = global<float>(0xF876A4);
inline s32& g_F89A0C = global<s32>(0xF89A0C);
inline s32& g_F89A10 = global<s32>(0xF89A10);
inline Ref<Object_12>& g_F89A54 = global<Ref<Object_12>>(0xF89A54);
inline s32& g_F89A60 = global<s32>(0xF89A60);
inline Ref<Object_12>& g_F89AA8 = global<Ref<Object_12>>(0xF89AA8);
namespace exe {
inline s32 free_BF65AC(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 BitCursor_ReadUnsignedDword(Word self, Word a1, Word a2) { return call<s32>(0x428D10, self, {a1, a2}); }
inline s32 BitCursor_ReadBoolean(Word self, Word a1) { return call<s32>(0x428D70, self, {a1}); }
inline s32 BitCursor_ReadWordBits(Word self, Word a1, Word a2) { return call<s32>(0x428E30, self, {a1, a2}); }
inline s32 BitCursor_WriteUnsignedDwordBits(Word self, Word a1, Word a2) { return call<s32>(0x429070, self, {a1, a2}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return call<s32>(0x4290B0, self, {a1}); }
inline s32 BitCursor_ReadNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4293F0, self, {a1, a2, a3, a4, a5}); }
inline s32 CommandTarget_FromEntity(Word self, Word a1, Word a2) { return call<s32>(0x465080, self, {a1, a2}); }
inline s32 function_5BCAB0(Word self) { return call<s32>(0x5BCAB0, self); }
inline s32 LuaVariantVector_Resize(Word self, Word a1) { return call<s32>(0x6B88E0, self, {a1}); }
inline s32 WeaponDirector_SetFlags1CC(Word self, Word a1) { return call<s32>(0x71C0A0, self, {a1}); }
inline s32 WeaponDirector_SetOverrideCommand(Word self, Word a1, Word a2) { return call<s32>(0x71E7F0, self, {a1, a2}); }
inline s32 WeaponDirector_ClearAllCommandSlots(Word self) { return call<s32>(0x720CA0, self); }
inline s32 CommandTargetDescriptor_Build(Word self, Word a1, Word a2) { return call<s32>(0x721090, self, {a1, a2}); }
inline s32 CommandTargetDescriptor_Write(Word self, Word a1) { return call<s32>(0x721100, self, {a1}); }
inline s32 CommandTargetDescriptor_Read(Word self, Word a1) { return call<s32>(0x7211B0, self, {a1}); }
inline CommandRecord* CommandRecord_Build(Word self, Word a1, Word a2, Word a3) { return call<CommandRecord*>(0x721760, self, {a1, a2, a3}); }
inline CommandTarget* CommandTargetDescriptor_ToTarget(Word self, Word a1) { return call<CommandTarget*>(0x7217C0, self, {a1}); }
inline s32 CommandControllerStateMessage_Apply(Word self, Word a1) { return call<s32>(0x721890, self, {a1}); }
}
}
