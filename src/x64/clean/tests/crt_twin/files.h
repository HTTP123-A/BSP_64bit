// files.h - for the cases of files and streams: the files of the small Windows, _write and _chsize as the library's callers see them, a race with another thread.
#pragma once
#include "common.h"
namespace crt_twin {
inline u32 lowFile(u32 file) { return m32(var::crt::lowFileBlocks + 4 * (file >> 5)) + 56 * (file & 31); }
inline std::string content() {
    static const char* const kPieces[] = {"\r\n", "\r\n", "\n", "\r", "ab", "line", "\xC3\xA9", "\xE2\x82\xAC", "\xF0\x9F\x98\x80", "\x1A", "\x80", "\xE2", "x", "\r\r\n"};
    std::string s; const u32 n = oneOf<u32>({0, 1, 2, 5, 30, 30, 200, 3000}), kinds = chance(0.5) ? 6 : 14; for (u32 i = 0; i < n; ++i) s += kPieces[number(kinds)];
    if (chance(0.15)) s += "\x1A"; if (chance(0.15)) s += "\r"; if (chance(0.3)) s = (chance(0.5) ? "\xEF\xBB\xBF" : chance(0.7) ? "\xFF\xFE" : "\xFE\xFF") + s; return s;
}
inline std::string contentWide() { std::string s = "\xFF\xFE"; for (char x : content().substr(0, 600)) { s += x; s += chance(0.97) ? '\0' : '\r'; } if (chance(0.1)) s.pop_back(); return s; }
inline void putFile(const std::string& name, const std::string& s) { windows.files[name].bytes.assign(s.begin(), s.end()); windows.files[name].readOnly = false; }
inline void answerWrites() {
    stub(fn::crt::writeLow, "_write", 3, Pops::None, [](Call& k) -> u32 {
        const u32 n = k.word(2); auto i = windows.open.find(m32(lowFile(k.word(0)))); if (i == windows.open.end() || n > 0x100000) return 0xFFFFFFFF;
        std::vector<u8>& b = windows.files[i->second.name].bytes; const u32 at = i->second.at; if (b.size() < at + n) b.resize(at + n); std::memcpy(b.data() + at, &m8(k.word(1)), n);
        for (u32 x = 0; x < n; ++x) note("written", {m8(k.word(1) + x)});
        if (windows.failures.count("write")) { windows.failures.erase("write"); return chance(0.5) || n < 2 ? 0xFFFFFFFF : (i->second.at += n - 1, n - 1); } i->second.at += n; return n; });
    stub(fn::crt::setLengthUnlocked, "_chsize", 3, Pops::None, [](Call& k) -> u32 { auto i = windows.open.find(m32(lowFile(k.word(0)))); if (i != windows.open.end()) windows.files[i->second.name].bytes.resize(k.word(1)); return chance(0.3) ? 0xFFFFFFFF : 0; });
}
// the n-th entering of a section from now runs f, as if another thread had been there first
inline void race(u32 n, std::function<void()> f) {
    static std::function<void()> work; static u32 at; work = std::move(f); at = windows.calls + n;
    stub(m32(0xCE2218), "Enter", 1, Pops::All, [](Call&) { if (windows.calls++ == at) work(); return 0u; });
}
inline void startFiles() {
    startLibrary(); answerWrites(); word(var::crt::systemPlatform) = oneOf<u32>({1, 1, 2, 2, 2, 2, 2, 2, 2, 0}); word(var::crt::programType) = number(3); word(var::crt::fileMode) = oneOf<u32>({0, 0, 0, 0x4000, 0x8000, 0x10000}); word(var::crt::creationMask) = number(512);
    stub(m32(0xCE21C8), "GetStartupInfo", 1, Pops::All, [](Call& k) { std::memset(&m8(k.word(0)), 0, 0x44); return 0u; }); stub(m32(0xCE20AC), "GetStdHandle", 1, Pops::All, [](Call&) { return oneOf<u32>({0, 0xFFFFFFFF}); });
    compare({0xC0D36C, "startLowFiles"}, {});
}
inline std::string fileName() { return oneOf<std::string>({"a.txt", "a.txt", "b.txt", "w.txt", "locked", "none", "new", "CON", "PIPE", "WRITEONLY"}); }
inline void someFiles() { putFile("a.txt", content()); putFile("b.txt", content()); putFile("w.txt", contentWide()); putFile("CON", content()); putFile("PIPE", content()); putFile("WRITEONLY", content()); putFile("locked", content()); windows.files["locked"].readOnly = true; }
inline void failSome() {
    for (const char* f : {"CreateFile", "CloseHandle", "GetFileType", "ReadFile", "ReadDenied", "ReadBroken", "ReadNoError", "ReadTooMuch", "SetFilePointer", "memory", "MultiByteToWideChar", "section", "write"}) if (chance(0.03)) failNext(f, number(3));
    for (int i = 0; i < 3; ++i) if (chance(0.3)) failNext("ReadShort", number(6));
}
}  // namespace crt_twin
