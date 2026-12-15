// missionload.cpp - B13 [missionload]: capture-at-load of the mission header readers (claude2 shadow_ai_load_new,
// 09/12/2026). CHUA THU trong game.
//
// Why capture and not a live shadow: the C++ port (MOD\migrate\mission, x64 static lib) parses the whole .scn
// header with its own tokenizer, property bag and library objects (std::shared_ptr, maps, strings): too heavy and
// heap-hungry to run inside the 32-bit game at load, and it needs the library files the exe already consumed.
// So the DLL only records inputs and the exe's outputs, and ml_compare.exe (x64, links bspmission_s.lib) replays
// them offline. Nothing in the game changes: the hooks observe and return the exe's own registers.
//
// Hooks (entry: 5+ byte jmp to a stub, prologue copied to a trampoline; exit: return-address swap, capture_hook.h):
//   0x8F67B0 PropLibrary::LoadFile (ECX = library, [esp+4] = path)   -> record 'LIB ' path
//   0x469BF0 scene header block (stdcall tok, record, a3, a4; ret 10h)  -> 'HDRB' at entry: .scn buffer (tok+82Ch/+830h),
//            record 0x2000 before, cw, linearize byte [0xF88A0C]; 'HDRE' at exit: EAX, record after
//   0x4F1D70 ApplyHeaderProperties (ECX = header bag, EDX = record, [esp+4]; ret 4)
//            -> 'BAGT' at entry: the bag as text (same format as harness t3_header.dump_exe_bag / C++ DumpBag), mission
//               name [[0xE188A8]+5FCh]+90Ch (NativeString, terrain LUT name), record before;
//               'APLY' at exit: record after, globals 0xE08260..0xE08280 and 0xE18800..0xE18A80, NativeStrings found in
//               the record ({len 1..4096, readable char*}), string at 0xE18990
// callsite_regs.py (09/12): 469BF0 one caller 46E73B ok; 4F1D70 one caller 469D45 ok; 8F67B0 one caller 8F7092 ok.
// Registers, flags, XMM and x87 are restored exactly (capture_hook.h), so callers see the exe function's own values.
//
// ini [missionload]: enabled=0, mode=capture (shadow = capture: live compare not possible, see above), report_s=60,
// file=missionload_cap.bin, max_mb=512 (stop writing above), scn=1 (store .scn buffers; 0 = header/bag only).
// Log every report_s while something happened:
//   "missionload: N calls, 0 differences, S skipped, pc53 K, other cw O (capture: H headers, A apply, L libs, M MB -> file)"
// differences are counted offline by ml_compare.exe (same line format, tag "missionload compare:").
#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif
#include "ultra.h"
#include "capture_hook.h"
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <string>
#include <utility>
#include <vector>

