// menu_test.cpp - own/menu/widgets against the exe where the made-up inputs of the oracle are no use: lists of rows, names, deleting of widgets, pools.
#include "notes.h"
#include "../../own/menu/menu.h"
#include "../../own/scene/pools.h"
#include <utility>

namespace menu {
using namespace test;
namespace {
constexpr u32 kHeapUsed = 0x0D000000;
constexpr int kRows = 6, kSlots = 64;
struct World { u32 table[kSlots]; u8 list[0x200], rows[kRows][0x200], parts[2 * kRows][0x200], other[2][0x200]; String names[kRows]; u8 reader[0x40], node[0x200], geometry[0x80], manager[0xA0]; u32 game[0x800]; };
World* world;

// the functions of a widget's table: number of arguments per slot; slot 10 answers its name, 23 its kind
constexpr int wordsOf(int slot) {
    constexpr int one[] = {0, 1, 4, 5, 8, 13, 15, 18, 19, 20, 21, 22, 24, 26, 32, 33};
    for (int s : one) if (s == slot) return 1;
    return slot == 34 ? 3 : slot == 3 ? 6 : 0;
}
template <int SLOT> void slot(Cpu& c) {
    if (SLOT == 10) { leaveStub(c, 0, c.ecx + 0x1F8); return; }
    if (SLOT == 23) { leaveStub(c, 0, x32::m32(c.ecx + 0x1F0)); return; }
    std::string text = say("slot %d of ", SLOT) + nameOf(c.ecx);
    for (int i = 1; i <= wordsOf(SLOT); ++i) {
        const u32 a = argument(c, i);
        text += SLOT == 13 || SLOT == 24 ? say(" %X", a & 0xFF) : " " + nameOf(a);
        if (a > 0x08000000 && (SLOT == 18 || SLOT == 20)) for (int k = 0; k < (SLOT == 18 ? 2 : 4); ++k) text += say(" %.3f", static_cast<double>(x32::gp<float>(a)[k]));
    }
    leaveStub(c, wordsOf(SLOT), answer(text));
}
template <int... SLOTS> void makeTable(u32* table, std::integer_sequence<int, SLOTS...>) { static const u32 made[] = {addressFor(slot<SLOTS>)...}; for (int i = 0; i < kSlots; ++i) table[i] = made[i]; }

STUB(returnBlock, 2, kAny, 0, 0); STUB(destroyBase, 0, kAny, 0, 0); STUB(layRow, 2, kYesNo, 4, 0); STUB(showBase, 1, kAny, 2, 0); STUB(rowState, 3, kAny, 0, 0); STUB(unlink, 0, kAny, 0, 0);
STUB(removeCamera, 1, kAny, 0, 0); STUB(leaveScene, 0, kAny, 0, 0); STUB(readWidget, 1, kAny, 0, 0); STUB(writeWidget, 1, kAny, 0, 0); STUB(addRow, 3, kAny, 0, 0);
void noteManager(Cpu& c) { leaveStub(c, 0, addressOf(world->manager)); }
void prepareExe() {
    static bool isReady = false;
    if (isReady) return;
    isReady = true;
    const std::pair<u32, x32::Fn> replaced[] = {{0xBD1510, note<&s_returnBlock>}, {0xAA9730, note<&s_destroyBase>}, {0xA9BB70, note<&s_layRow>}, {0xAA8530, note<&s_showBase>}, {0xA9BA90, note<&s_rowState>}, {0xB6DFA0, note<&s_unlink>},
        {0xAA4B30, note<&s_removeCamera>}, {0xB72250, note<&s_leaveScene>}, {0xAAA710, note<&s_readWidget>}, {0xAAAED0, note<&s_writeWidget>}, {0xA9D750, note<&s_addRow>}, {0x4C12B0, noteManager}};
    for (const auto& [address, f] : replaced) x32::set_fn(address, f, "note");
}
Widget* row(int i) { return reinterpret_cast<Widget*>(world->rows[i]); }
Widget* list() { return reinterpret_cast<Widget*>(world->list); }
List<Ref<Widget>>& rowsOfList() { return field<List<Ref<Widget>>>(world->list, 0xFC); }
void startWidget(Widget* w, Random& r) {
    w->table = addressOf(world->table);
    w->position = {r.number(0, 1), r.number(0, 1), r.number(0, 1)};
    w->size = {r.number(0.1f, 1), r.number(0.1f, 1)};
    w->children.construct();
    w->userData = r.next() % 100;
    w->isDisabled = r.chance(40);
    field<s32>(w, 0x1F0) = r.chance(50) ? kText : r.chance(50) ? kIcon : kFilm;
    static const char* const kNames[] = {"", "Alpha", "ALPHA", "beta", "Gamma_2", "gamma_10"};
    field<String>(w, 0x1F8).construct(kNames[r.below(6)]);
}
void makeWorld(Random& r) {
    if (!world) world = fresh<World>();
    worldFirst = addressOf(world); worldEnd = addressOf(world + 1);
    static const u32 heapUsed = x32::m32(kHeapUsed);                      // the world stays, everything behind it is made anew in every case
    x32::m32(kHeapUsed) = heapUsed;
    std::memset(static_cast<void*>(world), 0, sizeof(World));
    startNotes(r.next());
    prepareExe();
    makeTable(world->table, std::make_integer_sequence<int, kSlots>());
    for (auto& w : world->rows) startWidget(reinterpret_cast<Widget*>(w), r);
    for (auto& w : world->parts) startWidget(reinterpret_cast<Widget*>(w), r);
    startWidget(list(), r);
    rowsOfList().construct();
    field<List<Ref<Widget>>>(list(), 0x14C).construct();
    const int rows = r.below(kRows + 1);
    Ref<Widget> place;
    for (int i = 0; i < rows; ++i) { setRef(place, row(i)); rowsOfList().append(place); }
    auto* chosen = rowsOfList().head.get();
    for (int i = r.below(rows + 1); i > 0; --i) chosen = chosen->next.get();
    field<u32>(list(), 0x108) = addressOf(&rowsOfList());
    field<u32>(list(), 0x10C) = addressOf(chosen);
    field<u32>(list(), 0x114) = r.next() & 0xFFFF;
    field<s32>(list(), 0x118) = r.below(4) - 1;
    world->list[0x11E] = r.chance(50);
    for (int i = 0; i < 2 * kRows; ++i) if (r.chance(70)) { setRef(place, reinterpret_cast<Widget*>(world->parts[i])); row(i % kRows)->children.append(place); }
    field<Ref<void>>(world->manager, 0x74).address = addressOf(world->rows[0]); field<Ref<void>>(world->manager, 0x78).address = addressOf(world->rows[1]);
}
std::string sayList() {
    std::string text;
    int i = 0, at = -1;
    for (auto* n = rowsOfList().head->next.get(); n != rowsOfList().head.get(); n = n->next.get(), ++i) if (n == field<Ref<void>>(list(), 0x10C).get()) at = i;
    text = say("rows %d chosen %d listener %X %.3f %d: ", rowsOfList().count, at, field<u32>(list(), 0x114), static_cast<double>(field<float>(list(), 0x124)), world->list[0x85]);
    for (int k = 0; k < kRows; ++k) text += say("%d %d %.4f, ", row(k)->isDisabled, row(k)->userData, static_cast<double>(row(k)->position.y));
    return text;
}
template <class F> void testList(const char* name, u32 function, F&& act) {
    compare(name, function, 400, [act](Run& run, Random& r) { makeWorld(r); const std::string result = act(run, r); return result + sayList() + notes; });
}
void testLists() {
    for (u32 f : {0xA9C920u, 0xA9C990u, 0xA9BA40u})
        testList("ask a list", f, [f](Run& run, Random&) { run(f, list()); return f == 0xA9BA40 ? say("%d ", run.result & 0xFF) : say("%d ", run.result); });
    testList("chosenRow", 0xA9CA00, [](Run& run, Random&) { run(0xA9CA00, list()); return nameOf(run.result); });
    testList("chooseRow", 0xA9C740, [](Run& run, Random& r) { run(0xA9C740, list(), {r.chance(10) ? nullptr : row(r.below(kRows))}); return std::string(); });
    testList("chooseIndex", 0xA9C7C0, [](Run& run, Random& r) { run(0xA9C7C0, list(), {r.below(8) - 1}); return std::string(); });
    testList("chooseSilently", 0xA9C8F0, [](Run& run, Random& r) { run(0xA9C8F0, list(), {r.below(8) - 1}); return std::string(); });
    testList("enableRow", 0xA9C380, [](Run& run, Random& r) { run(0xA9C380, list(), {r.below(8) - 1, r.below(2)}); return std::string(); });
    testList("addRow", 0xA9DA30, [](Run& run, Random& r) { run(0xA9DA30, list(), {row(2), r.below(50), 5, 6}); return std::string(); });
    testList("moveUp", 0xA9CC50, [](Run& run, Random& r) { run(0xA9CC50, list(), {r.below(rowsOfList().count + 1)}); return std::string(); });
    testList("loaded", 0xA9C050, [](Run& run, Random&) { run(0xA9C050, list()); return std::string(); });
    testList("setShare", 0xA9CEB0, [](Run& run, Random& r) { run(0xA9CEB0, list(), {r.number(0, 1), r.below(2)}); return std::string(); });
    testList("setListActive", 0xA9CD20, [](Run& run, Random& r) { run(0xA9CD20, list(), {r.below(2)}); return std::string(); });
    testList("showList", 0xA9CCE0, [](Run& run, Random& r) { run(0xA9CCE0, list(), {r.below(2)}); return std::string(); });
    testList("clearChoice", 0xA9CDC0, [](Run& run, Random&) { run(0xA9CDC0, list()); return std::string(); });
    testList("applyState", 0xA9B340, [](Run& run, Random& r) {
        Widget* part = row(0);
        field<s32>(part, 0xEC) = r.below(2);
        field<String>(part, 0xF4).construct(r.chance(50) ? "globals.live" : "globals.back");
        run(0xA9B340, list(), {part, r.below(4)});
        return std::string();
    });
    compare("rowIsUsable", 0x67C170, 200, [](Run& run, Random& r) {
        auto* s = fresh<u8>(0x400);
        for (int i = 0; i < 0x400; ++i) s[i] = static_cast<u8>(r.below(2));
        run(0x67C170, s, {r.below(256)});
        return say("%d", run.result & 0xFF);
    });
}
void testNames() {
    compare("isBefore", 0xAA2420, 400, [](Run& run, Random& r) {
        makeWorld(r);
        auto* two = fresh<Ref<Widget>>(2);
        setRef(two[0], row(0)); setRef(two[1], row(1));
        run(0xAA2420, 0, {&two[0], &two[1]});
        return say("%d %s %s", run.result & 0xFF, field<String>(row(0), 0x1F8).text(), field<String>(row(1), 0x1F8).text()) + notes;
    });
}
// widgets are made by the exe, filled a little, and deleted by either version
struct Made { const char* name; u32 construct, destroy, bytes; std::initializer_list<u32> strings; };
void testDeleting() {
    static const Made kinds[] = {{"frame", 0xAD2600, 0xAD2880, 0x11C, {0x104}}, {"section", 0xABF3F0, 0xABF4F0, 0x12C, {0xEC}}};
    for (const Made& m : kinds)
        compare(m.name, m.destroy, 100, [&m](Run& run, Random& r) {
            makeWorld(r);
            auto* w = fresh<u8>(static_cast<s32>(m.bytes));
            run.prepare(0xAA9390, w, {static_cast<s32>(kGroup)});
            for (u32 at : m.strings) if (r.chance(80)) field<String>(w, at).construct(r.chance(50) ? "textures/a.dds" : "b");
            const u32 before = addressOf(w);
            worldFirst = before; worldEnd = before + m.bytes;
            run(m.destroy, w);
            return say("table %X ", field<u32>(w, 0)) + notes;
        });
    compare("layer", 0xAC5480, 200, [](Run& run, Random& r) {
        makeWorld(r);
        Widget* w = row(0);
        field<String>(w, 0x100).construct(r.chance(50) ? "page" : "");
        w->unknownE8 = 3;
        field<u8>(w, 0xF4) = r.chance(50);
        field<u32>(w, 0xF0) = 77;
        auto* scene = reinterpret_cast<CountedObject*>(world->other[0]);
        *scene = {addressOf(world->table), 1 + r.below(2)};
        if (r.chance(80)) field<u32>(w, 0xEC) = addressOf(scene);
        run(0xAC5480, w);
        return say("users %d ", scene->users) + notes;
    });
    compare("model", 0xACC7B0, 200, [](Run& run, Random& r) {
        makeWorld(r);
        Widget* w = row(0);
        std::memset(world->rows[0] + 0xEC, 0, 0x100);
        field<String>(w, 0x10C).construct(r.chance(50) ? "model.mmod" : "");
        field<String>(w, 0x114).construct(r.chance(50) ? "walk" : "");
        auto* resource = reinterpret_cast<CountedObject*>(world->other[0]);
        *resource = {addressOf(world->table), 1 + r.below(2)};
        if (r.chance(80)) field<u32>(w, 0xF0) = addressOf(resource);
        run(0xACC7B0, w);
        return say("users %d ", resource->users) + notes;
    });
}
template <u32 BYTES, u32 COUNT> void testGive(u32 give) {                  // two blocks with all places taken, some are given back
    compare("give back to a pool", give, 60, [give](Run& run, Random& r) {
        using Block = PoolBlock<BYTES, COUNT>;
        auto* pool = fresh<Pool<Block>>();
        Block* blocks[2] = {fresh<Block>(), fresh<Block>()};
        for (u32 i = 0; i < 2; ++i) { blocks[i]->start(i); blocks[i]->freeCount = 0; Ref<Block> place; setRef(place, blocks[i]); pool->blocks.append(place); }
        pool->firstWithSpace = Pool<Block>::kNone;
        std::string text;
        for (u32 i = 0; i < COUNT; i += 1 + static_cast<u32>(r.below(5))) {
            run(give, pool, {&blocks[r.below(2)]->places[i]});
            text += say("%d ", pool->firstWithSpace);
        }
        for (Block* block : blocks) { text += say("free %d: ", block->freeCount); for (u32 i = 0; i < block->freeCount; ++i) text += say("%d ", block->freePlaces[i]); }
        return text;
    });
}
void testPools() {
    testGive<0x18, 1024>(0x736090); testGive<0xEC, 64>(0xAA75F0); testGive<0x1F4, 64>(0xAB75A0); testGive<0x124, 32>(0xAC47F0);
    testGive<0xEC, 32>(0xAC7260); testGive<0x124, 16>(0xAC9640); testGive<0xFC, 16>(0xAC80A0);
}
void run() { testLists(); testNames(); testDeleting(); testPools(); }
Group group("menu", run);
}  // namespace
}  // namespace menu
