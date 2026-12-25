// cases_named.cpp - functions that had C++ and still ran the translation: the start of the program (command line, search paths, packages) against the frozen translation
// modules: own/shared/resource_paths.cpp own/shared/application_mount_packages.cpp own/shared/strings.cpp own/generated_mission/xmission735b40e_01.cpp own/generated_mixed/xshared73d410f_01.cpp own/generated_menu/xmenubecee0y_01.cpp
// lifted: 738360 73CB10 73CE20 73D410 73DC70 BECEE0 41DD40 41DD20 41E870 438E40 BF55BE 469840 426060
#include "named_help.h"
#include "own/exe/addresses.h"
#include <set>
#include <vector>
DIRECT(4072D0) DIRECT(408720) DIRECT(4116A0) DIRECT(41CC80) DIRECT(425560) DIRECT(425570) DIRECT(4278A0) DIRECT(4B3FC0) DIRECT(4B5970) DIRECT(4BCDF0)
DIRECT(4BCE50) DIRECT(4BEB60) DIRECT(4C1E90) DIRECT(4C2DF0) DIRECT(4C3020) DIRECT(4C44D0) DIRECT(4CDBE0) DIRECT(4CE520) DIRECT(4D05E0) DIRECT(557A90) DIRECT(778610)
DIRECT(7849C0) DIRECT(786A80) DIRECT(94EC70) DIRECT(BD1860) DIRECT(BDB120) DIRECT(BDD990) DIRECT(BE1890) DIRECT(BF8417) DIRECT(BFAE6B) DIRECT(A40DF0) DIRECT(A4D356)
DIRECT(A79230) DIRECT(A88770) DIRECT(A8FE30) DIRECT(A900F0) DIRECT(A982D0) DIRECT(AA09D0) DIRECT(AA0D30) DIRECT(AD71C0) DIRECT(AD9AC0) DIRECT(AD9F90) DIRECT(AF0060)
DIRECT(AF0B10) DIRECT(AF1450) DIRECT(B14A10) DIRECT(B32410) DIRECT(B3C4C0) DIRECT(B80A50) DIRECT(BB40B0) DIRECT(BBCB40) DIRECT(BD1780) DIRECT(BD17A0) DIRECT(BD9230)
DIRECT(BD9F90) DIRECT(BE0660) DIRECT(BE0A30) DIRECT(BE2900) DIRECT(BE7AB0) DIRECT(BE80B0) DIRECT(BEB2C0) DIRECT(BECDA0) DIRECT(BEDA60) DIRECT(BEDFB0) DIRECT(BF9440)
DIRECT(BF97CB) DIRECT(419CC0) DIRECT(439040) DIRECT(4C1400) DIRECT(4C14C0) DIRECT(4C9C90) DIRECT(4DDB90) DIRECT(4E5540) DIRECT(4FC150) DIRECT(5547D0) DIRECT(6A7BE0)
DIRECT(6AD0D0) DIRECT(7364A0) DIRECT(7366B0) DIRECT(7367F0) DIRECT(736A90) DIRECT(736B60) DIRECT(736C30) DIRECT(736DD0) DIRECT(736EA0) DIRECT(7372A0) DIRECT(737C40)
DIRECT(737E20) DIRECT(73BF80) DIRECT(73C3B0) DIRECT(73C960) DIRECT(740840) DIRECT(757FE0) DIRECT(8D4870) DIRECT(8D8190) DIRECT(8D88E0) DIRECT(BEC3E0) DIRECT(BEC870)

// ---- the string itself: 41DD40 and the two around it run inside every test below, their own branches are reached here
TWIN(strings) {
    heapIsKnown(4096); const u32 s = arena(8); setGameText(s, std::string(number(20), 'a')); const u32 length = oneOf<u32>({0, m32(s), number(20), number(200)});
    both({0x41DD40, "NativeString_Resize", 2, Pops::All, Gives::Nothing}, s, 0, {length, chance() ? 1u : 0u});
    both({0x41DD20, "NativeString_DestroyStorage", 0, Pops::All, Gives::Nothing}, s, 0, {});
    const u32 text = arena(64); for (u32 i = 0, n = number(40); i < n; ++i) m8(text + i) = static_cast<u8>(1 + number(255));
    both({0x41E870, "NativeString_Assign", 1, Pops::All, Gives::Eax}, s, 0, {text});
}

