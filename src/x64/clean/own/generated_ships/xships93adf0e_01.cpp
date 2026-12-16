// xships93adf0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships93adf0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships93adf0e {
namespace {
// 93ADF0
// to polish: 4 places without a name
Object_2* named_row_copy(Object_1* object, Object_1* object2, Object_2* object3) {
    auto* string = as<String>(advance(object3, 4));
    auto* string2 = as<String>(advance(object, 4));
    while (object != object2) {
        object3->field_0 = object->field_0;
        string->assign(*string2);
        object = advance(object, 16);
        at<float>(string, 8) = at<float>(string2, 8);
        object3 = advance(object3, 16);
        string += 2;
        string2 += 2;
    }
    return object3;
}

// 93AEC0
// to polish: 5 places without a name
s32* named_row_copy_backward(Object_4* object, Object_4* object2, s32* to) {
    if (object != object2) {
        auto* string = as<String>(to + 1);
        auto* string2 = as<String>(advance(object2, 4));
        for (;;) {
            auto* object3 = advance(object2, -16);
            string2 += -2;
            to += -4;
            string += -2;
            *to = at<s32>(object2, -16);
            string->assign(*string2);
            at<float>(string, 8) = at<float>(string2, 8);
            if (object3 == object) break;
            object2 = object3;
        }
    }
    return to;
}

// 93B070
// to polish: 2 places without a name
Object_6* named_row_uninit_copy(Object_5* self, Object_5* object, Object_6* object2, u32, u32, u32) {
    for (;;) {
        if (self == object) return object2;
        if (object2) {
            auto* string = as<String>(advance(object2, 4));
            auto* string2 = as<String>(advance(self, 4));
            object2->field_0 = self->field_0;
            string->length = 0;
            string->characters.address = 0;
            string->assign(*string2);
            object2->field_C = self->field_C;
        }
        object2 = advance(object2, 16);
        self = advance(self, 16);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::named_row_copy_0093adf0), "auto_ships", "named_row_copy", GAME_CDECL(named_row_copy)},
    {EXE_ROW(fn::other::named_row_copy_backward_0093aec0), "auto_ships", "named_row_copy_backward", GAME_CDECL(named_row_copy_backward)},
    {EXE_ROW(fn::app::named_row_uninit_copy_0093b070), "auto_ships", "named_row_uninit_copy", GAME_REGISTERS(named_row_uninit_copy)},
};
extern "C" const x32::Fn k3a_0093ADF0 = GAME_CDECL(named_row_copy); extern "C" void k3_0093ADF0(x32::Cpu& c) { k3a_0093ADF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0093AEC0 = GAME_CDECL(named_row_copy_backward); extern "C" void k3_0093AEC0(x32::Cpu& c) { k3a_0093AEC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0093B070 = GAME_REGISTERS(named_row_uninit_copy); extern "C" void k3_0093B070(x32::Cpu& c) { k3a_0093B070(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