namespace ultra::missionload {
namespace {
static_assert(sizeof(void*) == 4, "missionload hooks exe code: 32-bit DLL only");

constexpr uintptr_t kLibLoad = 0x8F67B0, kHeader = 0x469BF0, kApply = 0x4F1D70;
const uint8_t kOrigLib[7] = {0x6A, 0xFF, 0x68, 0x5D, 0x4C, 0xCA, 0x00};              // push -1; push 0CA4C5Dh
const uint8_t kOrigHeader[6] = {0x64, 0xA1, 0x00, 0x00, 0x00, 0x00};                 // mov eax, fs:[0]
const uint8_t kOrigApply[7] = {0x6A, 0xFF, 0x68, 0xAB, 0x82, 0xC6, 0x00};            // push -1; push 0C682ABh
constexpr uint32_t kRec = 0x2000, kLinearize = 0xF88A0C, kWorld = 0xE188A8, kLutStr = 0xE18990;
constexpr uint32_t kGlob[2][2] = {{0xE08260, 0xE08280}, {0xE18800, 0xE18A80}};
enum { SLOT_LIB, SLOT_HDR, SLOT_APPLY };

constexpr uint32_t kMagic = 0x434C4D42u;   // 'BMLC'
constexpr uint32_t kVersion = 1;
constexpr uint32_t FourCC(char a, char b, char c, char d) { return uint32_t(uint8_t(a)) | uint32_t(uint8_t(b)) << 8 | uint32_t(uint8_t(c)) << 16 | uint32_t(uint8_t(d)) << 24; }

CRITICAL_SECTION g_cs;
FILE* g_file;
uint64_t g_bytes, g_maxBytes;
bool g_scn = true;
volatile long g_calls, g_skipped, g_pc53, g_other, g_headers, g_apply, g_libs, g_seq;
thread_local long t_seq;   // header sequence number of the current 469BF0 call (nested 4F1D70 records use it)
thread_local uint32_t t_rec;

// ------------------------------------------------------------------ file records: tag, seq, len, payload
struct Out {                       // payload assembled in memory (load time only; freed after the record)
    std::vector<uint8_t> b;
    bool ok = true;
    void Raw(const void* p, size_t n) { const uint8_t* q = static_cast<const uint8_t*>(p); b.insert(b.end(), q, q + n); }
    void U32(uint32_t v) { Raw(&v, 4); }
    void U16(uint16_t v) { Raw(&v, 2); }
    void U8(uint8_t v) { Raw(&v, 1); }
    void Str(const std::string& s) { U32(uint32_t(s.size())); Raw(s.data(), s.size()); }
    void Mem(uint32_t a, uint32_t n) {             // n bytes of game memory (zeros + ok=false if unreadable)
        const size_t at = b.size();
        b.resize(at + n);
        if (!caphook::SafeCopy(b.data() + at, a, n)) { ok = false; memset(b.data() + at, 0, n); }
    }
};
void Write(uint32_t tag, long seq, const Out& o) {
    EnterCriticalSection(&g_cs);
    if (g_file && g_bytes + o.b.size() + 12 <= g_maxBytes) {
        const uint32_t h[3] = {tag, uint32_t(seq), uint32_t(o.b.size())};
        fwrite(h, 4, 3, g_file);
        fwrite(o.b.data(), 1, o.b.size(), g_file);
        fflush(g_file);
        g_bytes += o.b.size() + 12;
    } else {
        _InterlockedIncrement(&g_skipped);
    }
    LeaveCriticalSection(&g_cs);
}

void CountCw(caphook::Regs* r) {
    _InterlockedIncrement(&g_calls);
    const unsigned pc = (caphook::SavedCw(r) >> 8) & 3;
    if (pc == 2) _InterlockedIncrement(&g_pc53);
    else if (pc != 0) _InterlockedIncrement(&g_other);
}

std::string CStr(uint32_t p, uint32_t max = 4096) {
    std::string s;
    if (!p) return s;
    char c;
    for (uint32_t i = 0; i < max && caphook::SafeCopy(&c, p + i, 1) && c; ++i) s.push_back(c);
    return s;
}
uint32_t RU(uint32_t a, bool* ok) { return caphook::RU(a, ok); }

// ------------------------------------------------------------------ bag text (= harness t3_header.dump_exe_bag)
// bag: +0Ch 64 buckets -> node {+4 key char*, +8 record, +0Ch next}; record: +4 type, +0Ch value, +34h ordinal,
// type 5 (enum ref): +8 k, +1Ch name; 7: three dwords +0Ch..; arrays (8..): +20h data, +24h count.
uint8_t Lower(uint8_t c) {   // Python str.lower() on latin-1
    if (c >= 'A' && c <= 'Z') return uint8_t(c + 32);
    if (c >= 0xC0 && c <= 0xDE && c != 0xD7) return uint8_t(c + 32);
    return c;
}
bool KeyLess(const std::string& a, const std::string& b) {
    const size_t n = (std::min)(a.size(), b.size());
    for (size_t i = 0; i < n; ++i) {
        const uint8_t x = Lower(uint8_t(a[i])), y = Lower(uint8_t(b[i]));
        if (x != y) return x < y;
    }
    if (a.size() != b.size()) return a.size() < b.size();
    return a < b;
}
void Hex8(std::string& o, uint32_t v) { char t[12]; _snprintf_s(t, sizeof t, _TRUNCATE, "%08X", v); o += t; }
bool DumpBag(uint32_t bag, int indent, std::string& o, int& budget) {
    if (indent > 24) return false;
    bool ok = true;
    std::vector<std::pair<std::string, uint32_t>> recs;
    for (uint32_t b = 0; b < 64; ++b) {
        uint32_t node = RU(bag + 0xC + 4 * b, &ok);
        for (int guard = 0; node && ok; ++guard) {
            if (guard > 100000 || --budget < 0) return false;
            recs.emplace_back(CStr(RU(node + 4, &ok)), RU(node + 8, &ok));
            node = RU(node + 0xC, &ok);
        }
    }
    if (!ok) return false;
    std::stable_sort(recs.begin(), recs.end(), [](const auto& x, const auto& y) { return KeyLess(x.first, y.first); });
    static const uint32_t kElem[16] = {1, 1, 1, 1, 1, 1, 1, 1, 1, 4, 4, 12, 1, 1, 1, 1};
    for (const auto& kv : recs) {
        const uint32_t r = kv.second;
        const uint32_t typ = RU(r + 4, &ok);
        const int32_t ordn = int32_t(RU(r + 0x34, &ok));
        const uint32_t v0 = RU(r + 0xC, &ok);
        if (!ok) return false;
        o.append(size_t(2 * indent), ' ');
        o += kv.first;
        char t[48];
        _snprintf_s(t, sizeof t, _TRUNCATE, " t=%u o=%d ", typ, ordn);
        o += t;
        if (typ == 0 || typ == 1 || typ == 4) Hex8(o, v0);
        else if (typ == 3) Hex8(o, v0 & 0xFF);
        else if (typ == 2) { if (!v0) o += "<null>"; else { o += '"'; o += CStr(v0, 1 << 20); o += '"'; } }
        else if (typ == 5) {
            _snprintf_s(t, sizeof t, _TRUNCATE, "k=%u \"", RU(r + 8, &ok));
            o += t;
            o += CStr(RU(r + 0x1C, &ok));
            o += '"';
        } else if (typ == 7) { Hex8(o, v0); o += ' '; Hex8(o, RU(r + 0x10, &ok)); o += ' '; Hex8(o, RU(r + 0x14, &ok)); }
        else if (typ != 6) {
            const uint32_t ptr = RU(r + 0x20, &ok), n = RU(r + 0x24, &ok);
            _snprintf_s(t, sizeof t, _TRUNCATE, "n=%u ", n);
            o += t;
            const uint64_t nb = ptr ? uint64_t(n) * kElem[typ & 15] : 0;
            if (nb > (1u << 20)) return false;
            std::vector<uint8_t> d(static_cast<size_t>(nb));
            if (nb && !caphook::SafeCopy(d.data(), ptr, uint32_t(nb))) return false;
            static const char* kH = "0123456789ABCDEF";
            for (uint8_t c : d) { o += kH[c >> 4]; o += kH[c & 15]; }
        }
        o += '\n';
        if (!ok) return false;
        if (typ == 6 && v0 && !DumpBag(v0, indent + 1, o, budget)) return false;
    }
    return true;
}

// ------------------------------------------------------------------ hooks
bool OnEntry(int slot, caphook::Regs* r) {
    uint32_t* st = caphook::EntryStack(r);
    const uint16_t cw = caphook::SavedCw(r);
    bool ok = true;
    if (slot == SLOT_LIB) {
        Out o;
        o.Str(CStr(st[1], 1024));
        Write(FourCC('L', 'I', 'B', ' '), 0, o);
        _InterlockedIncrement(&g_libs);
        return false;
    }
    CountCw(r);
    if (slot == SLOT_HDR) {
        t_seq = _InterlockedIncrement(&g_seq);
        const uint32_t tok = st[1], rec = st[2];
        t_rec = rec;
        Out o;
        o.U32(tok); o.U32(rec); o.U32(st[3]); o.U32(st[4]);
        o.U16(cw);
        uint8_t lin = 0;
        caphook::SafeCopy(&lin, kLinearize, 1);
        o.U8(lin); o.U8(0);
        const uint32_t data = RU(tok + 0x82C, &ok), size = RU(tok + 0x830, &ok);
        const bool have = ok && g_scn && size && size < (256u << 20) && caphook::Readable(data, size);
        o.U32(have ? size : 0);
        if (have) o.Mem(data, size);
        o.Mem(rec, kRec);
        if (!have || !o.ok) _InterlockedIncrement(&g_skipped);
        Write(FourCC('H', 'D', 'R', 'B'), t_seq, o);
        _InterlockedIncrement(&g_headers);
        return true;
    }
    // SLOT_APPLY
    Out o;
    o.U32(r->ecx); o.U32(r->edx); o.U32(st[1]);
    o.U16(cw);
    uint8_t lin = 0;
    caphook::SafeCopy(&lin, kLinearize, 1);
    o.U8(lin); o.U8(0);
    std::string mission;                               // [[0xE188A8]+5FCh]+90Ch NativeString {len, char*}
    bool mok = true;
    const uint32_t world = RU(kWorld, &mok), mis = mok && world ? RU(world + 0x5FC, &mok) : 0;
    if (mok && mis) {
        const uint32_t len = RU(mis + 0x90C, &mok), p = RU(mis + 0x910, &mok);
        if (mok && p && len < 4096) { mission.resize(len); if (!caphook::SafeCopy(&mission[0], p, len)) mission.clear(); }
    }
    o.Str(mission);
    std::string text;
    int budget = 200000;
    const bool bagOk = DumpBag(r->ecx, 0, text, budget);
    o.U8(bagOk ? 1 : 0);
    o.Str(text);
    o.Mem(r->edx, kRec);
    if (!bagOk || !o.ok) _InterlockedIncrement(&g_skipped);
    Write(FourCC('B', 'A', 'G', 'T'), t_seq, o);
    return true;
}

void OnExit(int slot, caphook::Regs* r) {
    if (slot == SLOT_HDR) {
        Out o;
        o.U32(r->eax); o.U32(t_rec);
        o.Mem(t_rec, kRec);
        Write(FourCC('H', 'D', 'R', 'E'), t_seq, o);
        return;
    }
    // SLOT_APPLY: ECX/EDX are the callee's now; the record is the one of the entry (t_rec of this header)
    Out o;
    o.U32(t_rec);
    o.Mem(t_rec, kRec);
    o.U32(2);
    for (const auto& g : kGlob) { o.U32(g[0]); o.U32(g[1] - g[0]); o.Mem(g[0], g[1] - g[0]); }
    std::vector<uint8_t> rec(kRec);
    uint32_t nstr = 0;
    Out s;
    if (caphook::SafeCopy(rec.data(), t_rec, kRec)) {
        for (uint32_t off = 0; off + 8 <= kRec; off += 4) {
            uint32_t len, p;
            memcpy(&len, &rec[off], 4);
            memcpy(&p, &rec[off + 4], 4);
            if (len == 0 || len > 4096 || p < 0x10000 || !caphook::Readable(p, len)) continue;
            s.U16(uint16_t(off)); s.U16(uint16_t(len)); s.Mem(p, len);
            ++nstr;
        }
    }
    // water 0x4EB180 / 0x4EB5A0 write two 60h structs through [rec+C18h] (WaterParticle) and [rec+C1Ch] (Beam);
    // the C++ port keeps their images at record offsets 1E00h / 1F00h. Their NativeStrings are listed under those
    // offsets too (review 09/12: without them ml_compare saw "<no string>" for the particle texture).
    for (uint32_t k = 0; k < 2; ++k) {
        uint32_t base = 0;
        memcpy(&base, &rec[0xC18 + 4 * k], 4);
        uint8_t img[0x60];
        if (base < 0x10000 || !caphook::SafeCopy(img, base, sizeof img)) continue;
        for (uint32_t off = 0; off + 8 <= sizeof img; off += 4) {
            uint32_t len, p;
            memcpy(&len, &img[off], 4);
            memcpy(&p, &img[off + 4], 4);
            if (len == 0 || len > 4096 || p < 0x10000 || !caphook::Readable(p, len)) continue;
            s.U16(uint16_t(0x1E00 + 0x100 * k + off)); s.U16(uint16_t(len)); s.Mem(p, len);
            ++nstr;
        }
    }
    o.U32(nstr);
    o.Raw(s.b.data(), s.b.size());
    for (uint32_t off : {0xC18u, 0xC1Cu}) {
        uint32_t p = 0;
        memcpy(&p, &rec[off], 4);
        const bool rd = p >= 0x10000 && caphook::Readable(p, 0x60);
        o.U32(rd ? p : 0);
        if (rd) o.Mem(p, 0x60);
    }
    bool ok = true;
    const uint32_t glen = RU(kLutStr, &ok), gp = RU(kLutStr + 4, &ok);
    std::string lut;
    if (ok && gp && glen < 4096) { lut.resize(glen); if (!caphook::SafeCopy(&lut[0], gp, glen)) lut.clear(); }
    o.Str(lut);
    Write(FourCC('A', 'P', 'L', 'Y'), t_seq, o);
    _InterlockedIncrement(&g_apply);
}

long g_reportS = 60;
DWORD WINAPI ReportThread(void*) {
    long last = -1;
    for (;;) {
        Sleep(DWORD(g_reportS) * 1000);
        const long c = g_calls + g_libs;
        if (c == last) continue;
        last = c;
        EnterCriticalSection(&g_cs);
        const double mb = double(g_bytes) / 1048576.0;
        LeaveCriticalSection(&g_cs);
        Log("missionload: %ld calls, 0 differences, %ld skipped, pc53 %ld, other cw %ld (capture: %ld headers, %ld apply, %ld libs, %.1f MB -> file; "
            "differences: ml_compare.exe offline)", g_calls, g_skipped, g_pc53, g_other, g_headers, g_apply, g_libs, mb);
    }
}

}  // namespace

void Install() {
    if (!IniInt("missionload", "enabled", 0)) return;
    char mode[32], name[MAX_PATH];
    IniString("missionload", "mode", "capture", mode, sizeof mode);
    if (_stricmp(mode, "capture") != 0 && _stricmp(mode, "shadow") != 0) { Log("missionload: mode=%s unknown (capture|shadow) - NOT installed", mode); return; }
    g_reportS = IniInt("missionload", "report_s", 60);
    if (g_reportS < 5) g_reportS = 5;
    g_maxBytes = uint64_t(IniInt("missionload", "max_mb", 512)) << 20;
    g_scn = IniInt("missionload", "scn", 1) != 0;
    IniString("missionload", "file", "missionload_cap.bin", name, sizeof name);
    InitializeCriticalSection(&g_cs);
    caphook::KeepPrevious(name);   // a test with two game starts keeps both captures (name and name.prev)
    g_file = fopen(name, "wb");
    if (!g_file) { Log("missionload: cannot open %s - NOT installed", name); return; }
    const uint32_t hdr[2] = {kMagic, kVersion};
    fwrite(hdr, 4, 2, g_file);
    g_bytes = 8;
    char why[128];
    int n = 0;
    n += caphook::Install(SLOT_LIB, kLibLoad, kOrigLib, sizeof kOrigLib, 4, &OnEntry, nullptr, why, sizeof why) ? 1 : (Log("missionload: 8F67B0: %s", why), 0);
    n += caphook::Install(SLOT_HDR, kHeader, kOrigHeader, sizeof kOrigHeader, 16, &OnEntry, &OnExit, why, sizeof why) ? 1 : (Log("missionload: 469BF0: %s", why), 0);
    n += caphook::Install(SLOT_APPLY, kApply, kOrigApply, sizeof kOrigApply, 4, &OnEntry, &OnExit, why, sizeof why) ? 1 : (Log("missionload: 4F1D70: %s", why), 0);
    if (n < 3) { Log("missionload: %d of 3 hooks - NOT installed (partial hooks stay passive)", n); return; }
    CloseHandle(CreateThread(nullptr, 0, &ReportThread, nullptr, 0, nullptr));
    Log("missionload: capture on (mode %s), hooks 8F67B0 469BF0 4F1D70 -> %s, max %u MB, scn %d (CHUA THU)", mode, name,
        unsigned(g_maxBytes >> 20), g_scn ? 1 : 0);
}

}  // namespace ultra::missionload
