// by hand: fix_menu, 15.12.2026; the judge: proven
#include "hbee800_calls.h"

namespace game::hbee800 {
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
    {0xBEE800, "auto_menu", "TextScanner_AcceptToken", GAME_MEMBER(TextScanner_AcceptToken)},
};
const bool installed = install(rows);
}  // namespace
}
