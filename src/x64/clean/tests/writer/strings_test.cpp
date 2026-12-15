// strings_test.cpp - own/shared/strings.cpp and memory.cpp against the exe, on proper strings (empty, short, longer than a pool block, with letters of both cases)
#include "harness.h"
using namespace test;

namespace {
std::string makeText(Random& r) {
    static const char letters[] = "aAbBzZ_./\\ 019";
    const s32 length = r.chance(15) ? 0 : r.chance(90) ? 1 + r.below(12) : 120 + r.below(60);
    std::string text;
    for (s32 i = 0; i < length; ++i) text += letters[r.below(14)];
    return text;
}
String* make(std::string_view text) {
    auto* s = fresh<String>();
    s->construct(text);
    return s;
}
String* make(Random& r) { return make(makeText(r)); }
String* raw() { auto* s = fresh<String>(); s->length = 77; s->characters.address = 0x0BAD0000; return s; }
char* plain(std::string_view text) { auto* p = fresh<char>(static_cast<s32>(text.size()) + 1); std::copy(text.begin(), text.end(), p); return p; }
String* alter(const String& s, Random& r) {                               // equal, other case, or something else
    std::string text(s.view());
    if (r.chance(40)) return make(r);
    if (r.chance(50)) for (char& c : text) c = static_cast<char>(std::toupper(c));
    if (r.chance(20) && !text.empty()) text.pop_back();
    return make(text);
}
bool al(u32 eax) { return (eax & 0xFF) != 0; }

void run() {
    for (u32 f : {0x41E350u, 0x41E870u}) compare(f == 0x41E350 ? "assignText" : "constructText", f, 300, [f](Run& go, Random& r) {
        String* s = f == 0x41E350 ? make(r) : raw();
        const bool same = go(f, s, {f == 0x41E350 && r.chance(10) ? nullptr : plain(makeText(r))}) == addressOf(s);
        return say(*s) + say("%d", same); });
    for (u32 f : {0x425F40u, 0x426060u}) compare(f == 0x425F40 ? "assignString" : "constructCopy", f, 300, [f](Run& go, Random& r) {
        String* s = f == 0x425F40 ? make(r) : raw();
        String* from = f == 0x425F40 && r.chance(10) ? s : make(r);
        const bool same = go(f, s, {from}) == addressOf(s);
        return say(*s) + say(*from) + say("%d", same); });
    compare("resize", 0x41DD40, 300, [](Run& go, Random& r) {
        String* s = make(r);
        const s32 before = s->length, now = r.chance(20) ? 0 : r.below(30);
        go(0x41DD40, s, {now, 1});
        return say("%d:%s", s->length, std::string(s->view().substr(0, static_cast<size_t>(std::min(before, now)))).c_str()) + say(" end %d", s->characters ? s->characters[s->length] : -1); });
    for (u32 f : {0x4260B0u, 0x711370u}) compare("constructInteger", f, 200, [f](Run& go, Random& r) {
        String* s = raw(); go(f, s, {r.chance(50) ? r.next() << 8 : static_cast<u32>(r.below(2000) - 1000)}); return say(*s); });
    for (u32 f : {0x43BDF0u, 0x781740u}) compare("float", f, 300, [f](Run& go, Random& r) {
        String* s = f == 0x43BDF0 ? raw() : make(r); go(f, s, {r.number(-1000, 1000)}); return say(*s); });
    compare("constructWide", 0x436630, 200, [](Run& go, Random& r) {
        const std::string t = makeText(r); auto* w = fresh<u16>(static_cast<s32>(t.size()) + 1); std::copy(t.begin(), t.end(), w);
        String* s = raw(); go(0x436630, s, {w}); return say(*s); });
    compare("append", 0x425E10, 300, [](Run& go, Random& r) { String* s = make(r); String* m = make(r); go(0x425E10, s, {m}); return say(*s) + say(*m); });
    compare("appendInteger", 0x4CACA0, 200, [](Run& go, Random& r) { String* s = make(r); go(0x4CACA0, s, {r.below(90000) - 45000}); return say(*s); });
    compare("erase", 0x5558F0, 300, [](Run& go, Random& r) { String* s = make(r); go(0x5558F0, s, {r.below(14), 1 + r.below(9)}); return say(*s); });
    compare("concat", 0x4261A0, 300, [](Run& go, Random& r) { String* s = make(r); String* o = raw(); String* m = make(r); const u32 e = go(0x4261A0, s, {o, m}); return say(*s) + say(*o) + say("%d", e == addressOf(o)); });
    compare("concatInteger", 0x4263B0, 200, [](Run& go, Random& r) { String* s = make(r); String* o = raw(); go(0x4263B0, s, {o, r.below(90000) - 45000}); return say(*o); });
    compare("concatFloat", 0x6AF2B0, 200, [](Run& go, Random& r) { String* s = make(r); String* o = raw(); go(0x6AF2B0, s, {o, r.number(-9, 9)}); return say(*o); });
    compare("concatPrefix", 0x43C130, 200, [](Run& go, Random& r) { String* o = raw(); char* p = plain(makeText(r)); go(0x43C130, o, {make(r)}, p); return say(*o); });
    compare("substring", 0x469840, 600, [](Run& go, Random& r) { String* s = make(r); String* o = raw(); go(0x469840, s, {o, r.below(16) - 3, r.chance(20) ? 0x7FFFFFFF : 3 + r.below(12)}); return say(*s) + say(*o); });
    compare("duplicate", 0x438E40, 100, [](Run& go, Random& r) { const u32 e = go(0x438E40, r.chance(10) ? nullptr : plain(makeText(r))); return e ? std::string(x32::gp<char>(e)) : "null"; });
    compare("equalsText", 0x425850, 300, [](Run& go, Random& r) { String* s = make(r); String* o = alter(*s, r); return say("%d", al(go(0x425850, s, {r.chance(5) ? nullptr : plain(o->view())}))); });
    for (u32 f : {0x435C40u, 0x449AF0u}) compare("equals/differs", f, 400, [f](Run& go, Random& r) { String* s = make(r); return say("%d", al(go(f, s, {alter(*s, r)}))); });
    compare("isBefore", 0x443D00, 400, [](Run& go, Random& r) { String* s = make(r); return say("%d", al(go(0x443D00, 0, {s, alter(*s, r)}))); });
    compare("hasAt", 0x43E9A0, 600, [](Run& go, Random& r) {
        String* s = make(r); const s32 at = r.below(8);
        String* part = r.chance(60) && s->length > at ? make(s->view().substr(static_cast<size_t>(at), static_cast<size_t>(r.below(6)))) : make(r);
        return say("%d", al(go(0x43E9A0, s, {part, at}))); });
    compare("toInteger", 0x425BD0, 200, [](Run& go, Random& r) { String* s = r.chance(70) ? make(std::to_string(r.below(90000) - 45000) + (r.chance(30) ? " x" : "")) : make(r); return say("%d", go(0x425BD0, s)); });
    compare("findLast", 0x467CF0, 600, [](Run& go, Random& r) {
        String* s = make(r); String* part = r.chance(70) && s->length > 0 ? make(s->view().substr(static_cast<size_t>(r.below(s->length)), static_cast<size_t>(1 + r.below(3)))) : make(r);
        return say(*s) + say(*part) + say("%d", go(0x467CF0, s, {part, r.chance(60) ? -1 : r.below(15)})); });
    for (u32 f : {0x4BCB80u, 0x5B69B0u}) compare(f == 0x4BCB80 ? "findLastOf" : "findFirstOf", f, 400, [f](Run& go, Random& r) {
        String* s = make(r); const char* set = r.chance(10) ? "" : r.chance(50) ? "./\\" : "a0Z";
        return say(*s) + say("%d", go(f, s, {plain(set), r.chance(40) ? (f == 0x4BCB80 ? 0x7FFFFFFF : 0) : r.below(14) - 1})); });
    compare("replaceCharacter", 0x4259F0, 300, [](Run& go, Random& r) { String* s = make(r); go(0x4259F0, s, {u32('\\'), u32('/'), r.below(5) - 1}); return say(*s); });
    for (u32 f : {0x584110u, 0x585EB0u}) compare("trim", f, 400, [f](Run& go, Random& r) { String* s = make(r); go(f, s, {plain(r.chance(10) ? "" : r.chance(60) ? "aAbB_./\\" : " 019zZ")}); return say(*s); });
    compare("lowercase", 0x4BCC00, 100, [](Run& go, Random& r) { String* s = make(r); go(0x4BCC00, s); return say(*s); });
    compare("replaceParts", 0x4CAD40, 400, [](Run& go, Random& r) {
        String* s = make(r); String* old = make(r.chance(50) ? "a" : r.chance(50) ? "/" : "zZ"); String* now = make(r.chance(30) ? "" : r.chance(50) ? "aa" : "x1");
        go(0x4CAD40, s, {old, now, r.below(4)}); return say(*s); });
    for (u32 f : {0x41DD20u, 0x431F40u, 0x4204A0u, 0x43BAE0u, 0x43D090u, 0x61F210u, 0x4CE690u}) compare("destroy", f, 100, [f](Run& go, Random& r) {
        auto* three = fresh<String>(3); for (int i = 0; i < 3; ++i) three[i].construct(makeText(r));
        const bool stack = f == 0x431F40 || f == 0x4204A0 || f == 0x43D090 || f == 0x4CE690;
        if (f == 0x4CE690) { auto* w = static_cast<char*>(poolAllocate(2 * three[1].length + 2)); three[1].destroy(); setRef(three[1].characters, w); }
        if (f == 0x4204A0) { u32* p = fresh<u32>(3); p[1] = word(three[0].length); p[2] = three[0].characters.address; go(f, 0, {p}); }
        else if (stack) go(f, 0, {three}); else go(f, three);
        std::string text = say("%d %d %d|", three[0].length, three[1].length, three[2].length);        // the freed block is the next one handed out
        for (int i = 0; i < 2; ++i) if (three[i].length > 0 && three[i].length < 140) { void* p = poolAllocate(static_cast<u32>(three[i].length + 1) * (f == 0x4CE690 ? 2 : 1)); text += say("%d%d ", p == three[0].characters.get(), p == three[1].characters.get()); }
        return text; });
    compare("builder", 0x425F80, 100, [](Run& go, Random& r) {
        auto* b = fresh<TextBuilder>(); go(r.chance(50) ? 0x4264A0 : 0x426500, b);
        for (int i = r.below(6); i > 0; --i) switch (r.below(5)) {
            case 0: go(0xBD1A20, b, {make(r)}); break; case 1: go(0xBD1A60, b, {plain(makeText(r))}); break; case 2: go(0xBD1BB0, b, {r.below(999) - 500}); break;
            case 3: go(0xBD1CA0, b, {r.below(999)}); break; default: go(0xBD1D90, b, {r.number(-50, 50)}); }
        const std::string text = say(b->text) + say(b->integerFormat) + say(b->floatFormat);
        go(0x425F80, b);
        return text; });
    compare("pool", 0xBD1120, 60, [](Run& go, Random& r) {                // a private ring: every order of take and put gives the same blocks
        constexpr u32 kBytes = 0x8AD4A0; auto* memory = static_cast<u8*>(allocate(kBytes));
        std::memset(memory, 0, kBytes); go(0xBD1480, memory);
        std::string text; std::vector<std::pair<u32, u32>> held;
        for (int i = 0; i < 1500; ++i) {
            if (held.empty() || r.chance(55)) { const u32 bytes = static_cast<u32>(r.chance(50) ? 10 + r.below(4) : 1 + r.below(149)); held.push_back({go(0xBD1120, memory, {bytes, 1}), bytes}); text += say("%X ", held.back().first - addressOf(memory)); }
            else { const size_t k = static_cast<size_t>(r.below(static_cast<s32>(held.size()))); go(0xBD1510, memory, {held[k].first, held[k].second, 1}); held.erase(held.begin() + static_cast<int64_t>(k)); }
        }
        u32 sum = 0; for (u32 i = 0x6ACFC8; i < 0x8AD484; i += 4) sum = sum * 31 + x32::m32(addressOf(memory) + i);
        return say("%08X ", sum) + text; });
}
Group group("strings", run);
}  // namespace
