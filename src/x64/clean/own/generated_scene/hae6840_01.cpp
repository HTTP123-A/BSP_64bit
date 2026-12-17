// by hand: fix_scene, 15.12.2026; the judge: proven
#include "hae6840_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::hae6840 {
namespace {
// AE6840
FoliageTypeRecord* FoliageTypeRecord_Assign(FoliageTypeRecord* self, Object_3* object) {
    self->field_0 = object->field_0;
    self->field_4 = object->field_4;
    auto* string = &object->field_C;
    auto* string2 = &self->field_C;
    self->field_8 = object->field_8;
    string2->assign(*string);
    auto* string3 = &object->field_14;
    auto* string4 = &self->field_14;
    string4->assign(*string3);
    auto* string5 = &object->field_1C;
    auto* string6 = &self->field_1C;
    string6->assign(*string5);
    self->field_24 = object->field_24;
    self->field_28 = object->field_28;
    self->field_2C = object->field_2C;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ocean::BSP_FoliageTypeRecord_Assign), "auto_scene", "FoliageTypeRecord_Assign", GAME_MEMBER(FoliageTypeRecord_Assign)},
};
extern "C" const x32::Fn k3a_00AE6840 = GAME_MEMBER(FoliageTypeRecord_Assign); extern "C" void k3_00AE6840(x32::Cpu& c) { k3a_00AE6840(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
