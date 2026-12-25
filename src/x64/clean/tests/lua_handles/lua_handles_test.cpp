// lua_handles_test.cpp - the handle table alone, then scripts in the shipped Lua that hold units and effects by handle, then the scan of the Lua heap.
// Run by tools/checks/lua_handles.py (--selftest plants one fault after the other in a copy of the headers).
#include "heap_exchange.h"
#include "heap_scan.h"
#include "lua_host.h"
#include <utility>
#include <chrono>
#include <thread>

namespace script_lua_slot_patches { int endDyingTrackers(unsigned, unsigned, unsigned, unsigned) { return 0; } }   // script/lua_slot_patches.cpp: this program has no frames of the game with tracked objects

namespace {
using script::HandleTable;
int failures = 0;
void expect(bool ok, const char* what) {
    if (!ok) { ++failures; std::printf("FAIL %s\n", what); }
}
const void* at(std::uint64_t address) { return reinterpret_cast<const void*>(address); }

// ---- the table alone
void testLives() {
    HandleTable table;
    const void* const unit = at(0x21000000);
    const void* const high = at(0x700021000000);                              // the same low 32 bits, above 4 GB
    const std::uint32_t first = table.handleOf(unit), second = table.handleOf(high);
    expect(first != 0 && table.handleOf(unit) == first, "one object keeps one handle");
    expect(second != first, "two objects have two handles");
    expect(table.find(first) == unit && table.find(second) == high, "a handle finds its object, above 4 GB too");
    expect(table.handleOf(nullptr) == 0 && table.find(0) == nullptr, "no object is 0");
    expect(first < 0x10000000 && second < 0x10000000, "a handle lies below the guest heap");
    bool smallFound = false;                                                  // 887220, judge 21.12: the word 1 found a host object and the exe ABI cut it to 70BA5580
    for (std::uint32_t word = 1; word < 1u << HandleTable::kGenerationBits; ++word) smallFound = smallFound || table.find(word) != nullptr;
    expect(!smallFound && first >> HandleTable::kGenerationBits != 0, "a small word is no handle: slot 0 is never given");
    expect(table.knows(unit) && !table.knows(at(0x21000010)) && table.live() == 2, "the table knows its live objects");

    expect(table.retire(unit) && table.find(first) == nullptr, "a handle of an ended object finds nothing");
    expect(!table.retire(unit) && !table.retire(at(0x21000010)), "an object ends once");
    expect(table.wasGiven(first) && table.wasGiven(second), "given words are known after the end");
    const std::uint32_t again = table.handleOf(unit);                        // another object at the same address, in the same slot
    expect(again >> 12 == first >> 12 && again != first, "a slot is used again with a new generation");
    expect(table.find(first) == nullptr && table.find(again) == unit, "an old handle does not find the next life");
    expect(!table.wasGiven(again + 1) && !table.wasGiven(0x21000000) && !table.wasGiven(5u << 12 | 1) && !table.wasGiven(first & ~0xFFFu), "words that were never given");
    expect(table.find(0x21000000) == nullptr && table.find(0xFFFFFFFFu) == nullptr, "a bare address finds nothing");
}
void testEffects() {                                                          // a save writes units only
    HandleTable table;
    const void* const unit = at(0x21000000);
    const void* const smoke = at(0x21000100);
    table.handleOf(unit);
    table.markEffect(smoke);
    expect(table.isEffect(smoke) && !table.isEffect(unit) && !table.isEffect(at(0x21000200)), "an effect is told from a unit");
    table.retire(smoke);
    table.handleOf(smoke);                                                    // a unit at the place of the effect, in its slot
    expect(!table.isEffect(smoke), "a unit in the slot of an effect is a unit");
}
void testLimits() {
    HandleTable table;
    std::uint32_t handle = 0;
    const std::uint32_t first = table.handleOf(at(0x1000));
    for (std::uint32_t life = 1; life < HandleTable::kMostLives; ++life) {
        table.retire(at(0x1000));
        handle = table.handleOf(at(0x1000));
    }
    expect(handle >> 12 == first >> 12 && (handle & 0xFFF) == HandleTable::kMostLives, "a slot has 4095 lives");
    table.retire(at(0x1000));
    expect(table.handleOf(at(0x1000)) >> 12 != first >> 12, "a used-up slot is not used again");
    expect(table.find(first) == nullptr && table.find(handle) == nullptr && table.wasGiven(handle), "no handle of the used-up slot finds anything");

    HandleTable order;                                                        // the slot that is free longest goes first
    const std::uint32_t a = order.handleOf(at(0x10)), b = order.handleOf(at(0x20));
    order.retire(at(0x20));
    order.retire(at(0x10));
    expect(order.handleOf(at(0x30)) >> 12 == b >> 12 && order.handleOf(at(0x40)) >> 12 == a >> 12, "free slots go out oldest first");

    struct Full {};
    static bool said = false;
    HandleTable full;
    for (std::uint64_t i = 1; i < HandleTable::kMostSlots; ++i) full.handleOf(at(i * 16));
    expect(full.live() == HandleTable::kMostSlots - 1 && full.find(full.handleOf(at(16))) == at(16), "all 1048575 slots can be used");
    game::ownerSink() = [](const char*, bool fatal) { said = fatal; throw Full{}; };
    try { full.handleOf(at(8)); } catch (const Full&) {}
    game::ownerSink() = nullptr;
    expect(said, "a full table stops the program with a message");
}
void testThreads() {
    HandleTable table;
    std::atomic<int> wrong{0};
    std::thread workers[8];
    for (std::uint64_t t = 0; t < 8; ++t)
        workers[t] = std::thread([&, t] {
            for (std::uint64_t i = 1; i < 4000; ++i) {
                const void* const object = at((t + 1) << 32 | i * 16);
                const std::uint32_t handle = table.handleOf(object);
                if (table.find(handle) != object || !table.retire(object) || table.find(handle)) ++wrong;
            }
        });
    for (std::thread& worker : workers) worker.join();
    expect(wrong == 0 && table.live() == 0, "eight threads at once");
}

// ---- units and effects of a small game, held by scripts. What the bindings do here is what the four rows will do.
struct Unit { std::uint32_t number; float x, y, z; };
HandleTable* handles;
int getPosition(lua_host::State L) {                                          // as the game: an empty table for a unit that is gone
    const auto* const unit = static_cast<const Unit*>(handles->find(lua_host::pointerField(L, 1, "Ptr")));
    lua_host::pushTable(L);
    if (unit) { lua_host::pushNumber(L, unit->x); lua_host::setField(L, "x"); }
    return 1;
}
int trulyDead(lua_host::State L) {
    lua_host::pushNumber(L, handles->find(lua_host::pointerField(L, 1, "Ptr")) ? 0 : 1);
    return 1;
}
Unit* newUnit(lua_host::State L, std::uint32_t number, float x, bool raw = false) {
    const std::uint32_t block = lua_host::guestBlock(sizeof(Unit));
    Unit* const unit = new (reinterpret_cast<void*>(static_cast<std::uintptr_t>(block))) Unit{number, x, 0, 0};
    const std::uint32_t handle = handles->handleOf(unit);
    char text[160];
    lua_host::pushTable(L);
    lua_host::pushPointer(L, raw ? block : handle);
    lua_host::setField(L, "Ptr");
    std::snprintf(text, sizeof text, "thisTable = thisTable or {} thisTable['%u'] = made made.ID = '%u' made = nil", number, number);
    lua_host::setGlobal(L, "made");
    expect(!lua_host::run(L, text), "the script line of a new unit runs");
    return unit;
}
void endUnit(Unit* unit) {
    handles->retire(unit);
    lua_host::freeBlock(static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(unit)));
}
script::lua_heap::Report scan(lua_host::State L) {
    return script::lua_heap::scan(L, *handles, [](const void* object) { return handles->knows(object); });
}

