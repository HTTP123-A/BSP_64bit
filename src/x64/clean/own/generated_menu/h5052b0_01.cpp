// by hand: fix_menu, 15.12.2026; the judge: proven
#include "h5052b0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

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
    {EXE_ROW(fn::other::TMPL_Rec2C_DestroyRange_005052b0), "auto_menu", "TMPL_Rec2C_DestroyRange", GAME_REGISTERS(TMPL_Rec2C_DestroyRange)},
};
extern "C" const x32::Fn k3a_005052B0 = GAME_REGISTERS(TMPL_Rec2C_DestroyRange); extern "C" void k3_005052B0(x32::Cpu& c) { k3a_005052B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
