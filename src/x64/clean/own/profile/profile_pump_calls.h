// xnetworka40020e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "profile_pump_types.h"

namespace game::xnetworka40020e {
namespace exe {
inline s32 XLiveSystem_PumpAchievements(Word self, Word a1) { return callVia<s32>(k3_00A3FA70, game::exe::fn::network::BSP_XLiveSystem_PumpAchievements, self, {a1}); }
inline s32 XenonSystemManager_DrainNotifications(Word self) { return callVia<s32>(k3_00A40110, game::exe::fn::other::BSP_XenonSystemManager_DrainNotifications, self); }
inline s32 XLiveSystem_PumpSigninUi(Word self) { return callVia<s32>(k3_00A40510, game::exe::fn::network::BSP_XLiveSystem_PumpSigninUi, self); }
inline s32 StlVectorInt_PushBack(Word self, Word a1) { return callVia<s32>(k3_00A41030, game::exe::fn::other::BSP_StlVectorInt_PushBack, self, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF67A7, game::exe::fn::other::memmove_s, 0, {a1, a2, a3, a4}); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2}); }
}
}
