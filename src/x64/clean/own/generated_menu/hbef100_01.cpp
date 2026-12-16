// by hand: fix_menu, 15.12.2026; the judge: proven
#include "hbef100_calls.h"

namespace game::hbef100 {
namespace {
// BEF100
s32 TextScanner_ReadInteger(TextScanner* self, u8* to) {
    s32 local{};
    const bool yes = exe::FID_conflict__sscanf(exe::TextScanner_PeekToken(self), kText_d, &local) == 1;
    *to = yes;
    if (!yes) {
        exe::TextScanner_SkipWhitespace(self);
        *to = 0;
        return 0;
    }
    auto* object = as<Object_2>(self->peekedToken);
    const s32 value = s32(addressOf(&self->token) - addressOf(object));
    for (;;) {
        const s32 value_0 = object->items_0[0];
        at<u8>(object, value) = u8(value_0);
        object = advance(object, 1);
        if (u8(value_0) == 0) {
            const s32 local2 = local;
            self->tokenPeeked = u8(value_0);
            return local2;
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::TextScanner_ReadInteger), "auto_menu", "TextScanner_ReadInteger", GAME_MEMBER(TextScanner_ReadInteger)},
};
const bool installed = install(rows);
}  // namespace
}
