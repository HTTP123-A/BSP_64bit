// utf8_widen_test.cpp - own/text/utf8_widen.h: UTF-8 text is decoded, old single-byte text is not changed.
// Run by tools/checks/test_utf8_widen.py (also from player.py's names step). Exit 0 = all cases right.
#include "../../clean/own/text/utf8_widen.h"
#include <cstdio>
#include <initializer_list>
#include <vector>

static int failures = 0;
static void expect(const char* name, const char* bytes, std::initializer_list<unsigned> want) {
    const uint8_t* from = reinterpret_cast<const uint8_t*>(bytes);
    const size_t counted = text::widenText(from, nullptr);
    std::vector<uint16_t> got(counted + 1, 0xFFFF);
    const size_t written = text::widenText(from, got.data());
    bool same = counted == written && written == want.size() && got[written] == 0;
    size_t i = 0;
    for (unsigned w : want) same = same && i < written && got[i++] == w;
    if (!same) {
        ++failures;
        std::printf("FAIL %s: got %zu characters:", name, written);
        for (size_t k = 0; k < written; ++k) std::printf(" %04X", got[k]);
        std::printf("\n");
    }
}

int main() {
    expect("ascii", "plain text", {'p', 'l', 'a', 'i', 'n', ' ', 't', 'e', 'x', 't'});
    expect("empty", "", {});
    expect("curly apostrophe", "we\xE2\x80\x99re", {'w', 'e', '\'', 'r', 'e'});
    expect("quotes, dash, ellipsis", "\xE2\x80\x9Cgo\xE2\x80\x9D \xE2\x80\x94 \xE2\x80\xA6", {'"', 'g', 'o', '"', ' ', '-', ' ', '.', '.', '.'});
    expect("two-byte letter", "caf\xC3\xA9", {'c', 'a', 'f', 0xE9});
    expect("lone latin-1 letter", "caf\xE9", {'c', 'a', 'f', 0xE9});
    expect("lone latin-1 letter then ascii", "\xE9 x", {0xE9, ' ', 'x'});
    expect("lone icon byte", "a\x85" "b", {'a', 0x85, 'b'});
    expect("icon codes in a row", "\x80\x85\x9F", {0x80, 0x85, 0x9F});
    expect("mixed", "caf\xE9 \x85 we\xE2\x80\x99re \xC3\xA9 ok", {'c', 'a', 'f', 0xE9, ' ', 0x85, ' ', 'w', 'e', '\'', 'r', 'e', ' ', 0xE9, ' ', 'o', 'k'});
    expect("four-byte character", "\xF0\x9F\x98\x80", {'?'});
    expect("cut off after lead", "ab\xE2", {'a', 'b', 0xE2});
    expect("cut off after one continuation", "ab\xE2\x80", {'a', 'b', 0xE2, 0x80});
    expect("cut off then ascii", "\xE2\x80" "a", {0xE2, 0x80, 'a'});
    expect("lead then ascii", "\xC3" "x", {0xC3, 'x'});
    expect("overlong two-byte", "\xC0\x80", {0xC0, 0x80});
    expect("overlong three-byte", "\xE0\x80\x80", {0xE0, 0x80, 0x80});
    expect("surrogate", "\xED\xA0\x80", {0xED, 0xA0, 0x80});
    expect("above 10FFFF", "\xF4\x90\x80\x80", {0xF4, 0x90, 0x80, 0x80});
    expect("bad lead FF", "\xFF\xFE", {0xFF, 0xFE});
    expect("continuation byte alone", "\xA9", {0xA9});
    expect("broken sequence then good one", "\xE2\x80\xE2\x80\x99", {0xE2, 0x80, '\''});
    expect("folds: single quotes", "\xE2\x80\x98\xE2\x80\x9A\xE2\x80\xB2", {'\'', '\'', '\''});
    expect("folds: double quotes", "\xE2\x80\x9E\xE2\x80\xB3", {'"', '"'});
    expect("folds: minus sign and en dash", "\xE2\x88\x92\xE2\x80\x93", {'-', '-'});
    expect("fold: no-break space", "a\xC2\xA0" "b", {'a', ' ', 'b'});
    expect("fold: other character above FF", "\xCE\xA9\xE4\xB8\xAD", {'?', '?'});
    expect("latin-1 icon code as UTF-8 stays", "\xC2\x85", {0x85});
    expect("lone A0 byte stays", "\xA0", {0xA0});
    // every valid UTF-8 character: the output is only characters the font draws (<= FF), and nothing is lost (at least one output character each)
    for (uint32_t cp = 0x80; cp <= 0x10FFFF; ++cp) {
        if (cp >= 0xD800 && cp <= 0xDFFF) continue;
        uint8_t b[8] = {}; int n = 0;
        if (cp < 0x800) { b[n++] = 0xC0 | cp >> 6; b[n++] = 0x80 | (cp & 63); }
        else if (cp < 0x10000) { b[n++] = 0xE0 | cp >> 12; b[n++] = 0x80 | (cp >> 6 & 63); b[n++] = 0x80 | (cp & 63); }
        else { b[n++] = 0xF0 | cp >> 18; b[n++] = 0x80 | (cp >> 12 & 63); b[n++] = 0x80 | (cp >> 6 & 63); b[n++] = 0x80 | (cp & 63); }
        uint16_t out[8] = {};
        const size_t k = text::widenText(b, out);
        bool ok = k >= 1 && k <= 3 && out[k] == 0;
        for (size_t i = 0; i < k; ++i) ok = ok && out[i] <= 0xFF;
        if (!ok) { ++failures; std::printf("FAIL code point %X gives a character above FF or none\n", cp); if (failures > 20) break; }
    }
    if (failures) { std::printf("utf8_widen_test: %d case(s) failed\n", failures); return 1; }
    std::printf("utf8_widen_test: all cases right\n");
    return 0;
}
