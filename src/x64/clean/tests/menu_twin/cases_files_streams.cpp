// cases_files_streams.cpp - own/files/streams.cpp and disk_streams.cpp against the frozen translation
// modules: tests/menu_twin/game_memory.cpp tests/menu_twin/game_locks.cpp own/shared/strings.cpp own/files/streams.cpp own/files/disk_streams.cpp
// lifted: BE40B0 BE40D0 BE40F0 BE4340 BE41A0 BE4770 BE4380 BE44A0 BF0430 BEF4C0 BEF540 BEF580 BF50D0 BF5590 BF5020 BF4F90 BF4F40 BF4F20 BF4F50 BF3930 BF42A0 BF4370 BD5CE0 BD5D60 BD5860
#include "world_files.h"
using namespace twin;

static u32 place() { return chance(0.3f) ? 0 : arena(4); }                 // where a count goes: may be null
TWIN(singleValues) {
    const u32 s = stream(), value = word();
    both({0xBE40B0, "writeWord", 2, Pops::All, Gives::Eax}, s, 0, {value, place()}); both({0xBE40D0, "writeWord", 2, Pops::All, Gives::Eax}, s, 0, {value, place()});
    both({0xBE40F0, "writeFloat", 2, Pops::All, Gives::Eax}, s, 0, {bits(real(-9, 9)), place()});
    const u32 r = stream(2 + number(9)); m32(m32(r) + 4 * 9) = madeUp({"stream.read", "i x x i i", 3, Gives::Eax, [](Cpu& c, Answer& a) { readsFrom(c, a); a.eax &= 0xFFFF; }});            // the result is a half word: its upper half is nobody's
    both({0xBE4340, "readHalfWord", 1, Pops::All, Gives::Eax}, r, 0, {place()});
    both({0xBE41A0, "sizeInWords", 1, Pops::All, Gives::Eax}, s, 0, {place()});
    oursAlone({0xBE4340, "readHalfWord", 1, Pops::All, Gives::Eax}, stream(0), {0}, [](u32 eax) { expect(eax == 0, "nothing is left: 0"); });
}
TWIN(readAllText) {
    unreached(0xBE47B0, "the count is asked a second time after the character: it is still not 0");
    callee(0x54AA70, {"text.append", "i x b", 1, Gives::Nothing}); const u32 to = arena(8); fill(to, 8);
    both({0xBE4770, "readAllText", 1, Pops::All, Gives::Eax}, stream(number(30)), 0, {to});
}
TWIN(holders) {
    counting(); const u32 files = arena(4), table = arena(8), opened = chance(0.2f) ? 0 : stream(), holder = arena(4), name = arena(8); m32(files) = table; m32(0x109CEEC) = files; m32(holder) = word();
    m32(table + 4) = madeUp({"files.open", "i x i i", 2, Gives::Eax, [=](Cpu&, Answer& r) { r.eax = opened; }});
    both({0xBE4380, "openInto", 2, Pops::All, Gives::Eax}, holder, 0, {name, number(20)});
    m32(holder) = chance(0.2f) ? 0 : stream(); both({0xBE44A0, "release", 0, Pops::All, Gives::Nothing}, holder, 0, {});
    both({0xBF0430, "setStream", 1, Pops::All, Gives::Nothing}, holder, 0, {oneOf<u32>({0, m32(holder), stream(), stream()})});
}
TWIN(inMemory) {
    const u32 s = arena(0x14), block = arena(16), size = number(200), bytes = arena(size + 4), at = number(size + 1); m32(s + 8) = block; m32(block + 8) = bytes; m32(block + 12) = size; m32(s + 0xC) = bytes + size; m32(s + 0x10) = bytes + at;
    both({0xBEF4C0, "isOpen", 0, Pops::All, Gives::Al}, s, 0, {}); both({0xBEF580, "placeInMemory", 0, Pops::All, Gives::EdxEax}, s, 0, {});
    constexpr Function f{0xBEF540, "seekInMemory", 3, Pops::All, Gives::Eax}; const u32 to = oneOf<u32>({0, size, number(size + 1)}), high = word();
    both(f, s, 0, {to, high, 0}); both(f, s, 0, {to - at, high, 1}); both(f, s, 0, {to - size, high, oneOf<u32>({2, 2, 3, 0xFFFFFFFF})});
    oursAlone(f, s, {size + 1 + number(1000), 0, 0}, [=](u32) { expect(m32(s + 0x10) == bytes + size, "behind the end: the end"); });
    oursAlone(f, s, {0u - at - 1 - number(1000), 0, 1}, [=](u32) { expect(m32(s + 0x10) == bytes, "before the start: the start"); });
    oursAlone(f, s, {oneOf<u32>({0x7FFFFFFF, 1}), 0, 2}, [=](u32) { expect(m32(s + 0x10) == bytes + size, "behind the end: the end"); });
}
static u32 diskStream() { const u32 s = arena(0x20); words(s, 0x20); m32(s + 8) = oneOf<u32>({0xFFFFFFFF, 0, 1, word()}); if (chance(0.3f)) m32(s + 0x10) = 0xFFFFFFFF - number(50); return s; }
TWIN(onDisk) {
    const u32 s = diskStream();
    both({0xBF5020, "isOpen", 0, Pops::All, Gives::Eax}, s, 0, {}); both({0xBF4F90, "sizeOf", 0, Pops::All, Gives::EdxEax}, s, 0, {}); both({0xBF4F40, "placeOf", 0, Pops::All, Gives::EdxEax}, s, 0, {});
    m32(0xCE22D8) = madeUp({"SetFilePointerEx", "x x i i i i i", 5, Gives::Eax, [](Cpu& c, Answer&) { m32(argument(c, 3)) = argument(c, 1) + 5; m32(argument(c, 3) + 4) = argument(c, 2) + 7; }});
    both({0xBF4F20, "seek", 3, Pops::All, Gives::Eax}, s, 0, {word(), word(), number(3)});
    const u32 written = oneOf<u32>({0, number(100), 0xFFFFFFF0}); const bool tells = chance(0.8f);
    m32(0xCE2290) = madeUp({"WriteFile", "x x i i i p4 i", 5, Gives::Eax, [=](Cpu& c, Answer&) { if (tells) m32(argument(c, 3)) = written; }});
    both({0xBF4F50, "write", 3, Pops::All, Gives::Eax}, s, 0, {arena(8), number(100), place()});
    callee(0xBF52A0, {"openFile", "i x i i", 2, Gives::Nothing}); both({0xBF5590, "open", 2, Pops::All, Gives::Nothing}, s, 0, {arena(8), number(16)});
    both({0xBF50D0, "construct", 0, Pops::All, Gives::Eax}, s, 0, {});
}
constexpr u32 kPool = 0x109DC28;
TWIN(pool) {
    unreached(0xBF4313, "operator new gives no null: it throws");
    memory(); locks(); const u32 registry = arena(0x14), made = arena(16), other = arena(16); m32(registry + 0x10) = chance(0.2f) ? 0 : arena(0x1C); m32(kPool) = chance(0.3f) ? made : 0;
    callee(0x415350, {"singletons", "x x", 0, Gives::Eax, [=](Cpu&, Answer& r) { r.eax = registry; }}); callee(0xBD0C30, {"register", "i x i", 1, Gives::Nothing});
    if (m32(registry + 0x10) && chance(0.3f)) m32(0xCE2218) = madeUp({"EnterCriticalSection", "x x p28", 1, Gives::Nothing, [=](Cpu&, Answer&) { m32(kPool) = other; }});                 // another thread made it while this one waited
    both({0xBF42A0, "pool", 0, Pops::All, Gives::Eax}, 0, 0, {});
    const u32 p = arena(16), count = number(5); words(p, 16); m32(p + 4) = count ? newBlock(4 * count) : 0; m32(p + 8) = count; m32(p + 12) = count; for (u32 i = 0; i < count; ++i) m32(m32(p + 4) + 4 * i) = chance(0.1f) ? 0 : newBlock(0x20);
    callee(0xBF3670, {"slots.resize", "i x i", 1, Gives::Nothing, [](Cpu& c, Answer&) { m32(c.ecx + 4) = argument(c, 0); }});
    both({0xBF3930, "emptyPool", 0, Pops::All, Gives::Nothing}, p + 4, 0, {});
    through(0xBF3930); both({0xBF4370, "endPool", 1, Pops::All, Gives::Eax}, p, 0, {number(4)});
}
TWIN(textFile) {
    memory(); const u32 f = arena(16), name = newString(someText()); words(f, 16);
    callee(0xBF838E, {"fopen", "x x i i", 2, Gives::Eax, {}, Pops::None}); callee(0xBF8081, {"fclose", "x x i", 1, Gives::Eax, {}, Pops::None});
    both({0xBD5CE0, "constructPlain", 1, Pops::All, Gives::Eax}, f, 0, {name}); both({0xBD5D60, "constructScrambled", 1, Pops::All, Gives::Eax}, f, 0, {name});
    both({0xBD5860, "destroyFile", 0, Pops::All, Gives::Nothing}, f, 0, {});
}
