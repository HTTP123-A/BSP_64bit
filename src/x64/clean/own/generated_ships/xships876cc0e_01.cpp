// xships876cc0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships876cc0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships876cc0e {
namespace {
// 876CC0
// to polish: 2 places without a name
s32* LIBINST_copy_words_backward(Object_1* object, Object_1* object2, s32* to) {
    if (object != object2) {
        for (;;) {
            auto* object3 = advance(object2, -4);
            --to;
            *to = at<s32>(object2, -4);
            if (object3 == object) break;
            object2 = object3;
        }
    }
    return to;
}

// 878790
DamageableSection* DamageableSection_Assign(DamageableSection* self, Object_3* source) {
    self->words0420 = source->field_4;
    self->field_8 = source->field_8;
    self->field_C = source->field_C;
    self->field_10 = source->field_10;
    self->field_14 = source->field_14;
    self->field_18 = source->field_18;
    self->field_1C = source->field_1C;
    self->field_20 = source->field_20;
    auto* child_24 = source->field_24.get();
    auto* child_242 = self->field_24.get();
    if (child_242 != child_24) {
        self->field_24.address = addressOf(child_24);
        hold(child_24);
        if (child_242 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_242->field_4}) == 0) callVirtual(child_242, 0);
    }
    self->field_28 = source->field_28;
    self->field_2C = source->field_2C;
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::LIBINST_copy_words_backward), "auto_ships", "LIBINST_copy_words_backward", GAME_CDECL(LIBINST_copy_words_backward)},
    {EXE_ROW(fn::other::BSP_DamageableSection_Assign), "auto_ships", "DamageableSection_Assign", GAME_MEMBER(DamageableSection_Assign)},
};
extern "C" const x32::Fn k3a_00878790 = GAME_MEMBER(DamageableSection_Assign); extern "C" void k3_00878790(x32::Cpu& c) { k3a_00878790(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
