// xunits42dfd0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xunits42dfd0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xlayout42dfd0 {
namespace {
// 848D70
Object_63* Shipyard_CopyStockRecord(Shipyard* self, Object_63* object, s32 arg2) {
    Object_64* object2 = pointer<Object_64>(arg2 * 32 + self->field_774);
    object->field_0 = kTable_ShipyardStockRecord;
    object->field_4 = object2->field_4;
    object->field_8 = object2->field_8;
    exe::function_8484A0(&object->field_C, &object2->field_C);
    object->field_1C = object2->field_1C;
    return object;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::ships::BSP_Shipyard_CopyStockRecord), "lanec_shared_units", "Shipyard_CopyStockRecord", GAME_MEMBER(Shipyard_CopyStockRecord)},
};
const bool installed = install(rows);
}  // namespace
}
