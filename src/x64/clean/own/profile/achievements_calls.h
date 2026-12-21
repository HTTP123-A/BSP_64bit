// xnetworka3eb20e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/owners.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "achievements_types.h"

namespace game::xnetworka3eb20e {
inline Ref<Object_16>& g_1090AB0 = owners::timer<Ref<Object_16>>();
namespace exe {
inline s32 function_4254B0_2(Word eax_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2}); }
inline s32 XLiveManager_RefreshCachedLocalUser_Provisional(Word self, Word a1) { return callVia<s32>(k3_00A3EBD0, game::exe::fn::network::BSP_XLiveManager_RefreshCachedLocalUser_Provisio, self, {a1}); }
inline s32 function_A4D422(Word a1) { return callVia<s32>(k3_00A4D422, game::exe::fn::network::fn_A4D422, 0, {a1}); }
inline s32 function_A4D42E(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A4D42E, game::exe::fn::network::fn_A4D42E, 0, {a1, a2, a3}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF67A7, game::exe::fn::other::memmove_s, 0, {a1, a2, a3, a4}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
}
}
