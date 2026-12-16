// by hand: fix_menu, 15.12.2026; the judge: proven
#include "hbef170_calls.h"

namespace game::hbef170 {
namespace {
// BEF170
float TextScanner_ReadFloat(TextScanner* self, u8* ok) {
    float number{};
    *ok = exe::FID_conflict__sscanf(exe::TextScanner_PeekToken(self), kText_f, &number) == 1;
    if (*ok == 0) {
        exe::TextScanner_SkipWhitespace(self);
        *ok = 0;
        return 0.0f;
    }
    const u8* from = self->peekedToken;
    u8* to = self->token;
    while ((*to++ = *from++) != 0) {}
    self->tokenPeeked = 0;
    return number;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::TextScanner_ReadFloat), "auto_menu", "TextScanner_ReadFloat", GAME_MEMBER(TextScanner_ReadFloat)},
};
const bool installed = install(rows);
}  // namespace
}
