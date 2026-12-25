// cases_widgets_scroller.cpp - own/menu/widgets/scroller.cpp against the frozen translation
// modules: tests/menu_twin/game_memory.cpp own/menu/widgets/scroller.cpp
// lifted: 683300 683320 683330 683380 6833F0 6834A0 683610 683680 683700 683790 683A40
#include "world_widgets.h"
using namespace twin;
static u32 widgetOrNone(float share) { return chance(share) ? 0 : widget(); }
static u32 scroller(bool thumb = true) {
    exactWidgets(); const u32 s = arena(0x60); fill(s, 0x5C); m32(s) = widgetOrNone(0.2f); m32(s + 4) = widgetOrNone(0.2f); m32(s + 8) = widgetOrNone(0.2f); m32(s + 0x28) = thumb ? widget() : widgetOrNone(0.3f);
    for (u32 at : {0x10u, 0x14u, 0x18u, 0x24u, 0x2Cu, 0x34u, 0x38u, 0x3Cu, 0x4Cu, 0x50u, 0x54u}) mf(s + at) = chance(0.1f) ? -0.0f : real(-2, 2);
    mf(s + 0xC) = oneOf({0.0f, -1.0f, real(0, 3), real(0, 0.1f), real(0, 1)}); mf(s + 0x1C) = real(-1, 0); mf(s + 0x30) = real(0, 1); mf(s + 0x40) = real(0, 0.3f); mf(s + 0x44) = real(0, 1); m8(s + 0x5B) = chance(0.7f);
    callee(0x683440, {"scroller.placeThumb", "i x", 0, Gives::Nothing});
    return s;
}
TWIN(construct) { const u32 s = scroller(); both({0x683610, "construct", 0, Pops::All, Gives::Eax}, s, 0, {}); }
TWIN(setContent) { const u32 s = scroller(false); both({0x683790, "setContent", 1, Pops::All, Gives::Nothing}, s, 0, {widgetOrNone(0.3f)}); }
TWIN(setBar) { const u32 s = scroller(false); both({0x683380, "setBar", 4, Pops::All, Gives::Nothing}, s, 0, {widget(), bits(real(0, 1)), widgetOrNone(0.3f), widgetOrNone(0.3f)}); both({0x6833F0, "placesHaveChanged", 0, Pops::All, Gives::Nothing}, s, 0, {}); }
TWIN(setHiddenHeight) {
    const u32 s = scroller(false); const float track = mf(s + 0x30);
    both({0x6834A0, "setHiddenHeight", 1, Pops::All, Gives::Nothing}, s, 0, {bits(oneOf({0.0f, -0.0f, -0.5f, track, std::nextafter(track, 0.0f), std::nextafter(track, 9.0f), std::numeric_limits<float>::quiet_NaN(), real(0, 0.2f), real(0, 1), real(0, 5)}))});
    if (m32(s + 0x28)) both({0x683330, "setAlphas", 3, Pops::All, Gives::Nothing}, s, 0, {bits(real(0, 1)), bits(real(0, 1)), bits(real(0, 1))});
}
TWIN(scroll) {
    const u32 s = scroller(); const float by = oneOf({real(0, 0.1f), real(0, 4), -mf(s + 0x1C), mf(s + 0xC) + mf(s + 0x1C), 0.0f});
    both({0x683680, "scrollToStart", 1, Pops::All, Gives::Nothing}, s, 0, {bits(by)});
    both({0x683700, "scrollToEnd", 1, Pops::All, Gives::Nothing}, s, 0, {bits(by)});
    both({0x683300, "runByItself", 3, Pops::All, Gives::Nothing}, s, 0, {number(3), bits(by), number(2)});
}
TWIN(thumb) {
    const u32 s = scroller(), manager = arena(0x80); mf(manager + 0x5C) = real(0, 1); mf(manager + 0x60) = real(0, 1); callee(0x4C12B0, {"guiManager", "x x", 0, Gives::Eax, [=](Cpu&, Answer& r) { r.eax = manager; }, Pops::All, false});
    both({0x683A40, "takeThumb", 0, Pops::All, Gives::Nothing}, s, 0, {}); both({0x683320, "letThumbGo", 0, Pops::All, Gives::Nothing}, s, 0, {});
}
