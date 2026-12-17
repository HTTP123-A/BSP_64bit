// xnetworka40020e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetworka40020e_types.h"

namespace game::xnetworka40020e {
constexpr u32 kText_XenonSystemManager_ChangeState_To_d = game::exe::var::text::XenonSystemManager_ChangeState_To_d;   // " ...   XenonSystemManager  ChangeState To %d"
inline u8& g_E0E3EC = global<u8>(game::exe::var::data::data_E0E3EC);
inline float& g_F8ABFC = global<float>(game::exe::var::data::data_F8ABFC);
inline Ref<Object_13>& g_1090AB0 = global<Ref<Object_13>>(game::exe::var::timer);
namespace exe {
inline s32 cNetworkServer_Update(Word self, Word a1) { return callVia<s32>(k3_00A3D6F0, game::exe::fn::network::BSP_cNetworkServer_Update, self, {a1}); }
inline s32 XLiveSystem_DownloadStorage(Word self) { return callVia<s32>(k3_00A3ED60, game::exe::fn::network::BSP_XLiveSystem_DownloadStorage, self); }
inline s32 XLiveSystem_UploadStorage(Word self) { return callVia<s32>(k3_00A3EF20, game::exe::fn::network::BSP_XLiveSystem_UploadStorage, self); }
inline s32 XLiveSystem_PumpAchievements(Word self, Word a1) { return callVia<s32>(k3_00A3FA70, game::exe::fn::network::BSP_XLiveSystem_PumpAchievements, self, {a1}); }
inline s32 XenonSystemManager_DrainNotifications(Word self) { return callVia<s32>(k3_00A40110, game::exe::fn::other::BSP_XenonSystemManager_DrainNotifications, self); }
inline s32 XLiveSystem_PumpSigninUi(Word self) { return callVia<s32>(k3_00A40510, game::exe::fn::network::BSP_XLiveSystem_PumpSigninUi, self); }
inline s32 StlVectorInt_PushBack(Word self, Word a1) { return callVia<s32>(k3_00A41030, game::exe::fn::other::BSP_StlVectorInt_PushBack, self, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF67A7, game::exe::fn::other::memmove_s, 0, {a1, a2, a3, a4}); }
inline s32 function_4254B0(Word eax_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2}); }
inline s32 MNetwork_QueueIncomingPeer(Word self, Word a1) { return callVia<s32>(k3_00785790, game::exe::fn::network::BSP_MNetwork_QueueIncomingPeer, self, {a1}); }
inline s32 MNetwork_ReceivePacket(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_007858C0, game::exe::fn::network::BSP_MNetwork_ReceivePacket, self, {a1, a2, a3}); }
}
}