// ---- 738360: 78 calls of the file system, each with two texts
TWIN(searchPaths) {
    heapIsKnown(0x3000); g_told = arena(4); m32(0x109CEEC) = kFileSystem;
    const auto told = [](Cpu& c, Answer&) { tell(gameText(argument(c, 0))); tell(gameText(argument(c, 1))); };
    callee(0xBE25E0, {"VFS_RegisterSearchExtension", "i x p8 p8", 2, Gives::Nothing, told});
    callee(0xBE2600, {"VFS_RegisterSearchDirectory", "i x p8 p8", 2, Gives::Nothing, told});
    callee(0xBE1480, {"VFS_RegisterExtensionPrefix", "i x p8 p8", 2, Gives::Nothing, told});
    both({0x738360, "Application_RegisterResourceSearchPaths", 0, Pops::All, Gives::Nothing}, 0, 0, {});
}

// ---- 73CB10: every package in the folder is mounted, the patches first
TWIN(packages) {
    static const char* const kNames[] = {"patch.mpkg", "patch1.mpkg", "PATCH12.mpkg", "patchx.mpkg", "data.mpkg", "a_patch2.mpkg", "patch", "pat", "", "sound_patch.mpkg", "mission.mpkg", "p", "patc", "Patch-3"};
    heapIsKnown(0x4000); g_told = arena(4); m32(0x109CEEC) = kFileSystem;
    const u32 first = arena(4), found = number(7); std::vector<std::string> names; for (u32 i = 0; i < found; ++i) names.push_back(kNames[number(std::size(kNames))]);
    callee(0x4C3020, {"PooledStringList_AllocateSentinel", "x x", 0, Gives::Eax, [](Cpu&, Answer& a) { a.eax = block(16); }});
    callee(0xBDD990, {"VFS_EnumerateResources", "i x p8 p8 i o12", 4, Gives::Nothing, [=](Cpu& c, Answer&) {
        tell(gameText(argument(c, 0))); tell(gameText(argument(c, 1))); m32(argument(c, 3) + 8) = found; }});
    callee(0x557A90, {"PooledStringList_PopFront", "o12 x o8", 1, Gives::Nothing, [=](Cpu& c, Answer&) {
        setGameText(argument(c, 0), names[m32(first)++]); --m32(c.ecx + 8); }});
    callee(0xBFAE6B, {"strnicmp", "x x i i i", 3, Gives::Eax, [](Cpu& c, Answer& a) {
        const auto low = [](u32 at) { const u8 ch = m8(at); return ch >= 'A' && ch <= 'Z' ? ch + 32 : ch; }; a.eax = 0;
        for (u32 i = 0; i < argument(c, 2) && !a.eax; ++i) { a.eax = low(argument(c, 0) + i) - low(argument(c, 1) + i); if (!low(argument(c, 0) + i)) break; } }, Pops::None});
    for (u32 label : {0x469882u, 0x46988Au}) unreached(label, "the game's part of a text: packages ask for a part from a place inside the name; its own test is in cases_text.cpp");
    through(0x469840); through(0x426060);                                      // part of a text and the copy of a whole one: ours calls its own C++ for them (tested in cases_text.cpp)
    callee(0xBF9280, {"memmove", "x x x x x", 3, Gives::Nothing, [](Cpu& c, Answer&) { memmove(&m8(argument(c, 0)), &m8(argument(c, 1)), argument(c, 2)); }, Pops::None, false});
    callee(0xBF8417, {"atoi", "x x i", 1, Gives::Eax, [](Cpu& c, Answer& a) { a.eax = static_cast<u32>(std::atoi(&reinterpret_cast<char&>(m8(argument(c, 0))))); }, Pops::None});
    const u32 mounted = number(8);
    callee(0xBDB120, {"VFS_FindMountedSystemName", "i x p8", 1, Gives::Eax, [=](Cpu& c, Answer& a) { tell(gameText(argument(c, 0))); a.eax = mounted == m32(first) ? 0x72000100 : 0; }});
    callee(0xBE1890, {"VFS_MountSystemPath", "i x p8 p8 i i i", 5, Gives::Nothing, [](Cpu& c, Answer&) { tell(gameText(argument(c, 0))); tell(gameText(argument(c, 1))); }});
    callee(0x4D05E0, {"PooledStringList_ClearStorage", "o12 x", 0, Gives::Nothing, [](Cpu& c, Answer&) { tell(std::to_string(m32(c.ecx + 4)) + ' ' + std::to_string(m32(c.ecx + 8))); }});
    both({0x73CB10, "Application_MountPackages", 0, Pops::All, Gives::Nothing}, 0, 0, {});
}