void testScripts() {
    HandleTable table;
    handles = &table;
    const lua_host::State L = lua_host::open();
    lua_host::bind(L, "GetPosition", getPosition);
    lua_host::bind(L, "TrulyDead", trulyDead);
    Unit* const ship = newUnit(L, 17, 250);
    newUnit(L, 18, 300);
    const char* const prepare =
        "ship = thisTable['17'] copy = {ID = ship.ID, Ptr = ship.Ptr} "             // as copy_table of the game's scripts
        "same = copy.Ptr == ship.Ptr and copy.Ptr ~= thisTable['18'].Ptr and 1 or 0 "
        "byPointer = {[ship.Ptr] = 5} before = GetPosition(ship).x";
    expect(!lua_host::run(L, prepare), "scripts run with handles");
    expect(lua_host::number(L, "same") == 1, "two copies of a handle are equal, two units are not");
    expect(lua_host::number(L, "before") == 250, "GetPosition finds the unit");

    endUnit(ship);                                                            // only the table is told: both script tables keep the old word
    Unit* const next = newUnit(L, 19, 400);                                   // the pool gives the same memory again
    expect(next == ship, "the next unit lies at the same address");
    const char* const after =
        "dead = GetPosition(ship).x deadCopy = GetPosition(copy).x gone = TrulyDead(ship) "
        "key = byPointer[ship.Ptr] nextX = GetPosition(thisTable['19']).x nextKey = byPointer[thisTable['19'].Ptr]";
    expect(!lua_host::run(L, after), "scripts run after the end of a unit");
    expect(lua_host::number(L, "dead") == -1 && lua_host::number(L, "deadCopy") == -1, "GetPosition after Kill gives nil");
    expect(lua_host::number(L, "gone") == 1, "TrulyDead after the end");
    expect(lua_host::number(L, "nextX") == 400, "the next unit at that address is found by its own handle");
    expect(lua_host::number(L, "key") == 5 && lua_host::number(L, "nextKey") == -1, "a table keyed by the pointer keeps its entry and does not confuse two units");

    const auto report = scan(L);
    expect(report.faults.empty(), "a heap with handles only is clean");
    expect(report.objects > 20 && report.values > 100, "the scan looks at the heap");
    expect(report.handles == 2 && report.stale == 3, "live and ended handles are counted");    // 18, 19; ship, copy, the key of byPointer
    lua_host::close(L);
}

