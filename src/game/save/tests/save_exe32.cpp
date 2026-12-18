// save_exe32.cpp - modules/save against the game's own machine code (x86, exe_host.h: the exe is only mapped, never started, and sees no real disk).
//   save_exe32.exe <battlestationspacific.exe.orig> [rounds=200] [seed=1] [folder with options.txt and save\0, copies; - = none] [break1..break7 | info]
// Groups: 1 container writing (0xBD34C0, 0xBD49B0, 0xBD4A70), 2 container reading (0xBD3EC0 + 0xBEABA0), 3 text writer (0xBD8C80, 0xBD8CD0, 0xBD6CC0),
// 4 options.txt writing (0x8D6170), 5 options.txt reading (0x8D8190), 6 the same to its end: the values fitted to a made-up graphics card, 7 the missions of `player`
// (0x920000, 0x90CB40) against save_profile.h. break<group> changes one thing on our side; the test must then fail.
#include "exe_host.h"
#include "../include/save_profile.h"
#include <cfloat>
#include <climits>
#include <cmath>
using namespace exehost;

static uint64_t g_r;
static u32 Rnd() { g_r ^= g_r << 13; g_r ^= g_r >> 7; g_r ^= g_r << 17; return static_cast<u32>(g_r >> 16); }
static u32 Below(u32 n) { return Rnd() % n; }
static bool Chance(u32 n) { return Rnd() % n == 0; }
static int g_break = 0;

struct Group { const char* name; u32 cases = 0, bad = 0; };
static Group g_groups[8] = {{""}, {"1 container write"}, {"2 container read"}, {"3 text writer"}, {"4 options.txt write"}, {"5 options.txt read"}, {"6 options and card"}, {"7 mission scores"}};
static void Check(int g, bool same, const std::string& what) {
    ++g_groups[g].cases;
    if (!same && ++g_groups[g].bad <= 8) { printf("  DIFF group %d: %s\n", g, what.c_str()); fflush(stdout); }
}
static std::string Num(const char* label, size_t v) { return std::string(label) + std::to_string(v); }
static std::string Around(const std::string& a, const std::string& b) {    // where two texts part, with a piece of both
    size_t i = 0; while (i < a.size() && i < b.size() && a[i] == b[i]) ++i;
    const size_t from = std::min(i > 30 ? i - 30 : 0, std::min(a.size(), b.size()));
    return Num("at byte ", i) + Num(" sizes ", a.size()) + Num("/", b.size()) + "\n    exe: " + a.substr(from, 90) + "\n    lib: " + b.substr(from, 90);
}
// Random x87 precision per case: the game runs with 24 bits while Direct3D 9 is up, with 53 bits elsewhere
static void RandomPrecision() { SetCw(Chance(2) ? 0x027F : 0x007F); }

// ---- inputs ------------------------------------------------------------------------------------------------------------------------
static std::string LuaLike(size_t size) {
    static const char* const words[] = {"Score", "MissionId", "Medals", "Unlocked", "Time", "PlayerProfile", "Keys", "true", "false", "Options", "Difficulty", "BSM_", "JM0"};
    std::string t = "PlayerProfile = {\n"; int depth = 1;
    while (t.size() < size) {
        if (depth > 1 && Chance(6)) { --depth; t.append(depth, '\t'); t += "},\n"; continue; }
        t.append(depth, '\t');
        t += Chance(3) ? "[" + std::to_string(Below(400)) + "] = " : "[\"" + std::string(words[Below(13)]) + std::to_string(Below(90)) + "\"] = ";
        if (depth < 7 && Chance(5)) { t += "{\n"; ++depth; continue; }
        const u32 k = Below(4);
        t += k == 0 ? std::to_string(static_cast<int>(Rnd())) : k == 1 ? std::to_string(Below(100000) / 64.0) : k == 2 ? words[7 + Below(2)] : "\"" + std::string(words[Below(13)]) + "\"";
        t += ",\n";
    }
    t.resize(size); return t;
}
static std::string Bytes(size_t size) {                                    // many kinds: noise, few symbols, long runs, far copies, mixtures of them
    std::string t; t.reserve(size + 70000); const u32 kind = Below(9);
    while (t.size() < size) {
        const u32 k = kind == 8 ? Below(8) : kind; const size_t n = 1 + Below(kind == 8 ? 6000 : 20000);
        switch (k) {
        case 0: for (size_t i = 0; i < n; ++i) t += static_cast<char>(Rnd()); break;
        case 1: for (size_t i = 0; i < n; ++i) t += static_cast<char>('a' + Below(3)); break;
        case 2: t.append(n, static_cast<char>(Rnd())); break;
        case 3: { if (t.empty()) t = LuaLike(50); const size_t back = 1 + Below(static_cast<u32>(std::min<size_t>(t.size(), 40000))); for (size_t i = 0; i < 3 + n % 700; ++i) t += t[t.size() - back];
                  if (Chance(2)) t += static_cast<char>(Rnd()); } break;
        case 4: { const std::string p = LuaLike(3 + Below(40)); for (size_t i = 0; i < 1 + n / 40; ++i) t += p; } break;
        case 5: for (size_t i = 0; i < n; ++i) t += static_cast<char>(Chance(40) ? Rnd() : i & 15); break;
        case 6: for (size_t i = 0; i < n; ++i) { u32 v = 0; while (v < 255 && !Chance(3)) ++v; t += static_cast<char>(v); } break;   // very uneven symbol counts
        default: t += LuaLike(n); break;
        }
    }
    t.resize(size); return t;
}
static size_t RandomSize() {
    static const u32 edge[] = {0, 1, 2, 5, 6, 65535, 65536, 65537, 131071, 131072, 131073, 196608, 200000};
    const u32 k = Below(10);
    return k == 0 ? edge[Below(13)] : k < 4 ? Below(300) : k < 7 ? Below(20000) : k < 9 ? Below(140000) : 60000 + Below(400000);
}

