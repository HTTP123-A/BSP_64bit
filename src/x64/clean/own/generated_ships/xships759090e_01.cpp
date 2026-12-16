// xships759090e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships759090e_calls.h"

namespace game::xships759090e {
namespace {
// 759090
s32 instantiate_ship_message_thunk(SessionMessage* self) {
    return exe::SessionMessage_SHIP_CREATE_Instantiate(self);
}

// 759120
void MotherShipClass_BindModelData_Provisional(VehicleClass* self) {
    exe::ShipClass_BindModelData_Provisional(self);
    CharacterString characterString{};
    characterString.field_18 = 15u;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_liftexitpoint, 13);
    auto* lastNamedPointGroup = exe::GameResource_FindLastNamedPointGroup(self->gameResource_50, &characterString, 2);
    auto* child_4 = lastNamedPointGroup->field_44.field_4.get();
    const u32 value_18 = characterString.field_18;
    auto* child_42 = lastNamedPointGroup->field_44.field_4.get();
    const float y = child_42->y;
    const float z = child_42->z;
    self->isHeavyCruiser = child_42->x;
    self->field_80C = y;
    self->field_810 = z;
    if (value_18 >= 16u) exe::free(at<s32>(&characterString, 4));
    CharacterString characterString2{};
    characterString2.field_18 = 15u;
    characterString2.field_14 = 0;
    characterString2.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString2, kText_runwaycenter, 12);
    auto* lastNamedPointGroup2 = exe::GameResource_FindLastNamedPointGroup(self->gameResource_50, &characterString2, 0);
    auto* child_43 = lastNamedPointGroup2->field_44.field_4.get();
    auto* object = &lastNamedPointGroup2->field_44;
    const u32 value_182 = characterString2.field_18;
    auto* child_44 = object->field_4.get();
    const float y2 = child_44->y;
    const float z2 = child_44->z;
    self->field_814 = child_44->x;
    self->field_818 = y2;
    self->field_81C = z2;
    if (value_182 >= 16u) exe::free(at<s32>(&characterString2, 4));
    self->field_80C = self->field_818;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::instantiate_ship_message_thunk), "auto_ships", "instantiate_ship_message_thunk", GAME_MEMBER(instantiate_ship_message_thunk)},
    {EXE_ROW(fn::ships::MotherShipClass_BindModelData_Provisional), "auto_ships", "MotherShipClass_BindModelData_Provisional", GAME_MEMBER(MotherShipClass_BindModelData_Provisional)},
};
const bool installed = install(rows);
}  // namespace
}
