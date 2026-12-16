// A3 tasks: memory adapters for the pilot-bot task ports (a3_ports.h).
// Every port is a template over an adapter M with this interface (all addresses are 32-bit game addresses,
// so the same port builds for x86 and x64):
//   uint8_t u8(a); uint16_t u16(a); uint32_t u32(a); float f32(a); double f64(a);
//   void w8(a, v); void w32(a, v); void wf(a, float v);
//   uint32_t call(fn, ecx, {args})  -> EAX of the callee (thiscall/stdcall/cdecl all look the same here)
//   float callf(fn, ecx, {args})   -> ST0 of the callee
//   uint32_t tail(fn, ecx, {args}) / float tailf(...)  -> a tail jump (jmp fn) of the exe
//   uint32_t local(n)               -> address of an n-byte local buffer (stack in the game)
// ReplayMem (this file) regenerates the harness memory (a3h.py gen_dword, same splitmix64), applies the seeds,
// and checks every call against the exe's log. GameMem (x86 only, a3_game.cpp) reads/writes real pointers.
// Session claude2 (a3_pilot_tasks), 08/12/2026.
#pragma once
#include <stdint.h>
#include <string.h>
#include <cmath>
#include <initializer_list>
#include <map>
#include <string>
#include <vector>

namespace a3 {

inline uint32_t fbits(float f) { uint32_t u; memcpy(&u, &f, 4); return u; }
inline float bitsf(uint32_t u) { float f; memcpy(&f, &u, 4); return f; }
// x87 NaN-pair rules (checked on the real CPU by test_x87nan.cpp). SSE would return the first operand instead.
//   register op register (both loaded by fld, so both quiet): the larger significand; equal -> the positive one.
//   st0 op mem: a signaling NaN in memory loses against st0 (always quiet after fld); else as above.
inline bool x87_isnan(uint32_t u) { return (u & 0x7F800000u) == 0x7F800000u && (u & 0x7FFFFFu) != 0; }
inline bool x87_nan2(float a, float b, float& out, bool mem) {
    uint32_t ua = fbits(a), ub = fbits(b);
    if (!x87_isnan(ua) || !x87_isnan(ub)) return false;
    ua |= 0x400000u;
    if (mem && !(ub & 0x400000u)) { out = bitsf(ua); return true; }
    ub |= 0x400000u;
    uint32_t ma = ua & 0x7FFFFFu, mb = ub & 0x7FFFFFu;
    out = bitsf(ma > mb ? ua : mb > ma ? ub : (ua & ub));
    return true;
}
// fld dword / fstp dword of a signaling NaN sets the quiet bit (SSE movss and integer copies keep it).
// Unicorn keeps it signaling, so a3_cli (replay against Unicorn logs) sets g_keep_snan; the game, a3_game and the
// native selftests leave it false. The quieting itself is checked on the real CPU with a3_nanstress.py.
inline bool g_keep_snan = false;
inline uint32_t x87_quiet(uint32_t u) { return ((u & 0x7F800000u) == 0x7F800000u && (u & 0x7FFFFFu)) ? (u | 0x400000u) : u; }
inline uint32_t x87_pass(uint32_t u) { return g_keep_snan ? u : x87_quiet(u); }
// a = st0, b = memory operand
inline float x87_addf(float a, float b) { float r; return x87_nan2(a, b, r, true) ? r : a + b; }
inline float x87_subf(float a, float b) { float r; return x87_nan2(a, b, r, true) ? r : a - b; }
inline float x87_mulf(float a, float b) { float r; return x87_nan2(a, b, r, true) ? r : a * b; }
inline float x87_divf(float a, float b) { float r; return x87_nan2(a, b, r, true) ? r : a / b; }
// a, b both in x87 registers (faddp st(i) after two fld)
inline float x87_addrr(float a, float b) { float r; return x87_nan2(a, b, r, false) ? r : a + b; }

// x87 PC24: one operation on float inputs rounded to 24 bits (the exe does fld dword / op dword / fstp dword).
// SSE float arithmetic gives the same rounding except for denormal / overflow intermediates.
inline float pc24(double v) { return (float)v; }

// ---------------------------------------------------------------- generator (== a3h.py)
inline uint64_t mix64(uint64_t z) {
    z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ull;
    z = (z ^ (z >> 27)) * 0x94D049BB133111EBull;
    return z ^ (z >> 31);
}
inline uint32_t gen_dword(uint64_t seed, uint32_t addr) {
    static constexpr uint32_t SP[8] = {0x00000000u, 0x80000000u, 0x3F800000u, ::game::exe::floatBits(-1.0f),
                                   0x7FC00000u, 0x7F800000u, 0xFF800000u, 0x00000001u};
    uint64_t h = mix64(seed + (uint64_t)addr * 0x9E3779B97F4A7C15ull);
    unsigned k = (unsigned)(h & 15);
    uint32_t hi = (uint32_t)(h >> 32);
    if (k < 4) {
        uint32_t v = hi;
        if ((v >= 0x00400000u && v < 0x06000000u) || v >= 0x7FFF0000u) v |= 0x80000000u;  // exe image, stack, stubs/scratch
        return v;
    }
    if (k < 6) return 0x10000000u + (uint32_t)((h >> 20) & 0x3FFFFFF0u);
    if (k < 8) return hi & 3;
    if (k < 11) {
        uint32_t sign = (uint32_t)(h >> 63);
        int e = (int)((h >> 40) & 31) - 12;
        return (sign << 31) | ((uint32_t)(e + 127) << 23) | (uint32_t)((h >> 8) & 0x7FFFFF);
    }
    if (k == 11) return SP[hi & 7];
    if (k < 14) return 0;
    return 1;
}

// ---------------------------------------------------------------- exe image
struct Image {
    uint32_t base = 0, size = 0;
    std::vector<uint8_t> img;
    bool load(const char* path) {
        FILE* f = fopen(path, "rb");
        if (!f) return false;
        std::vector<uint8_t> pe;
        uint8_t buf[65536];
        size_t n;
        while ((n = fread(buf, 1, sizeof buf, f)) > 0) pe.insert(pe.end(), buf, buf + n);
        fclose(f);
        uint32_t off; memcpy(&off, &pe[60], 4);
        uint16_t count; memcpy(&count, &pe[off + 6], 2);
        uint16_t optsz; memcpy(&optsz, &pe[off + 20], 2);
        uint32_t opt = off + 24;
        memcpy(&base, &pe[opt + 28], 4);
        uint32_t sz, headers; memcpy(&sz, &pe[opt + 56], 4); memcpy(&headers, &pe[opt + 60], 4);
        size = (sz + 0xFFF) & ~0xFFFu;
        img.assign(size, 0);
        memcpy(&img[0], &pe[0], headers);
        uint32_t table = opt + optsz;
        for (unsigned i = 0; i < count; ++i) {
            uint32_t vsize, rva, rawsize, raw;
            const uint8_t* s = &pe[table + i * 40 + 8];
            memcpy(&vsize, s, 4); memcpy(&rva, s + 4, 4); memcpy(&rawsize, s + 8, 4); memcpy(&raw, s + 12, 4);
            if (rawsize) {
                uint32_t k = vsize && vsize < rawsize ? vsize : rawsize;
                memcpy(&img[rva], &pe[raw], k);
            }
        }
        return true;
    }
};

// ---------------------------------------------------------------- replay
struct LogCall {
    uint32_t tail, site, fn, ecx, crc, eax, st0;
    std::vector<uint32_t> args;
    std::vector<std::pair<uint32_t, std::vector<uint8_t>>> outs;
    std::vector<std::pair<int32_t, std::vector<uint8_t>>> inb;   // bytes behind ECX (-1) / an arg at call time
};

uint32_t crc32_update(uint32_t crc, const uint8_t* p, size_t n);

struct Runaway {};   // the port loops on after it left the exe's path (a mutated exe): a3_cli counts a failure

struct ReplayMem {
    static const uint32_t STACKMARK = uint32_t(-45056);
    static const uint32_t SCRATCH = 0x7FFF0000u;
    const Image* im = nullptr;
    uint64_t seed = 0;
    std::map<uint32_t, uint8_t> seeds;     // seeded bytes (not compared)
    std::map<uint32_t, uint8_t> wr;        // bytes written by the port (compared, CRC'd)
    std::map<uint32_t, uint8_t> scratch;   // local buffers
    // port_ai_1211 lượt 2: bytes a semantic harness stub wrote outside the stack (STL node links, sizes of heap
    // objects). Read before wr / seeds, not compared as port writes; a later port write to the byte wins.
    static const uint32_t OUT_ABS = 0x7FFFFFFFu;
    std::map<uint32_t, uint8_t> over;
    uint32_t next_local = SCRATCH;
    const std::vector<LogCall>* log = nullptr;
    size_t pos = 0;
    std::string err;
    bool pc53 = false;
    // value of an x87 result that stays in a register (no fstp dword): PC24 rounds to float, PC53 to double
    double r(double v) const { return pc53 ? v : (double)(float)v; }

