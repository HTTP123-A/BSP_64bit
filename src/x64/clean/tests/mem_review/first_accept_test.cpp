// first_accept_test.cpp - review5 item 2: the first Accept in the options with HardwareReported = 0. 5F65C0 then asks what the PC is (9927D0 and what it calls), on Linux and on a
// Windows without the retail game everything it asks may be missing: no processor in the registry, no screen mode, no sample count, a card that is not in the game's table.
#include "guest_test.h"
#include "../../own/menu/hardware_info_collect.cpp"
#include "../../own/menu/hardware_info_describe_os_version.cpp"
#include "../../own/menu/hardware_query_display_driver_version.cpp"
#include "../../own/generated_menu/h992180_01.cpp"
#include "../../own/generated_menu/h98c940_01.cpp"
#include "../../own/generated_menu/xmenu98f760e_01.cpp"
namespace fn = ::game::exe::fn; namespace var = ::game::exe::var;
static void on(u32 f, u32 pops, std::function<void(Cpu&)> does) { stub(f, [=](Cpu& c) { does(c); c.esp += pops; }); }
// 98C940 is still in the exe's form: its two clock calls pop the return address, too (8 = 4 + 4)
static u32 number; static void import(u32 slot, u32 pops, std::function<void(Cpu&)> does) { word(slot) = ++number; on(number, pops, does); }
static int released, listed, opened, closed; static u32 modes, counts; static std::map<std::string, std::string> registry;      // of HARDWARE\...\CentralProcessor\0
static bool clock(u32 at) { return word(at + 0x30) >= 20 && word(at + 0x30) < 100000; }    // measured: 10 or more looks at the clock of 2M ticks each
static u32 info() {                                                          // the PC as the game asks it
    number = 0x400; released = listed = opened = closed = 0; const u32 direct = block(4), table = block(0x80); word(direct) = table;
    setText(var::text::ProcessorNameString, "ProcessorNameString"); setText(var::text::MHz, "~MHz"); setText(var::text::AMD_Athlon_tm_64, "AMD Athlon(tm) 64"); setText(var::rdata::rdata_CEB484, "%s"); setText(var::text::d_d_d_d, "%d.%d.%d.%d");
    import(var::import::kernel32_GetVersionExA, 4, [](Cpu& c) { answer(c, 0); }); import(var::import::kernel32_GlobalMemoryStatus, 4, [](Cpu& c) { word(arg(c, 0) + 8) = 0x7FFFFFFF; });
    import(var::import::kernel32_QueryPerformanceFrequency, 8, [](Cpu& c) { word(arg(c, 0)) = 10000; word(arg(c, 0) + 4) = 0; answer(c, 1); });
    import(var::import::kernel32_QueryPerformanceCounter, 8, [](Cpu& c) { for (const unsigned long long from = __builtin_ia32_rdtsc(); __builtin_ia32_rdtsc() - from < 1u << 21;) {} static u32 t = 0xFFFFF000u, high = 0; const u32 was = t; t += 1000; high += t < was; word(arg(c, 0)) = t; word(arg(c, 0) + 4) = high; answer(c, 1); });    // the low word runs over in between
    import(var::mission::importRegOpenKeyExA, 20, [](Cpu& c) { if (registry.empty()) return answer(c, 2); ++opened; word(arg(c, 4)) = 5; answer(c, 0); }); import(var::mission::closeKey, 4, [](Cpu&) { ++closed; });
    import(var::mission::importRegQueryValueExA, 24, [](Cpu& c) { const auto f = registry.find(chars(arg(c, 1))); if (f == registry.end()) return answer(c, 2); if (arg(c, 4)) std::memcpy(chars(arg(c, 4)), f->second.data(), f->second.size()); word(arg(c, 5)) = u32(f->second.size()); answer(c, 0); });
    stub(fn::other::sprintf, [](Cpu& c) { if (!strcmp(chars(arg(c, 1)), "%s")) setText(arg(c, 0), chars(arg(c, 2))); else sprintf(chars(arg(c, 0)), chars(arg(c, 1)), arg(c, 2), arg(c, 3), arg(c, 4), arg(c, 5)); });
    stub(fn::other::strstr, [](Cpu& c) { const char* f = strstr(chars(arg(c, 0)), chars(arg(c, 1))); answer(c, f ? u32(uintptr_t(f)) : 0); });
    on(fn::menu::fn_991910, 8, [](Cpu& c) { word(c.ecx + 4) = take(arg(c, 0)); word(c.ecx + 8) = word(c.ecx + 12) = word(c.ecx + 4) + arg(c, 0); }); on(fn::other::fn_54AA40, 0, [](Cpu& c) { give(word(c.ecx + 4)); });
    on(var::rdata::rdata_CE18C0, 4, [direct](Cpu& c) { answer(c, direct); }); const auto ask = [table](u32 slot, u32 pops, std::function<void(Cpu&)> f) { word(table + 4 * slot) = 0x500 + slot; on(0x500 + slot, pops, f); };
    ask(2, 4, [](Cpu&) { ++released; }); ask(5, 16, [](Cpu& c) { strcpy(chars(arg(c, 3)) + 512, "llvmpipe"); word(arg(c, 3) + 512 + 512 + 32 + 12) = 0x73DF; answer(c, 0); }); ask(6, 12, [](Cpu& c) { answer(c, modes); });
    ask(7, 20, [](Cpu& c) { answer(c, 0x8876086C); }); ask(11, 28, [](Cpu& c) { answer(c, arg(c, 5) <= counts ? 0 : 0x8876086A); }); ask(14, 16, [](Cpu& c) { word(arg(c, 3) + 0xCC) = 0xFFFE0300u; answer(c, 0); });
    on(fn::other::fn_441F30, 16, [](Cpu&) { ++listed; }); stub(fn::menu::fn_A4C2A2, [](Cpu& c) { answer(c, 0); c.esp += 8; });
    const u32 at = block(0xC3C); on(fn::other::BSP_HardwareInfo_Construct, 0, [](Cpu&) {}); guest_test::stubs().erase(fn::other::BSP_HardwareInfo_Construct); game::call(fn::other::BSP_HardwareInfo_Construct, at, {1033}); return at;
}
TEST("a PC that says nothing: no processor in the registry, no mode, no samples, an unknown card") {
    modes = counts = 0; registry.clear(); const u32 at = info();
    CHECK(clock(at) && word(at + 0x34) == 0); CHECK(word(at + 0x2C) == 2047); CHECK(s32(word(at + 0x28)) == -1 && word(at + 0x24) == 2); CHECK(word(at + 0x14) == 0 && word(at + 4) == 0); CHECK(listed == 0 && released == 1);
    CHECK(!strcmp(chars(at + 0xA34), "llvmpipe") && !strcmp(chars(at + 0xB34), "0.0.0.0")); CHECK(word(at + 0xC38) == 1033);
}
TEST("a processor without a name, modes that cannot be asked") {
    modes = 3; counts = 8; registry = {{"~MHz", std::string("\x10\x0E\0\0", 4)}}; const u32 at = info(); CHECK(clock(at) && word(at + 0x34) == 0); CHECK(listed == 7); CHECK(word(at + 4) == 0);
}
TEST("a processor with its name") {
    modes = counts = 0; registry = {{"~MHz", std::string("\x10\x0E\0\0", 4)}, {"ProcessorNameString", std::string("AMD Ryzen 7", 12)}}; const u32 at = info();
    CHECK(word(at + 0x30) == 3600 && !strcmp(chars(at + 0x34), "AMD Ryzen 7")); CHECK(opened == closed);
}
