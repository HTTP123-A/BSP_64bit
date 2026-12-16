#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h773120_types.h"

namespace game::h773120 {
constexpr u32 kTable_Session = 0xD03860;   // table of functions
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline Ref<Object_15>& g_F8A2FC = global<Ref<Object_15>>(0xF8A2FC);
namespace exe {
inline s32 function_A4D48E(Word a1, Word a2, Word a3) { return call<s32>(0xA4D48E, 0, {a1, a2, a3}); }
inline s32 function_A4D494(Word a1) { return call<s32>(0xA4D494, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 Game_OccupyParticipantSlot(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12) { return call<s32>(0x4BB550, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12}); }
inline s32 VoiceMuteTable_Add(Word self, Word a1, Word a2) { return callVia<s32>(k3_00778620, 0x778620, self, {a1, a2}); }
inline s32 SessionTarget_ReleaseSlot(Word self) { return callVia<s32>(k3_007827D0, 0x7827D0, self); }
inline s32 SessionTarget_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_007839D0, 0x7839D0, self, {a1, a2}); }
inline s32 Session_SendMessageE3(Word a1) { return callVia<s32>(k3_007F8690, 0x7F8690, 0, {a1}); }
}
}