// ---- 1: container write --------------------------------------------------------------------------------------------------------------
static u8 g_manager[0x600];                                                // +50C buffer, +510 vector of {ptr, len}, +520 used, +524 mode
static std::string ExeFinish() {                                           // 0xBD4A70, then takes the finished file out of the manager
    This(0xBD4A70, g_manager);
    const u32 m = A(g_manager), p = M<u32>(m + 0x50C);
    std::string out(&M<const char>(p), M<u32>(m + 0x520));
    if (M<u32>(m + 0x524) != 2 || M<u32>(m + 0x514) != M<u32>(m + 0x518)) Die("state after Finalize");
    Free(p); M<u32>(m + 0x50C) = 0; return out;
}
static std::string ExeEncode(const std::string& text, u32 split) {
    This(0xBD34C0, g_manager);
    for (size_t at = 0; at < text.size();) {
        // one piece may fill this block and one more; a longer one runs over the exe's 64 KB buffer (a fault of the exe, never reached by its own writer)
        const u32 room = 0x20000 - M<u32>(A(g_manager) + 0x520);
        u32 n = split == 0 ? room : split == 1 ? 1 + Below(40) : split == 2 ? 1 + Below(9000) : split == 3 ? 0x10000 : Below(room + 1);
        n = static_cast<u32>(std::min<size_t>({n, room, text.size() - at}));
        const Str s{n, n ? A(text.data() + at) : 0}; This(0xBD49B0, g_manager, A(&s)); at += n;
    }
    return ExeFinish();
}
static size_t g_bytesIn = 0;
static void WriteCase(const std::string& text, const char* kind) {
    const u32 split = Below(5); RandomPrecision();
    const std::string exe = ExeEncode(text, split);
    std::string ours = text; if (g_break == 1 && ours.size() > 1000) ours[500] ^= 1;
    std::vector<u8> lib; std::string err;
    const bool ok = save::EncodeArchive(ours, lib, err);
    size_t i = 0; while (i < exe.size() && i < lib.size() && static_cast<u8>(exe[i]) == lib[i]) ++i;
    g_bytesIn += text.size();
    Check(1, ok && i == exe.size() && i == lib.size(), std::string("write ") + kind + Num(" size ", text.size()) + Num(" split ", split) + Num(": first difference at ", i) + Num(" of ", exe.size()) + Num("/", lib.size()) + " " + err);
}

// ---- 2: container read ---------------------------------------------------------------------------------------------------------------
static u8 g_reader[0x600]; static u32 g_readerVt[0x20];
static std::string g_text; static bool g_captured;
static void __fastcall CaptureText(u32 self) {                             // stands in for 0xBD3470 (which gives the text to Lua and frees it)
    const u32 p = M<u32>(self + 0x30); g_text.assign(&M<const char>(p), M<u32>(self + 0x34)); g_captured = true; Free(p); M<u32>(self + 0x30) = 0;
}
static const std::string kFolder = std::string(kDocuments) + "\\Battlestations-Pacific\\save", kSlot = "0";
static bool ExeDecode(const std::string& file, std::string& text, bool missing = false) {
    static const char* const leaf[3] = {"quick", "player", "game"};
    memset(g_reader, 0, sizeof g_reader); g_readerVt[0x28 / 4] = 0xBEABA0;
    const u32 o = A(g_reader), kind = Below(3);
    M<u32>(o) = A(g_readerVt); M<Str>(o + 0x24) = {1, A(kSlot.c_str())}; M<u32>(o + 0x2C) = kind; M<Str>(o + 0x530) = {static_cast<u32>(kFolder.size()), A(kFolder.c_str())};
    g_files.clear(); if (!missing) g_files[kFolder + "\\0\\" + leaf[kind]] = file;
    g_captured = false; g_text.clear();
    This(0xBD3EC0, g_reader);
    if ((M<u8>(o + 0x20) != 0) == g_captured) Die("error flag and text do not agree");
    text = g_text; return g_captured;
}
static void Unmask(std::string& f, size_t at) { static const u8 key[6] = {0xC7, 0x04, 0x0F, 0x48, 0xFE, 0x4C}; for (size_t i = 0; i < 6 && at + i < f.size(); ++i) f[at + i] = static_cast<char>(f[at + i] ^ key[i]); }
static u32 Length(const std::string& f, size_t at) { u32 n; memcpy(&n, f.data() + at, 4); return n; }
// Follows the lengths as the exe does. true = a length points past the end of the file: there the exe reads foreign memory.
static bool PointsOutside(std::string f) {
    if (f.size() >= 4) for (const char* p : {"Opti", "Play", "BSP_", "Save"}) if (_strnicmp(f.c_str(), p, 4) == 0) return false;
    for (size_t at = 0; at < f.size();) {
        if (f.size() - at < 6) return false;                               // the exe stops with an error by itself
        Unmask(f, at); const u32 n = Length(f, at);
        if (n > f.size() - at - 4) return true;
        at += 4 + static_cast<size_t>(n);
    }
    return false;
}
static u32 g_outside = 0, g_refused = 0, g_readOk = 0;
static void ReadCase(const std::string& file, const char* kind) {
    if (PointsOutside(file)) { ++g_outside; return; }
    RandomPrecision();
    std::string exe, lib, err; const bool e = ExeDecode(file, exe);
    const bool l = save::DecodeArchive(file.data(), file.size(), lib, err);
    if (g_break == 2 && l && !lib.empty()) lib.back() ^= 1;
    ++(e ? g_readOk : g_refused);
    Check(2, e == l && (!e || exe == lib), std::string("read ") + kind + Num(" file ", file.size()) + (e ? " exe ok" : " exe error") + (l ? " lib ok" : " lib error: " + err) + Num(" text ", exe.size()) + Num("/", lib.size()));
}
static std::string Encoded(const std::string& t) { std::vector<u8> v; std::string e; if (!save::EncodeArchive(t, v, e)) Die("EncodeArchive"); return std::string(v.begin(), v.end()); }
static const char* g_brokenKind = "";
static std::string BrokenFile() {
    std::string f; const u32 parts = 1 + Below(4);
    for (u32 i = 0; i < parts; ++i) f += Encoded(Bytes(1 + Below(3000)));
    Unmask(f, 0); u32 n = Length(f, 0);                                    // plain form of the first block's head while we change it
    const auto setLength = [&](u32 v) { memcpy(&f[0], &v, 4); n = v; };
    const u32 k = Below(9);
    static const char* const names[] = {"short blocks joined", "tail of 1..5 bytes", "one bit", "bytes after the stream", "stream cut", "zlib head", "noise", "code tables", "block of more than 64 KB"};
    g_brokenKind = names[k];
    switch (k) {
    case 1: f += std::string(1 + Below(5), 'z'); break;
    case 2: { char& c = f[6 + Below(static_cast<u32>(f.size() - 6))]; c = static_cast<char>(c ^ (1 << Below(8))); } break;
    case 3: { const u32 extra = 1 + Below(9); f.insert(4 + n, std::string(extra, static_cast<char>(Rnd()))); setLength(n + extra); } break;
    case 4: { const u32 cut = 1 + Below(std::min<u32>(n, 9)); f.erase(4 + n - cut, cut); setLength(n - cut); } break;
    case 5: f[4 + Below(2)] = static_cast<char>(Rnd()); break;
    case 6: return Bytes(Below(40));
    case 7: for (int i = 0; i < 3; ++i) f[6 + Below(std::min<u32>(n - 2, 60))] = static_cast<char>(Rnd()); break;
    case 8: {                                                              // a hand-made stream: stored blocks, 65536 bytes + 0..2 more
        const std::string t = LuaLike(0x10000 + Below(3)); std::string z = "\x78\x9C"; u32 a = 1, b = 0;
        for (size_t at = 0; at < t.size();) { const u32 c = static_cast<u32>(std::min<size_t>(t.size() - at, 60000)); z += static_cast<char>(at + c == t.size()); z += static_cast<char>(c); z += static_cast<char>(c >> 8); z += static_cast<char>(~c); z += static_cast<char>(~c >> 8); z.append(t, at, c); at += c; }
        for (const char ch : t) { a = (a + static_cast<u8>(ch)) % 65521; b = (b + a) % 65521; }
        for (const u32 v : {b >> 8, b, a >> 8, a}) z += static_cast<char>(v);
        f = std::string(4, '\0') + z; setLength(static_cast<u32>(z.size()));
    } break;
    default: break;
    }
    Unmask(f, 0); return f;
}
static std::string PlainFile() {
    static const char* const heads[] = {"Opti", "Play", "BSP_", "Save", "OPTI", "pLaY", "bsp_", "save", "Optx", "Pla", "BSP-", "Savf"};
    return heads[Below(12)] + (Chance(5) ? std::string() : Chance(3) ? Bytes(Below(5)) : LuaLike(Below(3000)));
}

