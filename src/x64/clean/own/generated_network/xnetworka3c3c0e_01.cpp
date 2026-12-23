// xnetworka3c3c0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetworka3c3c0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xnetworka3c3c0e {
namespace {

// A3D1A0
void NetworkConsoleSend_Destroy(NetworkConsoleSend* self) {
    self->field_0 = kTable_NetworkConsoleSend;
    exe::CriticalSection_DestroyOwned(&self->field_148);
    exe::CriticalSection_DestroyOwned(&self->field_14C);
    exe::destroyArray(&self->field_2046EC, 2080, 1000, kFunction_NetworkConsoleQueue820_Destroy);
    exe::destroyArray(&self->field_5B08, 2092, 1000, kFunction_NetworkConsoleQueue82c_Destroy);
    exe::destroyArray(&self->field_19C, 1180, 16, kFunction_NetworkConsoleChannel_DestroySlots);
    exe::NetworkConsoleSendBase_Destroy(self);
}

// A3D540
void cNetworkServer_AnswerLanProbes(BSP* self) {
    // No LAN listener.
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::NetworkConsoleSend_Destroy), "auto_network", "NetworkConsoleSend_Destroy", GAME_MEMBER(NetworkConsoleSend_Destroy)},
    {EXE_ROW(fn::network::BSP_cNetworkServer_AnswerLanProbes), "auto_network", "cNetworkServer_AnswerLanProbes", GAME_MEMBER(cNetworkServer_AnswerLanProbes)},
};
extern "C" const x32::Fn k3a_00A3D540 = GAME_MEMBER(cNetworkServer_AnswerLanProbes); extern "C" void k3_00A3D540(x32::Cpu& c) { k3a_00A3D540(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
