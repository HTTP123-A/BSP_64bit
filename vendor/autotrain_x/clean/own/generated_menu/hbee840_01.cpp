// by hand: fix_menu, 15.12.2026; the judge: proven
#include "hbee840_calls.h"

namespace game::hbee840 {
namespace {
// BEE840
u8 TextScanner_PeekByte(TextScanner* self) {
    if (self->field_804 != 0) return self->field_803;
    s32 read{};
    callVirtual(self->file.get(), 9, {&self->field_803, 1, &read});
    if (read == 0) {
        self->field_803 = 0;
        self->field_805 = 1;                                               // the end
    }
    else {
        self->field_804 = 1;
        if (self->field_803 == '\n') ++self->line;
    }
    return self->field_803;
}

x32::Rep rows[] = {
    {0xBEE840, "auto_menu", "TextScanner_PeekByte", GAME_MEMBER(TextScanner_PeekByte)},
};
const bool installed = install(rows);
}  // namespace
}