// ---- 3: text writer ------------------------------------------------------------------------------------------------------------------
struct Tagged { u32 tag, payload; };                                       // key and value of the exe's writer: 0 text, 1 int, 2 float, 3 bool
struct Writer { u32 vt, depth; };
static u32 Bits(double d) { const float f = static_cast<float>(d); u32 b; memcpy(&b, &f, 4); return b; }
static float FromBits(u32 b) { float f; memcpy(&f, &b, 4); return f; }
static double RandomFloat() {
    static const float edge[] = {0.0f, -0.0f, 0.5f, 1.0f, -1.0f, FLT_MAX, -FLT_MAX, FLT_MIN, 1e-45f, -1e-7f, 5e-7f, -5e-7f, 0.00000149f, 1234567.875f, 16777216.0f, 0.1f, 0.0000015f, 2.5e-6f};
    switch (Below(4)) {
    case 0: return edge[Below(18)];
    case 1: for (;;) if (const float f = FromBits(Rnd()); std::isfinite(f)) return f;
    case 2: return static_cast<float>(static_cast<int>(Below(2000001)) - 1000000) / 128.0f;                         // exact halves in the 7th decimal
    default: return static_cast<float>(Below(100000)) / 1000.0f;
    }
}
static std::string RandomName(bool value) {
    static const char special[] = "\"\\\n\r\t %{}[]=,";
    std::string s; const u32 n = value && Chance(60) ? 3000 + Below(4000) : Chance(5) ? 140 + Below(20) : Below(14);
    for (u32 i = 0; i < n; ++i) s += Chance(5) ? special[Below(13)] : Chance(8) ? static_cast<char>(1 + Below(255)) : static_cast<char>('A' + Below(50));
    return s;
}
static save::Value RandomValue(int depth) {
    using T = save::Value::Type; save::Value v;
    if (depth < 8 && Chance(depth < 2 ? 2 : 4)) {
        v.type = T::Table;
        for (u32 n = Chance(5) ? 0 : 1 + Below(9); n; --n) {
            save::Field f; const u32 k = Below(5);
            f.kind = k < 3 ? save::Field::Key::Name : k == 3 ? save::Field::Key::Index : save::Field::Key::Number;
            if (k < 3) f.name = RandomName(false); else if (k == 3) f.index = Chance(4) ? static_cast<int32_t>(Rnd()) : static_cast<int32_t>(Below(50)); else f.number = RandomFloat();
            f.value = RandomValue(depth + 1); v.fields.push_back(std::move(f));
        }
        return v;
    }
    switch (Below(4)) {
    case 0: v.type = T::String; v.text = RandomName(true); break;
    case 1: v.type = T::Int; v.integer = Chance(6) ? (Chance(2) ? INT32_MIN : INT32_MAX) : Chance(2) ? static_cast<int32_t>(Rnd()) : static_cast<int32_t>(Below(100)); break;
    case 2: v.type = T::Float; v.number = RandomFloat(); break;
    default: v.type = T::Bool; v.flag = Chance(2); break;
    }
    return v;
}
static void ExeWrite(Writer& w, Tagged key, const save::Value& v) {
    using T = save::Value::Type; using K = save::Field::Key;
    if (v.type == T::Table) {
        This(0xBD8C80, &w, key.tag, key.payload);
        for (const save::Field& f : v.fields)
            ExeWrite(w, f.kind == K::Name ? Tagged{0, A(f.name.c_str())} : f.kind == K::Index ? Tagged{1, static_cast<u32>(f.index)} : Tagged{2, Bits(f.number)}, f.value);
        This(0xBD6CC0, &w);
        return;
    }
    const Tagged t = v.type == T::String ? Tagged{0, A(v.text.c_str())} : v.type == T::Int ? Tagged{1, static_cast<u32>(v.integer)} : v.type == T::Float ? Tagged{2, Bits(v.number)}
                   : Tagged{3, (Rnd() & 0xFFFFFF00u) | (v.flag ? 1u : 0u)};                                        // only the low byte counts
    This(0xBD8CD0, &w, key.tag, key.payload, t.tag, t.payload);
}
static bool BreakOne(save::Value& v) {                                     // changes the first float in the tree a little
    if (v.type == save::Value::Type::Float) { v.number += 0.000002 + std::fabs(v.number) * 1e-6; return true; }
    for (save::Field& f : v.fields) if (BreakOne(f.value)) return true;
    return false;
}
static u32 g_nodes = 0;
static u32 Count(const save::Value& v) { u32 n = 1; for (const save::Field& f : v.fields) n += Count(f.value); return n; }
static void TextCase() {
    save::LuaText doc; const u32 n = 1 + Below(3);
    for (u32 i = 0; i < n; ++i) doc.globals.emplace_back(Chance(4) ? RandomName(false) : "PlayerProfile", RandomValue(Chance(4) ? 3 : 0));
    RandomPrecision();
    M<u8>(0x109CEE4) = 0; M<u32>(0x109CEE0) = 0; M<u32>(0x109CECC) = A(g_manager);   // no compact form, no FILE: into the archive
    This(0xBD34C0, g_manager);
    Writer w{0xCE4104, 0};
    for (const auto& g : doc.globals) { ExeWrite(w, Tagged{0, A(g.first.c_str())}, g.second); g_nodes += Count(g.second); }
    if (w.depth) Die("writer depth");
    const std::string file = ExeFinish();
    std::string exe; if (!ExeDecode(file, exe)) Die("the exe does not read its own archive");
    if (g_break == 3) for (auto& g : doc.globals) if (BreakOne(g.second)) break;
    const std::string lib = save::WriteLua(doc);
    Check(3, exe == lib && Encoded(lib) == file, "text " + Around(exe, lib));
}

