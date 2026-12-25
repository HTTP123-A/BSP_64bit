// cases_save_parts.cpp - own/save/archive_parts.cpp, archive_sets.cpp, storage_prompt.cpp and own/files/checksum.cpp against the frozen translation
// modules: tests/menu_twin/game_memory.cpp own/shared/strings.cpp own/save/archive_parts.cpp own/save/archive_sets.cpp own/save/storage_prompt.cpp own/files/checksum.cpp
// lifted: 410630 4107B0 4106A0 410820 4106C0 410840 410700 410730 410750 410850 435640 96E3A0 96E460 96E520 9722D0 972390 57BDA0 57BDC0 6AD3C0 BD3580 BB9F40 BBA030
// helpers: 96A070 969B50 96A200
#include "world_files.h"
#include "world_trees.h"
using namespace twin;

constexpr u32 kEntries = 250, kNamesBytes = 8 * kEntries + 4;
static u32 archive(std::function<void(Cpu&)> read = {}, u32 names = 0) {
    const u32 t = arena(4 * 8), a = arena(8); for (u32 i = 0; i < 8; ++i) m32(t + 4 * i) = 0x00DEAD00 + i;
    m32(a) = t; const auto slot = [&](u32 i, Callee f) { m32(t + 4 * i) = madeUp(std::move(f)); };
    slot(1, {"archive.open", "i x i i", 2, Gives::Nothing}); slot(2, {"archive.close", "i x", 0, Gives::Nothing});
    slot(3, {"archive.write", "i x i i i i", 4, Gives::Nothing});
    slot(4, {"archive.read", read ? "i x i i i o4" : "i x i i i i", 4, Gives::Nothing, [read](Cpu& c, Answer&) { if (read) read(c); }});
    slot(5, {"archive.has", "i x i i", 2, Gives::Eax});
    slot(6, {"archive.list", names == ~0u ? "i x i" : "i x o2004", 1, Gives::Nothing, [names](Cpu& c, Answer&) {
        if (names == ~0u) return;
        for (u32 i = 0; i < names; ++i) { m32(argument(c, 0) + 8 * i) = i % 3 == 0; m32(argument(c, 0) + 8 * i + 4) = 0x4000 + i; }
        m32(argument(c, 0) + 8 * kEntries) = names; }});
    return a;
}
TWIN(partOfAnArchive) {
    memory(); const u32 users = arena(4), a = archive({}, ~0u); const auto part = [&] { const u32 p = arena(12); m32(p) = word(); m32(p + 4) = users; m32(p + 8) = a; return p; };
    m32(users) = oneOf<u32>({1, 1, 2, 3, 0});
    both({0x410630, "letGo (reading)", 0, Pops::All, Gives::Nothing}, part(), 0, {}); m32(users) = 1 + number(2); both({0x4107B0, "letGo (writing)", 0, Pops::All, Gives::Nothing}, part(), 0, {});
    const u32 p = part(), kind = number(2), key = number(500), type = number(9), value = word();
    both({0x4106A0, "open (reading)", 2, Pops::All, Gives::Nothing}, p, 0, {kind, key}); both({0x410820, "open (writing)", 2, Pops::All, Gives::Nothing}, p, 0, {kind, key});
    both({0x4106C0, "close (reading)", 0, Pops::All, Gives::Nothing}, p, 0, {}); both({0x410840, "close (writing)", 0, Pops::All, Gives::Nothing}, p, 0, {});
    both({0x410700, "readOr", 6, Pops::All, Gives::Nothing}, p, 0, {kind, key, type, value, type + 1, 77}); both({0x410730, "has", 2, Pops::All, Gives::Eax}, p, 0, {kind, key});
    both({0x410750, "list", 1, Pops::All, Gives::Nothing}, p, 0, {arena(kNamesBytes)}); both({0x410850, "write", 4, Pops::All, Gives::Nothing}, p, 0, {kind, key, type, value});
    both({0x435640, "destroyWriting", 1, Pops::All, Gives::Eax}, part(), 0, {oneOf<u32>({0, 1, 2, 3, 0xFFFFFF00, 0x101})});
}
static u32 set(u32 count, u32 bytes) {                                     // bytes = of one member
    const u32 s = arena(0x10); words(s, 8); s32 value = bytes == 4 ? -20000 : 0;
    treeObject(s + 4, count, bytes, [&](u32 at, u32) { if (bytes == 1) m8(at) = static_cast<u8>(value); else if (bytes == 2) m16(at) = static_cast<u16>(value); else m32(at) = static_cast<u32>(value); value += 1 + static_cast<s32>(number(bytes == 1 ? 3 : 9000)); });
    return s;
}
static u32 howMany(u32 most) { return oneOf<u32>({0, 1, 2, number(20), most}); }
TWIN(saveSets) {
    for (u32 label : {0x96E3E5u, 0x96E4A5u, 0x96E565u, 0x96E3EAu, 0x96E3F9u, 0x96E403u, 0x96E4AAu, 0x96E4B9u, 0x96E4C3u, 0x96E56Au, 0x96E579u, 0x96E583u}) unreached(label, "the checked iterator complains about a foreign set or a step past the end: the loop makes neither");
    memory(); for (u32 step : {0x96A070u, 0x969B50u, 0x96A200u}) through(step);
    const u32 a = archive(), kind = number(2), key = number(500);
    both({0x96E3A0, "saveSet (units)", 2, Pops::All, Gives::Nothing}, a, set(howMany(60), 2), {kind, key});
    both({0x96E460, "saveSet (numbers)", 2, Pops::All, Gives::Nothing}, a, set(howMany(60), 4), {kind, key});
    // of a yes / no only the lowest byte is set: the rest of the word is what lay on the stack
    m32(m32(a) + 12) = madeUp({"archive.write", "i x i i i b", 4, Gives::Nothing}); both({0x96E520, "saveSet (yes or no)", 2, Pops::All, Gives::Nothing}, a, set(howMany(60), 1), {kind, key});
}
TWIN(loadSets) {
    memory(); const u32 kind = number(2), key = number(500), names = howMany(kEntries), start = number(100000), s = arena(0x10);
    callee(0x971250, {"set.insert", "i x o12 p4", 2, Gives::Eax}); callee(0x971310, {"set.insertByte", "i x o12 p1", 2, Gives::Eax});
    both({0x9722D0, "loadSet (numbers)", 2, Pops::All, Gives::Nothing}, archive([=](Cpu& c) { m32(argument(c, 3)) = start - 50000 + 7 * argument(c, 1); }, names), s, {kind, key});
    both({0x972390, "loadSet (yes or no)", 2, Pops::All, Gives::Nothing}, archive([=](Cpu& c) { m8(argument(c, 3)) = static_cast<u8>(start + 7 * argument(c, 1)); }, names), s, {kind, key});
}
TWIN(storage) {
    m32(0x109CECC) = arena(4); m32(0xE198F8) = number(3) * 0x1000; m8(0xE194B8) = oneOf<u8>({0, 1, 2});
    callee(0xBD3550, {"setAnswer", "i x i", 1, Gives::Nothing}); callee(0x6ADB50, {"afterStorage", "i x", 0, Gives::Nothing});
    both({0x6AD3C0, "giveAnswer", 0, Pops::All, Gives::Nothing}, oneOf<u32>({0, 1, 2, 3, ~0u}), 0, {});
    both({0x57BDA0, "beginStep", 0, Pops::All, Gives::Nothing}, 0, 0, {}); m8(0xE194B8) = oneOf<u8>({0, 1, 2}); both({0x57BDC0, "endStep", 0, Pops::All, Gives::Nothing}, 0, 0, {});
    const u32 s = arena(4), t = arena(4 * 18); for (u32 i = 0; i < 18; ++i) m32(t + 4 * i) = 0x00DEAD00 + i;
    m32(s) = t; m32(t + 4 * 17) = madeUp({"storage.update", "i x", 0, Gives::Nothing}); both({0xBD3580, "update", 0, Pops::All, Gives::Nothing}, s, 0, {});
}
TWIN(checksum) {
    constexpr u32 kTable = 0x1090500; const u32 t = arena(1024), sum = arena(4), n = oneOf<u32>({0, 1, 2, number(300)}), bytes = arena(300); fill(bytes, 300); fill(sum, 4);
    both({0xBB9F40, "buildTable", 0, Pops::All, Gives::Eax}, t, 0, {});
    fill(kTable, 1024); both({0xBBA030, "addBytes", 2, Pops::All, Gives::Nothing}, sum, 0, {bytes, n});
}
