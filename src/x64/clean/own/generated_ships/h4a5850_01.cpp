// by hand: fix_rest, 15.12.2026; the judge: weak
#include "own/auto/checked_iterators.h"
#include "h4a5850_calls.h"

namespace game::h4a5850 {
namespace {
// 4A5850
s32 cellsAlong(float from, float to, float spacing) { return static_cast<s32>(static_cast<int64_t>((double(to) - from) / spacing + 1.0)); }

BuoyField* BuoyField_Construct(BuoyField* self, s32 arg1, const Box* box, const Vector<String>* classNames, const Vector<float>* weights, float spacing, float x6) {
    exe::ListChildNode_Construct(self, arg1);
    self->field_0 = kTable_TrafficCellTree;
    self->classes.construct();
    self->weights.construct();
    self->cells.construct();
    self->box = *box;
    const float edge = spacing * 0.1f;
    self->box.high.x += edge;
    self->box.high.z += edge;
    exe::function_495C80(&self->classes, classNames->size(), 0);          // resize
    for (u32 i = 0; i < exe::NativeStringVector_Size(classNames); ++i) {
        checked::checkIndexShift<3>(classNames, i);
        auto* name = advance(classNames->first.get(), s32(i << 3));
        checked::checkIndex<4>(&self->classes, i);
        auto* slot = advance(self->classes.first.get(), s32(i << 2));
        slot->address = exe::BuoyClass_GetOrCreate(name);
    }
    exe::STL_Vector_Assign(&self->weights, weights);
    exe::TrafficWeights_Normalize(&self->weights);
    self->spacing = spacing;
    self->field_44 = x6;
    const s32 columns = cellsAlong(box->low.x, box->high.x, spacing), rows = cellsAlong(box->low.z, box->high.z, spacing);
    exe::function_4A48D0(&self->cells, columns, 0, 0, 0, 0);              // resize; the last four words are an empty vector
    for (s32 i = 0; i < columns; ++i) {
        checked::checkIndexShift<4>(&self->cells, i);
        exe::STL_Vector_Resize(advance(self->cells.first.get(), s32(u32(i) << 4)), rows, 0);
    }
    self->field_70 = x6 + 5.0f;
    self->field_74 = 5.0f;
    self->field_78 = x6 + 5.0f;
    self->field_7C = spacing + spacing;
    self->field_80 = 0;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::BuoyField_Construct), "auto_ships", "BuoyField_Construct", GAME_MEMBER(BuoyField_Construct)},
};
const bool installed = install(rows);
}  // namespace
}