// ---- 4 / 5: options.txt --------------------------------------------------------------------------------------------------------------
static u8 g_settings[0x200], g_renderer[0x1C00];
static const char* const kLanguages[] = {"english", "french", "german", "italian", "spanish", "englishauthentic"};
static Str g_languages[6][4];                                              // entries of 20h bytes, the first member is the name
static const std::string kOptions = std::string(kDocuments) + "\\Battlestations-Pacific\\options.txt";
static void InitSettings() {
    for (int i = 0; i < 6; ++i) g_languages[i][0] = {static_cast<u32>(strlen(kLanguages[i])), A(kLanguages[i])};
    M<u32>(0xF88974) = A(g_languages); M<u32>(0xF88978) = 6;               // a filled language table: 0x8D7BC0 then leaves at once
    M<u32>(0xF8D394) = A(g_renderer);
}
static const struct { const char* key; int save::OptionsTxt::*field; u32 at; bool byte; } kFields[] = {
    {"Fullscreen", &save::OptionsTxt::fullscreen, 0x1E, true}, {"Width", &save::OptionsTxt::width, 0x14, false}, {"Height", &save::OptionsTxt::height, 0x18, false},
    {"Vsync", &save::OptionsTxt::vsync, 0x60, true}, {"ShaderModel", &save::OptionsTxt::shaderModel, 0x88, false}, {"Antialias", &save::OptionsTxt::antialias, 0x58, false},
    {"Clouds", &save::OptionsTxt::clouds, 0x74, true}, {"Foliage", &save::OptionsTxt::foliage, 0x86, true}, {"Shadow", &save::OptionsTxt::shadow, 0x84, true},
    {"Reflection", &save::OptionsTxt::reflection, 0x6C, true}, {"TextureDetail", &save::OptionsTxt::textureDetail, 0x68, false}, {"ObjectDetail", &save::OptionsTxt::objectDetail, 0x54, false},
    {"SoundEnabled", &save::OptionsTxt::soundEnabled, 0x24, true}, {"Firewall", &save::OptionsTxt::firewall, 0x94, true}, {"HardwareReported", &save::OptionsTxt::hardwareReported, 0x95, true}};
