// save_test.cpp - test of the save library (include/save_files.h). Prints "save_test: N checks, M wrong", exit code 0 or 1.
//   save_test.exe [folder] [rounds] [seed]
// folder: every quick / player / game / options.txt / *.json below it must come out byte for byte the same; then damaged variants of
//         each (made in memory) are read. The files are only ever opened for reading. "-" = no folder.
// rounds: damaged variants of each kind per file (folder: 1500, the self-made set: 200)
#include "save_files.h"
#include "save_profile.h"
#include <windows.h>
#include <malloc.h>
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>

// ---- memory: how much is in use, and a way to let the n-th request fail -----------------------------------------------------------
static size_t g_live = 0, g_peak = 0;
static int g_failAt = -1;   // 0 = the next request fails, -1 = never

void* operator new(size_t n) {
    if (g_failAt >= 0 && g_failAt-- == 0) throw std::bad_alloc();
    void* p = malloc(n ? n : 1);
    if (!p) throw std::bad_alloc();
    g_live += _msize(p);
    g_peak = std::max(g_peak, g_live);
    return p;
}
void operator delete(void* p) noexcept {
    if (p) g_live -= _msize(p);
    free(p);
}
void operator delete(void* p, size_t) noexcept { operator delete(p); }

namespace {

using namespace save;
namespace fs = std::filesystem;
using Bytes = std::vector<uint8_t>;
using Type = Value::Type;
using Key = Field::Key;

constexpr size_t MB = 1u << 20;

// ---- checks -----------------------------------------------------------------------------------------------------------------------
uint64_t g_checks = 0, g_wrong = 0;
char g_case[512] = "";                // what runs now: printed with a failure, a crash or a hang
volatile ULONGLONG g_busySince = 0;   // start of the running library call, 0 = none

bool Check(bool ok, const char* what) {
    ++g_checks;
    if (!ok && ++g_wrong <= 40) printf("WRONG: %s [%s]\n", what, g_case);
    return ok;
}
void Case(const std::string& name, const char* step, size_t n = 0) {
    snprintf(g_case, sizeof g_case, "%s, %s %llu", name.c_str(), step, static_cast<unsigned long long>(n));
}

// Runs a library call: it must not throw, not take long and not use more than `limit` bytes at a time
template <class F> bool Run(size_t limit, F call) {
    const size_t before = g_live;
    g_peak = g_live;
    g_busySince = GetTickCount64();
    bool result = false, threw = false;
    try {
        result = call();
    } catch (...) {
        threw = true;
    }
    const ULONGLONG ms = GetTickCount64() - g_busySince;
    g_busySince = 0;
    Check(!threw, "nothing is thrown");
    Check(ms < 30000, "no call takes 30 seconds");
    const size_t used = g_peak - before;
    if (!Check(used <= limit, "memory stays in bounds")) printf("       %zu bytes, limit %zu\n", used, limit);
    return result;
}

DWORD WINAPI Watchdog(void*) {
    for (;;) {
        Sleep(1000);
        const ULONGLONG since = g_busySince;
        if (!since || GetTickCount64() - since < 60000) continue;
        printf("WRONG: hangs [%s]\n", g_case);
        fflush(stdout);
        TerminateProcess(GetCurrentProcess(), 1);
    }
}
#ifndef __SANITIZE_ADDRESS__
LONG WINAPI Crashed(EXCEPTION_POINTERS* e) {
    printf("WRONG: crash %08lX [%s]\n", e->ExceptionRecord->ExceptionCode, g_case);
    fflush(stdout);
    TerminateProcess(GetCurrentProcess(), 1);
    return EXCEPTION_EXECUTE_HANDLER;
}
#endif

// ---- random -----------------------------------------------------------------------------------------------------------------------
struct Random {   // splitmix64: the same numbers in x86 and x64
    uint64_t state;
    uint64_t Next() {
        uint64_t z = state += 0x9E3779B97F4A7C15u;
        z = (z ^ z >> 30) * 0xBF58476D1CE4E5B9u;
        z = (z ^ z >> 27) * 0x94D049BB133111EBu;
        return z ^ z >> 31;
    }
    size_t Below(size_t n) { return n ? size_t(Next() % n) : 0; }
    bool OneIn(size_t n) { return Below(n) == 0; }
};
Random g_random{1};

std::string RandomBytes(size_t most) {
    std::string s(g_random.Below(most + 1), '\0');
    for (char& c : s) c = char(g_random.Next());
    return s;
}
std::string RandomWord(size_t most) {
    std::string s(1 + g_random.Below(most), '\0');
    for (char& c : s) c = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ_"[g_random.Below(53)];
    return s;
}

// ---- damage -----------------------------------------------------------------------------------------------------------------------
Bytes ToBytes(std::string_view s) { return Bytes(s.begin(), s.end()); }
std::string_view View(const Bytes& b) { return {reinterpret_cast<const char*>(b.data()), b.size()}; }

// One to four damages of the kind that fits any content
template <class Container> void Damage(Container& d) {
    using Byte = typename Container::value_type;
    for (size_t n = 1 + g_random.Below(4); n > 0; --n) {
        const size_t at = g_random.Below(d.size() + 1), some = std::min(d.size() - at, g_random.Below(40));
        const auto here = d.begin() + ptrdiff_t(at);
        switch (g_random.Below(6)) {
        case 0:
            if (at < d.size()) d[at] = Byte(uint8_t(d[at]) ^ 1u << g_random.Below(8));
            break;
        case 1:
            if (at < d.size()) d[at] = Byte(g_random.Next());
            break;
        case 2:
            for (size_t i = 0; i < some; ++i) d[at + i] = Byte(g_random.Next());
            break;
        case 3:
            d.erase(here, here + ptrdiff_t(some));
            break;
        case 4: {
            const Container piece(here, here + ptrdiff_t(some));
            d.insert(d.begin() + ptrdiff_t(g_random.Below(d.size() + 1)), piece.begin(), piece.end());
            break;
        }
        default: {
            const std::string noise = RandomBytes(40);
            d.insert(here, noise.begin(), noise.end());
        }
        }
    }
}

// Damage that means something to a text reader
void DamageText(std::string& text) {
    using namespace std::string_view_literals;
    static constexpr std::string_view kPieces[] = {
        "{"sv, "}"sv, "["sv, "]"sv, "\""sv, "'"sv, "\\"sv, "="sv, ","sv, ";"sv, ":"sv, "--"sv, "-"sv, "."sv, "\n"sv, "\r"sv, "\t"sv, "\0"sv,
        "\x1A"sv, "\xEF\xBB\xBF"sv, "nil"sv, "true"sv, "nan"sv, "1e999"sv, "-1e-999"sv, "1e38"sv, "0x10"sv, "99999999999999999999999999"sv,
        "-2147483649"sv, "9223372036854775808"sv, "0.00000049999999999999999999"sv, "\\999"sv, "\\1"sv, "{{{{{{{{"sv, "[[[["sv, "= {}, "sv,
        "Language "sv, "Resolution 1"sv};
    for (size_t n = 1 + g_random.Below(3); n > 0; --n) {
        if (g_random.OneIn(3)) {
            Damage(text);
        } else {
            const std::string_view piece = kPieces[g_random.Below(std::size(kPieces))];
            text.replace(g_random.Below(text.size() + 1), g_random.OneIn(2) ? piece.size() : 0, piece);
        }
    }
}

// ---- the archive format once more, written here from the notes about the exe ------------------------------------------------------
constexpr uint8_t kMaskHere[6] = {0xC7, 0x04, 0x0F, 0x48, 0xFE, 0x4C};

uint32_t BlockLength(const Bytes& f, size_t at) {
    uint32_t v = 0;
    for (size_t i = 0; i < 4; ++i) v |= uint32_t(f[at + i] ^ kMaskHere[i]) << (8 * i);
    return v;
}
void SetBlockLength(Bytes& f, size_t at, uint32_t v) {
    for (size_t i = 0; i < 4; ++i) f[at + i] = uint8_t(v >> (8 * i)) ^ kMaskHere[i];
}
// Start of every block, and the end of the last one. Empty = not such a file
std::vector<size_t> BlockStarts(const Bytes& f) {
    std::vector<size_t> starts{0};
    while (starts.back() < f.size()) {
        const size_t at = starts.back();
        if (f.size() - at < 6 || BlockLength(f, at) > f.size() - at - 4) return {};
        starts.push_back(at + 4 + BlockLength(f, at));
    }
    return starts;
}
// One block that holds the text uncompressed (zlib "stored"), so it needs no zlib here
Bytes StoredBlock(std::string_view text) {
    Bytes z{0x78, 0x01};
    uint32_t a = 1, b = 0;   // adler32
    for (const char c : text) {
        a = (a + uint8_t(c)) % 65521;
        b = (b + a) % 65521;
    }
    do {
        const size_t part = std::min<size_t>(text.size(), 65535);
        const uint8_t head[5] = {uint8_t(part == text.size()), uint8_t(part), uint8_t(part >> 8), uint8_t(~part), uint8_t(~part >> 8)};
        z.insert(z.end(), head, head + 5);
        z.insert(z.end(), text.begin(), text.begin() + ptrdiff_t(part));
        text.remove_prefix(part);
    } while (!text.empty());
    for (const uint32_t v : {b >> 8, b, a >> 8, a}) z.push_back(uint8_t(v));
    Bytes f(4);
    SetBlockLength(f, 0, uint32_t(z.size()));
    z[0] ^= kMaskHere[4];
    z[1] ^= kMaskHere[5];
    f.insert(f.end(), z.begin(), z.end());
    return f;
}

// ---- comparing --------------------------------------------------------------------------------------------------------------------
bool Same(const LuaText& a, const LuaText& b) { return a.globals == b.globals; }
bool Same(const FlatJson& a, const FlatJson& b) {
    const auto same = [](const FlatJson::Item& x, const FlatJson::Item& y) {
        return x.name == y.name && x.list == y.list && x.numbers == y.numbers;
    };
    return std::equal(a.items.begin(), a.items.end(), b.items.begin(), b.items.end(), same);
}
// The exe writes a key without escapes and line ends as they are, so a key with \ or " and any text with a line end does not read back.
// The library does the same on purpose
bool ReadsBack(const Value& v) {
    if (v.text.find_first_of("\r\n") != std::string::npos) return false;
    return std::all_of(v.fields.begin(), v.fields.end(), [](const Field& f) {
        return f.name.find_first_of("\\\"\r\n") == std::string::npos && ReadsBack(f.value);
    });
}
bool ReadsBack(const LuaText& d) {
    return std::all_of(d.globals.begin(), d.globals.end(), [](const auto& g) { return ReadsBack(g.second); });
}

// ---- one file: whole, then damaged ------------------------------------------------------------------------------------------------
enum class Format { Archive, Options, Json };
struct Sample { std::string name; Format format; Bytes data; };

FileKind KindOf(Format f) { return f == Format::Options ? FileKind::Options : FileKind::Player; }
size_t Limit(size_t textSize) { return 4 * MB + 100 * textSize; }

// Whatever can be read must also survive being written: the second writing gives the same text as the first
void ReadTyped(const std::string& text) {
    for (const FileKind k : {FileKind::Quick, FileKind::Player, FileKind::Game}) {
        std::string once, twice, about, err, err2;
        LuaText doc;
        if (!RebuildTyped(k, text, once, about, err)) { Check(!err.empty() && once.empty(), "a refused content gives a reason"); continue; }
        if (ParseLua(once, doc, err2) && ReadsBack(doc))
            Check(RebuildTyped(k, once, twice, about, err) && twice == once, "typed: write(read(write)) == write");
    }
}
bool ReadLuaText(const std::string& text, std::string& written) {
    LuaText doc, again;
    std::string err;
    if (!Run(Limit(text.size()), [&] { return ParseLua(text, doc, err); })) {
        Check(!err.empty() && doc.globals.empty(), "a refused Lua text gives a reason and no content");
        return false;
    }
    ReadTyped(text);
    written = WriteLua(doc);
    if (ReadsBack(doc)) Check(ParseLua(written, again, err) && WriteLua(again) == written, "Lua: write(read(write)) == write");
    return true;
}
bool ReadJsonText(const std::string& text) {
    FlatJson doc, again;
    std::string err;
    if (!Run(Limit(text.size()), [&] { return ParseFlatJson(text, doc, err); })) {
        Check(!err.empty() && doc.items.empty(), "a refused json gives a reason and no content");
        return false;
    }
    Check(ParseFlatJson(WriteFlatJson(doc), again, err) && Same(doc, again), "json: read(write) is the same");
    return true;
}
bool ReadArchiveOrOptions(Format format, const Bytes& data, size_t textSize) {
    Rebuilt r;
    std::string err;
    const Bytes exact(data);   // no spare room behind the end, so the address sanitizer sees a read beyond it
    if (!Run(Limit(textSize + data.size()), [&] { return Rebuild(KindOf(format), exact.data(), exact.size(), r, err); })) {
        Check(!err.empty(), "a refused file gives a reason");
        return false;
    }
    Check(r.same == (r.file == data), "Rebuild: `same` is true for the same bytes only");
    Check(!r.file.empty(), "Rebuild: never an empty file");
    return true;
}
bool ReadAny(Format format, const Bytes& data, size_t textSize) {
    return format == Format::Json ? ReadJsonText(std::string(View(data))) : ReadArchiveOrOptions(format, data, textSize);
}

void DamageBlockLength(Bytes& d, const std::vector<size_t>& starts) {
    const size_t at = starts[g_random.Below(starts.size() - 1)];
    const uint32_t good = BlockLength(d, at);
    const uint32_t lengths[] = {0, 1, 2, good - 1, good + 1, uint32_t(d.size()), 0x7FFFFFFF, 0x80000000, 0xFFFFFFFC, 0xFFFFFFFF,
                                uint32_t(g_random.Next())};
    SetBlockLength(d, at, lengths[g_random.Below(std::size(lengths))]);
}

void TestFile(const Sample& s, size_t rounds) {
    Case(s.name, "whole file");
    std::string text(View(s.data)), err;
    std::vector<size_t> starts;   // of the blocks
    if (s.format == Format::Json) {
        FlatJson doc;
        if (!Check(ParseFlatJson(text, doc, err) && WriteFlatJson(doc) == text, "the file comes out the same")) return;
    } else {
        Rebuilt r;
        if (!Check(Rebuild(KindOf(s.format), s.data.data(), s.data.size(), r, err), "the file can be read")) {
            printf("       %s\n", err.c_str());
            return;
        }
        if (!Check(r.same && r.file == s.data, "the file comes out the same")) return;
        text = r.text;
        if (s.format == Format::Archive) {
            starts = BlockStarts(s.data);
            if (!Check(starts.size() == r.blocks + 1u && r.blocks == (text.size() + kBlockBytes - 1) / kBlockBytes, "the number of blocks")) return;
        }
    }

    // cut: at every length of a small file, at some of a big one
    const bool every = s.data.size() <= std::max<size_t>(rounds, 4096);
    for (size_t i = 0, n = every ? s.data.size() : rounds; i < n; ++i) {
        const size_t size = every ? i : g_random.Below(s.data.size());
        Case(s.name, "cut at", size);
        const bool read = ReadAny(s.format, Bytes(s.data.begin(), s.data.begin() + ptrdiff_t(size)), text.size());
        const bool border = size != 0 && std::find(starts.begin(), starts.end(), size) != starts.end();
        if (s.format != Format::Options && !border) Check(!read, "a cut file is refused");
    }
    // the file itself damaged
    for (size_t i = 0; i < rounds; ++i) {
        Case(s.name, "damage", i);
        Bytes d = s.data;
        if (s.format == Format::Archive && g_random.OneIn(3)) DamageBlockLength(d, starts);
        else Damage(d);
        ReadAny(s.format, d, text.size());
    }
    // the decoded text damaged; every 8th also goes through the archive
    for (size_t i = 0; i < rounds; ++i) {
        Case(s.name, "text damage", i);
        std::string d = text;
        DamageText(d);
        if (s.format != Format::Archive) {
            ReadAny(s.format, ToBytes(d), 0);
            continue;
        }
        std::string written;
        const bool read = ReadLuaText(d, written);
        if (i % 8) continue;
        Bytes file;
        Check(EncodeArchive(d, file, err), "a damaged text can be packed");
        Check(ReadArchiveOrOptions(s.format, file, d.size()) == (read && !written.empty()), "packed and plain text are judged alike");
    }
}

// ---- self-made content ------------------------------------------------------------------------------------------------------------
Value RandomValue(int depth) {
    Value v;
    switch (g_random.Below(depth > 0 ? 6 : 4)) {
    case 0: v.type = Type::Bool; v.flag = g_random.OneIn(2); break;
    case 1: v.type = Type::Int; v.integer = int32_t(g_random.OneIn(3) ? g_random.Next() : g_random.Below(100)); break;
    case 2: v.type = Type::Float; v.number = (double(g_random.Below(1u << 24)) - (1 << 23)) / 64; break;   // six places show all of it
    case 3:
        v.type = Type::String;
        v.text = g_random.OneIn(2) ? RandomWord(20) : RandomBytes(30);
        for (char& c : v.text) c = c == '\r' || c == '\n' ? ' ' : c;   // see ReadsBack
        break;
    default:
        v.type = Type::Table;
        for (size_t n = g_random.Below(9); n > 0; --n) {
            Field& f = v.fields.emplace_back();
            f.kind = Key(g_random.Below(3));
            if (f.kind == Key::Name) f.name = RandomWord(20);
            if (f.kind == Key::Index) f.index = int32_t(g_random.OneIn(4) ? g_random.Next() : g_random.Below(50));
            if (f.kind == Key::Number) f.number = double(g_random.Below(1000)) / 4;
            f.value = RandomValue(depth - 1);
        }
    }
    return v;
}
LuaText RandomLua(size_t globals, int depth) {
    LuaText d;
    while (globals-- > 0) d.globals.emplace_back(RandomWord(12), RandomValue(depth));
    return d;
}
OptionsTxt RandomOptions() {   // values the game can write
    OptionsTxt o;
    o.language = "x" + RandomWord(15);   // never the name of a key
    for (int OptionsTxt::*yesNo : {&OptionsTxt::fullscreen, &OptionsTxt::vsync, &OptionsTxt::clouds, &OptionsTxt::foliage, &OptionsTxt::shadow,
                                   &OptionsTxt::reflection, &OptionsTxt::soundEnabled, &OptionsTxt::firewall, &OptionsTxt::hardwareReported})
        o.*yesNo = int(g_random.Below(2));
    for (int OptionsTxt::*number : {&OptionsTxt::shaderModel, &OptionsTxt::antialias, &OptionsTxt::textureDetail, &OptionsTxt::objectDetail})
        o.*number = int(g_random.Below(17));
    o.width = int(g_random.Below(16385));
    o.height = int(g_random.Below(16385));
    return o;
}
FlatJson RandomJson() {
    FlatJson j;
    for (size_t n = g_random.Below(20); n > 0; --n) {
        FlatJson::Item& item = j.items.emplace_back();
        for (const char c : RandomBytes(15))
            if (uint8_t(c) >= 32) item.name += c;
        item.list = g_random.OneIn(2);
        for (size_t k = item.list ? g_random.Below(6) : 1; k > 0; --k)
            item.numbers.push_back(int64_t(g_random.OneIn(3) ? g_random.Next() : g_random.Below(1000)));
    }
    return j;
}

void TestRoundTrips(size_t rounds) {
    std::string err, text;
    Bytes file;
    for (size_t i = 0; i < rounds; ++i) {
        Case("round trip", "number", i);
        const LuaText lua = RandomLua(g_random.Below(5), 5);
        LuaText lua2;
        Check(ParseLua(WriteLua(lua), lua2, err) && Same(lua, lua2), "Lua: read(write) is the same");
        const OptionsTxt options = RandomOptions();
        OptionsTxt options2;
        Check(ParseOptionsTxt(WriteOptionsTxt(options), options2, err) && options == options2, "options.txt: read(write) is the same");
        const FlatJson json = RandomJson();
        FlatJson json2;
        Check(ParseFlatJson(WriteFlatJson(json), json2, err) && Same(json, json2), "json: read(write) is the same");
    }
    for (const size_t size : {size_t(1), size_t(3000), kBlockBytes - 1, kBlockBytes, kBlockBytes + 1, 3 * kBlockBytes, 3 * kBlockBytes + 77}) {
        Case("archive", "text size", size);
        std::string big(size, '\0');
        for (char& c : big) c = char(g_random.OneIn(2) ? g_random.Next() : 7);
        ArchiveInfo info;
        Check(EncodeArchive(big, file, err) && DecodeArchive(file.data(), file.size(), text, err, &info) && text == big, "read(write) is the same");
        Check(!info.plain && info.blocks == (size + kBlockBytes - 1) / kBlockBytes && BlockStarts(file).size() == info.blocks + 1u, "blocks of 64 KB");
    }
}

// Every float32 is written as %f, a half rounded away from zero (the exe's old C library); today's printf differs in exact halves only
void TestFloats(size_t count) {
    for (size_t i = 0; i < count; ++i) {
        const uint32_t bits = uint32_t(g_random.Next());
        float f = 0;
        memcpy(&f, &bits, sizeof f);
        if (g_random.OneIn(2)) f = float(int(g_random.Below(2000001)) - 1000000) / 128;   // many halves
        if (!std::isfinite(f)) continue;
        LuaText doc, again;
        doc.globals.emplace_back("f", Value());
        doc.globals[0].second.type = Type::Float;
        doc.globals[0].second.number = f;
        const std::string text = WriteLua(doc);
        snprintf(g_case, sizeof g_case, "float %.9g -> %s", double(f), text.substr(0, 60).c_str());
        std::string err;
        if (!Check(ParseLua(text, again, err) && WriteLua(again) == text, "float: write(read(write)) == write")) continue;
        if (std::fabs(f) >= 1e9f) {
            Check(float(again.globals[0].second.number) == f, "float: a big number keeps its value");
            continue;
        }
        char today[64];
        snprintf(today, sizeof today, "f = %f\n", double(f));
        const double size = std::fabs(double(f));
        const bool half = std::fmod(size * 2e6, 2.0) == 1.0;   // exact: 24 + 14 bits
        Check(text == today || (half && std::fabs(std::atof(text.c_str() + 4)) > size), "float: six places, halves up");
    }
}

// ---- contents written down by hand ------------------------------------------------------------------------------------------------
void TestKnownArchive() {
    Case("known", "archive");
    std::string text, err;
    const uint8_t start[] = {0xD6, 0x04, 0x0F, 0x48, 0x86, 0x4D, 0x01, 0x06, 0x00, 0xF9, 0xFF, 'X', ' ', '=', ' ', '5', '\n'};
    const Bytes one = StoredBlock("X = 5\n");
    Check(one.size() == sizeof start + 4 && memcmp(one.data(), start, sizeof start) == 0, "the test's own block");
    Check(DecodeArchive(one.data(), one.size(), text, err) && text == "X = 5\n", "a block made by hand");
    Bytes file;
    Check(EncodeArchive("X = 5\n", file, err) && file.size() > 6 && BlockLength(file, 0) == file.size() - 4, "the masked length");
    Check(file.size() > 6 && (file[4] ^ 0xFE) == 0x78 && (file[5] ^ 0x4C) == 0x9C, "the masked zlib header (level 6)");
    ArchiveInfo info;
    for (const std::string_view plain : {"Options = {}", "pLAYER = 1", "BSP_Chk_Save = {}", "Save = 1"})
        Check(DecodeArchive(plain.data(), plain.size(), text, err, &info) && info.plain && text == plain, "plain text is taken as it is");
    Check(EncodeArchive("", file, err) && file.empty(), "an empty text is an empty file");
    for (const size_t size : {0, 100}) Check(!DecodeArchive(nullptr, size, text, err) && !err.empty(), "no data: refused");
    Check(!DecodeArchive("Save", 4, text, err) && text.empty(), "too short: refused");

    Case("known", "Rebuild");
    Rebuilt r;
    for (const FileKind k : {FileKind::Quick, FileKind::Player, FileKind::Game, FileKind::Options})
        for (const size_t size : {size_t(6), WriteOptionsTxt(OptionsTxt{}).size()})
            Check(!Run(MB, [&] { return Rebuild(k, nullptr, size, r, err); }) && !err.empty(), "no data: refused");
    const std::string nothing = "-- only a comment";
    Check(EncodeArchive(nothing, file, err) && !Rebuild(FileKind::Player, file.data(), file.size(), r, err), "a text without content: refused");
}

void TestKnownLua() {
    Case("known", "Lua");
    std::string err;
    LuaText doc;
    const std::string text =
        "T = {\n\t[\"a\"] = 1,\n\t[2] = {\n\t\t[\"s\"] = \"q\\\"b\\\\\",\n\t},\n\t[0.500000] = true,\n\t[\"f\"] = -0.007813,\n"
        "\t[\"e\"] = {\n\t},\n}\nN = -5\n";
    Check(ParseLua(text, doc, err) && WriteLua(doc) == text, "the layout of the exe");
    const Value *t = doc.Global("T"), *n = doc.Global("N");
    if (Check(t && n && t->Find("a") && t->Find(2) && t->Find(2)->Find("s"), "Find finds"))
        Check(t->Find("a")->integer == 1 && t->Find(2)->Find("s")->text == "q\"b\\" && n->integer == -5, "the right values");
    Check(t && !t->Find("x") && !t->Find(3) && !doc.Global("X"), "Find does not find what is not there");

    Check(ParseLua("-- note\na = {1, 'x'; nil, b = false,} a = {7,[2.0]=8} -- end", doc, err) && doc.globals.size() == 2, "lists and comments");
    const Value* a = doc.Global("a");   // the last one counts
    Check(a && a->Find(1) && a->Find(1)->integer == 7 && a->Find(2) && a->Find(2)->integer == 8, "[2.0] is [2]");
    Check(ParseLua("a = 'x\\\ny\\nz\\065\\t'", doc, err) && doc.globals[0].second.text == "x\ny\nzA\t", "escapes");
    for (const char* bad : {"a", "a =", "a = {", "a = \"x", "a = \"x\\", "a = \"\\999\"", "a = \"x\ny\"", "a = \"x\ry\"", "a = f()", "a = {[nil]=1}",
                            "a = {[{}]=1}", "a = 1e999", "a = -", "a = 0x10", "a = 1 = 2", "= 1", "a = {1 2}", "a = }", "a = 1#", "a = [[x]]", "os.exit()"})
        if (!Check(!ParseLua(bad, doc, err) && !err.empty() && doc.globals.empty(), "refused")) printf("       %s\n", bad);
}

// A mission record and a checkpoint with everything in them, spelled out: field names, order and what is left out
void TestKnownTyped() {
    Case("known", "typed");
    std::string again, about, err;
    const std::string record =
        "\t\t\t\t[\"sum\"] = {\n\t\t\t\t\t[\"play_time\"] = 12.500000,\n\t\t\t\t\t[\"mission_completed\"] = 2,\n\t\t\t\t\t[\"ranking\"] = 3,\n\t\t\t\t\t[\"completion_time\"] = 9.250000,\n"
        "\t\t\t\t\t[\"difficulty\"] = 1,\n\t\t\t\t\t[\"TotalScores\"] = {\n\t\t\t\t\t\t[0] = {\n\t\t\t\t\t\t\t[\"completed\"] = 1,\n\t\t\t\t\t\t\t[\"score\"] = 10,\n\t\t\t\t\t\t},\n"
        "\t\t\t\t\t\t[1] = {\n\t\t\t\t\t\t\t[\"completed\"] = 0,\n\t\t\t\t\t\t\t[\"score\"] = 20,\n\t\t\t\t\t\t},\n\t\t\t\t\t\t[2] = {\n\t\t\t\t\t\t\t[\"completed\"] = 1,\n\t\t\t\t\t\t\t[\"score\"] = 30,\n\t\t\t\t\t\t},\n"
        "\t\t\t\t\t\t[\"winnerMode\"] = 1,\n\t\t\t\t\t},\n";
    PlayerProfile p;
    MissionRecord r;
    r.playTime = 12.5f; r.completed = 2; r.ranking = 3; r.completionTime = 9.25f; r.difficulty = 1; r.winnerMode = 1; r.usedSlot = 4;
    r.totals = {PartyTotal{1, 10}, PartyTotal{0, 20}, PartyTotal{1, 30}};
    r.playerKills = {{"ENEMY", {{"cruiser", {{"fighter", 2}}}}}};
    r.alliedPrimary = {{"obj1", {"", 100}}};
    r.checkpoint = CheckpointUse{1, 2, 3, 4};
    p.missions = {{"usn_01", {r, 5}}};
    const std::string text = WriteLua(WritePlayer(p));
    Check(text.find(record) != std::string::npos, "a mission record begins as the exe writes it");
    for (const char* piece : {"\t[\"map_usage\"] = 0.000000,\n\t\t\t\t\t[\"usedSlot\"] = 4,\n\t\t\t\t\t[\"ChackPointData\"] = {\n", "[\"player_kills\"] = {\n\t\t\t\t\t\t\t[\"ENEMY\"] = {\n\t\t\t\t\t\t\t\t[\"cruiser\"] = {\n\t\t\t\t\t\t\t\t\t[\"fighter\"] = 2,\n",
                              "[\"allied_primary_objectives\"] = {\n\t\t\t\t\t\t\t[\"obj1\"] = {\n\t\t\t\t\t\t\t\t[\"\"] = 100,\n", "[\"RANK\"] = 1,\n", "[\"Version\"] = 2,\n"})
        Check(text.find(piece) != std::string::npos, "a piece of the player file");
    Check(RebuildTyped(FileKind::Player, text, again, about, err) && again == text && about == "1 missions, 0 unlocks and medals, 1 achievements", "player: read and written");
    for (int rank : {0, 1}) {
        p.missions[0].second.sum.ranking = rank;
        Check((WriteLua(WritePlayer(p)).find("\"ranking\"") != std::string::npos) == (rank != 0), "only a ranking of 0 is left out");
    }
    p.missions[0].second.sum.completed = 0;
    Check(WriteLua(WritePlayer(p)).find("ranking") == std::string::npos, "a mission never completed has no ranking");

    const std::string game = "BSP_Chk_Save = {\n\t[\"usn_01\"] = {\n\t\t[\"__difficulty\"] = 1,\n\t\t[\"__unlockFrom\"] = -1,\n\t\t[\"__unlockTo\"] = 3,\n\t\t[\"__unlockName\"] = \"x\",\n\t\t[\"__playTime\"] = 61.500000,\n"
                             "\t\t[\"Ships\"] = {\n\t\t\t[1] = \"a\",\n\t\t\t[2] = true,\n\t\t},\n\t},\n}\n";
    LuaText doc;
    Checkpoints c;
    Check(ParseLua(game, doc, err) && ReadGame(doc, c, err) && c.size() == 1 && c[0].second.unlockTo == 3 && c[0].second.playTime == 61.5f && c[0].second.data.Find("Ships"), "checkpoint: read");
    Check(RebuildTyped(FileKind::Game, game, again, about, err) && again == game, "checkpoint: read and written");
    Check(RebuildTyped(FileKind::Player, "PlayerProfile = {\n\t[\"Surprise\"] = 1,\n}\n", again, about, err) && again.find("Surprise") == std::string::npos, "an unknown value is dropped");
    Check(!RebuildTyped(FileKind::Quick, game, again, about, err) && !err.empty(), "another file is refused");
}

void TestKnownJson() {
    Case("known", "json");
    std::string err;
    FlatJson j;
    Check(ParseFlatJson(" { \"a\" : -3 , \"b\\\"\\\\\" : [ ] , \"c\":[1,9223372036854775807]}\r\n", j, err) &&
          WriteFlatJson(j) == "{\"a\":-3,\"b\\\"\\\\\":[],\"c\":[1,9223372036854775807]}", "read and written");
    for (const char* bad : {"", "{", "[]", "{}{}", "{\"a\"}", "{\"a\":}", "{\"a\":1.5}", "{\"a\":[[1]]}", "{\"a\":{}}", "{\"a\":1,}", "{\"a\":[1}", "{\"a",
                            "{\"a\":9223372036854775808}", "{\"a\":\"b\"}", "{a:1}"})
        if (!Check(!ParseFlatJson(bad, j, err) && !err.empty() && j.items.empty(), "refused")) printf("       %s\n", bad);
}

void TestKnownOptions() {
    Case("known", "options.txt");
    std::string err;
    OptionsTxt o;
    const std::string text =
        "Language german\r\nFullscreen 1\r\nResolution 1920 1080\r\nVsync 1\r\nShaderModel 2\r\nAntialias 8\r\nClouds 1\r\nFoliage 1\r\nShadow 1\r\n"
        "Reflection 0\r\nTextureDetail 2\r\nObjectDetail 1\r\nSoundEnabled 1\r\nFirewall 0\r\nHardwareReported 1\r\n";
    Check(ParseOptionsTxt(text, o, err) && WriteOptionsTxt(o) == text, "read and written");
    Check(o.language == "german" && o.width == 1920 && o.height == 1080 && o.antialias == 8 && o.reflection == 0, "the right values");
    // every line alone: it reaches its own field, and only that line of the text changes
    const struct { const char* key; int OptionsTxt::*field; } lines[] = {
        {"Fullscreen", &OptionsTxt::fullscreen}, {"Vsync", &OptionsTxt::vsync}, {"ShaderModel", &OptionsTxt::shaderModel}, {"Antialias", &OptionsTxt::antialias},
        {"Clouds", &OptionsTxt::clouds}, {"Foliage", &OptionsTxt::foliage}, {"Shadow", &OptionsTxt::shadow}, {"Reflection", &OptionsTxt::reflection},
        {"TextureDetail", &OptionsTxt::textureDetail}, {"ObjectDetail", &OptionsTxt::objectDetail}, {"SoundEnabled", &OptionsTxt::soundEnabled},
        {"Firewall", &OptionsTxt::firewall}, {"HardwareReported", &OptionsTxt::hardwareReported}};
    const std::string start = WriteOptionsTxt(OptionsTxt{});
    for (const auto& line : lines) {
        const int old = OptionsTxt{}.*line.field, other = old == 0 ? 1 : 0;
        const std::string key = std::string(line.key) + " ";
        std::string want = start;
        want.replace(want.find(key) + key.size(), 1, std::to_string(other));
        if (!Check(ParseOptionsTxt(key + std::to_string(other), o, err) && o.*line.field == other && WriteOptionsTxt(o) == want, "a line reaches its own field")) printf("       %s\n", line.key);
    }
}

void TestFitOptions() {
    Case("known", "options and the graphics card");
    CardLimits card;
    card.resolutions = {{640, 480}, {800, 600}, {1920, 1080}};
    card.antialias = {0, 2, 4, 8};
    card.languages = {"english", "german"};
    card.shaderCeiling = 3;
    card.maxTexture = 4096;
    OptionsTxt o;
    GameSettings s;
    o.language = "GERMAN"; o.width = 1920; o.height = 1080; o.shaderModel = 2; o.antialias = 4; o.resolutionRead = o.shadowRead = true;
    Check(FitOptions(o, card, s) && s.language == 1 && s.width == 1920 && s.resolutionIndex == 2 && s.shaderModel == 2 && s.antialias == 4 && s.antialiasIndex == 2 &&
          s.shadow && s.shadowSecond && !s.weakCard, "all on offer");
    o.language = "klingon"; o.height = 1081; o.shaderModel = 9; o.antialias = 3;
    Check(FitOptions(o, card, s) && s.language == 0 && s.width == 640 && s.height == 480 && s.resolutionIndex == 0 && s.shaderModel == 3 && s.antialias == 0 && s.antialiasIndex == 0, "nothing on offer");
    card.resolutions.clear(); card.languages.clear(); card.maxTexture = 511;
    Check(FitOptions(o, card, s) && s.resolutionIndex == -1 && s.language == 0 && s.weakCard && !s.shadow && !s.shadowSecond, "a weak card, empty lists");
    card.antialias.clear();
    Check(!FitOptions(o, card, s), "no antialias list is refused");
}

void SetTime(const fs::path& p, uint64_t t) {
    const HANDLE h = CreateFileW(p.c_str(), FILE_WRITE_ATTRIBUTES, 7, nullptr, OPEN_ALWAYS, 0, nullptr);
    const FILETIME f{DWORD(t), DWORD(t >> 32)};
    Check(SetFileTime(h, nullptr, nullptr, &f), "the test sets a time");
    CloseHandle(h);
}
void TestSlots() {
    Case("slots", "newest, stamp, clear");
    const fs::path root = fs::temp_directory_path() / ("bsp_slots_" + std::to_string(GetCurrentProcessId())), save = root / "save";
    std::wstring name;
    std::string err;
    Check(!NewestSlot(save, name), "no folder, no slot");
    for (const wchar_t* slot : {L"a", L"b", L"c", L"d", L"\x4E2D"}) fs::create_directories(save / slot);
    Check(!NewestSlot(save, name) && name.empty(), "no marker, no slot");
    const uint64_t t = 134000000000000000ull;
    SetTime(save / kMarkerName, t + 90);                       // a marker beside the slots is no slot
    SetTime(save / "a" / kMarkerName, t);
    SetTime(save / "b" / kMarkerName, t + 5);
    SetTime(save / "c" / kMarkerName, t + 5);
    fs::create_directories(save / "d" / kMarkerName);          // a folder of that name is no marker
    Check(NewestSlot(save, name) && name == L"b", "the newest, the first of two equal ones");
    Check(StampMarker(save / "a" / kMarkerName, err) && NewestSlot(save, name) && name == L"a", "a stamp makes it the newest");
    Check(StampMarker(save / L"\x4E2D" / kMarkerName, err) && FileThere(save / L"\x4E2D" / kMarkerName), "a stamp makes the file");
    Check(ClearMarker(save / L"\x4E2D" / kMarkerName, err) && ClearMarker(save / L"\x4E2D" / kMarkerName, err) && NewestSlot(save, name) && name == L"a", "cleared, also twice");
    Check(!StampMarker(save / "nowhere" / kMarkerName, err) && !err.empty(), "no folder, no marker");
    Check(!ClearMarker(save / "d" / kMarkerName, err) || !FileThere(save / "d" / kMarkerName), "a folder is not a marker");
    const HANDLE held = CreateFileW((save / "a" / kMarkerName).c_str(), GENERIC_WRITE, 0, nullptr, OPEN_EXISTING, 0, nullptr);
    Check(FileThere(save / "a" / kMarkerName) && NewestSlot(save, name) && name == L"a", "a file held open is still there");
    Check(!ClearMarker(save / "a" / kMarkerName, err), "a file held open is not cleared");
    CloseHandle(held);
    std::error_code ec;
    fs::remove_all(root, ec);
}

// ---- contents made to hurt: deep, endless, huge ----------------------------------------------------------------------------------
std::string Repeat(std::string_view piece, size_t times) {
    std::string s;
    s.reserve(piece.size() * times);
    while (times-- > 0) s += piece;
    return s;
}

void TestHostileTexts() {
    std::string err;
    LuaText doc;
    const auto refuse = [&](const char* name, const std::string& s, size_t limit) {
        Case("hostile Lua", name);
        Check(!Run(limit, [&] { return ParseLua(s, doc, err); }) && !err.empty() && doc.globals.empty(), "refused");
    };
    refuse("deep tables", "a = " + Repeat("{", MB), MB);
    refuse("deep tables, closed", "a = " + Repeat("{", 100000) + Repeat("}", 100000), MB);
    refuse("deep keys", "a = " + Repeat("{[", MB), MB);
    refuse("deep named tables", "a = " + Repeat("{a=", MB), MB);
    refuse("endless string", "a = \"" + std::string(10 * MB, 'x'), 40 * MB);
    refuse("endless number", "a = " + std::string(10 * MB, '9'), MB);
    refuse("endless fraction", "a = 1." + std::string(MB, '0') + "x", MB);
    refuse("NUL behind the text", std::string("a = 1\n\0", 7), MB);
    refuse("too many values", "a = {" + Repeat("0,", 1100000) + "}", 500 * MB);
    refuse("too many globals", Repeat("a=0 ", 1100000), 500 * MB);
    Case("hostile Lua", "readable");
    Check(ParseLua("a = " + Repeat("{", 60) + Repeat("}", 60), doc, err), "60 tables in each other");
    Check(ParseLua("a = \"" + std::string(200000, '\0') + "\"", doc, err) && doc.Global("a")->text.size() == 200000, "a long string of NUL");
    Check(ParseLua("-- " + std::string(MB, '-'), doc, err) && doc.globals.empty(), "one long comment");

    Case("hostile Lua", "writing 2000 tables in each other");
    Value deep;
    deep.type = Type::Table;
    for (int i = 0; i < 2000; ++i) {
        Value outer;
        outer.type = Type::Table;
        outer.fields.emplace_back().value = std::move(deep);
        deep = std::move(outer);
    }
    LuaText deepDoc;
    deepDoc.globals.emplace_back("a", std::move(deep));
    Check(Run(64 * MB, [&] { return WriteLua(deepDoc).size() > 2000 * 2000; }), "written");

    FlatJson j;
    for (const std::string& s : {Repeat("[", MB), "{\"a\":" + Repeat("[", MB), "{\"" + std::string(MB, 'x'), "{\"a\":[" + Repeat("0,", 1100000) + "0]}",
                                 "{" + Repeat("\"\":0,", 1100000) + "\"\":0}", "{\"a\":" + std::string(MB, '9') + "}", std::string("{\"a\0\":1}", 8),
                                 "{}" + std::string(17 * MB, ' ')}) {
        Case("hostile", "json of size", s.size());
        Check(!Run(300 * MB, [&] { return ParseFlatJson(s, j, err); }) && !err.empty(), "refused");
    }
    for (const std::string& s : {std::string(10 * MB, 'x'), Repeat("Language ", MB), Repeat("\n", MB), Repeat("a b\n", MB / 4), std::string(MB / 2, '\0'),
                                 "Resolution " + std::string(5000, '9'), std::string(100000, ' ')}) {
        Case("hostile", "options.txt of size", s.size());
        OptionsTxt o;
        Run(100 * MB, [&] { return ParseOptionsTxt(s, o, err); });
    }
}

void TestHostileArchives() {
    std::string err, text;
    const auto decode = [&](const Bytes& file, size_t limit) {
        const bool ok = Run(limit, [&] { return DecodeArchive(file.data(), file.size(), text, err); });
        Check(ok ? err.empty() : !err.empty() && text.empty(), "content or a reason, not both");
        return ok;
    };
    Case("hostile archive", "block size");
    Check(decode(StoredBlock(std::string(kBlockBytes, 'x')), MB) && text.size() == kBlockBytes, "exactly 64 KB in a block are read");
    Check(!decode(StoredBlock(std::string(kBlockBytes + 1, 'x')), MB), "more than 64 KB in a block are refused");

    Case("hostile archive", "bomb");   // a file of some 90 KB that unpacks to more than 64 MB
    Bytes block, bomb;
    Check(EncodeArchive(std::string(kBlockBytes, ' '), block, err), "packed");
    for (size_t i = 0; i < kMaxTextBytes / kBlockBytes; ++i) bomb.insert(bomb.end(), block.begin(), block.end());
    Check(decode(bomb, 200 * MB) && text.size() == kMaxTextBytes, "64 MB are read");
    bomb.insert(bomb.end(), block.begin(), block.end());
    Check(!decode(bomb, 200 * MB), "more than 64 MB are refused");

    Case("hostile archive", "endless empty blocks");
    const Bytes empty = StoredBlock("");
    bomb.clear();
    for (int i = 0; i < 70000; ++i) bomb.insert(bomb.end(), empty.begin(), empty.end());
    Check(!decode(bomb, MB), "refused");
    Check(!EncodeArchive(std::string(kMaxTextBytes + 1, ' '), block, err) && block.empty(), "a text over 64 MB is not packed");
}

// Lets the 1st, 2nd, 3rd ... memory request of a library call fail, until the call needs no more. `call` gives its result, `after` checks it
template <class Call, class After> void FailEveryRequest(const char* name, Call call, After after) {
    bool enough = false;
    for (int n = 0; n < 20000 && !enough; ++n) {
        Case(name, "no memory at request", size_t(n));
        bool ok = false, threw = false;
        g_failAt = n;
        try {
            ok = call();
        } catch (...) {
            threw = true;
        }
        enough = g_failAt >= 0;
        g_failAt = -1;
        Check(!threw && ok == enough, "no memory: false, nothing thrown");
        after(ok);
    }
    Check(enough, "it works with enough memory");
}

void TestNoMemory() {
    const LuaText lua = RandomLua(3, 4);
    const FlatJson json = RandomJson();
    const std::string luaText = WriteLua(lua), jsonText = WriteFlatJson(json), optionsText = WriteOptionsTxt(RandomOptions());
    Bytes archive;
    std::string err, text;
    Check(EncodeArchive(luaText, archive, err), "packed");
    Rebuilt r;
    FlatJson j;
    const auto rebuilt = [&](bool ok) { Check(!ok || r.same, "the file comes out the same"); };
    FailEveryRequest("Rebuild player", [&] { r = {}; return Rebuild(FileKind::Player, archive.data(), archive.size(), r, err); }, rebuilt);
    FailEveryRequest("Rebuild options", [&] { r = {}; return Rebuild(FileKind::Options, optionsText.data(), optionsText.size(), r, err); }, rebuilt);
    FailEveryRequest("ParseFlatJson", [&] { j = {}; return ParseFlatJson(jsonText, j, err); }, [&](bool ok) { Check(!ok || Same(j, json), "the same"); });
    FailEveryRequest("WriteFlatJson", [&] { text = WriteFlatJson(json); return !text.empty(); }, [&](bool ok) { Check(!ok || text == jsonText, "the same"); });
    FailEveryRequest("WriteLua", [&] { text = WriteLua(lua); return !text.empty(); }, [&](bool ok) { Check(!ok || text == luaText, "the same"); });
}

// ---- disk -------------------------------------------------------------------------------------------------------------------------
struct TempFolder {
    fs::path path;
    TempFolder() {
        path = fs::temp_directory_path() / ("save_test_" + std::to_string(GetCurrentProcessId()));
        fs::remove_all(path);
        fs::create_directories(path);
    }
    ~TempFolder() {
        std::error_code ignored;
        fs::remove_all(path, ignored);
    }
    TempFolder(const TempFolder&) = delete;
    TempFolder& operator=(const TempFolder&) = delete;
};
fs::path Plus(fs::path p, const wchar_t* tail) { return p += tail; }
// The content, "(missing)" or "(failed)"
std::string Content(const fs::path& p) {
    Bytes b;
    std::string err;
    const ReadResult r = ReadWholeFile(p, b, err);
    return r == ReadResult::Ok ? std::string(View(b)) : r == ReadResult::Missing ? "(missing)" : "(failed)";
}
bool Whole(const void* data, size_t size) { return size > 0 && *static_cast<const char*>(data) == 'W'; }

void TestDisk() {
    const TempFolder temp;
    const fs::path file = temp.path / L"t\u1EC7p", previous = temp.path / L"old" / L"deep" / L"file";   // a name outside ANSI
    const fs::path folder = temp.path / L"folder", nowhere = temp.path / L"none" / L"file";
    fs::create_directory(folder);
    std::string err;
    const auto write = [&](std::string_view text, const fs::path& to, const fs::path& keep, WholeCheck check = nullptr) {
        const bool ok = Run(10 * MB, [&] { return WriteFileSafe(to, text.data(), text.size(), keep, check, err); });
        Check(ok == err.empty(), "a reason when it fails, and only then");
        return ok;
    };
    const auto expect = [&](const std::string& now, const std::string& old) {
        Check(Content(file) == now, "the file has the right content");
        Check(Content(previous) == old, "the previous copy has the right content");
        Check(!fs::exists(Plus(file, L".new")) && !fs::exists(Plus(previous, L".new")), "no .new file is left");
    };

    Case("disk", "new file");
    Check(write("W1", file, previous), "written");
    expect("W1", "(missing)");
    Case("disk", "replaced, no copy wanted");
    Check(write("W2", file, {}), "written");
    expect("W2", "(missing)");
    Case("disk", "replaced, previous kept, its folder is made");
    Check(write("W3", file, previous, Whole), "written");
    expect("W3", "W2");
    Case("disk", "left over .new files");
    Check(write("junk", Plus(file, L".new"), {}) && write("junk", Plus(previous, L".new"), {}), "prepared");
    Check(write("W4", file, previous, Whole), "written");
    expect("W4", "W3");
    Case("disk", "a broken file does not replace the previous copy");
    Check(write("broken", file, {}) && write("W5", file, previous, Whole), "written");
    expect("W5", "W3");
    Case("disk", "empty content");
    Check(write("", file, previous), "written");
    expect("", "W5");
    Case("disk", "5 MB");
    const std::string big(5 * MB + 3, 'W');
    Check(write(big, file, {}), "written");
    expect(big, "W5");
    Check(write("W6", file, {}), "written");

    // from here on everything that is refused leaves W6 and W5
    Case("disk", "read-only target");
    SetFileAttributesW(file.c_str(), FILE_ATTRIBUTE_READONLY);
    Check(!write("W7", file, previous), "refused");
    expect("W6", "W5");
    SetFileAttributesW(file.c_str(), FILE_ATTRIBUTE_NORMAL);
    Case("disk", "the target is a folder");
    Check(!write("W7", folder, previous) && fs::is_directory(folder) && !fs::exists(Plus(folder, L".new")), "refused");
    Check(!write("W7", folder / L"", {}) && Content(folder) == "(failed)", "no file name, and a folder is no file");
    expect("W6", "W5");
    Case("disk", "missing folder");
    Check(!write("W7", nowhere, previous) && !fs::exists(nowhere.parent_path()), "refused");
    expect("W6", "W5");
    const fs::path sameFile[] = {file, Plus(file, L".new"), temp.path / L"T\u1EC7P", temp.path / L"." / file.filename(), folder / L".." / file.filename(),
                                 folder / L".." / Plus(file.filename(), L".new"), temp.path.generic_wstring() + L"/" + file.filename().wstring()};
    for (const fs::path& same : sameFile) {
        Case("disk", "previous is the target itself: name", size_t(&same - sameFile));
        Check(!write("W7", file, same), "refused");
        expect("W6", "W5");
    }
    Case("disk", "no data, too much data, no path");
    Check(!WriteFileSafe(file, nullptr, 5, {}, nullptr, err) && !WriteFileSafe(file, "x", kMaxFileBytes + 1, {}, nullptr, err), "refused");
    Check(!WriteFileSafe({}, "x", 1, {}, nullptr, err), "refused");
    expect("W6", "W5");

    const auto hold = [](const fs::path& p, DWORD share) { return CreateFileW(p.c_str(), GENERIC_READ, share, nullptr, OPEN_EXISTING, 0, nullptr); };
    for (const DWORD share : {DWORD(0), DWORD(FILE_SHARE_READ), DWORD(FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE)}) {
        Case("disk", "target open elsewhere, share mode", share);
        const HANDLE h = hold(file, share);
        Check(h != INVALID_HANDLE_VALUE, "the test can open it");
        const ULONGLONG start = GetTickCount64();
        const bool ok = write("W8", file, {});   // with FILE_SHARE_DELETE it depends on the Windows version
        Check(GetTickCount64() - start < 10000, "it does not wait for ever");
        CloseHandle(h);
        Check(!ok || (share & FILE_SHARE_DELETE), "refused while it cannot be replaced");
        expect(ok ? "W8" : "W6", "W5");
        Check(write("W6", file, {}), "works again afterwards");
    }
    Case("disk", "previous copy open elsewhere");
    HANDLE h = hold(previous, 0);
    Check(!write("W8", file, previous), "refused");
    CloseHandle(h);
    expect("W6", "W5");
    Case("disk", "target held for a moment only");
    h = hold(file, 0);
    const HANDLE helper = CreateThread(nullptr, 0, [](void* p) -> DWORD { Sleep(150); return CloseHandle(p); }, h, 0, nullptr);
    Check(write("W7", file, previous), "written after a short wait");
    if (helper) {
        WaitForSingleObject(helper, INFINITE);
        CloseHandle(helper);
    }
    expect("W7", "W6");

    Case("disk", "reading");
    Check(Content(temp.path / L"nothing") == "(missing)" && Content(nowhere) == "(missing)", "a missing file is told apart");
    const fs::path huge = temp.path / L"huge";
    h = CreateFileW(huge.c_str(), GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, 0, nullptr);
    LARGE_INTEGER size{};
    size.QuadPart = LONGLONG(kMaxFileBytes) + 1;
    Check(SetFilePointerEx(h, size, nullptr, FILE_BEGIN) && SetEndOfFile(h), "a file of 64 MB + 1 is made");
    CloseHandle(h);
    Bytes bytes;
    Check(Run(MB, [&] { return ReadWholeFile(huge, bytes, err) == ReadResult::Failed; }) && bytes.empty(), "a file over 64 MB is refused");

    const auto reset = [&] { return write("W8", file, {}) && write("W9", previous, {}); };
    Check(reset(), "prepared");
    FailEveryRequest("WriteFileSafe", [&] { return WriteFileSafe(file, "Wnew", 4, previous, Whole, err); }, [&](bool ok) {
        const std::string old = Content(previous);
        Check(Content(file) == (ok ? "Wnew" : "W8") && (old == "W8" || (!ok && old == "W9")), "both files are whole");
        Check(!fs::exists(Plus(file, L".new")) && !fs::exists(Plus(previous, L".new")), "no .new file is left");
        if (!ok) Check(reset(), "prepared");
    });
}

// ---- killed in the middle of writing ----------------------------------------------------------------------------------------------
std::string KillContent(int which) {
    std::string s(200000 + size_t(which) * 70001, '\0');
    for (size_t i = 0; i < s.size(); ++i) s[i] = char(i * 31 + i / 251 + size_t(which) * 7);
    return s;
}
// The child: writes the two contents in turn until it is killed (or for 20 seconds)
int WriteLoop(const fs::path& file, const wchar_t* eventName) {
    const std::string contents[2] = {KillContent(0), KillContent(1)};
    const HANDLE started = OpenEventW(EVENT_MODIFY_STATE, FALSE, eventName);
    std::string err;
    for (const ULONGLONG end = GetTickCount64() + 20000; GetTickCount64() < end;)
        for (const std::string& c : contents) {
            if (!WriteFileSafe(file, c.data(), c.size(), Plus(file, L".previous"), nullptr, err)) return 3;
            if (started) SetEvent(started);
        }
    return 2;
}
void TestKill(int times) {
    const TempFolder temp;
    const fs::path file = temp.path / L"target", previous = Plus(file, L".previous");
    const std::string contents[2] = {KillContent(0), KillContent(1)};
    const auto whole = [&](const fs::path& p) {
        const std::string c = Content(p);
        return c == contents[0] || c == contents[1];
    };
    const auto leftOver = [&] { return fs::exists(Plus(file, L".new")) || fs::exists(Plus(previous, L".new")); };
    std::string err;
    Check(WriteFileSafe(file, contents[0].data(), contents[0].size(), {}, nullptr, err), "the first content");
    wchar_t self[MAX_PATH] = L"";
    GetModuleFileNameW(nullptr, self, MAX_PATH);
    const std::wstring eventName = L"Local\\save_test_" + std::to_wstring(GetCurrentProcessId());
    const HANDLE started = CreateEventW(nullptr, FALSE, FALSE, eventName.c_str());
    int inTheMiddle = 0;
    for (int i = 0; i < times; ++i) {
        Case("killed while writing", "time", size_t(i));
        ResetEvent(started);
        std::wstring command = L"\"" + std::wstring(self) + L"\" --write-loop \"" + file.wstring() + L"\" " + eventName;
        STARTUPINFOW info{};
        info.cb = sizeof info;
        PROCESS_INFORMATION child{};
        if (!Check(CreateProcessW(self, command.data(), nullptr, nullptr, FALSE, CREATE_NO_WINDOW, nullptr, nullptr, &info, &child), "the child starts")) break;
        const HANDLE either[] = {started, child.hProcess};
        Check(WaitForMultipleObjects(2, either, FALSE, 30000) == WAIT_OBJECT_0, "the child writes");
        Sleep(DWORD(g_random.Below(30)));
        const LONGLONG more = LONGLONG(g_random.Below(20000));   // up to 2 ms: Sleep alone always hits the same moments
        LARGE_INTEGER from{}, now{};
        QueryPerformanceCounter(&from);
        do QueryPerformanceCounter(&now); while (now.QuadPart - from.QuadPart < more);
        TerminateProcess(child.hProcess, 99);
        Check(WaitForSingleObject(child.hProcess, 30000) == WAIT_OBJECT_0, "the child is gone");
        DWORD code = 0;
        GetExitCodeProcess(child.hProcess, &code);
        Check(code == 99, "the child wrote without an error until it was killed");
        CloseHandle(child.hThread);
        CloseHandle(child.hProcess);
        inTheMiddle += leftOver();
        Check(whole(file), "the target is one of the two whole contents");
        Check(whole(previous), "so is the previous copy");
    }
    CloseHandle(started);
    printf("killed %d times while writing, %d times a .new file was left\n", times, inTheMiddle);
    Check(WriteFileSafe(file, "x", 1, previous, nullptr, err) && Content(file) == "x" && !leftOver(), "the next write works and cleans up");
}

// ---- the two runs -----------------------------------------------------------------------------------------------------------------
void TestFolder(const fs::path& folder, size_t rounds) {
    std::error_code bad;
    size_t files = 0;
    for (fs::recursive_directory_iterator it(folder, bad), end; !bad && it != end; it.increment(bad)) {
        std::wstring name = it->path().filename().wstring();
        for (wchar_t& c : name) c = wchar_t(towlower(c));
        const bool archive = name == L"quick" || name == L"player" || name == L"game", options = name == L"options.txt";
        const bool json = fs::path(name).extension() == L".json";
        if (!(archive || options || json) || !it->is_regular_file()) continue;
        ++files;
        Sample s{it->path().u8string(), archive ? Format::Archive : options ? Format::Options : Format::Json, {}};
        Case(s.name, "reading");
        const auto date = fs::last_write_time(it->path());
        std::string err;
        if (!Check(ReadWholeFile(it->path(), s.data, err) == ReadResult::Ok, "can be read from disk")) continue;
        if (archive) {
            std::string text, again, about;
            const FileKind k = name == L"quick" ? FileKind::Quick : name == L"player" ? FileKind::Player : FileKind::Game;
            const bool same = DecodeArchive(s.data.data(), s.data.size(), text, err) && RebuildTyped(k, text, again, about, err) && again == text;
            if (!Check(same, "nothing in the file is unknown to the typed data")) {
                size_t i = 0;
                while (i < text.size() && i < again.size() && text[i] == again[i]) ++i;
                printf("       %s at %zu: file %.160s\n       ---- typed %.160s\n", err.c_str(), i, text.substr(i > 60 ? i - 60 : 0).c_str(), again.substr(i > 60 ? i - 60 : 0).c_str());
            } else printf("%s: %s\n", s.name.c_str(), about.c_str());
        }
        TestFile(s, rounds);
        Case(s.name, "afterwards");
        Check(Content(it->path()) == View(s.data) && fs::last_write_time(it->path()) == date, "the file on disk is untouched");
    }
    Case(folder.u8string(), "files found:", files);
    Check(!bad && files > 0, "the folder holds files to test");
    printf("%zu files of the folder\n", files);
}

void TestSelfMade(size_t rounds) {
    TestKnownArchive();
    TestKnownLua();
    TestKnownTyped();
    TestKnownJson();
    TestKnownOptions();
    TestFitOptions();
    TestSlots();
    TestHostileTexts();
    TestHostileArchives();
    TestRoundTrips(rounds);
    TestFloats(rounds * 100);
    TestNoMemory();

    const auto packed = [](const LuaText& d) {
        Bytes file;
        std::string err;
        Check(EncodeArchive(WriteLua(d), file, err), "packed");
        return file;
    };
    LuaText small = RandomLua(1, 0), big = RandomLua(1, 0);
    while (WriteLua(big).size() < 3 * kBlockBytes) big.globals.emplace_back(RandomWord(9), RandomValue(6));
    TestFile({"small archive", Format::Archive, packed(small)}, rounds);
    TestFile({"big archive", Format::Archive, packed(big)}, rounds);
    TestFile({"options.txt", Format::Options, ToBytes(WriteOptionsTxt(RandomOptions()))}, rounds);
    TestFile({"json", Format::Json, ToBytes("{\"a\":1,\"b\":[2,-3],\"c\\\"\":[]}")}, rounds);
    TestFile({"random json", Format::Json, ToBytes(WriteFlatJson(RandomJson()))}, rounds);

    TestDisk();
    TestKill(30);
}

}  // namespace

