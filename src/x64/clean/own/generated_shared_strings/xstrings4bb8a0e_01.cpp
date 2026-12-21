// xstrings4bb8a0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xstrings4bb8a0e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout4bb8a0e {
namespace {
// 4C5E20
WideString* WideString_Assign(WideString* self, WideString* src) {
    if (self != src) {
        exe::WideString_Resize(self, src->length, 1);
        if (src->length != 0) {
            auto* text2 = src->text.get();
            auto* text3 = self->text.get();
            s32 value_0{};
            do {
                value_0 = text2->field_0;
                text3->field_0 = u16(value_0);
                text2 = advance(text2, 2);
                text3 = advance(text3, 2);
            } while (u16(value_0) != 0);
        }
    }
    return self;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::menu::assignWide), "auto_shared_strings", "WideString_Assign", GAME_MEMBER(WideString_Assign)},
};
extern "C" const x32::Fn k3a_004C5E20 = GAME_MEMBER(WideString_Assign); extern "C" void k3_004C5E20(x32::Cpu& c) { k3a_004C5E20(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