static int RandomInt() { return Chance(8) ? static_cast<int>(Rnd()) : Chance(4) ? static_cast<int>(Below(3000)) : static_cast<int>(Below(5)); }
static save::OptionsTxt RandomOptions() {
    save::OptionsTxt o; o.language = kLanguages[Below(6)];
    for (const auto& f : kFields) o.*f.field = f.byte ? static_cast<int>(Chance(6) ? Below(256) : Below(2)) : RandomInt();
    return o;
}
static void OptionsWriteCase() {
    save::OptionsTxt o = RandomOptions(); RandomPrecision();
    memset(g_settings, Rnd() & 0xFF, sizeof g_settings); const u32 s = A(g_settings);
    for (u32 i = 0; i < 6; ++i) if (o.language == kLanguages[i]) M<u32>(s + 4) = i;
    for (const auto& f : kFields) if (f.byte) M<u8>(s + f.at) = static_cast<u8>(o.*f.field); else M<int>(s + f.at) = o.*f.field;
    g_files.clear(); This(0x8D6170, g_settings);
    if (g_files.size() != 1 || !g_files.count(kOptions)) Die("options.txt was not written to its place");
    if (g_break == 4) o.width ^= 1;
    const std::string exe = g_files[kOptions], lib = save::WriteOptionsTxt(o);
    Check(4, exe == lib, "options.txt " + Around(exe, lib));
}
// 0x8D8190 from 0x8D878F on fits ShaderModel, Antialias and Shadow to the graphics card; there is none here. Leaves with the values as they were read.
__declspec(naked) static void SkipCardLimits() { __asm { mov edx, [esi + 58h] } __asm { pop edi } __asm { pop ebx } __asm { push 8D8876h } __asm { ret } }
static void OptionsReadCase(const std::string& text, const char* kind) {
    save::OptionsTxt lib; std::string err; const bool ok = save::ParseOptionsTxt(text, lib, err);
    // the exe only takes a resolution that the graphics card offers (else 640x480): offer the one the library found
    int pair[2] = {lib.width, lib.height}; const u32 r = A(g_renderer);
    M<u32>(r + 0x1C) = A(pair); M<u32>(r + 0x20) = 1; M<u32>(r + 0x24) = 1; M<u32>(r + 0x1B48) = 0;                // shader ceiling = the value without a ShaderModel line
    memset(g_settings, 0, sizeof g_settings); RandomPrecision();
    const save::OptionsTxt start;                                          // the start values of the constructor 0x8D7710
    for (const auto& f : kFields) if (f.byte) M<u8>(A(g_settings) + f.at) = static_cast<u8>(start.*f.field); else M<int>(A(g_settings) + f.at) = start.*f.field;
    g_files.clear(); g_files[kOptions] = text; This(0x8D8190, g_settings);
    if (g_break == 5) lib.shadow ^= 1;
    const u32 s = A(g_settings); std::string diff = ok ? "" : " lib error: " + err;
    if (M<u32>(s + 4) >= 6) Die("language number", M<u32>(s + 4));
    u32 known = 0; for (u32 i = 0; i < 6; ++i) if (_stricmp(kLanguages[i], lib.language.c_str()) == 0) known = i;   // unknown = the first one
    if (M<u32>(s + 4) != known) diff += std::string(" Language ") + kLanguages[M<u32>(s + 4)] + "/" + lib.language;
    for (const auto& f : kFields) {
        // 0x8D8190 skips the value of SoundEnabled and does not know HardwareReported: both keep the value from before
        if (f.at == 0x24 || f.at == 0x95) continue;
        const int e = f.byte ? M<u8>(s + f.at) : M<int>(s + f.at);
        if (e != lib.*f.field) diff += std::string(" ") + f.key + " " + std::to_string(e) + "/" + std::to_string(lib.*f.field);
    }
    if (M<u8>(s + 0x1D) != lib.hiResShadow || M<u8>(s + 0x1C) != lib.noLod) diff += " HiResShadow / NoLOD";
    if (M<u8>(s + 0x24) != start.soundEnabled || M<u8>(s + 0x95) != start.hardwareReported) Die("the exe did read SoundEnabled or HardwareReported");
    Check(5, diff.empty(), std::string("read ") + kind + " (exe/lib)" + diff + (diff.empty() ? "" : "\n----\n" + text.substr(0, 700) + "\n----"));
}
static std::string ShuffledOptions(int strange) {                          // 0 only the order, 1 also missing / unknown keys and blanks, 2 also values that are no plain numbers
    std::vector<std::string> lines; const std::string t = save::WriteOptionsTxt(RandomOptions());
    for (size_t a = 0; a < t.size();) { const size_t b = t.find("\r\n", a); lines.push_back(t.substr(a, b - a)); a = b + 2; }
    for (size_t i = lines.size(); i > 1; --i) std::swap(lines[i - 1], lines[Below(static_cast<u32>(i))]);
    if (strange) {
        for (auto it = lines.begin(); it != lines.end();) it = Chance(5) ? lines.erase(it) : it + 1;
        static const char* const extra[] = {"Unknown 12", "Brightness", "FooBar 1 2 3", "HiResShadow 1", "NoLOD 1", "", "  ", "// a note", "Gamma 0.5"};
        for (u32 n = Below(4); n; --n) lines.insert(lines.begin() + Below(static_cast<u32>(lines.size()) + 1), extra[Below(9)]);
        for (std::string& l : lines) {
            if (Chance(8)) for (char& c : l) c = static_cast<char>(Chance(2) ? toupper(static_cast<u8>(c)) : tolower(static_cast<u8>(c)));
            if (const size_t p = l.find(' '); strange == 2 && Chance(9) && p != std::string::npos && l[0] != 'L' && l[0] != 'l') {
                static const char* const v[] = {"", " x", " 1x", " 2", " -1", " 0x10", " 1.5", " +1", " 99999999999", " \"1\"", " 01", " /* c */ 1", " 1 // c", " 1, 2", " ;1"};
                l = l.substr(0, p) + v[Below(15)];
            }
            if (Chance(9)) l = (Chance(2) ? "\t" : "  ") + l;
            if (const size_t p = l.find(' '); Chance(9) && p != std::string::npos) l.insert(p, Chance(2) ? "\t" : "   ");
            if (Chance(9)) l += Chance(2) ? " " : "\t";
        }
    }
    static const char* const ends[] = {"\r\n", "\n", "\r", "\n\n"}; const std::string end = ends[Below(strange ? 4 : 2)];
    std::string out; for (const std::string& l : lines) out += l + end;
    if (strange && Chance(4) && !out.empty()) out.resize(out.size() - end.size());                                  // no line end at the end of the file
    return out;
}

