// by hand: fix_menu, 15.12.2026; the judge: proven
#include "h65a740_calls.h"

namespace game::h65a740 {
namespace {
// 65A740
void HudSupportManagerScreen_UpdatePayloadStrip(HudSupportManagerScreen* self) {
    for (s32 i = 0; i < 4; ++i) {
        callVirtual(self->icons[i].get(), 13 /* SetVisible */, {0});
        callVirtual(self->frames[i].get(), 13 /* SetVisible */, {0});
        callVirtual(self->cursors[i].get(), 13 /* SetVisible */, {0});
    }
    callVirtual(self->cursors[self->field_314].get(), 13 /* SetVisible */, {1});
    auto* payloads = self->field_2E4.count != 0 ? &self->field_2E4 : &self->field_37C;
    if (payloads->count == 0) return;
    const auto* end = payloads->end.get();                                 // the ring of the list starts and ends here
    const auto chosen = [&] {
        const auto* payload = end->next.get();
        for (s32 i = 0; i < self->field_310; ++i) payload = payload->next.get();
        return payload;
    };
    const auto* payload = chosen();
    const s32 cursorPlace = self->field_314;
    s32 pictures[4]{};
    pictures[cursorPlace] = exe::Hud_PayloadIconFrame(payload->value);
    s32 shown = 1;
    for (s32 i = cursorPlace - 1; i >= 0; --i, ++shown) {                  // to the left of the cursor, around the end
        if (payload == end->next.get()) payload = end;
        payload = payload->previous.get();
        pictures[i] = exe::Hud_PayloadIconFrame(payload->value);
    }
    payload = chosen();
    for (s32 i = self->field_314 + 1; i <= 3; ++i, ++shown) {              // to the right
        payload = payload->next.get();
        if (payload == end) {
            if (payloads->count <= 4u) break;
            payload = end->next.get();
        }
        pictures[i] = exe::Hud_PayloadIconFrame(payload->value);
    }
    for (s32 i = 0; i < shown; ++i) {
        callVirtual(self->icons[i].get(), 13 /* SetVisible */, {1});
        callVirtual(self->icons[i].get(), 34, {u16(pictures[i]), 0, 1.0f});
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::weapons::BSP_HudSupportManagerScreen_UpdatePayloadStrip), "auto_menu", "HudSupportManagerScreen_UpdatePayloadStrip", GAME_MEMBER(HudSupportManagerScreen_UpdatePayloadStrip)},
};
const bool installed = install(rows);
}  // namespace
}
