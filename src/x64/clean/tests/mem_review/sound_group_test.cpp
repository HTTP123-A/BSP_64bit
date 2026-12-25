// sound_group_test.cpp - "file.fev:project/group/event" with a file, project or group that does not exist. aup_sound3.h load_event_group (A83850).
#include "guest_env.h"
extern "C" volatile long aup_diag = 0;
#include "../../../../game/core/audio_port/src/aup_sound3.h"
using Env = GuestEnv<aup::CallRet>;
static std::vector<std::string> parts; static bool knowsGroup; static int loaded;
static u32 object(u32 group) { const u32 o = block(4), t = block(0x40); word(o) = t; word(t + 8) = group; word(t + 0xC) = group; word(t + 4) = 0x102; return o; }
static u32 sample(std::vector<std::string> path, bool project, bool group) {
    parts = path; knowsGroup = group; loaded = 0;
    stub(aup::kFmMemGetStats, [](Cpu& c) { word(arg(c, 0)) = 0; answer(c, 0); }); stub(aup::kStrVecReserve, [](Cpu& c) { word(c.ecx) = block(8 * arg(c, 0)); });
    stub(aup::kSplitOnByte, [](Cpu& c) { const u32 v = arg(c, 0); word(v + 4) = u32(parts.size()); for (u32 i = 0; i < parts.size(); ++i) { word(word(v) + 8 * i) = u32(parts[i].size()); word(word(v) + 8 * i + 4) = text(parts[i].c_str()); } });
    stub(0x101, [](Cpu& c) { const bool known = knowsGroup || !strcmp(chars(arg(c, 1)), "guns"); if (known) word(arg(c, 3)) = object(0x101); answer(c, known ? 0 : 74); }); stub(0x102, [](Cpu& c) { ++loaded; answer(c, 0); });
    stub(aup::kStrVecResize, [](Cpu&) {}); stub(aup::kFree2, [](Cpu&) {}); stub(aup::kDebugPrintf, [](Cpu&) {});
    const u32 s = block(0x80), owner = block(0x30); word(s + 0x78) = owner; word(s + 0x5C) = text("planes.fev:planes/x/y"); word(owner + 8) = project ? object(0x101) : 0; return s;
}
static void load(u32 s) { Env e; aup::load_event_group_a83850(e, s); }
TEST("a sound that exists is loaded") { const u32 s = sample({"planes", "guns", "bofors"}, true, true); load(s); CHECK(loaded == 1); CHECK(word(s + 0x68) != 0); }
TEST("a file without events is silent") { const u32 s = sample({"planes", "guns", "bofors"}, false, true); load(s); CHECK(loaded == 0); CHECK(word(s + 0x68) == 0); }
TEST("a group that does not exist is silent") { for (const char* deep : {"", "more"}) { const u32 s = *deep ? sample({"planes", "gnus", deep, "bofors"}, true, false) : sample({"planes", "gnus", "bofors"}, true, false); load(s); CHECK(loaded == 0); CHECK(word(s + 0x68) == 0); } }
TEST("a name without a slash is silent") { const u32 s = sample({"bofors"}, true, true); load(s); CHECK(loaded == 0); CHECK(word(s + 0x68) == 0); }
TEST("a group that does not exist in one that does is silent") { const u32 s = sample({"planes", "guns", "gnus", "bofors"}, true, false); load(s); CHECK(loaded == 0); CHECK(word(s + 0x68) == 0); }