// ---- 6: 0x8D8190 as a whole. Stand-ins: the card's description (vtable +104h) and the search for sample counts 0xB295C0 (asks Direct3D)
static u32 g_card[16], g_cardVt[0x50];
static void* __fastcall CardDescription(void*) { return g_card; }
static u32 g_sampleSearch;
static void __fastcall FindSamples(void*, u32, u32 format) { g_sampleSearch = format; }
static u8 g_tail[5];
static void CardCase(const std::string& text, const char* kind) {
    save::OptionsTxt o; std::string err; if (!save::ParseOptionsTxt(text, o, err)) return;
    save::CardLimits card; card.shaderCeiling = 1 + Below(4); card.maxTexture = Chance(4) ? 0x1FF + Below(2) : 4096;
    static const int sizes[][2] = {{640, 480}, {800, 600}, {1024, 768}, {1920, 1080}, {1920, 1200}, {2560, 1440}, {1, 2}};
    for (const auto& z : sizes) if (Chance(2)) card.resolutions.emplace_back(z[0], z[1]);
    if (Chance(2)) card.resolutions.insert(card.resolutions.begin() + Below(static_cast<u32>(card.resolutions.size()) + 1), {o.width, o.height});
    card.antialias = {0}; for (int i = 2; i < 16; ++i) if (Chance(3)) card.antialias.push_back(i);
    if (Chance(3)) card.antialias.push_back(o.antialias);
    for (const char* l : kLanguages) card.languages.push_back(l);
    std::vector<int> pairs{0}; pairs.clear(); for (const auto& p : card.resolutions) { pairs.push_back(p.first); pairs.push_back(p.second); } pairs.push_back(0);
    const u32 r = A(g_renderer), s = A(g_settings), n = static_cast<u32>(card.resolutions.size()), k = static_cast<u32>(card.antialias.size());
    g_cardVt[0x104 / 4] = A(&CardDescription); M<u32>(r) = A(g_cardVt); g_card[0x28 / 4] = card.maxTexture; M<int>(r + 0x1B48) = card.shaderCeiling;
    M<u32>(r + 0x1C) = A(pairs.data()); M<u32>(r + 0x20) = n; M<u32>(r + 0x24) = n; M<u32>(r + 0x28) = A(card.antialias.data()); M<u32>(r + 0x2C) = k; M<u32>(r + 0x30) = k;
    memset(g_settings, 0, sizeof g_settings); RandomPrecision();
    const save::OptionsTxt start; for (const auto& f : kFields) if (f.byte) M<u8>(s + f.at) = static_cast<u8>(start.*f.field); else M<int>(s + f.at) = start.*f.field;
    const bool hdr = Chance(2); M<u8>(s + 0x8C) = hdr; M<int>(s + 0x90) = 7; M<int>(s + 0x78) = 99;
    g_files.clear(); g_files[kOptions] = text; g_sampleSearch = 0;
    This(0x8D8190, g_settings);
    if (g_sampleSearch != (hdr ? 0x71u : 0x15u)) Die("sample search", g_sampleSearch);
    if (g_break == 6) o.antialias = card.antialias[0] == o.antialias ? card.antialias.back() : 0;
    save::GameSettings g; if (!save::FitOptions(o, card, g)) Die("FitOptions");
    std::string diff; const auto same = [&](const char* what, int exe, int lib) { if (exe != lib) diff += std::string(" ") + what + " " + std::to_string(exe) + "/" + std::to_string(lib); };
    same("language", M<int>(s + 4), g.language); same("width", M<int>(s + 0x14), g.width); same("height", M<int>(s + 0x18), g.height);
    // a file with two Resolution lines can leave the place of the first one behind; the game never writes such a file
    same("resolution index", M<int>(s + 0x78), g.resolutionIndex < 0 ? 99 : g.resolutionIndex);
    same("shader model", M<int>(s + 0x88), g.shaderModel); same("antialias", M<int>(s + 0x58), g.antialias); same("antialias index", M<int>(s + 0x5C), g.antialiasIndex);
    same("texture", M<int>(s + 0x68), g.textureDetail); same("object", M<int>(s + 0x54), g.objectDetail); same("fullscreen", M<u8>(s + 0x1E), g.fullscreen); same("vsync", M<u8>(s + 0x60), g.vsync);
    same("clouds", M<u8>(s + 0x74), g.clouds); same("foliage", M<u8>(s + 0x86), g.foliage); same("shadow", M<u8>(s + 0x84), g.shadow); same("shadow 2", M<u8>(s + 0x85), g.shadowSecond);
    same("reflection", M<u8>(s + 0x6C), g.reflection); same("firewall", M<u8>(s + 0x94), g.firewall); same("hires", M<u8>(s + 0x1D), g.hiResShadow); same("nolod", M<u8>(s + 0x1C), g.noLod);
    same("old film", M<int>(s + 0x90), g.weakCard ? 0 : 7);
    Check(6, diff.empty(), std::string("card ") + kind + " (exe/lib)" + diff + (diff.empty() ? "" : "\n----\n" + text.substr(0, 700) + "\n----"));
}
static void CardCases(u32 rounds) {
    u8 jump[5]; memcpy(jump, &M<u8>(0x8D878F), 5); memcpy(&M<u8>(0x8D878F), g_tail, 5);      // without SkipCardLimits
    Jump(0xB295C0, &FindSamples);
    for (u32 i = 0; i < rounds; ++i) for (int k = 0; k < 3; ++k) CardCase(ShuffledOptions(k), "random");
    memcpy(&M<u8>(0x8D878F), jump, 5);
}

// ---- main ----------------------------------------------------------------------------------------------------------------------------
static std::string Load(const std::string& p) { const auto v = exechild::Read(p.c_str()); if (v.empty()) Die(("cannot read " + p).c_str()); return std::string(v.begin(), v.end()); }
static void Info() {                                                       // things that are shown, not counted
    for (const u32 bits : {0x7F800000u, 0xFF800000u, 0x7FC00000u, 0xFFC00000u, 0x7F800001u, 0xFF800001u, 0x7FFFFFFFu, 0xFFC00001u}) {
        u8 w[8] = {}; u32 arg = bits; Str* s = reinterpret_cast<Str*>(w); This(0x43BDF0, s, arg);
        save::LuaText d; save::Value v; v.type = save::Value::Type::Float; v.number = FromBits(bits); d.globals.emplace_back("x", v);
        printf("  %%f of %08X: exe %-12s lib %s", bits, &M<const char>(s->ptr), save::WriteLua(d).c_str());
    }
    // a length that points past the end of the file although the zlib stream is whole
    std::string f = Encoded("PlayerProfile = {\n}\n"), text, err; Unmask(f, 0); f[0] = static_cast<char>(f[0] + 3); Unmask(f, 0);
    const bool e = ExeDecode(f, text), l = save::DecodeArchive(f.data(), f.size(), text, err);
    printf("  length 3 bytes past the end of the file, stream whole: exe %s, lib %s (%s)\n", e ? "loads it" : "error", l ? "loads it" : "error", err.c_str());
    printf("  missing file: exe %s\n", ExeDecode("", text, true) ? "loads it" : "sets the error flag");
    printf("  nothing written: exe makes a file of %zu bytes\n", ExeEncode("", 0).size());
}

// ---- 7: the score part of `player` through the exe: text -> its Lua -> 0x920000 / 0x916A00 -> its containers -> 0x90CB40 / 0x908A30 -> text ----------
static const char* const kParties[] = {"OWN", "ENEMY", "NEUTRAL", "UNKNOWN"};
static const char* const kCategories[] = {"mothership", "destroyer", "torpedoboat", "battleship", "cruiser", "cargo", "landingship", "levelbomber", "divebomber", "torpedobomber", "fighter",
                                          "reconplane", "kamikaze", "submarine", "landvehicle", "landfort", "airfield", "shipyard", "path", "other"};
