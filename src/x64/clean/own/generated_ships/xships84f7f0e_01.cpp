// xships84f7f0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xships84f7f0e_calls.h"

namespace game::xships84f7f0e {
namespace {
// 84F7F0
void function_84F7F0(Object_1* self, Object_2* object) {
    self->field_178 = object->field_50;
    self->field_17C = object->field_48;
    self->field_180 = object->field_4C;
    auto* child_13C = object->field_13C.get();
    auto* child_184 = self->field_184.get();
    if (child_184 != child_13C) {
        self->field_184.address = addressOf(child_13C);
        hold(child_13C);
        if (child_184 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_184->field_4}) == 0) callVirtual(child_184, 0);
    }
    const s32 value_1C = object->field_1C;
    Vec3* p{};
    if (value_1C != 0) {
        const s32 value = (object->field_20 - value_1C) / 48;
        if (value != 0) {
            checked::checkIndex<48>(advance(object, 0x18), 0);
            p = pointer<Vec3>(object->field_1C + 12);
            self->field_188 = p->x;
            self->field_18C = p->y;
            self->field_190 = p->z;
            self->field_194 = -1;
            self->field_198 = object->field_138;
            return;
        }
    }
    p = pointer<Vec3>(game::exe::var::nowhere);
    self->field_188 = p->x;
    self->field_18C = p->y;
    self->field_190 = p->z;
    self->field_194 = -1;
    self->field_198 = object->field_138;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ship::createProp), "auto_ships", "function_84F7F0", GAME_MEMBER(function_84F7F0)},
};
const bool installed = install(rows);
}  // namespace
}
