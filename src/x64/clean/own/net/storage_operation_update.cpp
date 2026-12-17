// by hand: like, 15.12.2026; the judge: proven
#include "storage_operation_update_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::net_storage_operation_update {
namespace {
// 7828A0
void StorageOperation_Update(StorageOperation* self) {
    callVirtual(self, 12);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_MNetworkClient_TailEndLanSearch), "net_storage_operation_update", "StorageOperation_Update", GAME_MEMBER(StorageOperation_Update)},
};
extern "C" const x32::Fn k3a_007828A0 = GAME_MEMBER(StorageOperation_Update); extern "C" void k3_007828A0(x32::Cpu& c) { k3a_007828A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
