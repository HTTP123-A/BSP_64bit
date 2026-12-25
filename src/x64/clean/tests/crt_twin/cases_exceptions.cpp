// cases_exceptions.cpp - exceptions.cpp: the handler of __try, the actions for Windows' exceptions, arrays of objects, stack pages.
#include "common.h"
using namespace crt_twin;
namespace {
constexpr u32 kFilter = 0x7E200000, kHandler = 0x7E200100, kFinally = 0x7E200200, kLocals = 0x60;
}
TWIN(cannot_change) { compare({0xC16DD0, "cannotChange"}, {oneOf<u32>({0x400000, 0x401000, 0x500000, 0xCE2000, 0xD693D8, 0xE08000, 0x109FED8, 0x10A0000, 0x2000000, number(0x2000000)})}); if (chance(0.1)) { const u32 w = word(0x400000); word(0x400000) = 0; compare({0xC16DD0, "cannotChange"}, {0xCE2000}); word(0x400000) = w; } }
TWIN(action_for_exception) {
    startLibrary(); const u32 data = compare({0xC0522E, "threadData"}, {}), n = word(var::crt::exceptionActionCount), actions = word(data + 0x5C); static u32 at; at = data;
    stub(0x7E200000, "signalHandler", 1, Pops::None, [](Call&) { note("state", {m32(at + 0x60), m32(at + 0x64)}); for (u32 i = 0, a = m32(at + 0x5C); i < m32(var::crt::exceptionActionCount); ++i) note("action", {m32(a + 12 * i + 8)}); return 0u; });
    for (int i = 0; i < 12; ++i) {
        for (u32 k = 0; k < n; ++k) if (chance(0.4)) word(actions + 12 * k + 8) = oneOf<u32>({0, 1, 5, 0x7E200000, 0x7E200000, 0x7E200000}); const u32 k = number(n); word(data + 0x64) = number(100);
        compare({0xC16EBE, "actionForException"}, {chance(0.9) ? word(actions + 12 * k) : number(0xFFFFFFFF), arena(8)});
    }
    if (chance(0.2)) { for (u32& s : windows.fiberSlots) s = 0; if (windows.slots.size() > 1) windows.slots[1] = 0; failNext("memory"); compare({0xC16EBE, "actionForException"}, {0xC0000005, arena(8)}); }
}
TWIN(handle_exception) {                                                                      // a frame of a parent, with up to four __try in it
    const u32 frame = stackBytes(0x100), base = frame + 0xA0, link = base - 16, table = arena(16 + 12 * 4), record = arena(80), context = arena(16), cookie = word(var::crt::securityCookie), cookieAt = chance(0.5) ? static_cast<u32>(-0x40) : static_cast<u32>(-2);
    word(table) = cookieAt; word(table + 4) = number(100); word(table + 8) = static_cast<u32>(-0x44); word(table + 12) = number(100); if (cookieAt != static_cast<u32>(-2)) word(base + cookieAt) = cookie ^ (word(table + 4) + base); word(base - 0x44) = cookie ^ (word(table + 12) + base);
    const u32 n = 1 + number(4); for (u32 i = 0; i < n; ++i) { const bool guards = chance(0.6); word(table + 16 + 12 * i) = i && chance(0.8) ? number(i) : static_cast<u32>(-2); word(table + 20 + 12 * i) = guards ? kFilter + 16 * i : 0; word(table + 24 + 12 * i) = (guards ? kHandler : kFinally) + 16 * i; }
    word(base - 4) = chance(0.9) ? number(n) : static_cast<u32>(-2); word(base - 8) = table ^ cookie; word(base - 12) = 0xC07C90; word(base - 16) = 0xFFFFFFFF; word(base - 24) = frame + 0x10; word(record) = oneOf<u32>({0xC0000005, 0xE06D7363}); word(record + 4) = chance(0.3) ? oneOf<u32>({2, 4, 0x20, 0x40}) : 0;
    static u32 answers[4], seen; seen = base; for (u32& a : answers) a = oneOf<u32>({0, 0, 1, 0xFFFFFFFF});
    for (u32 i = 0; i < 4; ++i) { stub(kFilter + 16 * i, i == 0 ? "filter0" : i == 1 ? "filter1" : i == 2 ? "filter2" : "filter3", 0, Pops::None, [i](Call& k) { note("in", {k.c.ebp, m32(m32(seen - 20)), m32(m32(seen - 20) + 4)}); return answers[i]; }); stub(kFinally + 16 * i, i == 0 ? "finally0" : i == 1 ? "finally1" : i == 2 ? "finally2" : "finally3", 0, Pops::None, [](Call& k) { note("in", {k.c.ebp, m32(seen - 4)}); return 0u; }); }
    stub(fn::crt::jumpToHandler, "handler", 0, Pops::None, [](Call& k) -> u32 { note("goes to", {k.c.ecx, k.c.edx, m32(seen - 4)}); m32(x32::g_fs) = 0xFFFFFFFF; throwNow(k.c); });
    stub(fn::crt::unwindOuterFrames, "unwindOuterFrames", 0, Pops::None, [](Call& k) { note("until", {k.c.ecx}); return 0u; }); stub(fn::crt::checkSecurityCookie, "checkCookie", 0, Pops::None, [](Call& k) { note("cookie", {k.c.ecx}); return 0u; });
    const u32 destroy = word(var::crt::destroyExceptionPlace); if (chance(0.2)) word(var::crt::destroyExceptionPlace) = 0; else stub(destroy, "destroyException", 2, Pops::None);
    ignore(base - 20, 4);                                                                     // the place of the two pointers, in the frame of the handler
    compare({0xC07C90, "handleException"}, {record, link, context, 0}); word(var::crt::destroyExceptionPlace) = destroy;
}
TWIN(construct_array) {
    static u32 left; const u32 to = arena(200), from = arena(200), size = oneOf<u32>({4, 8, 20}), count = number(9); left = chance(0.5) ? 1000 : number(9); word(to) = left; for (u32 i = 0; i < 50; ++i) word(from + 4 * i) = number(1000);
    static u32 made; made = arena(4);
    stub(0x7E300000, "copyConstructor", 1, Pops::All, [](Call& k) { note("this", {k.c.ecx}); m32(k.c.ecx) = m32(k.word(0)); if (m32(made)++ == left) throwNow(k.c); return k.c.ecx; }); stub(0x7E300010, "destructor", 0, Pops::None, [](Call& k) { note("this", {k.c.ecx}); m32(k.c.ecx) = 0; return 0u; });
    compare({0xBF9A96, "constructArray", Pops::All, Gives::Nothing}, {to, from, size, count, 0x7E300000, 0x7E300010});
}
TWIN(destroy_made) {
    const u32 frame = stackBytes(0x100), base = frame + 0x80, to = arena(200); Registers r; r.ebp = base; word(base + 8) = to + 40; word(base + 16) = 8; word(base - 32) = number(2); word(base - 28) = number(5); word(base + 28) = 0x7E300010;
    stub(0x7E300010, "destructor", 0, Pops::None, [](Call& k) { note("this", {k.c.ecx}); return 0u; }); compare({0xBF9AE7, "destroyMade", Pops::None, Gives::Nothing}, {}, r);
}
TWIN(stack_pages) { for (int i = 0; i < 8; ++i) { Registers r; r.eax = oneOf<u32>({0, 4, 16, 0xFFC, 0x1000, 0x1004, 0x2000, 0x5000, number(0x20000)}); compare({chance(0.5) ? 0xBF9410u : 0xC0F700u, "lowerStack", Pops::None, Gives::AllRegisters}, {}, r); } }
