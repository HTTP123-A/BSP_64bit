// xnetworka42980_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetworka42980_types.h"

namespace game::xnetworka42980 {

namespace exe {
inline s32 function_992B10(Word self) { return callVia<s32>(k3_00992B10, game::exe::fn::other::fn_992B10, self); }
inline s32 function_993540(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00993540, game::exe::fn::network::fn_993540, 0, {a1, a2, a3}); }
inline s32 function_9936D0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_009936D0, game::exe::fn::network::fn_9936D0, 0, {a1, a2, a3}); }
inline s32 function_993990(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00993990, game::exe::fn::network::fn_993990, self, edx_, {a1, a2}); }
inline bool function_993A00(Word self, Word a1) { return callVia<bool>(k3_00993A00, game::exe::fn::network::fn_993A00, self, {a1}); }
inline s32 function_993B20(Word self, Word a1, Word a2) { return callVia<s32>(k3_00993B20, game::exe::fn::network::fn_993B20, self, {a1, a2}); }
inline s32 function_993C90(Word self) { return callVia<s32>(k3_00993C90, game::exe::fn::network::fn_993C90, self); }
inline s32 function_A467D0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A467D0, game::exe::fn::other::fn_A467D0, self, {a1, a2, a3}); }
inline s32 XLiveSession_FlagRestart_Provisional(Word self) { return callVia<s32>(k3_00A49A00, game::exe::fn::network::BSP_XLiveSession_FlagRestart_Provisional, self); }
inline s32 XLiveSessionInfo_FillFromGameSetup(Word self, Word ebx_, Word a1) { return callWith<s32>(game::exe::fn::network::BSP_XLiveSessionInfo_FillFromGameSetup, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 STL_ParticipantPairList_AllocateSentinel() { return callVia<s32>(k3_004C3180, game::exe::fn::other::STL_ParticipantPairList_AllocateSentinel, 0); }
}
}
