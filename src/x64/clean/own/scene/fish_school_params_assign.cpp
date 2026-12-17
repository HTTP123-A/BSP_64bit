// by hand: fix_scene, 15.12.2026; the judge: proven
#include "fish_school_params_assign_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::scene_fish_school_params_assign {
namespace {
// 708C60
FishSchoolParams* FishSchoolParams_Assign(FishSchoolParams* self, Object_3* object) {
    self->count00 = object->field_0;
    self->field_4 = object->field_4;
    auto* string = &object->field_54;
    self->field_8 = object->field_8;
    auto* string2 = &self->field_54;
    self->field_C = object->field_C;
    self->field_10 = object->field_10;
    self->field_14 = object->field_14;
    self->field_18 = object->field_18;
    self->field_1C = object->field_1C;
    self->field_20 = object->field_20;
    self->field_24 = object->field_24;
    self->field_28 = object->field_28;
    self->field_2C = object->field_2C;
    self->field_30 = object->field_30;
    self->field_34 = object->field_34;
    self->field_38 = object->field_38;
    self->field_3C = object->field_3C;
    self->field_40 = object->field_40;
    self->field_44 = object->field_44;
    self->field_48 = object->field_48;
    self->field_4C = object->field_4C;
    self->field_50 = object->field_50;
    string2->assign(*string);
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_FishSchoolParams_Assign), "scene_fish_school_params_assign", "FishSchoolParams_Assign", GAME_MEMBER(FishSchoolParams_Assign)},
};
extern "C" const x32::Fn k3a_00708C60 = GAME_MEMBER(FishSchoolParams_Assign); extern "C" void k3_00708C60(x32::Cpu& c) { k3a_00708C60(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
