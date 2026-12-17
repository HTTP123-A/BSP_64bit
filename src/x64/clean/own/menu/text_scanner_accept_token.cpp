// by hand: fix_menu, 15.12.2026; the judge: proven
#include "text_scanner_accept_token_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::menu_text_scanner_accept_token {
namespace {
// BEE800
Object_2* TextScanner_AcceptToken(TextScanner* self) {
    auto* object = as<Object_2>(self->peekedToken);
    const s32 value = s32(addressOf(&self->token) - addressOf(object));
    for (;;) {
        const s32 value_0 = object->items_0[0];
        object->items_0[value] = u8(value_0);
        object = advance(object, 1);
        if (u8(value_0) == 0) {
            self->tokenPeeked = u8(value_0);
            return object;
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mission::takeWord), "menu_text_scanner_accept_token", "TextScanner_AcceptToken", GAME_MEMBER(TextScanner_AcceptToken)},
};
extern "C" const x32::Fn k3a_00BEE800 = GAME_MEMBER(TextScanner_AcceptToken); extern "C" void k3_00BEE800(x32::Cpu& c) { k3a_00BEE800(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