// ---- 73CE20: the command line. Its words are std::string {?, 16 bytes of text or a pointer, length, room}; the functions of that class are answered here
static u32 wordText(u32 w) { return m32(w + 0x18) < 16 ? w + 4 : m32(w + 4); }
static std::string word(u32 w) { return std::string(&reinterpret_cast<char&>(m8(wordText(w))), m32(w + 0x14)); }
static void setWord(u32 w, const std::string& s) {
    m32(w + 0x14) = static_cast<u32>(s.size()); m32(w + 0x18) = 15; if (s.size() > 15) { m32(w + 0x18) = static_cast<u32>(s.size()) | 15; m32(w + 4) = block(m32(w + 0x18) + 1); }
    memcpy(&m8(wordText(w)), s.c_str(), s.size() + 1);
}
static std::string textAt(u32 at) { return std::string(&reinterpret_cast<char&>(m8(at))); }
static u32 order(const std::string& a, const std::string& b) { const int o = a.compare(b); return o < 0 ? 0xFFFFFFFFu : o > 0 ? 1u : 0u; }
static void wordsAreKnown(const std::vector<std::string>& words) {
    constexpr u32 kWord = 0x1C, kTest = 0x73000000;
    callee(0x408720, {"string assign", "o28 x i i", 2, Gives::Eax, [](Cpu& c, Answer& a) { a.eax = c.ecx; const std::string s = textAt(argument(c, 0)); tell(s); setWord(c.ecx, s.substr(0, argument(c, 1))); }});
    callee(0x94EC70, {"split_command_line", "o16 o28 i", 1, Gives::Eax, [=](Cpu& c, Answer& a) {
        tell(word(c.edx)); a.eax = c.ecx; const u32 n = static_cast<u32>(words.size()), at = n ? block(n * kWord) : 0;
        m32(c.ecx + 4) = at; m32(c.ecx + 8) = m32(c.ecx + 12) = at + n * kWord; for (u32 i = 0; i < n; ++i) setWord(at + i * kWord, words[i]); }});
    callee(0x4B3FC0, {"compare bytes", "x x i i i", 3, Gives::Eax, [](Cpu& c, Answer& a) { const int o = memcmp(&m8(argument(c, 0)), &m8(argument(c, 1)), argument(c, 2)); a.eax = o < 0 ? 0xFFFFFFFFu : o > 0; }, Pops::None});
    callee(0x4BEB60, {"string compare", "i x i i i i", 4, Gives::Eax, [](Cpu& c, Answer& a) { a.eax = order(word(c.ecx).substr(argument(c, 0), argument(c, 1)), textAt(argument(c, 2)).substr(0, argument(c, 3))); }});
    callee(0x4C2DF0, {"CommandLine_MatchesToken", "x x o28 i", 2, Gives::Al, [](Cpu& c, Answer& a) { tell(word(argument(c, 0))); a.eax = word(argument(c, 0)) == textAt(argument(c, 1)); }, Pops::None});
    callee(0x4CDBE0, {"string part", "i x o28 i i", 3, Gives::Eax, [](Cpu& c, Answer& a) { a.eax = argument(c, 0); setWord(a.eax, word(c.ecx).substr(argument(c, 1), argument(c, 2))); }});
    callee(0x4116A0, {"string copy", "o28 x i", 1, Gives::Eax, [](Cpu& c, Answer& a) { a.eax = c.ecx; setWord(c.ecx, word(argument(c, 0))); }});
    callee(0x4072D0, {"string end", "o28 x", 0, Gives::Nothing, [](Cpu& c, Answer&) { tell(word(c.ecx)); }});
    // a place in the list of words: {the list, the word}
    callee(0x4BCE50, {"next word", "o8 x", 0, Gives::Eax, [](Cpu& c, Answer& a) { a.eax = c.ecx; m32(c.ecx + 4) += kWord; }});
    callee(0x4C44D0, {"end of the words", "o16 x o8", 1, Gives::Eax, [](Cpu& c, Answer& a) { a.eax = argument(c, 0); m32(a.eax) = c.ecx; m32(a.eax + 4) = m32(c.ecx + 8); }});
    callee(0x4B5970, {"same place", "o8 x o8", 1, Gives::Al, [](Cpu& c, Answer& a) { a.eax = m32(c.ecx) == m32(argument(c, 0)) && m32(c.ecx + 4) == m32(argument(c, 0) + 4); }});
    for (u32 va : {0x4BCDF0u, 0x4BCE20u}) callee(va, {"the word there", "o8 x", 0, Gives::Eax, [](Cpu& c, Answer& a) { a.eax = m32(c.ecx + 4); }});
    callee(0x4CE520, {"end of a row of strings", "i i x x", 2});
    callee(0xBF8417, {"atoi", "x x i", 1, Gives::Eax, [](Cpu& c, Answer& a) { a.eax = static_cast<u32>(std::atoi(&reinterpret_cast<char&>(m8(argument(c, 0))))); }, Pops::None});
    callee(0x4C1E90, {"AutoTest_GetSingleton", "x x", 0, Gives::Eax, [](Cpu&, Answer& a) { a.eax = kTest; }});
    callee(0x425560, {"AutoTest_SelectMpakClasses", "i x", 0}); callee(0x425570, {"AutoTest_SelectMpakScenes", "i x", 0});
    callee(0x4278A0, {"AutoTest_ParseTestName", "i x p8", 1, Gives::Nothing, [](Cpu& c, Answer&) { tell(gameText(argument(c, 0))); }});
}
TWIN(commandLine) {
    static const char* const kWords[] = {"cachedload", "nozip", "fixfps", "1frame", "filelog", "freecam", "debug:", "debug:all", "auto", "memlimit", "nomemlimit", "mpak", "test", "classes", "scenes"};
    static const char* const kNearly[] = {"", "cachedloa", "cachedloadx", "nozi", "nozips", "Nozip", "fixfp", "fixfps2", "1fram", "filelogs", "freecams", "ip", "ip:", "localport", "localport:", "connectport", "connectport:",
                                          "debug", "autos", "memlimits", "mpaks", "tests", "genshaders", "a_word_longer_than_fifteen_letters", "nozip_and_more_than_fifteen"};
    heapIsKnown(0x8000); g_told = arena(4); std::vector<std::string> words; const auto any = [&](u32 of) { return std::string(kWords[of]); };
    for (u32 n = number(7); n > 0; --n) switch (number(9)) {
        case 0: words.push_back(kNearly[number(std::size(kNearly))]); break;
        case 1: words.push_back("ip:" + std::string(number(2) ? "203.0.113.2" : "a.long.name.of.a.computer")); break;
        case 2: words.push_back("localport:" + std::to_string(number(70000)) + (chance(0.2f) ? "0000000000" : "")); break;
        case 3: words.push_back("connectport:" + std::to_string(number(70000)) + (chance(0.2f) ? "0000000000" : "")); break;
        case 4: words.push_back("auto"); words.push_back("mpak"); words.push_back(chance(0.3f) ? "other" : any(13 + number(2))); break;
        case 5: words.push_back("auto"); words.push_back("test"); words.push_back(chance() ? "a_test_with_a_long_name.lua" : "short"); break;
        default: words.push_back(any(number(std::size(kWords))));
    }
    if (!words.empty() && (words.back() == "auto" || words.back() == "mpak" || words.back() == "test")) words.push_back("end");   // as the very last word they make the exe step behind the list; its check (BF6713) ends the program
    std::string line; for (const std::string& w : words) line += w + ' '; if (chance(0.2f)) line = "short";
    const u32 text = arena(1024), application = arena(0x40); memcpy(&m8(text), line.c_str(), std::min<size_t>(line.size() + 1, 1000)); m32(0xE1AE78) = text; fill(application, 0x40);
    for (u32 flag : {0xE1AE75u, 0xE1AE76u, 0xE1AE77u, 0xE1AE80u, 0xE1AE81u, 0xE0A538u}) m8(flag) = static_cast<u8>(number(3));
    m32(0xF1AF30) = number(10); m32(0xF1AF34) = number(10); wordsAreKnown(words);
    constexpr const char* why = "the checks of the library's iterators: the list is whole, and nobody else has it";
    for (u32 label : {0x73CECEu, 0x73CEE9u, 0x73CEF5u, 0x73CEFAu, 0x73CF0Bu, 0x73CF15u, 0x73D375u, 0x73D37Fu}) unreached(label, why);
    both({0x73CE20, "Application_ParseCommandLine", 0, Pops::All, Gives::Nothing}, application, 0, {});
}

