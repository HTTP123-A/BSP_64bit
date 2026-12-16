// xnetworka42980_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetworka42980_types.h"

namespace game::xnetworka42980 {

namespace exe {
inline s32 function_992B10(Word self) { return call<s32>(0x992B10, self); }
inline s32 function_993540(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00993540, 0x993540, 0, {a1, a2, a3}); }
inline s32 function_9936D0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_009936D0, 0x9936D0, 0, {a1, a2, a3}); }
inline s32 function_993990(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00993990, 0x993990, self, edx_, {a1, a2}); }
inline bool function_993A00(Word self, Word a1) { return callVia<bool>(k3_00993A00, 0x993A00, self, {a1}); }
inline s32 function_993B20(Word self, Word a1, Word a2) { return callVia<s32>(k3_00993B20, 0x993B20, self, {a1, a2}); }
inline s32 function_993C90(Word self) { return callVia<s32>(k3_00993C90, 0x993C90, self); }
inline s32 function_A467D0(Word self, Word a1, Word a2, Word a3) { return call<s32>(0xA467D0, self, {a1, a2, a3}); }
inline s32 XLiveSession_FlagRestart_Provisional(Word self) { return callVia<s32>(k3_00A49A00, 0xA49A00, self); }
inline s32 XLiveSessionInfo_FillFromGameSetup(Word self, Word ebx_, Word a1) { return callWith<s32>(0xA4BB00, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 STL_ParticipantPairList_AllocateSentinel() { return call<s32>(0x4C3180, 0); }
}
}
