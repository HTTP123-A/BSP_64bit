// xshared746e65m_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared746e65m_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared746e65m {
namespace {
// 746E65
// to be polished: plain form, because: esp from ebp
void enter_746E65(Cpu& c) {
    using namespace plain;
    u32 &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    edi = pop(c);
    esi = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
}

// 74DA10
void LandVehicleClass_BindModel(VehicleClass* self) {
    exe::VehicleClass_BindModelData(self);
    s32 value = 1;
    CharacterString characterString{};
    for (;;) {
        characterString.field_18 = 15u;
        characterString.field_14 = 0;
        characterString.field_4 = 0;
        exe::CharacterString_AssignCounted(&characterString, kText_kemeny, 6);
        auto* namedPointGroup = exe::GameResource_LookupNamedPointGroup(self->gameResource_50, &characterString, value);
        if (characterString.field_18 >= 16u) exe::free(at<s32>(&characterString, 4));
        characterString.field_18 = 15u;
        characterString.field_14 = 0;
        characterString.field_4 = 0;
        if (!namedPointGroup) return;
        auto* child_48 = namedPointGroup->field_48.get();
        auto* child_482 = namedPointGroup->field_48.get();
        const s32 value_148 = self->field_148;
        const float x = child_482->x;
        const float y = child_482->y;
        auto* pointsArray = &self->field_140;
        const float z = child_482->z;
        if (self->field_140.field_4 == value_148) {
            s32 value2 = value_148 * 2;
            if (value2 <= 1) value2 = 1;
            exe::PointsArray_ReserveCapacity(pointsArray, value2);
        }
        Vec3* p = pointer<Vec3>(pointsArray->field_0 + pointsArray->field_4 * 12);
        if (p) {
            p->x = x;
            p->y = y;
            p->z = z;
        }
        ++pointsArray->field_4;
        ++value;
    }
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_746E65), "auto_mixed", "sub_746E65", enter_746E65},
    {EXE_ROW(fn::mixed::LandVehicleClass_BindModel), "auto_mixed", "LandVehicleClass_BindModel", GAME_MEMBER(LandVehicleClass_BindModel)},
};
const bool installed = install(rows);
}  // namespace
}