// ---- 73D410: the start of the program. What is compared is the row of calls: who is called, in which order and with what
static u32 thing() { const u32 at = arena(16); fill(at, 16); return at; }
static void started(u32 va, const char* name, u32 result = 0) { callee(va, {name, "x x", 0, result ? Gives::Eax : Gives::Nothing, [=](Cpu&, Answer& a) { if (result) a.eax = result; }}); }
static void made(u32 va, const char* name) { callee(va, {name, "i x", 0, Gives::Eax, [](Cpu& c, Answer& a) { a.eax = c.ecx; }}); }
static const auto kTellText = [](Cpu& c, Answer&) { tell(gameText(argument(c, 0))); };
TWIN(initialize) {
    static const char* const kLines[] = {"", "genshaders", "devshaders", "hiresmode", "reloadresources", "devrr", "nozip  devrr", "genshaders devshaders  hiresmode reloadresources", "auto test  a", "a line with nothing in it"};
    heapIsKnown(0x18000); g_told = arena(4); constexpr const char* why = "nobody builds the network console and its statistics any more (N1 5d): the translation stops there, our C++ leaves it out";
    for (u32 label : {0x73DCC4u, 0x73DCCBu, 0x73DD60u, 0x73DD67u}) unreached(label, why);
    unreached(0x73E1A8, "operator new (BF681B) never answers null for the game object: it throws. With null the exe clears address 0 first");
    unreached(0x438E4B, "a command line is always given (WinMain), a null one would have ended the program some lines before");
    m32(game::exe::var::data::data_F8ABDC) = m32(0xF871B4) = 1; through(0x438E40); through(0x73DC70);
    const u32 slotted = madeUp({"virtual function with a number", "i x i", 1}), pointed = madeUp({"virtual function", "i x", 0}), share = madeUp({"set brightness", "i x f", 1});
    const u32 window = madeUp({"create window and device", "x x i p8 i i i i i i i i i", 11, Gives::Eax, [](Cpu& c, Answer&) { tell(gameText(argument(c, 1))); }, Pops::None});
    const auto objectWith = [&](u32 slot, u32 function) { const u32 at = arena(0x240), t = arena(0x100), no = madeUp({"a slot not to be called", "x x"}); fill(at, 0x240); m32(at) = t; for (u32 i = 0; i < 64; ++i) m32(t + 4 * i) = i == slot ? function : no; return at; };
    const u32 clockTable = m32(objectWith(9, slotted)), blockOfTime = objectWith(1, slotted), files = arena(0x100); fill(files, 0x100);
    m32(0x1090AB0) = chance() ? 0 : objectWith(9, slotted); m32(0x109CEEC) = chance() ? 0 : files; m32(0x109CF00) = number(2); m32(0x109CEE8) = number(2);
    m32(0x109CF04) = objectWith(1, window); m32(0xF8D394) = objectWith(60, share); m32(0xF8C218) = objectWith(3, pointed);
    for (u32 global : {0xF8BBCCu, 0xF8ABE8u, 0xF8BBF4u, 0xF8C26Cu, 0xF8C210u, 0xF8BC4Cu}) m32(global) = objectWith(99, 0);
    for (u32 flag : {0xE1AE76u, 0xE1AE77u, 0xE1AE81u, 0xF8899Du, 0xF8899Eu, 0xF889A4u, 0xF889E0u, 0xF88A06u, 0xF88A0Cu, 0xF8D398u, 0x108D6F0u, 0x108D6F1u, 0x108D4BAu, 0x108D4BBu}) m8(flag) = static_cast<u8>(oneOf<u32>({0, 0, 1, 2, 0x80}));
    for (u32 value : {0xE1AE88u, 0xE1AE8Cu, 0xF88994u, 0xF88998u, 0xF889D8u, 0xF889A8u, 0xF889B0u}) m32(value) = number(5000);
    mf(0xF889E4) = real(0, 2); const u32 log = arena(32); strcpy(&reinterpret_cast<char&>(m8(log)), "files.log"); m32(0xE0A534) = log;
    const u32 less = number(40), sizes = arena(4);                         // which of the blocks the heap refuses. (The clock, the file system, the copy of the command line and the game object are used without a look)
    static const std::set<u32> kMayFail{4, 12, 20, 28, 44, 48, 52, 168, 248, 376, 388, 564, 572, 1344, 1708, 7572, 16448};
    callee(0xBF681B, {"new", "x x i", 1, Gives::Eax, [=](Cpu& c, Answer& a) {
        const u32 bytes = argument(c, 0), which = m32(sizes)++; const bool mayFail = kMayFail.count(bytes) != 0; a.eax = (which == less && mayFail) || (bytes == 0x3F0 && less % 2) ? 0 : block(bytes == 29088 ? bytes : std::min(bytes, 512u)); }, Pops::None});
    callee(0xBF6989, {"free", "x x i", 1, Gives::Nothing, {}, Pops::None});
    callee(0xBF79F0, {"memset", "x x x x x", 3, Gives::Nothing, [](Cpu& c, Answer&) { memset(&m8(argument(c, 0)), static_cast<int>(argument(c, 1)), argument(c, 2)); }, Pops::None, false});
    callee(0xBD1780, {"GameAllocator_Allocate", "x x i", 1, Gives::Eax, [](Cpu&, Answer& a) { a.eax = 0x90000000u | (a.eax & 0xFFFFFFu); }, Pops::None}); callee(0xBD17A0, {"GameAllocator_Release", "x x i i", 2, Gives::Nothing, {}, Pops::None});
    callee(0xBF9440, {"strstr", "x x i i", 2, Gives::Eax, [](Cpu& c, Answer& a) { const size_t at = textAt(argument(c, 0)).find(textAt(argument(c, 1))); a.eax = at == std::string::npos ? 0 : argument(c, 0) + static_cast<u32>(at); }, Pops::None});
    m32(0xCE2264) = madeUp({"GetCurrentDirectoryA", "x x i o250", 2, Gives::Eax, [](Cpu& c, Answer&) { strcpy(&reinterpret_cast<char&>(m8(argument(c, 1))), "C:\\Games\\Battlestations Pacific"); }});
    callee(0xBF97CB, {"strcat_s", "x x o256 i i", 3, Gives::Nothing, [](Cpu& c, Answer&) { strcat(&reinterpret_cast<char&>(m8(argument(c, 0))), textAt(argument(c, 2)).c_str()); tell(textAt(argument(c, 0))); }, Pops::None});
    for (const auto& [va, name] : std::initializer_list<std::pair<u32, const char*>>{{0x439040, "CaptureModulePath"}, {0x6AD0D0, "InstallObjectHandleResolvers"}, {0x73C3B0, "ProbeHardware"}, {0x73CB10, "MountPackages"},
         {0x738360, "RegisterResourceSearchPaths"}, {0xBBCB40, "WaterRenderer_RegisterTextureSources"}, {0xBB40B0, "CreateGlobalLock"}, {0x4C9C90, "Trace_MessageStub"}, {0x8D88E0, "8D88E0"}, {0x4C14C0, "DiagnosticSink_GetOrCreate"}}) started(va, name);
    for (const auto& [va, name] : std::initializer_list<std::pair<u32, const char*>>{{0x4FC150, "FileStoreFactory"}, {0x736A90, "MpkgProviderFactory"}, {0x736B60, "MpakProviderFactory"}, {0x736C30, "PakArchiveRegistry"},
         {0x5547D0, "InputSettings"}, {0x4C1400, "ResourceManager"}, {0x736DD0, "AnimationChannelsParser"}, {0x736EA0, "BoneParser"}}) started(va, name, thing());
    for (const auto& [va, name] : std::initializer_list<std::pair<u32, const char*>>{{0xBE2900, "AllocationStats"}, {0x737E20, "LifetimeSingleton"}, {0xBECDA0, "Win32Platform"}, {0xBEB2C0, "SaveStorage"}, {0xB32410, "D3D9Renderer"},
         {0xA79230, "StreamedDialogManager"}, {0xA982D0, "InputDeviceManager"}, {0x7364A0, "Singleton 7364A0"}, {0x740840, "DecalSystem"}, {0xAD9AC0, "FoliageSystem"}, {0xB14A10, "RenderResources"}, {0xB3C4C0, "RenderSingleton"},
         {0xAD9F90, "TerrainRenderObject"}, {0xAF1450, "ParticleSystem"}, {0x7366B0, "Singleton 7366B0"}, {0x7367F0, "Singleton 7367F0"}, {0xAF0B10, "FoliageGroupManager"}, {0x73C960, "LocaleTableManager"}, {0x757FE0, "MetricsSystem"},
         {0x7372A0, "FrameHook"}, {0x73CE20, "ParseCommandLine"}, {0x6A7BE0, "LoadDataTables"}, {0x8D8190, "GameSettings_Load"}, {0x73BF80, "ShaderCache_PreloadFromScript"}, {0xA900F0, "InputDeviceTable_ResetSlots"},
         {0x4E5540, "Game_BeginStartupSequence"}}) made(va, name);
    callee(0xBEDFB0, {"FrameClock", "i x", 0, Gives::Eax, [=](Cpu& c, Answer& a) { a.eax = c.ecx; m32(c.ecx) = clockTable; m32(0x1090AB0) = c.ecx; }});
    callee(0xBEDA60, {"VFS_ProviderManager", "i x", 0, Gives::Eax, [](Cpu& c, Answer& a) { a.eax = c.ecx; m32(0x109CEEC) = c.ecx; }});
    for (const auto& [va, name] : std::initializer_list<std::pair<u32, const char*>>{{0xBE0660, "VFS_RegisterProviderFactory"}, {0xBD9230, "SetProviderPolicy"}, {0xBD9F90, "SetCachedLoad"}, {0xB80A50, "RegisterTypeParser"},
         {0xAD71C0, "FoliageSystem_SetEnabled"}}) callee(va, {name, "i x i", 1});
    callee(0xBE1890, {"VFS_MountSystemPath", "i x p8 p8 i i i", 5, Gives::Nothing, [](Cpu& c, Answer&) { tell(gameText(argument(c, 0))); tell(gameText(argument(c, 1))); }});
    callee(0x737C40, {"CreateFileAccessLog", "i x i i", 2, Gives::Nothing, [](Cpu& c, Answer&) { tell(gameText(c.esp + 4)); }});
    callee(0xBE0A30, {"FileBlock_Construct", "i x p8 i", 2, Gives::Eax, [=](Cpu& c, Answer& a) { tell(gameText(argument(c, 0))); a.eax = blockOfTime; }});
    callee(0xA88770, {"SoundSystem", "i x b i i", 3}); callee(0xA40DF0, {"XLiveSystem", "i x i i", 2}); callee(0xA8FE30, {"ShadowDepthTarget", "i x i i", 2}); callee(0xA4D356, {"A4D356", "x x i i", 2});
    callee(0xAF0060, {"TextureAtlas_Load", "i x p8", 1, Gives::Nothing, kTellText}); callee(0xAA09D0, {"SetLanguage", "i x p8", 1, Gives::Nothing, kTellText}); callee(0xAA0D30, {"RegisterTableName", "i x p8", 1, Gives::Nothing, kTellText});
    const u32 language = arena(16); strcpy(&reinterpret_cast<char&>(m8(language)), "english"); callee(0x8D4870, {"GetLanguageName", "i x", 0, Gives::Eax, [=](Cpu&, Answer& a) { a.eax = language; }});
    const auto withEbx = [](Cpu& c, Answer&) { tell(std::to_string(c.ebx)); };                                      // these three read ebx
    callee(0xAA06D0, {"ReloadTables", "i x i", 1, Gives::Nothing, withEbx}); callee(0x73BAE0, {"LoadDefinitions", "x x", 0, Gives::Nothing, withEbx}); callee(0x8D5B50, {"ApplyAll", "i x", 0, Gives::Nothing, withEbx});
    callee(0x4DDB90, {"Game", "i x p8", 1, Gives::Eax, [](Cpu& c, Answer& a) { tell(gameText(argument(c, 0))); a.eax = c.ecx; }});
    callee(0xBE80B0, {"FileStore", "i x", 0, Gives::Eax, [](Cpu& c, Answer& a) { a.eax = c.ecx + 4; }}); callee(0xBE7AB0, {"CacheFromVFS", "i x p8 i", 2, Gives::Nothing, kTellText});
    const u32 application = arena(0x20), line = arena(128); fill(application, 0x20); strcpy(&reinterpret_cast<char&>(m8(line)), kLines[number(std::size(kLines))]);
    both({0x73D410, "Application_Initialize", 2, Pops::All, Gives::Nothing}, application, 0, {0x400000, line});
}