static int Number() { return Chance(4) ? 0 : Chance(8) ? static_cast<int>(Below(1u << 25)) - (1 << 24) : static_cast<int>(Below(5000)); }   // beyond 2^24 the exe rounds: its Lua numbers are floats
static float Seconds() { return Below(1u << 22) / 64.0f; }
static std::string FreeName() { static const char* const n[] = {"Player", "mo", "Obj", "USN_", "IJN_", "cv "}; return n[Below(6)] + std::to_string(Below(60)); }
static std::string Party() { return kParties[Below(4)]; }
static std::string Category() { return kCategories[Below(19)]; }
template <class T, class Name, class Make> static void Fill(save::Named<T>& m, u32 most, Name name, Make make) {        // names differ, whatever their case; sometimes none
    if (Chance(3)) return;
    for (u32 n = 1 + Below(most); n; --n) {
        const std::string s = name(); bool there = false;
        for (const auto& e : m) there = there || _stricmp(e.first.c_str(), s.c_str()) == 0;
        if (!there) m.emplace_back(s, make());
    }
}
static save::Counts Points(std::string (*name)()) { save::Counts m; Fill(m, 5, name, Number); return m; }
static save::MissionRecord RandomRecord() {
    save::MissionRecord r; r.playTime = Seconds(); r.completed = Number(); if (r.completed) { r.ranking = Number(); r.completionTime = Chance(3) ? 0 : Seconds(); } r.difficulty = Number();
    for (auto& t : r.totals) t = {Number(), Number()};
    for (int* p : {&r.winnerMode, &r.mission, &r.action, &r.ship, &r.plane, &r.command, &r.badge, &r.total, &r.alliedParty, &r.japaneseParty, &r.usedSlot}) *p = Number();
    for (save::Counts* m : {&r.missionPoints, &r.actionPoints, &r.planePoints, &r.shipPoints, &r.commandPoints, &r.actionMedals, &r.missionMedals, &r.alliedLosses, &r.japaneseLosses}) *m = Points(&FreeName);
    const auto some = [](std::string (*name)()) { return [name] { save::Counts c; while (c.empty()) c = Points(name); return c; }; };
    for (auto* m : {&r.playerKills, &r.partyKills}) Fill(*m, 4, &Party, [&] { save::Named<save::Counts> c; while (c.empty()) Fill(c, 4, &Category, some(&Category)); return c; });
    for (auto* m : {&r.playerDamage, &r.partyDamage}) Fill(*m, 4, &Category, [&] { save::Named<save::Counts> c; while (c.empty()) Fill(c, 3, &Party, some(&Category)); return c; });
    Fill(r.unitsLeft, 4, &Party, some(&Category)); r.suicides = Points(&Category); Fill(r.unitUse, 6, &Category, Seconds);
    for (auto* m : {&r.alliedPrimary, &r.alliedSecondary, &r.alliedHidden, &r.japanesePrimary, &r.japaneseSecondary, &r.japaneseHidden}) Fill(*m, 3, &FreeName, [] { return save::ObjectivePoints{Chance(2) ? "" : FreeName(), Number()}; });
    r.mapUse = Seconds(); return r;
}
static const save::Value* Score(const save::LuaText& d) { const save::Value* p = d.Global("PlayerProfile"); return p ? p->Find("Score") : nullptr; }
static void Sort(save::Value& v) {                                         // by name without case, as the exe's containers
    std::stable_sort(v.fields.begin(), v.fields.end(), [](const save::Field& a, const save::Field& b) {
        return a.kind != b.kind ? a.kind < b.kind : a.kind == save::Field::Key::Name ? _stricmp(a.name.c_str(), b.name.c_str()) < 0 : a.index < b.index; });
    for (save::Field& f : v.fields) Sort(f.value);
    // a table that held only zeros is written empty; the exe forgets it when it reads that, our structures remember it
    v.fields.erase(std::remove_if(v.fields.begin(), v.fields.end(), [](const save::Field& f) { return f.value.type == save::Value::Type::Table && f.value.fields.empty(); }), v.fields.end());
}
static std::string ScoreText(const save::Value& score, bool sorted) {
    save::LuaText d; d.globals.emplace_back("Score", score); if (sorted) Sort(d.globals[0].second); return save::WriteLua(d);
}
static u8 g_game[0x800];
static u32 g_records = 0, g_marked = 0;
static void EachRecord(u32 node, u32 head, bool mark) {                    // the tree of missions: left 0, right 8, record +14h (0x284 bytes), then the count
    if (node == head) return;
    const u32 r = node + 0x14; ++g_records;
    if (mark && Chance(3)) { M<u8>(r + 0x24C) = 1; for (u32 o = 0x168; o < 0x178; o += 4) M<int>(r + o) = Number(); ++g_marked; }
    EachRecord(M<u32>(node), head, mark); EachRecord(M<u32>(node + 8), head, mark);
}
// The whole text in, the text of the Score table (inside PlayerProfile) out
static std::string ExeScore(const std::string& text, bool mark) {
    M<u32>(0xE188A8) = A(g_game); M<int>(A(g_game) + 0x738) = 2;           // the profile's Version
    static u32 state[0x180]; memset(state, 0, sizeof state); M<u8>(A(state)) = 1;   // the Lua owner: own it, lua_State, then where its objects are
    u32 object[5] = {}, reader[8] = {}, progress[16] = {};
    state[1] = Cdecl(0xA6A260); if (!state[1]) Die("lua state");
    if (This(0xB65EF0, state, A(text.data()), static_cast<u32>(text.size()))) Die("the exe's Lua does not take the text");
    This(0xB67980, state, A(object)); This(0x4425C0, reader, object[0], object[1], object[2], object[3], object[4]);
    for (const char* key : {"PlayerProfile", "Score"}) This(M<u32>(reader[0] + 4), reader, 0u, A(key));
    This(0x920E10, progress); This(0x920000, progress, A(reader));
    EachRecord(M<u32>(progress[1] + 4), progress[1], mark);
    for (int i = 0; i < 2; ++i) This(M<u32>(reader[0] + 8), reader);
    This(0x441A20, reader); This(0xB65E80, state);

    M<u8>(0x109CEE4) = 0; M<u32>(0x109CEE0) = 0; M<u32>(0x109CECC) = A(g_manager);
    This(0xBD34C0, g_manager);
    Writer w{0xCE4104, 0};
    for (const char* key : {"PlayerProfile", "Score"}) This(0xBD8C80, &w, 0u, A(key));
    This(0x90CB40, progress, A(&w));
    for (int i = 0; i < 2; ++i) This(0xBD6CC0, &w);
    const std::string file = ExeFinish(); std::string out;
    This(0x7FD780, progress);
    if (!ExeDecode(file, out)) Die("the exe does not read its own archive");
    return out;
}
static void ScoreCase(const std::string& text, bool real) {
    SetCw(0x027F);
    const bool mark = !real && Chance(2);
    const std::string exe = ExeScore(text, mark);
    save::LuaText from, made; std::string err;
    if (!save::ParseLua(text, from, err) || !save::ParseLua(exe, made, err) || !Score(from) || !Score(made)) Die("score text");
    // what the exe wrote, through our structures: the same text?
    save::PlayerProfile p; save::ReadPlayer(made, p, err);
    if (g_break == 7 && !p.missions.empty()) p.missions[0].second.sum.usedSlot ^= 1;
    const save::LuaText again = save::WritePlayer(p);
    const std::string a = ScoreText(*Score(made), false), b = ScoreText(*Score(again), false);
    Check(7, a == b, "score " + Around(a, b));
    if (mark) return;                                                      // we changed records in the exe's memory
    // and did the exe read the same values as we? Its containers sort, so both are compared sorted; a real file must come out as it was
    save::ReadPlayer(from, p, err);
    const std::string c = ScoreText(*Score(made), !real), d = ScoreText(*Score(save::WritePlayer(p)), !real);
    Check(7, c == d, "score read " + Around(c, d));
}
static void RandomScore() {
    save::PlayerProfile p; p.bestScores = Points(&FreeName); p.multiScores = Points(&FreeName);
    Fill(p.missions, 6, &FreeName, [] { return save::MissionScore{RandomRecord(), Number()}; });
    ScoreCase(save::WriteLua(save::WritePlayer(p)), false);
}