    uint32_t reads = 0;
    uint8_t rb(uint32_t a) {
        if (++reads > 2000000u) throw Runaway();
        if (a >= SCRATCH && a < SCRATCH + 0x10000u) {
            auto s = scratch.find(a);
            return s == scratch.end() ? 0xCC : s->second;
        }
        if (!over.empty()) { auto o = over.find(a); if (o != over.end()) return o->second; }
        auto w = wr.find(a);
        if (w != wr.end()) return w->second;
        auto s = seeds.find(a);
        if (s != seeds.end()) return s->second;
        if (a >= im->base && a - im->base < im->size) return im->img[a - im->base];
        uint32_t d = gen_dword(seed, a & ~3u);
        return (uint8_t)(d >> (8 * (a & 3)));
    }
    void wb(uint32_t a, uint8_t v) {
        if (a >= SCRATCH && a < SCRATCH + 0x10000u) scratch[a] = v;
        else if (a >= 0x1000u) { wr[a] = v; if (!over.empty()) over.erase(a); }
    }
    uint8_t u8(uint32_t a) { return rb(a); }
    uint16_t u16(uint32_t a) { return (uint16_t)(rb(a) | (rb(a + 1) << 8)); }
    uint32_t u32(uint32_t a) { return (uint32_t)rb(a) | ((uint32_t)rb(a + 1) << 8) | ((uint32_t)rb(a + 2) << 16) | ((uint32_t)rb(a + 3) << 24); }
    float f32(uint32_t a) { return bitsf(u32(a)); }
    double f64(uint32_t a) { uint64_t v = (uint64_t)u32(a) | ((uint64_t)u32(a + 4) << 32); double d; memcpy(&d, &v, 8); return d; }
    void w8(uint32_t a, uint8_t v) { wb(a, v); }
    void w32(uint32_t a, uint32_t v) { for (int i = 0; i < 4; ++i) wb(a + i, (uint8_t)(v >> (8 * i))); }
    void wf(uint32_t a, float v) { w32(a, fbits(v)); }
    uint32_t local(uint32_t n) { uint32_t a = next_local; next_local += (n + 15) & ~15u; return a; }

