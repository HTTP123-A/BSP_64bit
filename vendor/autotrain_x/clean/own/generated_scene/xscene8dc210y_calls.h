// xscene8dc210y_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xscene8dc210y_types.h"

namespace game::xscene8dc210y {
constexpr u32 kText_ID = 0xCE59B4;   // "ID"
constexpr u32 kText_entity = 0xCE5818;   // "entity"
constexpr u32 kText_pos = 0xCF8FA4;   // "pos"
constexpr u32 kText_positions = 0xD1603C;   // "positions"
constexpr u32 kText_quiet = 0xD16048;   // "quiet"
constexpr u32 kText_state = 0xCE7324;   // "state"
constexpr u32 kText_text = 0xCF1010;   // "text"
constexpr u32 kText_type = 0xCE4AD0;   // "type"
inline Ref<Object_18>& g_E19988 = global<Ref<Object_18>>(0xE19988);
namespace exe {
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(0xBD2F10, self, {a1, a2}); }
inline s32 Vector3f_ScaleTo(Word self, Word a1, Word a2) { return call<s32>(0x414260, self, {a1, a2}); }
inline s32 Vector3f_AddTo(Word self, Word a1, Word a2) { return call<s32>(0x4142A0, self, {a1, a2}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline float Math_MinFloatByRef(Word self, Word edx_) { return callFloatRegisters(0x415510, self, edx_); }
inline float Math_MaxFloatByRef(Word self, Word edx_) { return callFloatRegisters(0x415550, self, edx_); }
inline Vector3f* EntityPose_GetWorldPositionRefreshed(Word self) { return call<Vector3f*>(0x427EB0, self); }
inline Object_11* CommandTarget_ResolveObject(Word self) { return call<Object_11*>(0x521EA0, self); }
inline s32 Party_RelativeTo(Word self, Word edx_) { return callRegisters<s32>(0x803510, self, edx_); }
inline s32 GunBot_IdleRestTimer(Word self, Word a1, Word a2) { return call<s32>(0x8FBCE0, self, {a1, a2}); }
inline bool PartySlot_IsAiHeld(Word a1) { return call<bool>(0x927F10, 0, {a1}); }
}
}
