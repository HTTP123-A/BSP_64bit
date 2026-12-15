// by hand: like, 15.12.2026; the judge: proven
#include "h7828b0_calls.h"

namespace game::h7828b0 {
namespace {
// 7828B0
void StorageOperation_Update(StorageOperation* self) {
    callVirtual(self, 16);
}

x32::Rep rows[] = {
    {0x7828B0, "auto_network", "StorageOperation_Update", GAME_MEMBER(StorageOperation_Update)},
};
const bool installed = install(rows);
}  // namespace
}