// one address past the table, in every place a value can lie
void testScan() {
    HandleTable table;
    handles = &table;
    const lua_host::State L = lua_host::open();
    Unit* const unit = newUnit(L, 17, 1);
    const std::uint32_t raw = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(unit));
    using script::lua_heap::Find;
    const auto finds = [&](const char* what, std::uint32_t word, Find::Kind kind, const char* place, std::size_t times = 1) {
        const auto report = scan(L);
        bool ok = report.faults.size() == times;
        for (const Find& fault : report.faults) ok = ok && fault.word == word && fault.kind == kind;
        bool named = false;
        for (const Find& fault : report.faults) named = named || fault.place.find(place) != std::string::npos;
        if (!ok || !named)
            for (const Find& fault : report.faults) std::printf("  found %08X kind %d at %s\n", fault.word, fault.kind, fault.place.c_str());
        expect(ok && named, what);
    };
    const auto clean = [&] {
        expect(!lua_host::run(L, "p, q, f, co, t = nil"), "clean up runs");
        lua_host::collect(L);
        expect(scan(L).faults.empty(), "nothing is left for the next case");
    };
    const auto global = [&](std::uint32_t word) { lua_host::pushPointer(L, word); lua_host::setGlobal(L, "p"); };

    clean();
    global(raw); finds("a raw address in a global", raw, Find::kRaw, "[p]"); clean();
    newUnit(L, 18, 2, true);
    {
        const auto report = scan(L);
        expect(report.faults.size() == 1 && report.faults[0].place.find("[Ptr] in 18") != std::string::npos, "a unit pushed by address is named: key and number");
    }
    expect(!lua_host::run(L, "thisTable['18'] = nil"), "the unit goes"); clean();
    global(raw); lua_host::run(L, "t = {1, 2, p} p = nil"); finds("a raw address in a list", raw, Find::kRaw, "[3]"); clean();
    global(raw); lua_host::run(L, "t = {[p] = 1} p = nil"); finds("a raw address as a key", raw, Find::kRaw, " key "); clean();
    global(raw); lua_host::run(L, "do local u = p f = function() return u end end p = nil"); lua_host::collect(L); finds("a raw address in an up-value", raw, Find::kRaw, "up-value"); clean();
    lua_host::pushClosureWith(L, raw); lua_host::setGlobal(L, "f"); finds("a raw address in a C function", raw, Find::kRaw, "C function"); clean();
    lua_host::pushUserdata(L, raw); lua_host::setGlobal(L, "q"); finds("a raw address in full userdata", raw, Find::kRaw, "byte 4"); clean();
    lua_host::pushPointer(L, raw); finds("a raw address on the stack", raw, Find::kRaw, "stack"); lua_host::pop(L); clean();
    lua_host::pushThreadWith(L, raw); lua_host::setGlobal(L, "co"); finds("a raw address on the stack of a coroutine", raw, Find::kRaw, "stack"); clean();
    lua_host::pushNumber(L, raw); lua_host::setGlobal(L, "p"); finds("a raw address as a number", raw, Find::kRaw, "as a number"); clean();
    global(raw + 4); finds("a word nobody gave out", raw + 4, Find::kUnknown, "[p]"); clean();
    global(0xD7983C); expect(scan(L).faults.empty() && scan(L).fixed == 1, "the mark of package.require is no fault"); clean();
    global(0); expect(scan(L).faults.empty() && scan(L).zero == 1, "Ptr = 0 is no fault"); clean();
    endUnit(unit);
    global(raw); finds("the address of an ended object", raw, Find::kUnknown, "[p]"); clean();
    lua_host::close(L);
}

