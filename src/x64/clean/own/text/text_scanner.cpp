// text_scanner.cpp - the scanner that reads its text from a stream, one character at a time (scripts, options, tables). Its numbers: own/menu/text_scanner_read.cpp.
#include "own/text/word_scanner.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace text {
struct TextScanner { WordScanner words; u32 unknown81C[2]; Ref<void> stream; };
static_assert(offsetof(TextScanner, stream) == 0x824);

namespace {
constexpr char kModule[] = "text_text_scanner";
constexpr u32 kStreamRead = 9;

struct Stream {
    static bool read(TextScanner& t, char& to) {
        u32 got = 0;
        callVirtual(t.stream.get(), kStreamRead, {&to, 1, &got});
        return got != 0;
    }
    static const char* blanks() { return global<Ref<char>>(exe::var::text::blanksOfStreams).get(); }
};
Scanning<Stream, TextScanner> scan(TextScanner* t) { return {*t}; }

u8 nextCharacter(TextScanner* t) { return static_cast<u8>(scan(t).advance()); }
char* peekWord(TextScanner* t) { return scan(t).peekWord(); }
void skipBlanks(TextScanner* t) { scan(t).skipBlanks(); }
bool acceptWord(TextScanner* t, const char* keyword) { return scan(t).accept(keyword); }
char* readText(TextScanner* t, u8* ok) { return scan(t).readText(ok); }

x32::Rep rows[] = {
    MENU_ROW(exe::fn::text::nextScannedCharacter, nextCharacter),
    MENU_ROW(exe::fn::mission::peekWord, peekWord),
    MENU_ROW(exe::fn::text::skipScannedBlanks, skipBlanks),
    MENU_ROW(exe::fn::text::acceptScannedWord, acceptWord),
    MENU_ROW(exe::fn::mission::scanText, readText),
};
const bool installed = install(rows);
}  // namespace
}  // namespace text
extern "C" const x32::Fn k3a_00BEE8C0 = game::entryOf<x32::CC_THISCALL, &::text::nextCharacter>(); extern "C" void k3_00BEE8C0(x32::Cpu& c) { k3a_00BEE8C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BEE8E0 = game::entryOf<x32::CC_THISCALL, &::text::peekWord>(); extern "C" void k3_00BEE8E0(x32::Cpu& c) { k3a_00BEE8E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BEEDB0 = game::entryOf<x32::CC_THISCALL, &::text::skipBlanks>(); extern "C" void k3_00BEEDB0(x32::Cpu& c) { k3a_00BEEDB0(c); }   // K3 direct target
