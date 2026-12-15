// scene_pool_test.cpp - pools and classes of own/scene: every row of pool_rows.inc and kind_rows.inc, on pools the test makes itself.
#include "fakes.h"
#include <array>
#include <map>
using namespace test;
static const bool freshGlobals = test::resetGlobals = true;                  // the pools of the game are globals that point into the heap

namespace {
#define FAKE [](const FakeArguments& a) -> u32
struct PoolRow { u32 function; int bytes, count; };
#define POOL_CONSTRUCT(...)
#define POOL_DESTROY(...)
#define POOL_START_BLOCK(...)
#define POOL_TRIM(...)
#define POOL_TAKE(...)
#define POOL_GIVE(...)
#define POOL_GIVE_TO(...)
#define START_POOL(...)
#define CALL_FOR(...)
#define CALL_SHIFTED(...)
#define DELETE_TO_POOL(...)
#undef POOL_TAKE
#define POOL_TAKE(VA, B, N) {VA, B, N},
const PoolRow kTake[] = {
#include "../../own/scene/pool_rows.inc"
};
#undef POOL_TAKE
#define POOL_TAKE(...)
#undef POOL_GIVE
#define POOL_GIVE(VA, B, N) {VA, B, N},
const PoolRow kGive[] = {
#include "../../own/scene/pool_rows.inc"
};
#undef POOL_GIVE
#define POOL_GIVE(...)
#undef POOL_TRIM
#define POOL_TRIM(VA, B, N) {VA, B, N},
const PoolRow kTrim[] = {
#include "../../own/scene/pool_rows.inc"
};
#undef POOL_TRIM
#define POOL_TRIM(...)
#undef POOL_START_BLOCK
#define POOL_START_BLOCK(VA, B, N) {VA, B, N},
const PoolRow kStart[] = {
#include "../../own/scene/pool_rows.inc"
};
#undef POOL_START_BLOCK
#define POOL_START_BLOCK(...)
#undef POOL_CONSTRUCT
#define POOL_CONSTRUCT(VA, T) VA,
const u32 kConstruct[] = {
#include "../../own/scene/pool_rows.inc"
};
#undef POOL_CONSTRUCT
#define POOL_CONSTRUCT(...)
#undef POOL_DESTROY
#define POOL_DESTROY(VA, T) VA,
const u32 kDestroy[] = {
#include "../../own/scene/pool_rows.inc"
};
#undef POOL_DESTROY
#define POOL_DESTROY(...)
#undef POOL_GIVE_TO
#undef CALL_FOR
#undef CALL_SHIFTED
#undef START_POOL
#define POOL_GIVE_TO(VA, O, F) {VA, O, F, 0},
#define CALL_FOR(VA, O, F) {VA, O, F, 1},
#define CALL_SHIFTED(VA, O, F) {VA, O, F, 2},
#define START_POOL(VA, O, F) {VA, O, F, 3},
const struct { u32 function, object, target; int kind; } kCalls[] = {
#include "../../own/scene/pool_rows.inc"
};

// the pool: which place of which block an object is, and all its counters
std::string where(u32* pool, u32 object, int bytes) { const u32 block = x32::m32(object + static_cast<u32>(bytes)); return say("%d:%d ", block, (object - x32::m32(pool[10] + 4 * block)) / static_cast<u32>(bytes + 4)); }
std::string say(u32* pool, int bytes, int count) {
    std::string s = test::say("| %X blocks %d/%d first %d depth %d ", pool[0], pool[11], pool[12], pool[13], pool[9]);
    const u32 freeAt = static_cast<u32>((bytes + 4) * count);
    for (u32 b = 0; b < pool[11]; ++b) {
        const u32 block = x32::m32(pool[10] + 4 * b); const u32 n = x32::m32(block + freeAt + 2 * static_cast<u32>(count)) & 0xFFFF;
        s += test::say("(%d free:", n); for (u32 i = 0; i < n && i < 40; ++i) s += test::say("%d ", x32::m32(block + freeAt + 2 * i) & 0xFFFF);
        s += test::say("no %d)", x32::m32(block + static_cast<u32>(bytes)));
    }
    return s;
}
u32 takeOf(int bytes, int count) { for (auto& t : kTake) if (t.bytes == bytes && t.count == count) return t.function; return 0; }
u32 giveOf(int bytes, int count) { for (auto& t : kGive) if (t.bytes == bytes && t.count == count) return t.function; return 0; }
void blocks() {
    for (const auto& p : kStart) compare("startBlock", p.function, 3, [&p](Run& go, Random& r) {
        const u32 bytes = static_cast<u32>((p.bytes + 6) * p.count + 4); auto* block = fresh<u32>(static_cast<s32>(bytes / 4 + 1)); const u32 e = go(p.function, block, {r.below(9)});
        u32 sum = 0; for (u32 i = 0; i <= bytes / 4; ++i) sum = sum * 31 + block[i]; return test::say("%d %X", e == addressOf(block), sum); });
    // whole life of a pool: both versions of each part that exists
    for (size_t w = 0; w < std::size(kConstruct); ++w) compare("construct, destroy", kConstruct[w], 5, [w](Run& go, Random&) {
        global<u32>(0xE188B4) = 0; u32* a = fresh<u32>(16); u32* b = fresh<u32>(16); u32* c = fresh<u32>(16);
        for (u32* p : {a, b, c}) go(kConstruct[w], p);
        std::string s = test::say("%X %d %d %d %d ", a[0], a[12], a[13], a[2] == 0, a[1] == addressOf(b)) + test::say("%d %d", c[2] == addressOf(b), global<u32>(0xE188B4) == addressOf(c));
        u32 destroy = 0; for (u32 d : kDestroy) if (d < kConstruct[w] + 0x1000 && d + 0x1000 > kConstruct[w]) { destroy = d; }
        if (!destroy) return s;
        a[9] = 1; go(destroy, b); s += test::say(" %X %d %d", b[0], a[1] == addressOf(c), c[2] == addressOf(a)); go(destroy, c); return s + test::say(" %d %d", a[1], global<u32>(0xE188B4) == addressOf(a)); });
    for (const auto& t : kGive) if (takeOf(t.bytes, t.count)) compare("take, give, trim", t.function, 25, [&t](Run& go, Random& r) {
        global<u32>(0xE188B4) = 0; u32* pool = fresh<u32>(16); go(0x411050, pool); std::vector<u32> live; std::string s; const u32 take = takeOf(t.bytes, t.count);
        u32 trim = 0; for (auto& q : kTrim) if (q.bytes == t.bytes && q.count == t.count) trim = q.function;
        for (int i = 0; i < 120; ++i) {
            if (r.chance(i < 80 ? 70 : 10) || live.empty()) { live.push_back(go(take, pool)); s += where(pool, live.back(), t.bytes); }
            else { const size_t k = static_cast<size_t>(r.below(static_cast<s32>(live.size()))); go(t.function, pool, {live[k]}); live.erase(live.begin() + static_cast<long>(k)); }
            if (trim && i % 40 == 39) { go(trim, pool); s += say(pool, t.bytes, t.count); }
        }
        return s.substr(0, 300) + say(pool, t.bytes, t.count); });
}
Group groupP("pools", blocks);

// the one-line functions: the target is replaced, it writes down its object and arguments
void calls() {
    for (const auto& c : kCalls) compare(c.kind == 3 ? "startPool" : "call on", c.function, 3, [&c](Run& go, Random& r) {
        Fakes fakes; fakeLog.clear(); const u32 x = r.next() & 0xFFFF;
        if (c.kind == 3) { fakes.replace<0>(0x411050, FAKE { note(test::say("start %X ", a.self())); return 0; }); fakes.replace<0>(0xBF6FF5, FAKE { note(test::say("at end %X", a[0])); return 0; }); go(c.function, 0); return fakeLog; }
        const bool noArguments = c.target == 0xB6EB00 || c.target == 0xB74D00 || c.target == 0xB185A0 || c.target == 0x410A60 || c.target == 0x924A70 || c.target == 0x57CFF0 || c.target == 0x70B070 || c.target == 0xB90800 || c.target == 0xB71770 || c.target == 0xB8F310 || c.target == 0xB90AC0;
        if (noArguments) fakes.replace<0>(c.target, FAKE { note(test::say("on %X", a.self())); return 77; }); else fakes.replace<1>(c.target, FAKE { note(test::say("on %X with %X", a.self(), a[0])); return 77; });
        u32 e; if (noArguments) e = go(c.function, 0x5000); else e = go(c.function, 0x5000, {x});
        return fakeLog + (c.kind == 0 ? "" : test::say(" %d", e)); });
}
Group groupC("calls", calls);

#define OBJECT_KIND(...)
#define CLASS_KIND(...)
#define CAST_KIND(...)
#define ENTER_LISTS(...)
#define LEAVE_LISTS(...)
#define TYPE_NAME(...)
#define CONSTANT(...)
#define END_SINGLETON(...)
#define END_AS_BASE(...)
#define END_ARRAY(...)
#define END_TREE(...)
#undef OBJECT_KIND
#undef CLASS_KIND
#define OBJECT_KIND(VA, ...) VA,
#define CLASS_KIND(VA, ...) VA,
const u32 kKinds[] = {
#include "../../own/scene/kind_rows.inc"
};
#undef OBJECT_KIND
#undef CLASS_KIND
#define OBJECT_KIND(...)
#define CLASS_KIND(...)
#undef CAST_KIND
#define CAST_KIND(VA, K) {VA, 0, K, 0},
#undef ENTER_LISTS
#undef LEAVE_LISTS
#define ENTER_LISTS(VA, BASE, ...) {VA, 1, BASE, 0},
#define LEAVE_LISTS(VA, BASE, ...) {VA, 2, BASE, 0},
#undef TYPE_NAME
#undef CONSTANT
#define TYPE_NAME(VA, T) {VA, 3, T, 0},
#define CONSTANT(VA, T) {VA, 4, T, 0},
#undef END_SINGLETON
#define END_SINGLETON(VA, T) {VA, 5, T, 0},
#undef END_AS_BASE
#undef END_ARRAY
#undef END_TREE
#define END_AS_BASE(VA, T, F) {VA, 6, F, 0},
#define END_ARRAY(VA, F) {VA, 7, F, 0},
#define END_TREE(VA, F) {VA, 8, F, 0},
const struct { u32 function; int kind; u32 other, none; } kOther[] = {
#include "../../own/scene/kind_rows.inc"
    ENTER_LISTS(0x928560, 0)
};
void kinds() {
    for (u32 function : kKinds) compare("is kind", function, 3, [function](Run& go, Random& r) {
        u32* o = fresh<u32>(64); o[0xC4 / 4] = static_cast<u32>(r.below(0x70)); std::string s; for (s32 k = 0; k < 0x70; ++k) s += go(function, o, {k}) ? "1" : "0"; return s; });
    for (const auto& q : kOther) compare("kind rows", q.function, 8, [&q](Run& go, Random& r) {
        Fakes fakes; fakeLog.clear(); std::string s; u32* o = fresh<u32>(64);
        if (q.kind == 0) { u32* t = fresh<u32>(30); o[0] = word(t); o[40] = static_cast<u32>(r.below(2)); t[23] = fakeAddress<1>(FAKE { note(test::say("kind %X ", a[0])); return x32::m32(a.self() + 160); }); const u32 e = go(q.function, r.chance(80) ? word(o) : 0); return fakeLog + test::say("%d", e == addressOf(o) ? 1 : static_cast<int>(e)); }
        if (q.kind == 1 || q.kind == 2) {
            static u32 world; u32* w = fresh<u32>(400); world = word(w); o[12] = world;
            fakes.replace<1>(0x484540, FAKE { note(test::say("enter %X ", a.self() - world)); return 0; });
            fakes.replace<1>(0x4837D0, FAKE { note(test::say("leave %X %d ", a.self() - world, x32::m32(a[0] + 12))); return 0; });
            if (q.other) fakes.replace<0>(q.other, FAKE { note("base "); return 0; });
            for (s32 l = 8; l < 398; l += 3) { u32 last = 0; for (s32 i = r.below(4); i > 0; --i) { u32* n = fresh<u32>(4); n[1] = last; n[2] = r.chance(50) ? word(o) : 5; n[3] = static_cast<u32>(l * 10 + i); last = word(n); } w[l] = w[l + 1] = w[l + 2] = last; }
            go(q.function, o); return fakeLog;
        }
        if (q.kind == 3) { auto* name = fresh<String>(); const u32 e = go(q.function, 0, {name}); return test::say(*name) + test::say("%d", e == addressOf(name)); }
        if (q.kind == 4) return test::say("%X", go(q.function, 0));
        if (q.kind == 5) { global<u32>(q.other) = 5; go(q.function, o); return test::say("%X %X", o[0], global<u32>(q.other)); }
        if (q.kind == 6) { fakes.replace<0>(q.other, FAKE { note(test::say("end of %X", x32::m32(a.self()))); return 3; }); go(q.function, o); return fakeLog; }
        if (q.kind == 7) { fakes.replace<1>(q.other, FAKE { note(test::say("resize %d %d", a[0], x32::m32(a.self() + 4))); return 0; }); o[0] = word(fresh<u32>(4)); o[1] = 3; go(q.function, o); return fakeLog; }
        static u32 tree; static u32 head; u32* h = fresh<u32>(8); h[0] = 1234; o[1] = head = word(h); o[2] = 4; tree = word(o);
        fakes.replace<5>(q.other, FAKE { note(test::say("erase %d %d %d %d %d", a.self() == tree, a[1] == tree, a[2], a[3] == tree, a[4] == head)); return 0; }); go(q.function, o); return fakeLog + test::say(" %d %d", o[1], o[2]); });
}
Group groupK("kinds", kinds);
}  // namespace
