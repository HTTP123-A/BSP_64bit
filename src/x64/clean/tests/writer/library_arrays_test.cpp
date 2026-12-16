// library_arrays_test.cpp - every row of library_arrays.inc and library_objects.inc.
// Elements whose kind is not known here are all zero: an empty string, an empty vector or no object for nearly every kind.
#include "library_rows_test.h"
#include "../../own/shared/library_arrays.h"
#include "../../own/shared/library_objects.h"
using namespace test;
using namespace game::library;

namespace {
std::string bytesOf(const void* at, u32 bytes) {
    u32 sum = bytes;
    for (u32 i = 0; i < bytes; ++i) sum = sum * 16777619u ^ static_cast<const u8*>(at)[i];
    return say("%d#%08X ", bytes, sum);
}
void randomWords(Random& r, void* at, u32 bytes) { for (u32 i = 0; i + 4 <= bytes; i += 4) x32::m32(addressOf(at) + i) = r.next(); }
VectorObject* makeVector(Random& r, u32 size, bool isRandom, bool isFull = false) {
    auto* v = fresh<VectorObject>();
    if (r.chance(12)) return v;
    const u32 count = static_cast<u32>(r.below(9)), room = count + (isFull || r.chance(30) ? 0 : static_cast<u32>(r.below(6)));
    if (room == 0) return v;
    auto* items = fresh<u8>(static_cast<s32>(room * size));
    if (isRandom) randomWords(r, items, count * size);
    setRef(v->first, items);
    setRef(v->last, items + count * size);
    setRef(v->limit, items + room * size);
    return v;
}
std::string dump(const VectorObject& v) { return say("%d/%d ", v.bytes(), v.room()) + bytesOf(v.first.get(), v.bytes()); }
CountedObject* makeCounted(Random& r) {
    static u32 table = 0;
    table = addressOf(fresh<u32>(4));
    x32::m32(table) = 0x415270;                                           // "delete" clears the object
    auto* o = fresh<CountedObject>();
    o->table = table;
    o->users = 1 + r.below(3);
    return o;
}
Words* makeWords(Random& r) {
    auto* w = fresh<Words>();
    w->count = r.below(9);
    w->capacity = w->count + (r.chance(50) ? 0 : r.below(5));
    if (w->capacity > 0) setRef(w->items, fresh<u32>(w->capacity));
    randomWords(r, w->items.get(), static_cast<u32>(w->count) * 4);
    return w;
}
std::string dump(const Words& w) { return say("%d/%d ", w.count, w.capacity) + bytesOf(w.items.get(), static_cast<u32>(w.count) * 4); }

std::string tryArray(const Row& row, Run& go, Random& r, const std::vector<Row>& rows) {
    const std::string& name = row.name;
    const u32 f = row.function;
    if (name == "insertPlain" || name == "insertOne") {
        u32 size = row.number(0);
        bool isRandom = true;
        if (name == "insertOne") {                                        // the size is that of the function below it
            size = 0;
            for (const Row& other : rows) if (other.function == row.number(0)) size = other.number(0);
            if (size == 0) {                                              // not known: the place in a vector of one kind of zeros
                isRandom = false;
                size = 0x60;
            }
        }
        VectorObject* v = makeVector(r, size, isRandom);
        const u32 front = v->first && isRandom ? static_cast<u32>(r.below(static_cast<s32>(v->bytes() / size) + 1)) * size : 0;
        u8* value = r.chance(20) && v->bytes() ? v->first.get() : fresh<u8>(static_cast<s32>(size));
        if (isRandom && value != v->first.get()) randomWords(r, value, size);
        if (name == "insertPlain") { go(f, v, {v, v->first.get() + front, r.below(6), value}); return dump(*v); }
        auto* out = fresh<VectorSpot>();
        go(f, v, {out, v, v->first.get() + front, value});
        return (isRandom ? dump(*v) : say("%d ", v->bytes())) + say("%d %d", out->vector.get() == v, out->item.address - v->first.address);
    }
    if (name == "append" || name == "appendPlain") {
        const u32 size = row.number(0);
        const bool isPlain = name == "appendPlain";
        VectorObject* v = makeVector(r, size, isPlain);
        auto* value = fresh<u8>(static_cast<s32>(size));
        if (isPlain) randomWords(r, value, size);
        go(f, v, {value});
        return dump(*v);
    }
    if (name == "resize") { VectorObject* v = makeVector(r, 4, true); go(f, v, {r.below(14), r.next()}); return dump(*v); }
    if (name == "erasePlain") {
        VectorObject* v = makeVector(r, 4, true);
        const s32 count = static_cast<s32>(v->bytes() / 4), from = r.below(count + 1), to = from + r.below(count - from + 1);
        auto* out = fresh<VectorSpot>();
        go(f, v, {out, v, v->first.get() + 4 * from, v, v->first.get() + 4 * to});
        return dump(*v) + say("%d %d", out->vector.get() == v, out->item.address - v->first.address);
    }
    if (name == "destroyVector") {
        auto* object = fresh<u32>(static_cast<s32>(row.number(0)) / 4 + 8);
        randomWords(r, object, row.number(0) + 32);
        object[row.number(0) / 4 + 1] = r.chance(50) ? 0 : addressOf(fresh<u32>(3));
        go(f, object);
        return bytesOf(object, row.number(0) + 32);
    }
    if (name == "allocateItems") { const u32 at = go(f, r.below(50)); return say("%X next %X", at, nextBlock()); }
    if (isOneOf(name, {"copyRange", "moveBackward", "fillCount", "fillRange"})) {
        auto* buffer = fresh<u32>(100);
        randomWords(r, buffer, 400);
        const s32 size = name == "copyRange" || name == "moveBackward" ? 4 : static_cast<s32>(row.number(0));
        const s32 from = 8 * r.below(10), count = size * 2 * r.below(6), to = name == "moveBackward" ? std::max(from, 8 * r.below(20)) : r.below(from / 4 + 1) * 4;
        u8* b = reinterpret_cast<u8*>(buffer);
        u32 result = 0;
        if (name == "copyRange") result = go(f, 0, {b + from, b + from + count, b + to});
        else if (name == "moveBackward") result = go(f, 0, {b + from, b + from + count, b + count + to});
        else if (name == "fillCount") result = go(f, 0, {b + from, count / size, b + 360});
        else go(f, 0, {b + from, b + from + count, b + 360});
        return bytesOf(buffer, 400) + say("%X", result);
    }
    if (name == "fillByCopy" || name == "copyByCopy") {
        const s32 size = static_cast<s32>(row.number(0)), count = r.below(5);
        auto* from = fresh<u8>(size * 6);
        auto* to = fresh<u8>(size * 6);
        const u32 result = name == "fillByCopy" ? (go(f, to, {from, 0, 0, 0}, count), 0) : go(f, from, {to, 0, 0, 0}, from + size * count);
        return bytesOf(to, static_cast<u32>(size) * 6) + say("%X", result);
    }
    if (isOneOf(name, {"handOnCopy", "handOnBackward", "handOnFill"})) {
        constexpr s32 kBytes = 10080;                                     // a multiple of nearly every element size
        auto* from = fresh<u8>(2 * kBytes);
        auto* to = fresh<u8>(2 * kBytes);
        if (r.chance(50) && name == "handOnFill") randomWords(r, from, 64);
        const s32 bytes = r.chance(30) ? 0 : kBytes;
        const u32 result = name == "handOnCopy" ? go(f, 0, {from, from + bytes, to}) : name == "handOnBackward" ? go(f, 0, {from, from + bytes, to + kBytes}) : go(f, 0, {to, bytes / 720, from});
        return bytesOf(to, 2 * kBytes) + say("%X", result);
    }
    if (name == "growCount") { auto* l = fresh<ListObject>(); l->count = 5; go(f, l, {r.below(5)}); return say("%d", l->count); }
    if (name == "makeListEnd") { auto* n = x32::gp<ListNode>(go(f, fresh<ListObject>())); return say("%X %X %X next %X", addressOf(n), n->next.address, n->previous.address, nextBlock()); }
    if (name == "destroyList" || name == "insertRange") {
        auto* lists = fresh<ListObject>(2);
        for (int k = 0; k < 2; ++k) {
            auto* end = fresh<ListNode>(0x20);
            end->next.address = end->previous.address = addressOf(end);
            setRef(lists[k].end, end);
            for (int i = r.below(6); i > 0; --i) {
                auto* n = fresh<ListNode>(0x20);
                n->next = lists[k].end; n->previous = end->previous;
                setRef(end->previous->next, n); setRef(end->previous, n);
                ++lists[k].count;
            }
        }
        if (name == "destroyList") { go(f, lists); return say("%X %d", lists->end.address, lists->count); }
        ListNode* before = r.chance(50) ? lists[0].end.get() : lists[0].end->next.get();
        go(f, lists, {&lists[0], before, &lists[1], lists[1].end->next, &lists[1], lists[1].end, 0});
        std::string text = say("%d: ", lists->count);
        int most = 40;
        for (ListNode* n = lists->end->next.get(); n != lists->end.get() && --most; n = n->next.get()) text += say("%X %d ", addressOf(n), n->next->previous.get() == n);
        return text;
    }
    if (name == "sizeOf") { VectorObject* v = makeVector(r, row.number(0), false); return say("%d", go(f, v)); }
    if (isOneOf(name, {"reserveAtLeastOne", "reserve", "setCapacity", "resizeWords"})) {
        Words* w = makeWords(r);
        go(f, w, {name == "setCapacity" ? w->count + r.below(8) : r.below(20)});
        return dump(*w);
    }
    if (name == "grow") { Words* w = makeWords(r); go(f, w); return dump(*w); }
    if (name == "appendWord" || name == "appendReserved") { Words* w = makeWords(r); auto* value = fresh<u32>(); *value = r.next(); go(f, w, {value}); return dump(*w); }
    if (name == "destroyArray") {
        auto* w = fresh<Words>();
        w->count = r.below(4);
        w->capacity = 4;
        setRef(w->items, fresh<u32>(0x800));
        go(f, w);
        return say("%d %d", w->count, w->capacity);
    }
    if (name == "reserveCounted") {
        Words* w = makeWords(r);
        for (u32& item : *w) item = r.chance(20) ? 0 : addressOf(makeCounted(r));
        go(f, w, {r.below(20)});
        std::string text = say("%d/%d ", w->count, w->capacity);
        for (u32 item : *w) text += item ? say("%X:%d ", item, x32::gp<CountedObject>(item)->users) : "0 ";
        return text;
    }
    const u32 at = row.number(0);                                         // letGo, letGoToo
    auto* object = fresh<u32>(static_cast<s32>(at) / 4 + 2);
    CountedObject* counted = makeCounted(r);
    object[at / 4] = r.chance(20) ? 0 : addressOf(counted);
    const u32 result = go(f, object);
    return say("%X %d %X %d", object[at / 4], counted->users, counted->table, name == "letGoToo" ? result == addressOf(object) : 0);
}

std::string tryObject(const Row& row, Run& go, Random& r, const std::vector<Row>& rows) {
    const std::string& name = row.name;
    const u32 f = row.function;
    const u32 before = singletons().last.address - singletons().first.address;
    const auto state = [&] { return say("singletons %+d ", singletons().last.address - singletons().first.address - before) + say("next %X ", nextBlock()); };
    if (isOneOf(name, {"deleteObject", "deleteFromBase", "deleteSingleton"})) {
        auto* object = fresh<u8>(0x4000) + 0x1000;
        const u32 result = go(f, object, {r.below(2)});
        std::string words;
        for (u32 i = 0; i < 0x4000 && words.size() < 300; i += 4) if (const u32 w = x32::m32(addressOf(object) - 0x1000 + i)) words += say("%X:%X ", i - 0x1000, w);
        return bytesOf(object - 0x1000, 0x4000) + words + say("%X ", result - addressOf(object)) + (name == "deleteSingleton" ? say("%X", global<u32>(row.number(0))) : "");
    }
    if (name == "getSingleton" || name == "getStateless") {
        u32& place = global<u32>(row.number(0));
        place = r.chance(30) ? 0x1234 : 0;
        const u32 result = go(f, 0);
        std::string text = say("%X %X ", result, place);
        if (place > 0x10000) text += bytesOf(x32::gp(place), row.number(1));
        return text + state();
    }
    if (name == "constructSingleton" || name == "destroySingleton") {
        auto* object = fresh<u32>(4);
        auto* other = fresh<u32>(4);
        registerSingleton(addressOf(object));
        registerSingleton(addressOf(other));
        global<u32>(row.number(1)) = addressOf(object);
        const u32 result = go(f, object);
        return say("%X %X %d ", object[0], global<u32>(row.number(1)), name[0] == 'c' ? result == addressOf(object) : 0) + state();
    }
    if (name == "destroyStrings") {
        auto* object = fresh<u8>(0x100);
        for (int i = 0; i < 2; ++i) reinterpret_cast<String*>(object + row.number(static_cast<size_t>(i)))->construct(r.chance(20) ? "" : i ? "first text" : "second");
        const u32 first = x32::m32(addressOf(object) + row.number(0) + 4), second = x32::m32(addressOf(object) + row.number(1) + 4);
        go(f, object);
        const u32 a = addressOf(poolAllocate(11)), b = addressOf(poolAllocate(7));
        return say("%d %d %d %d", a == first, a == second, b == first, b == second);
    }
    // ---- pools
    auto* pool = fresh<ObjectPool>();
    auto* other = fresh<ObjectPool>();
    if (name == "constructPool") {
        Ref<ObjectPool>& newest = global<Ref<ObjectPool>>(::game::exe::var::scene::newestPool);
        const u32 result = go(f, pool);
        return say("%X %X %X %d %d %d %X %d %X", pool->table, pool->previous.address, pool->next.address, pool->blocks.count, pool->blocks.capacity, pool->lock.depth, pool->firstFree, newest.get() == pool, result) + state();
    }
    pool->firstFree = kNone;
    call(global<u32>(::game::exe::var::scene::startLock), 0, {&pool->lock});
    if (name == "destroyPool") {
        auto* third = fresh<ObjectPool>();
        Ref<ObjectPool>& newest = global<Ref<ObjectPool>>(::game::exe::var::scene::newestPool);
        setRef(pool->next, other); setRef(other->previous, pool);
        const bool isNewest = r.chance(50);
        if (isNewest) setRef(newest, pool); else { setRef(pool->previous, third); setRef(third->next, pool); }
        for (int i = r.below(4); i > 0; --i) { Ref<u8> block; setRef(block, fresh<u8>(8)); pool->blocks.append(block); }
        go(f, pool);
        return say("%X %X %X %X", pool->table, newest.address, other->previous.address, third->next.address) + state();
    }
    if (name == "constructBlock") {
        const u32 bytes = row.number(4) + 2;
        auto* block = fresh<u8>(static_cast<s32>(bytes) + 8);
        const u32 result = go(f, block, {r.below(100)});
        return bytesOf(block, bytes + 8) + say("%d", result == addressOf(block));
    }
    const auto same = [&](const Row& b, std::initializer_list<std::pair<int, int>> pairs) {
        for (auto [mine, its] : pairs) if (row.number(static_cast<size_t>(mine)) != b.number(static_cast<size_t>(its))) return false;
        return b.name == "constructBlock";
    };
    const Row* block = nullptr;                                           // the function that makes a block of this pool:  count, size, owner, stack, height
    for (const Row& b : rows) {
        if (name == "takeObject" && b.function == row.number(1)) block = &b;
        if (name == "giveBack" && same(b, {{0, 1}, {1, 2}, {2, 3}, {3, 4}})) block = &b;
        if (name == "freeEmptyBlocks" && same(b, {{0, 0}, {1, 1}, {2, 2}, {3, 4}})) block = &b;
    }
    if (!block) return "";
    const u32 count = block->number(0), size = block->number(1), owner = block->number(2), stack = block->number(3), height = block->number(4);
    const auto addBlock = [&] {
        Ref<u8> made;
        setRef(made, fresh<u8>(static_cast<s32>(height) + 8));
        call(block->function, made, {pool->blocks.count});
        pool->blocks.append(made);
    };
    const auto heightOf = [&](s32 i) -> u16& { return *reinterpret_cast<u16*>(pool->blocks[i].get() + height); };
    const auto describe = [&] {
        std::string text = say("%d/%d first %X: ", pool->blocks.count, pool->blocks.capacity, pool->firstFree);
        for (s32 i = 0; i < pool->blocks.count; ++i) text += say("%X ", pool->blocks[i].address) + bytesOf(pool->blocks[i].get(), height + 2);
        return text;
    };
    if (name == "takeObject") {
        std::string text;
        if (r.chance(50)) { addBlock(); addBlock(); pool->firstFree = 0; heightOf(0) = static_cast<u16>(1 + r.below(2)); heightOf(1) = static_cast<u16>(r.below(2)); }
        for (int i = 0; i < 5; ++i) text += say("%X ", go(f, pool));
        return text + describe();
    }
    addBlock(); addBlock(); addBlock();
    if (name == "giveBack") {
        pool->firstFree = r.chance(50) ? kNone : 2;
        for (int i = 0; i < 4; ++i) {
            const s32 number = r.below(3);
            if (heightOf(number) == count && count > 0) --heightOf(number);
            go(f, pool, {pool->blocks[number].get() + size * static_cast<u32>(r.below(static_cast<s32>(count)))});
        }
        return describe();
    }
    for (s32 i = 0; i < 3; ++i) heightOf(i) = static_cast<u16>(r.chance(50) ? count : r.below(static_cast<s32>(count)));
    (void)stack; (void)owner;
    go(f, pool);
    return describe();
}
void runArrays() {
    quickReset = quiet = true;
    const std::vector<Row> rows = readRows("library_arrays.inc");
    for (const Row& row : rows) compare(row.name.c_str(), row.function, 30, [&](Run& go, Random& r) { return tryArray(row, go, r, rows); });
    quickReset = quiet = false;
}
void runObjects() {
    quickReset = quiet = resetGlobals = true;
    const std::vector<Row> rows = readRows("library_objects.inc");
    for (const Row& row : rows) compare(row.name.c_str(), row.function, 6, [&](Run& go, Random& r) { return tryObject(row, go, r, rows); });
    quickReset = quiet = resetGlobals = false;
}
Group arrays("arrays", runArrays), objects("objects", runObjects);
}  // namespace
