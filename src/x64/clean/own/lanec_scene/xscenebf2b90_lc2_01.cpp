// xscenebf2b90_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscenebf2b90_lc2_calls.h"

namespace game::xscenebf2b90_lc2 {
namespace {
// BF2B90
void ErrorReporter_Destroy(ErrorReporter* self) {
    self->field_0 = kTable_ErrorReporter;
    exe::CriticalSection_DestroyOwned(&self->field_4);
    auto* head = self->field_C.head.get();
    auto* errorContextMap = &self->field_C;
    u32 local[2]{};
    exe::ErrorContextMap_EraseRange(errorContextMap, local, errorContextMap, *head, errorContextMap, head);
    exe::free(errorContextMap->head);
    errorContextMap->head.address = 0;
    errorContextMap->size = 0;
    g_109DBDC = 0;
    self->field_0 = kText_A;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::ErrorReporter_Destroy), "lanec_scene", "ErrorReporter_Destroy", GAME_MEMBER(ErrorReporter_Destroy)},
};
const bool installed = install(rows);
}  // namespace
}
