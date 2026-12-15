// xshareda322b0_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xshareda322b0_types.h"

namespace game::xshareda322b0 {
inline Ref<NetworkConsoleSend>& g_F8ABDC = global<Ref<NetworkConsoleSend>>(0xF8ABDC);
namespace exe {
inline float NetworkConsoleSend_EstimateLatencyByIpv4(Word self, Word a1, Word a2) { return callFloat(0xA3BDA0, self, {a1, a2}); }
inline float NetworkConsoleSend_GetProfileValueByIpv4(Word self, Word a1) { return callFloat(0xA3BE60, self, {a1}); }
inline s32 NetworkConsoleSend_GetPendingCountByIpv4(Word self, Word a1) { return call<s32>(0xA3BEE0, self, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
}
}
