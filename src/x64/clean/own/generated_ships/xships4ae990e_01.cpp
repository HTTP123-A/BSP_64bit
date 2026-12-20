// xships4ae990e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xships4ae990e_calls.h"

namespace game::xships4ae990e {
namespace {
// 4AE990
ShipPartClassRegistry* ShipPartClassRegistry_Construct(ShipPartClassRegistry* self) {
    auto* object = &self->field_4;
    self->field_0 = kTable_ShipPartClassRegistry;
    auto* result = exe::function_4AC2F0();
    object->field_4.address = addressOf(result);
    result->field_19 = 1;
    auto* child_4 = object->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = object->field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    object->field_8 = 0;
    return self;
}

// 4AEA00
void ShipPartClassRegistry_Destruct(ShipPartClassRegistry* self) {
    self->field_0 = kTable_ShipPartClassRegistry;
    auto* child_0 = self->field_4.field_4->field_0.get();
    auto* object = &self->field_4;
    Object_4 local{};
    local.field_4.address = addressOf(child_0);
    local.field_0.address = addressOf(object);
    Object_5 local2{};
    for (;;) {
        local2.field_4.address = object->field_4.address;
        checked::checkIteratorOwner(local.field_0.address, addressOf(object));
        if (child_0 == local2.field_4.get()) break;
        checked::checkIteratorNode(local.field_0.address, addressOf(child_0));
        auto* child_14 = child_0->field_14.get();
        if (child_14) {
            callVirtual(child_14, 0, {1});
            child_0->field_14.address = 0;
        }
        exe::function_4ABDA0(&local);
        child_0 = local.field_4.get();
    }
    exe::function_4ADB80(object, object->field_4->field_4);
    auto* child_4 = object->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = object->field_4.get();
    object->field_8 = 0;
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    exe::function_4AD2A0();
    auto* child_44 = object->field_4.get();
    exe::function_4AE3E0(object, &local2, object, child_44->field_0, object, child_44);
    exe::free(object->field_4);
    object->field_4.address = 0;
    object->field_8 = 0;
    g_E187E8 = 0;
    self->field_0 = kText_A;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::ShipPartClassRegistry_Construct), "auto_ships", "ShipPartClassRegistry_Construct", GAME_MEMBER(ShipPartClassRegistry_Construct)},
    {EXE_ROW(fn::ships::ShipPartClassRegistry_Destruct), "auto_ships", "ShipPartClassRegistry_Destruct", GAME_MEMBER(ShipPartClassRegistry_Destruct)},
};
const bool installed = install(rows);
}  // namespace
}