int main(int argc, char** argv) {
    if (argc < 2) { printf("save_exe32 <battlestationspacific.exe.orig> [rounds] [seed] [folder | -] [break1..break5 | info]\n"); return 2; }
    if (!exechild::IsChild(argc, argv)) return exechild::Run(argc, argv);
    --argc;                                                                // the last word only marks the child
    AddVectoredExceptionHandler(1, exechild::Report);
    const u32 rounds = argc > 2 ? strtoul(argv[2], nullptr, 10) : 200; g_r = strtoull(argc > 3 ? argv[3] : "1", nullptr, 10) * 0x9E3779B97F4A7C15ull + 88172645463325252ull;
    const std::string dir = argc > 4 ? argv[4] : "-"; bool info = false;
    for (int i = 5; i < argc; ++i) { if (strncmp(argv[i], "break", 5) == 0) g_break = atoi(argv[i] + 5); if (strcmp(argv[i], "info") == 0) info = true; }
    Imports(exechild::Read(argv[1])); StartRuntime(); memcpy(g_tail, &M<u8>(0x8D878F), 5); Jump(0xBD3470, &CaptureText); Jump(0x8D878F, &SkipCardLimits); InitSettings();

    if (dir != "-") for (const char* name : {"quick", "player"}) {                         // the owner's files (copies)
        const std::string file = Load(dir + "\\save\\0\\" + name); std::string text;
        if (!ExeDecode(file, text)) Die("the exe cannot read the real file");
        ReadCase(file, name); ReadCase(text, "real text, plain");
        for (u32 i = 0; i < 5; ++i) { WriteCase(text, name); RandomPrecision(); Check(1, ExeEncode(text, i) == file, std::string("the exe writes the real file again: ") + name); }
    }
    if (dir != "-") OptionsReadCase(Load(dir + "\\options.txt"), "the real options.txt");
    for (const u32 size : {0u, 1u, 65535u, 65536u, 65537u, 131072u, 200000u, 262144u}) for (int k = 0; k < 3; ++k) WriteCase(k ? Bytes(size) : LuaLike(size), "fixed size");

    for (u32 i = 0; i < rounds; ++i) {
        const size_t size = RandomSize(); const std::string t = Chance(3) ? LuaLike(size) : Bytes(size);
        WriteCase(t, "random"); if (i % 4 == 0) ReadCase(Encoded(t), "whole archive");
        for (int k = 0; k < 3; ++k) { const std::string f = BrokenFile(); ReadCase(f, g_brokenKind); }
        ReadCase(PlainFile(), "plain"); TextCase(); OptionsWriteCase();
        OptionsReadCase(ShuffledOptions(0), "shuffled"); OptionsReadCase(ShuffledOptions(1), "missing / unknown keys"); OptionsReadCase(ShuffledOptions(2), "odd values");
        if (i % 500 == 499) { printf("  round %u\n", i + 1); fflush(stdout); }
    }
    CardCases(rounds);
    if (dir != "-") { std::string t; if (ExeDecode(Load(dir + "\\save\\0\\player"), t)) ScoreCase(t, true); }
    for (u32 i = 0; i < rounds; ++i) RandomScore();
    printf("  mission records through the exe: %u, with the checkpoint block: %u\n", g_records, g_marked);
    SetCw(0x027F); if (info) Info();
    u32 cases = 0, bad = 0;
    for (int i = 1; i < 8; ++i) { printf("group %-20s %8u cases %6u mismatches\n", g_groups[i].name, g_groups[i].cases, g_groups[i].bad); cases += g_groups[i].cases; bad += g_groups[i].bad; }
    printf("compressed %.1f MB; archives read %u, refused %u, not run because a length points outside the file %u; %u tree values; %u files opened by the exe, all in memory\n",
           g_bytesIn / 1048576.0, g_readOk, g_refused, g_outside, g_nodes, g_opens);
    printf("save_exe32: %u cases, %u mismatches\n", cases, bad); fflush(stdout);
    TerminateProcess(GetCurrentProcess(), bad ? 1u : 0u);                  // the exe's runtime is never shut down
    return 1;
}
