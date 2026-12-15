// by hand: like, 15.12.2026; the judge: proven
#include "h7828a0_calls.h"

namespace game::h7828a0 {
namespace {
// 7828A0
void StorageOperation_Update(StorageOperation* self) {
    callVirtual(self, 12);
}

x32::Rep rows[] = {
    {0x7828A0, "auto_network", "StorageOperation_Update", GAME_MEMBER(StorageOperation_Update)},
};
const bool installed = install(rows);
}  // namespace
}