    uint32_t crc() const {
        if (wr.empty()) return 0;
        uint32_t c = 0;
        for (auto& kv : wr) {
            uint8_t b[5]; memcpy(b, &kv.first, 4); b[4] = kv.second;
            c = crc32_update(c, b, 5);
        }
        return c;
    }
    static uint32_t norm(uint32_t v) { return (v >= SCRATCH && v < SCRATCH + 0x10000u) ? STACKMARK : v; }

    const LogCall* take(uint32_t fn, uint32_t ecx, const std::vector<uint32_t>& args, bool tail) {
        if (!err.empty()) return nullptr;
        char b[256];
        if (pos >= log->size()) { snprintf(b, sizeof b, "extra call %08X ecx %08X", fn, ecx); err = b; return nullptr; }
        const LogCall& e = (*log)[pos++];
        std::vector<uint32_t> a;
        for (uint32_t x : args) a.push_back(norm(x));
        // Unicorn (QEMU x87) keeps a signaling NaN through fld/fstp dword; the CPU sets the quiet bit (checked natively
        // by adapter32\a3shadow_selftest, 09/12). Port = x87_pass(exe log value) is the hardware result: accepted.
        if (e.args.size() == a.size())
            for (size_t i = 0; i < a.size(); ++i)
                if (e.args[i] != a[i] && x87_quiet(e.args[i]) == a[i]) a[i] = e.args[i];
        uint32_t c = crc();
        if (e.fn != fn || e.ecx != norm(ecx) || e.args != a || e.crc != c || (e.tail != 0) != tail) {
            snprintf(b, sizeof b, "call #%u site %08X: exe fn %08X ecx %08X crc %08X n%u | port fn %08X ecx %08X crc %08X n%u%s",
                     (unsigned)(pos - 1), e.site, e.fn, e.ecx, e.crc, (unsigned)e.args.size(), fn, norm(ecx), c,
                     (unsigned)a.size(), e.args != a ? " (args differ)" : "");
            if (e.args != a && e.args.size() == a.size()) {
                std::string d = b;
                for (size_t i = 0; i < a.size(); ++i)
                    if (e.args[i] != a[i]) { char t[64]; snprintf(t, sizeof t, " [%u] %08X/%08X", (unsigned)i, e.args[i], a[i]); d += t; }
                err = d; return nullptr;
            }
            err = b;
            return nullptr;
        }
        std::vector<uint32_t> raw(args);
        for (auto& ib : e.inb) {
            uint32_t p = ib.first < 0 ? ecx : raw[ib.first];
            for (size_t i = 0; i < ib.second.size(); ++i)
                if (rb(p + (uint32_t)i) != ib.second[i]) {
                    snprintf(b, sizeof b, "call #%u site %08X fn %08X: buffer %d byte %u exe %02X port %02X", (unsigned)(pos - 1),
                             e.site, fn, ib.first, (unsigned)i, ib.second[i], rb(p + (uint32_t)i));
                    err = b;
                    return nullptr;
                }
        }
        for (auto& o : e.outs) {
            if (o.first == OUT_ABS) {   // absolute bytes written by a semantic stub (data = addr + bytes): overlay
                if (o.second.size() < 4) continue;
                uint32_t base; memcpy(&base, o.second.data(), 4);
                for (size_t i = 4; i < o.second.size(); ++i) over[base + (uint32_t)(i - 4)] = o.second[i];
                continue;
            }
            for (size_t i = 0; i < o.second.size(); ++i)
                wb(((int32_t)o.first < 0 ? ecx : raw[o.first]) + (uint32_t)i, o.second[i]);
        }
        return &e;
    }
    uint32_t call(uint32_t fn, uint32_t ecx, std::initializer_list<uint32_t> args = {}) {
        const LogCall* e = take(fn, ecx, args, false);
        return e ? e->eax : 0;
    }
    float callf(uint32_t fn, uint32_t ecx, std::initializer_list<uint32_t> args = {}) {
        const LogCall* e = take(fn, ecx, args, false);
        return e ? bitsf(e->st0) : 0.0f;
    }
    uint32_t tail(uint32_t fn, uint32_t ecx, std::initializer_list<uint32_t> args = {}) {
        const LogCall* e = take(fn, ecx, args, true);
        return e ? e->eax : 0;
    }
    // callee that also takes EDX: the harness logs EDX as one more argument (site cfg edx=True)
    uint32_t callr(uint32_t fn, uint32_t ecx, uint32_t edx, std::initializer_list<uint32_t> args = {}) {
        std::vector<uint32_t> a(args);
        a.push_back(edx);
        const LogCall* e = take(fn, ecx, a, false);
        return e ? e->eax : 0;
    }
    // x87 fsin / fcos stored as float, as Unicorn computes them (host libm in double; |x| >= 2^63 and inf are left
    // unchanged). The CPU turns inf into the default NaN: GameMem uses the real fsin / fcos instead.
    float fsinf(float x) { return std::fabs(x) >= 9223372036854775808.0f ? x : (float)std::sin((double)x); }
    float fcosf(float x) { return std::fabs(x) >= 9223372036854775808.0f ? x : (float)std::cos((double)x); }
};

inline uint32_t crc32_update(uint32_t crc, const uint8_t* p, size_t n) {
    static uint32_t t[256];
    static bool init = false;
    if (!init) {
        for (uint32_t i = 0; i < 256; ++i) {
            uint32_t c = i;
            for (int k = 0; k < 8; ++k) c = (c & 1) ? 0xEDB88320u ^ (c >> 1) : c >> 1;
            t[i] = c;
        }
        init = true;
    }
    crc = ~crc;
    while (n--) crc = t[(crc ^ *p++) & 0xFF] ^ (crc >> 8);
    return ~crc;
}

}  // namespace a3
