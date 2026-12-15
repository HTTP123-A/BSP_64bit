// by hand: fix_menu, 15.12.2026; the judge: proven
#include "h5052b0_calls.h"

namespace game::h5052b0 {
namespace {
// 5052B0
void TMPL_Rec2C_DestroyRange(Object_1* record, Object_1* end, u32, u32) {
    for (; record != end; ++record) {
        if (record->first != 0) exe::free(record->first);                  // the vector behind the name
        record->first = 0;
        record->last = 0;
        record->limit = 0;
        record->name.destroy();
    }
}

x32::Rep rows[] = {
    {0x5052B0, "auto_menu", "TMPL_Rec2C_DestroyRange", GAME_REGISTERS(TMPL_Rec2C_DestroyRange)},
};
const bool installed = install(rows);
}  // namespace
}
