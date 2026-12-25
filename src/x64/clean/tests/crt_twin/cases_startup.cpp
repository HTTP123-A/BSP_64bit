// cases_startup.cpp - startup.cpp: atexit, the arguments, the constructors, and the function that runs the program.
#include "files.h"
using namespace crt_twin;
namespace {
constexpr u32 kFrameToBase = 16;                                                              // from the link in fs:0 to the ebp of its function
constexpr Function kInit{0xBF6F8A, "startExitFunctions"};
void endsProgram(u32 va, const char* name) { stub(va, name, 1, Pops::None, [](Call& k) -> u32 { endNow(k.c); }); }
}
TWIN(at_exit) {
    startLibrary(); word(var::crt::heapKind) = 1; if (chance(0.1)) failNext("memory"); if (compare(kInit, {})) return;
    for (int i = 0; i < 12; ++i) {
        const u32 bulk = number(12); for (u32 k = 0; k < bulk; ++k) compare({0xBF6FB9, "callAtExit"}, {number(0xFFFFFF)});
        if (chance(0.1)) { failNext("memory"); if (chance(0.5)) failNext("memory"); }
        if (chance(0.5)) compare({0xBF6FF5, "atExit"}, {number(0xFFFFFF)}); else compare({0xBF6ED1, "addExitFunction"}, {number(0xFFFFFF)});
    }
    if (chance(0.2) && !windows.encodes) { word(var::crt::atExitEnd) = oneOf<u32>({word(var::crt::atExitBegin) - 4, 0xFFFFFFFC}); if (word(var::crt::atExitEnd) == 0xFFFFFFFC) word(var::crt::atExitBegin) = 0; compare({0xBF6ED1, "addExitFunction"}, {5}); compare({0xBF6FF5, "atExit"}, {5}); }
}
TWIN(run_starters) {
    startLibrary(); word(var::crt::heapKind) = 1; compare(kInit, {}); windows.kernel = chance(0.5);
    for (u32 at = var::crt::cStartersBegin; at < var::crt::cStartersEnd; at += 4) word(at) = chance(0.5) ? 0 : 0x7E100000; for (u32 at = var::crt::cxxStartersBegin; at < var::crt::cxxStartersEnd; at += 4) word(at) = chance(0.98) ? 0 : 0x7E100010; word(0xCE2734) = 0x7E100010; word(0xCE36E0) = 0x7E100010;
    stub(0x7E100000, "starter", 0, Pops::None, [](Call&) { return chance(0.1) ? 31u : 0u; }); stub(0x7E100010, "constructor", 0, Pops::None); stub(0x7E100020, "threadStart", 3, Pops::All);
    u32 flags[16]; const bool readOnly = chance(0.5); const u32 pe = 0x400000 + word(0x40003C), count = m16(pe + 6); for (u32 i = 0; i < count; ++i) { u32& f = word(pe + 24 + m16(pe + 20) + 40 * i + 36); flags[i] = f; if (readOnly) f &= 0x7FFFFFFF; }
    word(var::crt::threadLocalStart) = chance(0.5) ? 0 : 0x7E100020; const u32 start = word(var::crt::startFloatPlace); if (chance(0.2)) word(var::crt::startFloatPlace) = 0;
    compare({0xBFBC47, "runStarters"}, {number(2)});
    for (u32 i = 0; i < count; ++i) word(pe + 24 + m16(pe + 20) + 40 * i + 36) = flags[i]; word(var::crt::startFloatPlace) = start;
}
TWIN(arguments) {
    startLibrary(); word(var::data::data_109FED4) = number(2); static std::string path; path = oneOf<std::string>({"C:\\Game\\bsp.exe", "a b.exe", ""});
    stub(m32(0xCE2244), "GetModuleFileName", 3, Pops::All, [](Call& k) { std::memcpy(&m8(k.word(1)), path.c_str(), path.size() + 1); return static_cast<u32>(path.size()); });
    word(var::data::data_109FEC4) = chance(0.2) ? 0 : text(chance(0.1) ? "" : (chance(0.5) ? "\"C:\\My Game\\bsp.exe\" " : "bsp.exe ") + letters(40, "ab \"\\\t\\\" -/")); if (chance(0.1)) failNext("memory", number(2));
    compare({0xC17F70, "readArguments"}, {});
}
TWIN(small_starts) { compare({0xBFD30A, "noteStartTime"}, {}); compare({0xC17C88, "setExceptionFilter"}, {}); }
TWIN(program) {
    word(var::crt::processHeap) = 0x4EA9; word(var::crt::heapKind) = 1; answerWrites(); static bool threads, known; static u32 end, code; known = chance(0.9); threads = chance(0.9); end = number(3); code = oneOf<u32>({0xC0000005, 0xC0000094, 0xE06D7363, 0x1234});
    if (!threads) windows.kernel = false;
    for (u32 at = var::crt::cStartersBegin; at < var::crt::cStartersEnd; at += 4) word(at) = 0; for (u32 at = var::crt::cxxStartersBegin; at < var::crt::cxxStartersEnd; at += 4) word(at) = 0; word(var::crt::cStartersBegin) = 0xBF6F8A; if (chance(0.1)) word(var::crt::cStartersBegin + 4) = 0x7E100000; stub(0x7E100000, "starter", 0, Pops::None, [](Call&) { return 31u; });
    stub(m32(0xCE21C8), "GetStartupInfo", 1, Pops::All, [](Call& k) { std::memset(&m8(k.word(0)), 0, 0x44); m32(k.word(0) + 0x2C) = number(2); m16(k.word(0) + 0x30) = static_cast<u16>(number(12)); return 0u; });
    stub(m32(0xCE2298), "GetVersionEx", 1, Pops::All, [](Call& k) -> u32 { for (u32 i = 1; i < 37; ++i) m32(k.word(0) + 4 * i) = 0; note("version", {m32(k.word(0))}); m32(k.word(0) + 4) = 5 + number(6); m32(k.word(0) + 8) = number(3); m32(k.word(0) + 12) = 2600 + (number(2) << 16); m32(k.word(0) + 16) = 1 + number(2); return known; });
    stub(m32(0xCE20AC), "GetStdHandle", 1, Pops::All, [](Call&) { return 0u; }); stub(m32(0xCE2244), "GetModuleFileName", 3, Pops::All, [](Call& k) { std::memcpy(&m8(k.word(1)), "bsp.exe", 8); return 7u; });
    static u32 line; line = text("bsp.exe -window"); stub(m32(0xCE20EC), "GetCommandLine", 0, Pops::All, [](Call&) { return line; });
    stub(0xC1815E, "cookie", 0, Pops::None); stub(0xBFD09C, "isManaged", 0, Pops::None, [](Call&) { return number(2); }); stub(fn::crt::startHeap, "startHeap", 1, Pops::None, [](Call&) { return chance(0.9) ? 1u : 0u; }); endsProgram(fn::crt::exitWithBanner, "exitWithBanner"); endsProgram(fn::crt::exitWithMessage, "exitWithMessage"); endsProgram(0xBFBDBB, "exit"); endsProgram(0xBFBDCC, "_exit");
    stub(0xBFBDDD, "_cexit", 0, Pops::None); stub(0xBFBDEC, "_c_exit", 0, Pops::None); stub(0xC16D02, "rtcInitialize", 0, Pops::None); stub(0xC18029, "environmentStrings", 0, Pops::None, [](Call&) { return 0x30000200u; }); stub(0xC17CF3, "setEnvironment", 0, Pops::None, [](Call&) { return chance(0.9) ? 0u : 0xFFFFFFFF; }); stub(0xC17C96, "commandLine", 0, Pops::None, [](Call&) { return line + 8; });
    if (chance(0.1)) failNext("memory", number(5));
    stub(fn::other::BSP_WinMain, "WinMain", 4, Pops::All, [](Call& k) -> u32 {
        if (!end) return number(200);
        const u32 base = m32(x32::g_fs) + kFrameToBase, record = k.c.esp - 0x400, pointers = record + 0x80; m32(record) = code; m32(pointers) = record; m32(pointers + 4) = 0; m32(base - 0x14) = pointers;      // an exception in the game: the filter, then the landing
        k.c.ebp = base; k.c.esp -= 0x800; m32(k.c.esp -= 4) = 0xC0DE; x32::call(k.c, 0xBFD26A); note("filter", {k.c.eax});
        throw x32::Resume{end == 1 ? fn::crt::programStartFailed : fn::crt::programStartNoInfo, fn::crt::programStart, m32(x32::g_fs)}; });
    if (chance(0.5)) compare({0xBFD0DD, "start"}, {}); else compare({0xBFD2BD, "programEntry"}, {});
}