int wmain(int argc, wchar_t** argv) {
    SetErrorMode(SEM_FAILCRITICALERRORS | SEM_NOGPFAULTERRORBOX);
    if (argc == 4 && wcscmp(argv[1], L"--write-loop") == 0) return WriteLoop(argv[2], argv[3]);
    SetConsoleOutputCP(CP_UTF8);
#ifndef __SANITIZE_ADDRESS__
    SetUnhandledExceptionFilter(Crashed);   // the sanitizer reports crashes better by itself
#endif
    if (const HANDLE h = CreateThread(nullptr, 0, Watchdog, nullptr, 0, nullptr)) CloseHandle(h);
    const bool folder = argc > 1 && argv[1][0] && wcscmp(argv[1], L"-") != 0;
    const size_t rounds = argc > 2 ? size_t(std::max(1, _wtoi(argv[2]))) : folder ? 1500 : 200;
    g_random.state = argc > 3 ? wcstoull(argv[3], nullptr, 10) : 1;
    try {
        TestSelfMade(folder ? 200 : rounds);
        if (folder) TestFolder(argv[1], rounds);
    } catch (const std::exception& e) {
        Check(false, e.what());
    }
    printf("save_test: %llu checks, %llu wrong\n", static_cast<unsigned long long>(g_checks), static_cast<unsigned long long>(g_wrong));
    return g_wrong ? 1 : 0;
}
