// xnetworka40020e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetworka40020e_types.h"

namespace game::xnetworka40020e {
constexpr u32 kText_XenonSystemManager_ChangeState_To_d = 0xD240B0;   // " ...   XenonSystemManager  ChangeState To %d"
inline u8& g_E0E3EC = global<u8>(0xE0E3EC);
inline float& g_F8ABFC = global<float>(0xF8ABFC);
inline Ref<Object_13>& g_1090AB0 = global<Ref<Object_13>>(0x1090AB0);
namespace exe {
inline s32 cNetworkServer_Update(Word self, Word a1) { return callVia<s32>(k3_00A3D6F0, 0xA3D6F0, self, {a1}); }
inline s32 XLiveSystem_DownloadStorage(Word self) { return call<s32>(0xA3ED60, self); }
inline s32 XLiveSystem_UploadStorage(Word self) { return call<s32>(0xA3EF20, self); }
inline s32 XLiveSystem_PumpAchievements(Word self, Word a1) { return call<s32>(0xA3FA70, self, {a1}); }
inline s32 XenonSystemManager_DrainNotifications(Word self) { return callVia<s32>(k3_00A40110, 0xA40110, self); }
inline s32 XLiveSystem_PumpSigninUi(Word self) { return call<s32>(0xA40510, self); }
inline s32 StlVectorInt_PushBack(Word self, Word a1) { return call<s32>(0xA41030, self, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF67A7, 0, {a1, a2, a3, a4}); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2) { return callWith<s32>(0x4254B0, {{&Cpu::eax, eax_}}, {a1, a2}); }
inline s32 MNetwork_QueueIncomingPeer(Word self, Word a1) { return callVia<s32>(k3_00785790, 0x785790, self, {a1}); }
inline s32 MNetwork_ReceivePacket(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_007858C0, 0x7858C0, self, {a1, a2, a3}); }
}
}