// ---- the judge's rule: the exe's heap holds addresses, ours handles; after the exchange both have the same bytes, unless our run took another object
std::uint32_t seen;
int see(lua_host::State L) { seen = lua_host::pointer(L, 1); return 0; }
void testExchange() {
    HandleTable table;
    handles = &table;
    const lua_host::State L = lua_host::open();
    lua_host::bind(L, "See", see);
    const std::uint32_t ship = lua_host::guestBlock(16), plane = lua_host::guestBlock(16);
    const auto wordOf = [&](const char* expression) {
        char text[100];
        std::snprintf(text, sizeof text, "See(%s)", expression);
        seen = 0xFFFFFFFFu;
        expect(!lua_host::run(L, text), "See runs");
        return seen;
    };
    const auto global = [&](const char* name, std::uint32_t word) { lua_host::pushPointer(L, word); lua_host::setGlobal(L, name); };
    const auto object = [](std::uint32_t address) { return at(address); };

    global("p", ship); global("q", plane);                                    // the start state, as the exe has it
    expect(!lua_host::run(L, "unit = {Ptr = p} list = {1, q} do local u = p up = function() See(u) end end p = nil q = nil"), "the start state is made");
    lua_host::pushThreadWith(L, plane); lua_host::setGlobal(L, "co");
    lua_host::pushClosureWith(L, ship); lua_host::setGlobal(L, "bound");
    global("mark", 0xD7983C); global("none", 0);
    lua_host::collect(L);

    script::lua_heap::Exchange heap(table, nullptr);
    expect(heap.isState(L) && !heap.isState(ship), "a Lua state is told from other memory");
    const std::size_t before = table.live();
    { script::lua_heap::Exchange other(table, nullptr); }
    expect(table.live() == before && table.find(1) == nullptr, "the exchange puts nothing of its own into the table (a host object found by a word would be cut by the exe)");
    expect(heap.roundTrip(L) && wordOf("unit.Ptr") == ship && wordOf("list[2]") == plane, "take and give leave the heap as it was");
    heap.take(L);
    const std::uint32_t shipHandle = table.handleOf(object(ship)), planeHandle = table.handleOf(object(plane));
    expect(heap.taken().size() >= 5 && table.live() == 2, "two objects in five places are taken in");
    expect(wordOf("unit.Ptr") == shipHandle && wordOf("list[2]") == planeHandle && wordOf("mark") == 0xD7983C && wordOf("none") == 0, "our run sees handles");
    expect(scan(L).faults.empty(), "no address is left in the heap for our run");

    global("right", shipHandle);                                              // what a row of ours writes: the ship is meant each time
    global("wrong", planeHandle);
    global("bare", ship);
    const std::uint32_t late = lua_host::guestBlock(16);
    global("late", table.handleOf(object(late)));                             // an object of this run
    table.retire(object(plane));                                              // and one that this run ended: the exe's heap keeps its address
    heap.give(L);
    expect(wordOf("unit.Ptr") == ship && wordOf("list[2]") == plane && wordOf("right") == ship && wordOf("late") == late && wordOf("mark") == 0xD7983C && wordOf("none") == 0, "after our run the heap has the exe's words");
    seen = 0;
    expect(!lua_host::run(L, "up()") && seen == ship, "an up-value has the exe's word again");
    heap.take(L);                                                             // a run after which no table reaches a place any more, as when a list grows into a new block
    using namespace script::lua_heap;
    const auto places = heap.taken();
    Legacy32_Table* shortened = nullptr;
    auto size = decltype(shortened->arraySize){};
    for (Address one = view<Legacy32_Global>(view<Legacy32_State>(L)->global)->objects; one; one = view<Legacy32_Object>(one)->next) {
        auto* const list = const_cast<Legacy32_Table*>(view<Legacy32_Table>(one));
        if (list->type != kTable || list->arraySize < 2 || view<Legacy32_Value>(list->array + sizeof(Legacy32_Value))->type != kLightUserdata) continue;
        shortened = list;
        size = std::exchange(list->arraySize, 0);
    }
    heap.give(L);
    expect(shortened != nullptr, "a list with an object is there");
    if (shortened != nullptr) shortened->arraySize = size;
    bool left = false;
    for (const auto& one : places) {
        const auto* const value = view<Legacy32_Value>(one.place);
        left = left || (value->type == kLightUserdata && value->word == one.handle);
    }
    expect(!left, "no handle stays in memory that our run gave back");
    expect(wordOf("wrong") != ship && wordOf("wrong") == plane, "another object is a difference");
    expect(wordOf("bare") != ship, "an address written without the table is a difference");

    heap.take(L);                                                             // an object whose address is the number of another object's handle
    const std::uint32_t number = table.handleOf(object(ship));
    global("p", table.handleOf(object(number)));
    expect(!lua_host::run(L, "unit.Ptr = p"), "the object is written over the ship");
    heap.give(L);
    expect(wordOf("unit.Ptr") == number, "a place is given back once");
    global("p", ship);
    expect(!lua_host::run(L, "unit.Ptr = p p = nil"), "the ship is back");
    heap.take(L);                                                             // Lua makes a place nil by its type alone: the word stays in it
    expect(!lua_host::run(L, "unit.Ptr = nil right = nil"), "two places become nil");
    heap.give(L);
    bool stale = false;
    for (const auto& one : heap.taken()) {
        const auto* const value = view<Legacy32_Value>(one.place);
        stale = stale || (value->type == kNil && value->word == one.handle);
    }
    expect(!stale, "no handle stays in a place that became nil");
    expect(!lua_host::run(L, "pair = {true, true}"), "two places hold true");  // `true` is the word 1, and it stays when the place becomes nil
    Legacy32_Value* old = nullptr;
    for (Address one = view<Legacy32_Global>(view<Legacy32_State>(L)->global)->objects; one && !old; one = view<Legacy32_Object>(one)->next) {
        const auto* const list = view<Legacy32_Table>(one);
        if (list->type == kTable && list->arraySize == 2 && view<Legacy32_Value>(list->array)->type == 1) old = const_cast<Legacy32_Value*>(view<Legacy32_Value>(list->array));
    }
    expect(old != nullptr && old->word == 1, "the list is there");
    if (old != nullptr) old->type = kNil;
    heap.take(L);
    heap.give(L);
    expect(old != nullptr && old->word == 1, "the word of an old true is no handle");
    lua_host::close(L);
}

void measure() {
    HandleTable table;
    std::vector<std::uint32_t> all;
    for (std::uint64_t i = 1; i <= 2000; ++i) all.push_back(table.handleOf(at(0x20000000 + i * 0x500)));
    const auto start = std::chrono::steady_clock::now();
    std::size_t found = 0;
    for (int round = 0; round < 1000; ++round)
        for (std::uint32_t handle : all) found += table.find(handle) != nullptr;
    const double ns = std::chrono::duration<double, std::nano>(std::chrono::steady_clock::now() - start).count() / (1000.0 * all.size());
    expect(found == 1000 * all.size(), "every handle is found");
    std::printf("one find: %.0f ns\n", ns);
}
}  // namespace

int main() {
    testLives();
    testEffects();
    testLimits();
    testThreads();
    testScripts();
    testScan();
    testExchange();
    measure();
    std::printf("lua_handles: %s (%d failures)\n", failures ? "FAIL" : "PASS", failures);
    return failures ? 1 : 0;
}
