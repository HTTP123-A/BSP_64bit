// menu_frame_test.cpp - what the menus and the HUD do in every frame, against the exe: widgets under the pointer, lists, layers, texts of a mission, hints.
#include "notes.h"
#include "../../own/menu/widgets/list_parts.h"
#include <utility>

namespace menu {
using namespace test;
namespace {
constexpr u32 kHeapUsed = 0x0D000000;
constexpr int kRows = 5, kSlots = 48;
struct World {
    u32 widgetTable[kSlots], listenerTable[kSlots], rowListenerTable[kSlots], deviceTable[kSlots], drawTable[kSlots];
    u8 list[0x200], rows[kRows][0x200], highlight[0x100], node[0x100], above[0x100], pointer[0x220], devices[0xA0], manager[0xA0], entries[4][0x10], game[0x7200], hud[0x100], narrative[0x60], layers[4][0x30], tree[5][0x18];
    u32 pointers[1], listener, rowListener, device, entryPlaces[4];
};
World* world;

template <int KIND, int SLOT> void slot(Cpu& c) {                         // KIND: 0 widget, 1 listener, 2 listener of rows, 3 device, 4 others
    constexpr int kWords = KIND == 0 ? (SLOT == 34 ? 3 : SLOT == 13 || SLOT == 16 || SLOT == 18 || SLOT == 20 || SLOT == 22 || SLOT == 24 || SLOT == 32 || SLOT == 33 || SLOT == 0 ? 1 : 0) : KIND == 1 ? (SLOT == 6 ? 2 : 1) : KIND == 2 ? 2 : KIND == 4 && SLOT == 0 ? 1 : 0;
    std::string text = say("slot %d/%d of ", KIND, SLOT) + nameOf(c.ecx);
    for (int i = 1; i <= kWords; ++i) {
        const u32 a = argument(c, i);
        if (KIND == 0 && SLOT == 22) text += say(" %.4f %.4f", static_cast<double>(x32::gp<float>(a)[0]), static_cast<double>(x32::gp<float>(a)[1]));
        else text += (KIND == 0 && SLOT == 13) || (KIND == 1 && i == 2) ? say(" %X", a & 0xFF) : " " + nameOf(a);
    }
    const u32 hash = answer(text);
    if (KIND == 3 && SLOT == 14) return leaveStubFloat(c, 0, 0.3f);
    leaveStub(c, kWords, KIND == 0 && (SLOT == 14 || SLOT == 35) ? (hash >> 8) % 4 != 0 : hash & 1);
}
template <int KIND, int... SLOTS> void makeTable(u32* table, std::integer_sequence<int, SLOTS...>) { static const u32 made[] = {addressFor(slot<KIND, SLOTS>)...}; std::memcpy(table, made, sizeof made); }

STUB(isOver, 0, kYesNo, 0, 0); STUB(firstRow, 0, kAny, 0, 0); STUB(rowLook, 3, kAny, 0, 0); STUB(submit, 2, kAny, 0, 0); STUB(pressed, 1, kYesNo, 0, 0);
STUB(countdown, 2, kAny, 0, 6); STUB(hideCountdown, 0, kAny, 0, 0); STUB(visibility, 1, kAny, 0, 2); STUB(nodeFactor, 0, kNumber, 0, 0); STUB(endArguments, 0, kAny, 0, 0);
void noteAdvance(Cpu& c) { const u32 h = answer("advance " + nameOf(c.ecx) + say(" %.3f ", static_cast<double>(floatArgument(c, 1))) + nameOf(argument(c, 2))); leaveStub(c, 2, h % 100 < 60); }
void noteFit(Cpu& c) { answer("fit " + nameOf(c.ecx) + nameOf(c.edx) + say(" %.3f", static_cast<double>(floatArgument(c, 1)))); leaveStub(c, 1, 0); }
void noteSetPlace(Cpu& c) { const float* p = x32::gp<float>(argument(c, 1)); answer("place " + nameOf(c.ecx) + say(" %.4f %.4f %.4f", static_cast<double>(p[0]), static_cast<double>(p[1]), static_cast<double>(p[2]))); std::memcpy(x32::gp<u8>(c.ecx) + 0xC, p, 12); leaveStub(c, 1, 0); }
void notePlace(Cpu& c) { std::memcpy(x32::gp(argument(c, 1)), x32::gp<u8>(c.ecx) + 0xC, 12); leaveStub(c, 1, argument(c, 1)); }
void noteManager(Cpu& c) { leaveStub(c, 0, addressOf(world->manager)); }
void noteDevice(Cpu& c) { const u32 h = answer(say("device %d %d", argument(c, 1), argument(c, 2))); leaveStub(c, 2, h % 3 ? addressOf(&world->device) : 0); }
void noteFilter(Cpu& c) {
    const u32 h = answer("input");
    x32::m8(c.ecx) = h & 1; x32::m8(c.edx) = h >> 1 & 1; x32::m8(argument(c, 1)) = (h >> 2) % 3 == 0;
    leaveStub(c, 1, 0);
}
void noteAfterInput(Cpu& c) { answer(say("after input %d %d", c.ecx & 0xFF, c.edx & 0xFF)); leaveStub(c, 0, 0); }
void noteLua(Cpu& c) { answer(say("lua %d ", argument(c, 1)) + say(*x32::gp<String>(argument(c, 2))) + say("%X %d %d", argument(c, 3), argument(c, 4), argument(c, 5))); leaveStub(c, 5, 0); }
void noteText(Cpu& c) { answer("show " + nameOf(argument(c, 1))); leaveStub(c, 4, 0); }

void makeWidget(Widget* w, Random& r) {
    w->table = addressOf(world->widgetTable);
    w->position = {r.number(0, 1), r.number(0, 1), r.number(0, 1)};
    w->size = {r.number(0.1f, 1), r.number(0.1f, 1)};
    w->children.construct();
    w->userData = 7;
    w->isDisabled = r.chance(30);
    w->clock = r.number(0, 1);
    setRef(w->node, reinterpret_cast<SceneNode*>(world->node));
}
void makeWorld(Random& r) {
    if (!world) world = fresh<World>();
    worldFirst = addressOf(world); worldEnd = addressOf(world + 1);
    static const u32 heapUsed = x32::m32(kHeapUsed), filter = addressFor(noteFilter), after = addressFor(noteAfterInput);
    x32::m32(kHeapUsed) = heapUsed;
    std::memset(static_cast<void*>(world), 0, sizeof(World));
    startNotes(r.next());
    World& w = *world;
    constexpr auto slots = std::make_integer_sequence<int, kSlots>();
    makeTable<0>(w.widgetTable, slots); makeTable<1>(w.listenerTable, slots); makeTable<2>(w.rowListenerTable, slots); makeTable<3>(w.deviceTable, slots); makeTable<4>(w.drawTable, slots);
    static bool isReady = false;
    const std::pair<u32, x32::Fn> replaced[] = {{0xAD39A0, noteAdvance}, {0xAA6A40, note<&s_isOver>}, {0xA9C310, note<&s_firstRow>}, {0xA9BA90, note<&s_rowLook>}, {0xAC0820, noteFit}, {0xAA8240, noteSetPlace}, {0xAA6750, notePlace},
        {0x4C12B0, noteManager}, {0x4BA6D0, noteDevice}, {0xA9ABD0, note<&s_nodeFactor>}, {0xAA3E00, note<&s_submit>}, {0x4C43C0, note<&s_pressed>}, {0x5BCA80, note<&s_countdown>}, {0x5BCAB0, note<&s_hideCountdown>},
        {0x5B5D20, note<&s_visibility>}, {0x887E50, noteLua}, {0x733D50, note<&s_endArguments>}, {0x5B7390, noteText}};
    if (!isReady) for (const auto& [address, f] : replaced) x32::set_fn(address, f, "note");
    isReady = true;
    w.listener = addressOf(w.listenerTable); w.rowListener = addressOf(w.rowListenerTable); w.device = addressOf(w.deviceTable);
    for (auto& one : w.rows) makeWidget(reinterpret_cast<Widget*>(one), r);
    makeWidget(reinterpret_cast<Widget*>(w.list), r); makeWidget(reinterpret_cast<Widget*>(w.highlight), r);
    field<u32>(w.node, 0x30) = r.chance(50) ? addressOf(w.above) : 0;
    field<float>(w.node, 0xAC) = r.chance(30) ? 0.0f : 0.5f;
    field<u32>(w.manager, r.chance(50) ? 0x74 : 0x78) = addressOf(w.highlight);
    field<u32>(w.manager, 0x74) = field<u32>(w.manager, 0x78) = addressOf(w.highlight);
    w.manager[0x70] = r.chance(5);
    global<u32>(::game::exe::var::inputDevices) = addressOf(w.devices);
    global<u32>(::game::exe::var::theGame) = addressOf(w.game);
    global<u32>(::game::exe::var::view) = addressOf(w.hud);
    global<u32>(0xF8BC08) = filter; global<u32>(0xF8BC0C) = after;
    // pointer
    field<u32>(w.pointer, 0) = addressOf(w.deviceTable);
    for (u32 at : {0xCu, 0xDu, 0x10Cu, 0x10Du}) w.pointer[at] = r.chance(50);
    w.pointers[0] = r.chance(90) ? addressOf(w.pointer) : 0;
    if (r.chance(90)) { field<u32>(w.devices, 0x94) = addressOf(w.pointers); field<u32>(w.devices, 0x98) = addressOf(w.pointers) + (r.chance(90) ? 4 : 0); }
    // the list is a widget with children and fades as well
    auto* list = reinterpret_cast<ListBox*>(w.list);
    list->rows.construct();
    list->unknown14C.construct();
    Ref<Widget> place;
    const int rows = r.below(kRows + 1);
    for (int i = 0; i < rows; ++i) { setRef(place, reinterpret_cast<Widget*>(w.rows[i])); list->rows.append(place); if (r.chance(60)) list->children.append(place); }
    auto* chosen = list->rows.head.get();
    for (int i = r.below(rows + 1); i > 0; --i) chosen = chosen->next.get();
    choose(list, chosen);
    for (int i = 0; i < 4; ++i) { field<u32>(w.entries[i], 0) = addressOf(w.drawTable); if (r.chance(60)) w.entryPlaces[i] = addressOf(w.entries[i]); }
    Widget* faded = r.chance(50) ? list : reinterpret_cast<Widget*>(w.rows[0]);
    faded->timedEntries.items.address = addressOf(w.entryPlaces); faded->timedEntries.count = r.below(5); faded->timedEntries.capacity = 4;
    list->isActive = r.chance(90); list->isDisabled = r.chance(10); list->takesInput = r.chance(80); list->doubleClickMode = r.chance(60); list->hovered = r.chance(50);
    list->pressTime = r.chance(50) ? 0 : r.number(0, 1);
    if (r.chance(85)) list->listener.address = addressOf(&w.listener);
    if (r.chance(85)) list->rowListener.address = addressOf(&w.rowListener);
    list->highlightNumber = 1 + r.below(2);
    list->staysActive = r.chance(50); list->hasOwnHighlight = r.chance(50); list->highlightIsHigh = r.chance(50);
    list->unknown124 = r.number(0, 1); list->highlightHeight = r.number(0, 1); list->unknown168 = r.number(-1, 1);
    list->highlightOffset = {r.number(0, 1), r.number(0, 1), r.number(0, 1)};
    if (r.chance(50)) list->inputFilter = filter;
}
std::string sayList() {
    auto* list = reinterpret_cast<ListBox*>(world->list);
    std::string text = say("clock %.3f press %.3f over %d left %.3f chosen %d at ", static_cast<double>(list->clock), static_cast<double>(list->pressTime), list->hovered, static_cast<double>(list->unknown168), chosenRow(list) ? 1 + static_cast<int>((chosenRow(list) - reinterpret_cast<Widget*>(world->rows[0])) ) : 0) + about(list->highlightPlace);
    for (u32 e : world->entryPlaces) text += nameOf(e) + " ";
    return text + notes;
}
void testWidgets() {
    compare("update a widget", 0xAA87B0, 2000, [](Run& run, Random& r) { makeWorld(r); run(0xAA87B0, world->list, {r.number(0, 0.1f)}); return sayList(); });
    compare("update a list", 0xA9D030, 2000, [](Run& run, Random& r) { makeWorld(r); run(0xA9D030, world->list, {r.number(0, 0.1f)}); return sayList(); });
    compare("placeHighlight", 0xA9C540, 600, [](Run& run, Random& r) { makeWorld(r); run(0xA9C540, world->list, {r.chance(80) ? world->rows[1] : nullptr, r.below(2), r.number(0, 1)}); return sayList(); });
    compare("drawLayers", 0xAA45A0, 200, [](Run& run, Random& r) {
        makeWorld(r);
        World& w = *world;                                                // head 4, root 1 with 0 and 2, 3 right of 2
        const auto node = [&](int i, int left, int above, int right) { u32* n = reinterpret_cast<u32*>(w.tree[i]); n[0] = addressOf(w.tree[left]); n[1] = addressOf(w.tree[above]); n[2] = addressOf(w.tree[right]); n[4] = addressOf(w.layers[i % 4]); w.tree[i][0x15] = i == 4; };
        node(0, 4, 1, 4); node(1, 0, 4, 2); node(2, 4, 1, 3); node(3, 4, 2, 4); node(4, 0, 1, 3);
        for (auto& layer : w.layers) { field<u32>(layer, 0x18) = r.next() & 0xFFFF; field<u32>(layer, 0x1C) = r.next() & 0xFFFF; field<s32>(layer, 0x20) = r.below(3) - 1; }
        field<u32>(w.manager, 0xC) = addressOf(w.tree[4]);
        static u32* other = nullptr; other = fresh<u32>(); *other = addressOf(w.drawTable);
        if (r.chance(50)) field<u32>(w.manager, 0x40) = addressOf(other);
        run(0xAA45A0, w.manager);
        return notes;
    });
}
void fill(String& s, Random& r) { static const char* const kTexts[] = {"", "a", "hint.one", "a longer text of a hint"}; s.construct(kTexts[r.below(4)]); }
void testStory() {
    for (const u32 f : {0x5FDD90u, 0x5FD6F0u})
        compare("copy a hint", f, 100, [f](Run& run, Random& r) {
            makeWorld(r);
            u8* hints[2] = {fresh<u8>(0x128), fresh<u8>(0x128)};
            for (u8* hint : hints) {
                for (int i = 0; i < 0x128; ++i) hint[i] = static_cast<u8>(r.next());
                for (u32 at = 0; at < 0x50; at += 8) fill(field<String>(hint, at), r);
                for (u32 at = 0x54; at < 0x114; at += 8) fill(field<String>(hint, at), r);
                fill(field<String>(hint, 0x118), r);
            }
            run(f, hints[0], {hints[1]});
            std::string text = say("%d ", run.result == addressOf(hints[0]));
            for (u32 at = 0; at < (f == 0x5FDD90u ? 0x50 : 0x18); at += 8) text += say(field<String>(hints[0], at));
            if (f != 0x5FDD90u) return text;
            for (u32 at = 0x54; at < 0x114; at += 8) text += say(field<String>(hints[0], at));
            return text + say(field<String>(hints[0], 0x118)) + say("%X %X %X %X %X %X", hints[0][0x50], hints[0][0x114], hints[0][0x115], hints[0][0x116], field<u32>(hints[0], 0x120), field<u32>(hints[0], 0x124));
        });
    compare("narrative", 0x735100, 2000, [](Run& run, Random& r) {
        makeWorld(r);
        u8* n = world->narrative;
        struct Waiting { String a, b; float c; };
        auto& waiting = field<List<Waiting>>(n, 4);
        waiting.construct();
        for (int i = r.below(3); i > 0; --i) { Waiting one{}; waiting.append(one); fill(waiting.head->previous->value.a, r); fill(waiting.head->previous->value.b, r); waiting.head->previous->value.c = r.number(1, 5); }
        n[0x14] = r.chance(70);
        field<s32>(n, 0x18) = r.below(3);
        for (u32 at : {0x1Cu, 0x20u, 0x24u}) field<float>(n, at) = r.number(0.05f, 0.4f);
        field<float>(n, 0x28) = r.number(0, 1);
        field<String>(n, 0x2C).construct(r.chance(40) ? &global<char>(0xCFE9C4) : "text");
        n[0x3C] = r.chance(60);
        field<float>(n, 0x44) = r.number(0, 2); field<float>(n, 0x48) = r.number(0, 2);
        fill(field<String>(n, 0x4C), r);
        field<u32>(n, 0x54) = r.next() & 0xFFFF;
        global<float>(::game::exe::var::gameTime) = r.number(1, 3);
        field<float>(world->game, 0x21F0) = r.number(0, 0.2f);
        run(0x735100, n, {0.1f});
        std::string text = say("%d active %d phase %d %.3f %.3f counts %d %X waiting %d ", run.result & 0xFF, n[0x14], field<s32>(n, 0x18), static_cast<double>(field<float>(n, 0x20)), static_cast<double>(field<float>(n, 0x28)), n[0x3C], field<u32>(n, 0x54), waiting.count);
        return text + say(field<String>(n, 0x2C)) + say(field<String>(n, 0x4C)) + notes;
    });
}
void run() { testWidgets(); testStory(); }
Group group("menu_frame", run);
}  // namespace
}  // namespace menu
