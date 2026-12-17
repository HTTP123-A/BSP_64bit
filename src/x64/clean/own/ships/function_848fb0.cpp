// by hand: fix_rest, 15.12.2026; the judge: proven
#include "function_848fb0_calls.h"

namespace game::ships_function_848fb0 {
namespace {
// 848FB0
// vector.insert(iterator, value): the iterator answered points at the new row
RowIterator* function_848FB0(Vector<Row>* self, RowIterator* result, Vector<Row>* vector, Row* before, const Row* row) {
    const s32 first = self->first.address, bytes = self->last.address - first;
    const s32 index = first != 0 && bytes / s32(sizeof(Row)) != 0 ? (s32(addressOf(before)) - first) / s32(sizeof(Row)) : 0;
    exe::STL_Vector_InsertN(self, vector, before, 1, row);
    setRef(result->vector, self);
    setRef(result->row, self->begin() + index);
    return result;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::function_848FB0), "ships_function_848fb0", "function_848FB0", GAME_MEMBER(function_848FB0)},
};
const bool installed = install(rows);
}  // namespace
}
