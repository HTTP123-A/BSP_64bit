// package_test.cpp - a .mpkg of the game folder that is cut, empty or no package at all: its table must not be read past the file
// (xsavebb4db0e: BB87A0, BB95B0, BB9700; xscenebb8570e: BB8850).
#include "guest_test.h"
#include "../../own/shared/strings.cpp"
#include "../../own/generated_save/xsavebb4db0e_01.cpp"
#include "../../own/generated_scene/xscenebb8570e_01.cpp"
namespace fn = ::game::exe::fn; using ::game::pointer;
static std::string le(u32 n, int bytes) { return std::string(reinterpret_cast<const char*>(&n), size_t(bytes)); }
static std::string entry(const std::string& name) { return "PK\1\2" + le(20, 2) + le(20, 2) + le(0, 2) + le(0, 2) + le(0, 4) + le(0, 4) + le(5, 4) + le(5, 4) + le(u32(name.size()), 2) + le(0, 2) + le(0, 2) + le(0, 2) + le(0, 2) + le(0, 4) + le(0, 4) + name; }
static std::string ending(u32 files, u32 bytes, u32 at) { return "PK\5\6" + le(0, 2) + le(0, 2) + le(files, 2) + le(files, 2) + le(bytes, 4) + le(at, 4) + le(0, 2); }
static std::string content; static s32 place; static std::vector<std::string> names;
static void open(std::string file) {
    content = std::move(file); place = 0; names.clear(); guest_test::lenient = true; guest_test::logged = 0; const u32 stream = block(16), table = block(0x40); word(stream) = table; word(table + 7 * 4) = 0x107; word(table + 9 * 4) = 0x109; word(table + 12 * 4) = 0x10C;
    stub(0x107, [](Cpu& c) { place = s32(arg(c, 0)); }); stub(0x109, [](Cpu& c) { const s32 n = std::max(0, std::min(s32(arg(c, 1)), s32(content.size()) - std::max(place, 0))); if (place >= 0) std::memcpy(chars(arg(c, 0)), content.data() + place, size_t(n)); place += n; }); stub(0x10C, [](Cpu& c) { answer(c, u32(content.size())); });
    stub(fn::memory::takeBytes, [](Cpu& c) { answer(c, take(s32(arg(c, 0)) > 0 ? arg(c, 0) : 1)); }); stub(fn::other::BSP_NativeString_Resize, [](Cpu& c) { pointer<game::String>(c.ecx)->resize(s32(arg(c, 0)), false); });
    stub(fn::other::BSP_MPKG_AppendEntryRecord, [](Cpu& c) { names.push_back(pointer<game::String>(arg(c, 0))->text()); });
    using namespace game::xsavebb4db0e; auto* p = pointer<MPKG>(block(0x34)); p->field_C.address = stream; pointer<game::String>(::game::addressOf(p) + 4)->construct("a.mpkg"); p->field_C.address = stream; p->field_1C = -1;
    MPKG_FindEndOfCentralDirectory(p); if (p->field_1C >= 0) { const char* e = content.data() + p->field_1C; std::memcpy(&p->field_14, e + 10, 2); std::memcpy(&p->field_20, e + 12, 4); std::memcpy(&p->field_24, e + 16, 4); }   // as BB9920 (xsavebb98f0e) reads them
    MPKG_LoadDirectoryEntries(p);
}
TEST("a whole package") { const std::string t = entry("a.txt") + entry("models/b.mmod"); open("12345" + t + ending(2, u32(t.size()), 5)); CHECK((names == std::vector<std::string>{"a.txt", "models/b.mmod"})); CHECK(guest_test::logged == 0); }
TEST("a package that is none") { for (const std::string& s : {std::string(), std::string("x"), std::string(300, 'x')}) { open(s); CHECK(names.empty()); CHECK(guest_test::logged == 1); } }
TEST("a package that says it has more files") { const std::string t = entry("a.txt"); open(t + ending(60000, u32(t.size()), 0)); CHECK(names.size() == 1); CHECK(guest_test::logged == 1); }
TEST("a name that is longer than the table") { std::string t = entry("a.txt"); t[28] = '\xFF'; t[29] = '\xFF'; open(t + ending(1, u32(t.size()), 0)); CHECK(names.empty()); CHECK(guest_test::logged == 1); }
TEST("a table that begins outside the file") { const std::string t = entry("a.txt"); for (const u32 at : {1000u, 0xFFFFFFF0u, 0x80000000u}) { open(t + ending(1, 5, at)); CHECK(names.empty()); CHECK(guest_test::logged == 1); } }
