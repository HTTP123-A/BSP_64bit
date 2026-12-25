// archive_test.cpp - what a file or a packet says about itself is not true: the table of a cut .mpak archive (vfsa_r2.h BB7C50), a session message with a code
// that no message has (vfsa_r4_4_sessmsg.h 768530).
#include "guest_env.h"
extern "C" volatile long vfsa_diag = 0;
#include "../../../../game/core/vfs_asset/src/vfsa_r2.h"
#include "../../../../game/core/vfs_asset/src/vfsa_r4_4_sessmsg.h"
namespace vfsa { inline void crt_memcpy(GuestEnv<CallRet>&, u32 to, u32 from, u32 n) { std::memcpy(chars(to), chars(from), n); } }
namespace fn = ::game::exe::fn;
using Env = GuestEnv<vfsa::CallRet>;
static std::string file; static size_t place; static int files, folders, names;
static std::string le(u32 v, int bytes) { return std::string(reinterpret_cast<const char*>(&v), size_t(bytes)); }
static std::string name(const std::string& s) { return char(s.size()) + s + '\0'; }
static std::string archive(int nfiles, int ndirs, const std::string& table) { return "MPAK" + le(4, 4) + le(u32(table.size()) - 4, 4) + le(u32(nfiles), 2) + le(u32(ndirs), 2) + "FILE" + table; }
static std::string oneFile(const std::string& n) { return le(0, 2) + le(16, 4) + le(100, 4) + '\0' + name(n) + le(0, 2); }
static void load(const std::string& content) {                               // the provider: stream at +14h
    file = content; place = 0; files = folders = names = 0; const u32 provider = block(0x44), stream = block(4), table = block(0x40);
    word(provider + 0x14) = stream; word(stream) = table; word(table + 0x24) = 0x100;
    stub(0x100, [](Cpu& c) { const size_t n = std::min<size_t>(arg(c, 1), file.size() - place); std::memcpy(chars(arg(c, 0)), file.data() + place, n); place += n; answer(c, u32(n)); });
    stub(fn::memory::takeBytes, [](Cpu& c) { answer(c, take(arg(c, 0))); }); stub(vfsa::kFree, [](Cpu& c) { give(arg(c, 0)); });
    stub(fn::files::BSP_MpakCursor_ReadString, [](Cpu& c) { ++names; const u32 p = word(c.ecx); const u32 n = u8(chars(p)[0]); word(arg(c, 0)) = 0; word(arg(c, 0) + 4) = 0; for (u32 i = 0; i <= n; ++i) if (i == n) CHECK(chars(p)[1 + n] == 0); word(c.ecx) = p + n + 2; answer(c, arg(c, 0)); });
    stub(fn::scene::MpakFileRecord_Construct, [](Cpu& c) { for (u32 i = 0; i < 0x24; i += 4) word(c.ecx + i) = 0; answer(c, c.ecx); });
    stub(fn::files::STL_MpakFileVector_PushBack_00bb7a20, [](Cpu&) { ++files; });
    Env e; vfsa::mpak_load_directory_bb7c50(e, provider);
}
TEST("a whole archive is read") { load(archive(2, 0, oneFile("a.txt") + oneFile("folder/b.lua") + "DIRS")); CHECK(files == 2); CHECK(names == 2); CHECK(guest_test::logged == 0); }
TEST("an archive that says it has more files than it has") { load(archive(60000, 0, oneFile("a.txt") + "DIRS")); CHECK(files == 0); CHECK(guest_test::logged == 1); }
TEST("an archive that ends in its table") { const std::string s = archive(2, 0, oneFile("a.txt") + oneFile("folder/b.lua") + "DIRS"); load(s.substr(0, 30)); CHECK(guest_test::logged <= 1); }
TEST("an archive with a table of 1 to 4 GB") {
    for (const auto [first, second] : {std::pair{0xFFFFFFF0u, 0x20u}, {4u, 0xFFFFFFF8u}, {4u, 0x40000000u}}) {   // the sum wraps to 10h; the room for the sum and 4 more wraps to 0; more than the game can have
        std::string s = archive(1, 0, oneFile("a") + "DIRS"); s.replace(4, 8, le(first, 4) + le(second, 4)); guest_test::logged = 0; load(s); CHECK(files == 0); CHECK(guest_test::logged == 1);
    }
}
TEST("a message with an unknown code") {
    static u32 code; const u32 holder = block(0x20);
    stub(vfsa::w4::kBitReadU8, [](Cpu& c) { chars(arg(c, 0))[0] = char(code); }); stub(vfsa::w4::kBitRewind, [](Cpu&) {});
    for (const u32 n : {0u, 54u, 70u, 203u, 0xEAu, 0xFFu}) { code = n; Env e; CHECK(vfsa::w4::session_msg_create_768530(e, holder) == 0); }
}
