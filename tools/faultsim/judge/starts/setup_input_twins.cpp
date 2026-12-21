#include "ship_parts.h"
// W1 20.12: the starts of the rows of the input whose state has a 64-bit owner: a game pad with its requests (a tree with a head, as the exe keeps it, which the import walks) and an action with its
// bindings and its listener.
namespace ori {
namespace inputTwins {
struct Many { Many(std::initializer_list<u32> vas, Setup fn) { for (u32 v : vas) g_hand = new HandSetup{v, fn, g_hand}; } };
constexpr u32 kPadBytes = 0x240, kNodeBytes = 0x18;
static u32 node(u32 head, u32 key, u8 black) {
    const u32 at = exe_new(kNodeBytes); for (u32 side : {0u, 4u, 8u}) set(at + side, head);
    set(at + 12, key); set(at + 16, object(0x40)); setByte(at + 0x14, black); setByte(at + 0x15, 0); return at;
}
static void padWords(u32 pad) {                                              // up to three requests: a black root and red leaves
    const u32 head = exe_new(kNodeBytes), count = random(4); for (u32 at = 0; at < kNodeBytes; at += 4) set(head + at, 0u);
    for (u32 side : {0u, 4u, 8u}) set(head + side, head);
    setByte(head + 0x14, 1); setByte(head + 0x15, 1);
    if (count) {
        const u32 root = node(head, 50 + random(50), 1); for (u32 side : {0u, 4u, 8u}) set(head + side, root);
        if (count > 1) { const u32 low = node(head, 1 + random(40), 0); set(low + 4, root); set(root, low); set(head, low); }
        if (count > 2) { const u32 high = node(head, 120 + random(40), 0); set(high + 4, root); set(root + 8, high); set(head + 8, high); }
    }
    set(pad + 0x210, head); set(pad + 0x214, count); for (u32 at : {0x218u, 0x21Cu}) set(pad + at, random(2) ? between(0.0f, 1.0f) : 0.0f);
    setByte(0xE12F2C, random(4) != 0);                                       // the option: pads shake
}
static void pad(x32::Cpu& c, u32 self) { const u32 at = longEnough(self, kPadBytes); c.ecx = at; padWords(at); }
static void padAndMotor(x32::Cpu& c, u32 self) { pad(c, self); arg(1) = random(2); }
static void padAndSeconds(x32::Cpu& c, u32 self) { pad(c, self); arg(1) = fb(between(0.0f, 0.2f)); }
static void padAndRequest(x32::Cpu& c, u32 self) { pad(c, self); arg(1) = 200 + random(50); arg(2) = object(0x40); }
static Many p1({0x00A95890, 0x00A95A80, 0x00A9A600}, pad), p2({0x00A949A0, 0x00A9A7C0}, padAndMotor), p3({0x00A954C0}, padAndSeconds), p4({0x00A95780}, padAndRequest);

constexpr u32 kActionBytes = 0x30, kBindingBytes = 0x34, kModifierBytes = 0x14;
static void modifiers(u32 at) {
    const u32 count = random(3) ? 0 : 1 + random(2), first = count ? exe_new(count * kModifierBytes) : 0;
    set(at, first); set(at + 4, count); set(at + 8, count);
    for (u32 i = 0; i < count; ++i) { const u32 m = first + i * kModifierBytes; set(m, random(4)); set(m + 4, 0u); set(m + 8, object(0x40)); set(m + 12, random(100)); set(m + 16, 0u); }
}
static void actionWords(u32 action) {
    const u32 contexts = random(4), places = contexts ? exe_new(4 * contexts) : 0, bindings = random(4), first = bindings ? exe_new(kBindingBytes * bindings) : 0;
    setByte(action + 1, random(2)); set(action + 4, places); set(action + 8, contexts); set(action + 12, contexts); for (u32 i = 0; i < contexts; ++i) set(places + 4 * i, random(6));
    set(action + 0x10, first); set(action + 0x14, bindings); set(action + 0x18, bindings);
    for (u32 i = 0; i < bindings; ++i) {
        const u32 b = first + i * kBindingBytes; set(b, 0u); setByte(b, random(4) != 0); setByte(b + 1, random(3) == 0); set(b + 4, random(4)); set(b + 8, random(2)); set(b + 12, object(0x40));
        set(b + 16, random(2) ? 60 + random(4) : random(60)); set(b + 20, 0u); setByte(b + 20, random(3) == 0); modifiers(b + 24); modifiers(b + 36); set(b + 48, between(0.2f, 2.0f));
    }
    for (u32 at : {0x1Cu, 0x24u}) set(action + at, random(2) ? between(0.0f, 1.0f) : 0.0f);
    set(action + 0x20, random(2)); set(action + 0x28, random(2));
    u32 listener = 0; if (random(3)) { listener = empty(0x40); set(listener, VTAB); set(listener + 4, 1u); }
    set(action + 0x2C, listener);
}
static void action(x32::Cpu& c, u32 self) { const u32 at = longEnough(self, kActionBytes); c.ecx = at; actionWords(at); }
static void actionAndLevels(x32::Cpu& c, u32 self) {                         // (levels of the contexts, are they used, the level)
    action(c, self); const u32 levels = object(12), first = exe_new(24); set(levels, first); set(levels + 4, 6u); set(levels + 8, 6u); for (u32 i = 0; i < 6; ++i) set(first + 4 * i, random(3));
    arg(1) = levels; arg(2) = random(4) != 0; arg(3) = random(3);
}
// the input manager F8BBF8 as the game has it long before any screen: its list at +4 holds an entry for every action of the controls
static void pressedActions(x32::Cpu&, u32) {
    constexpr u32 kActions = 0x120; const u32 manager = empty(0x24), first = exe_new(kActions * kActionBytes);
    set(manager, 0xD5B630u); set(manager + 4, first); set(manager + 8, kActions); set(manager + 12, kActions); setByte(manager + 0x1C, 1); set(manager + 0x20, 1u); set(0xF8BBF8, manager);
    for (u32 i = 0; i < kActions; ++i) { const u32 at = first + i * kActionBytes; for (u32 value : {0x1Cu, 0x24u}) set(at + value, random(3) ? 0.0f : between(-1.0f, 1.0f)); set(at + 0x20, random(2)); set(at + 0x28, random(2)); }
}
// 651800 also runs the mod's key X (weapon_groups pickKey -> target_pick::pickUnderCrosshair): it asks the player's director (slot +114 of the unit at
// E188D8) for its flags at +1CC, as the right-click cycle does. A made-up answer is a wild pointer; here the director is real, its flags random.
static u32 word(u32 at) { touch(at, 4); return *(u32*)(uintptr_t)at; }
static void hudUnitView(x32::Cpu& c, u32 self) {
    pressedActions(c, self);
    const u32 director = object(0x200); set(director + 0x1CC, random(4) ? 0xFFFFFFFFu : random(16)); answer(ori::slot(0x114), random(8) ? director : 0u);
    // then the unit under the crosshair: view E198C4 +CC = the pick screen, its +4C = the unit (made-up words there were floats read as pointers).
    // Nothing, the player himself or a unit of his side: each ends the pick before an order is given, as the game does for them.
    const u32 view = word(0xE198C4), me = word(0xE188D8);
    if (!view || !me) return;
    const u32 pick = random(4) ? empty(0x60) : 0u; set(view + 0xCC, pick); keep(view + 0xCC, 4);
    if (!pick) return;
    u32 unit = 0;
    if (const u32 choice = random(3); choice == 1) unit = me;
    else if (choice == 2) { unit = object(0x200); set(unit + 0x54, word(me + 0x54)); }
    set(pick + 0x4C, unit); keep(pick + 0x4C, 4);
}
static Many a3({0x00651800}, hudUnitView);
static Many a1({0x00A92090, 0x00A92370}, action), a2({0x00A92D40}, actionAndLevels);
}
}