// ---- BECEE0: the window and the device
TWIN(window) {
    heapIsKnown(0x1000); g_told = arena(4);
    const u32 closed = madeUp({"close the old window", "i x", 0, Gives::Nothing}), createDevice = madeUp({"create device", "i x i i i i i i i i i i", 10});
    const u32 platform = arena(0x200), renderer = arena(16), no = madeUp({"a slot not to be called", "x x"}), title = arena(8); fill(platform, 0x200);
    m32(platform) = table({no, no, closed, no}); m32(platform + 0x30) = chance() ? 0 : 0x5550; m32(renderer) = table({no, createDevice, no}); m32(0xF8D394) = renderer; m32(0x108FE88) = 0x74000000;
    setGameText(platform + 4, std::string(number(6), 'o')); setGameText(title, chance(0.2f) ? "" : chance() ? "title" : "Battlestations Pacific");
    const auto import = [](u32 va, Callee f) { m32(va) = madeUp(std::move(f)); };
    const auto handle = [](Cpu&, Answer& a) { a.eax &= 0xFFFFF; };
    const u32 desk[4] = {number(50), number(50), 640 + number(3000), 480 + number(2000)}; const int mode = static_cast<int>(number(3));
    import(0xCE2370, {"LoadCursorA", "x x i i", 2, Gives::Eax}); import(0xCE2300, {"RegisterClassA", "x x p40", 1, Gives::Eax});
    import(0xCE232C, {"AdjustWindowRect", "x x p16 i i", 3, Gives::Eax, [](Cpu& c, Answer&) { const u32 r = argument(c, 0); m32(r) -= 8; m32(r + 4) -= 30; m32(r + 8) += 8; m32(r + 12) += 8; }});
    import(0xCE2304, {"CreateWindowExA", "x x i i i i i i i i i i i i", 12, Gives::Eax, handle}); import(0xCE2328, {"SetWindowLongA", "x x i i i", 3, Gives::Eax});
    import(0xCE2324, {"SetWindowPos", "x x i i i i i i i", 7, Gives::Eax}); import(0xCE2360, {"GetDesktopWindow", "x x", 0, Gives::Eax, handle});
    import(0xCE236C, {"GetClientRect", "x x i o16", 2, Gives::Eax, [=](Cpu& c, Answer&) { for (u32 i = 0; i < 4; ++i) m32(argument(c, 1) + 4 * i) = desk[i]; }});
    import(0xCE2364, {"GetDC", "x x i", 1, Gives::Eax, handle}); import(0xCE2064, {"GetDeviceCaps", "x x i i", 2, Gives::Eax, handle}); import(0xCE2330, {"ReleaseDC", "x x i i", 2, Gives::Eax});
    import(0xCE2320, {"ShowWindow", "x x i i", 2, Gives::Eax}); import(0xCE2340, {"SystemParametersInfoA", "x x i i i i", 4, Gives::Eax});
    callee(0xCE1840, {"show without a border", "x x i", 1}); const bool cached = chance(0.8f);
    callee(0xBF681B, {"new", "x x i", 1, Gives::Eax, [=](Cpu& c, Answer& a) { a.eax = cached ? block(argument(c, 0)) : 0; }, Pops::None});
    callee(0xBEC870, {"RenderEntryCache", "i x", 0}); callee(0xBEC3E0, {"RenderEntryArray_Reallocate", "i x i", 1});
    callee(0xC2DDDC, {"XInput 1", "x x i", 1, Gives::Al, [=](Cpu& c, Answer& a) { m32(argument(c, 0)) = 3; a.eax = mode != 0; }});
    callee(0xC2DDD6, {"XInput 2", "x x i i", 2, Gives::Nothing, [](Cpu& c, Answer&) { for (u32 i = 0; i < 144; ++i) m8(argument(c, 1) + i) = static_cast<u8>(i * 7 + 1); }});
    callee(0xC2DDD0, {"XInput 3", "x x i i i", 3});
    const u32 width = oneOf<u32>({1280, 1280, 1920, 1024, 640}), height = oneOf<u32>({720, 720, 1080, 768, 480});
    both({0xBECEE0, "Win32Platform_CreateWindowAndDevice", 11, Pops::None, Gives::Nothing}, 0, 0,
         {platform, title, oneOf<u32>({0, 1}), number(3), number(100), number(100), width, height, number(5), 0x5000, 0x400000});
}
