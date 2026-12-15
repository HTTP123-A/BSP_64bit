// particles64.cpp - particles (smoke, fire, spray, foam), particles64_1412 / finish6_fx_1412 (claude3 14/12). The only way particles are built: no switch.
// AF63A0 NativeParticleModel_BuildFrameGeometry (pt_frame below, called by effect site 9) takes the ranges of the dynamic vertex buffer (fast_particles.cpp), walks the
// emitters and sends particle records (80 bytes) to the 64-bit host, which evaluates the tracks and writes the 4 vertices per quad (shared\particle_packet.h).
//
// Kept on this side because the game reads it back: the sort (B05420 with LAST frame's positions), p+0..8 (bounding spheres B05DD0 / B08950 and the next sort), texture
// frames of looping types (B0C8B0 takes a random number), attached lights (position, colour, radius), which floating particles are drawn (their count fills one shared
// range), object and tracer particles (no quads: the exe moves the attached object / trace line). Everything else (tracks of size, colour, alpha, rotation, distance
// fade, atlas) is the host's. Not written any more: p+30h / p+38h of non-looping types (B0C8B0 computes them from scratch every time).
// The quads the game would leave out (too faint) are known only to the host: it writes the visible ones first and fills the range with empty quads.
// What can't be sent (host not ready, no room in the buffer, a type that doesn't fit the packet) is not drawn and counted with its reason (40 different ones logged).
#include "ultra.h"
#include "../../shared/particle_packet.h"
#include <intrin.h>
#include <emmintrin.h>
#include <atomic>
#include <cstdio>
#include <cstring>
#include <unordered_map>
#include <vector>

namespace ultra::r4shadow {   // r4shadow.cpp
uint32_t PtReady();           // 0 = not now, else frame number + 1
bool PtSend(uint16_t op, const void* head, uint32_t headBytes, const void* body, uint32_t bodyBytes, const void* tail, uint32_t tailBytes, const void* vb);   // vb: its r4 id goes into the first dword
const void* BufLockedAt(const void* p, uint32_t bytes, uint32_t* off);   // the vertex buffer this thread holds locked around p
void BufClaim(const void* p, uint32_t bytes);                            // ... its Unlock leaves these bytes out
}
namespace ultra::fastpt {   // fast_particles.cpp
struct Range { uint32_t stream, phys, vb, stride, quads, at, size; uint8_t* mem; };
bool Take(uint32_t model, Range* main, Range* alt);   // the model's vertex ranges (model +1C0h / +1D0h = write addresses); false = none taken
void Release(const Range& r);
}
using u32 = uint32_t;

namespace {
inline u32& D(u32 a) { return *reinterpret_cast<u32*>(static_cast<uintptr_t>(a)); }
inline float& F(u32 a) { return *reinterpret_cast<float*>(static_cast<uintptr_t>(a)); }
inline uint8_t& B(u32 a) { return *reinterpret_cast<uint8_t*>(static_cast<uintptr_t>(a)); }
inline uint16_t& W(u32 a) { return *reinterpret_cast<uint16_t*>(static_cast<uintptr_t>(a)); }
inline void* P(u32 a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }
inline u32 A(const void* p) { return static_cast<u32>(reinterpret_cast<uintptr_t>(p)); }
template <class R, class... T> R This(u32 fn, u32 self, T... a) { return reinterpret_cast<R(__thiscall*)(u32, T...)>(static_cast<uintptr_t>(fn))(self, a...); }

constexpr u32 kSprite = 0xB09510, kAxial = 0xB06B10, kFloating = 0xB08210, kObject = 0xAF85B0, kTracer = 0xB0A110;   // vtable slot +28h of a particle type
// where the quads go: 0 = main range, 1 = alternate stream, 2 = the floating particles of all models (one range of the manager [F8C274])
constexpr u32 kKinds = 3, kNoQuads = 3;
constexpr u32 kCursor[kKinds] = {0x1C0, 0x1D0, 0x1C4}, kLeft[kKinds] = {0x1B8, 0x1CC, 0x1BC}, kQuad[kKinds] = {pt::kQuadBytes, pt::kQuadBytes, pt::kFloatQuadBytes};

enum Why { W_NOT_READY, W_EMITTER, W_TYPE, W_NO_ROOM, W_FLOAT_RANGE, W_OTHER_MODEL, W_RANGE, W_COUNT };
const char* const kWhy[W_COUNT] = {"host not ready", "unknown emitter", "type does not fit", "no quad left", "floating range not locked", "emitter of another model", "no vertex range"};
std::atomic<u32> g_why[W_COUNT], g_models, g_containers, g_parts, g_lights, g_loops, g_defs, g_sendFail, g_faded, g_far;
std::atomic<u32> g_kind[kKinds], g_objects, g_tracers;   // particles per range; particles that only move something

// every different reason (why, type, emitter) once, 40 of them
void Refuse(Why w, u32 a, u32 b, const char* note = "") {
    ++g_why[w];
    struct Seen { u32 w, a, b; };
    static Seen seen[40]; static std::atomic<u32> n; static SRWLOCK lock = SRWLOCK_INIT;
    if (n.load(std::memory_order_relaxed) >= 40) return;
    AcquireSRWLockExclusive(&lock);
    const u32 have = n.load();
    bool fresh = have < 40;
    for (u32 i = 0; fresh && i < have; ++i) fresh = seen[i].w != static_cast<u32>(w) || seen[i].a != a || seen[i].b != b;
    if (fresh) { seen[have] = {static_cast<u32>(w), a, b}; n = have + 1; }
    ReleaseSRWLockExclusive(&lock);
    if (fresh) ultra::Log("particles64: not drawn: %s (%08X %08X %s)", kWhy[w], a, b, note);
}

// ---- particle types ("definitions"): the blob is built once and sent; the type's own bytes are compared once per frame, the keys every 16 frames
struct DefEntry { u32 id = 0, frame = 0, full = 0; bool ok = false; uint8_t sig[0xA4] = {}; std::vector<u32> blob; };
SRWLOCK g_defLock = SRWLOCK_INIT;
std::unordered_map<u32, DefEntry>* g_def;

struct Builder { u32 w[pt::kMaxBlob / 4]; u32 n; const char* bad; };
void AddTrack(Builder& b, pt::TrackDesc& d, u32 tr) {
    if (b.bad) return;
    if (!tr) { b.bad = "no track"; return; }
    d.type = W(tr + 0xA); d.value = D(tr + 4); d.first = b.n; d.keys = 0;
    if (!d.type) return;
    const u32 step = d.type == 1 ? 5 : 7;
    d.value = 0;
    for (u32 k = D(tr + 4);; k += step * 4) {
        if (d.keys >= 512 || b.n + step > pt::kMaxBlob / 4) { b.bad = "track too long"; return; }
        memcpy(b.w + b.n, P(k), step * 4);
        b.n += step; ++d.keys;
        if (!(100.0f > F(k + 4))) return;   // t never passes 100: the walk ends here at the latest
    }
}
bool BuildDef(Builder& b, u32 def) {   // reads what the emitters read; a fault = the type is not drawn
    __try {
        const u32 emit = D(D(def) + 0x28);
        const bool axial = emit == kAxial, floating = emit == kFloating;
        b.n = sizeof(pt::DefHead) / 4; b.bad = nullptr;
        pt::DefHead& h = *reinterpret_cast<pt::DefHead*>(b.w);
        memset(&h, 0, sizeof h);
        h.axial = axial; h.floating = floating; h.alt = !floating && B(def + 0x65) != 0; h.blend = D(def + 0x7C); h.adv = B(def + 0x4C) != 0; h.loop = B(def + 0x61) != 0; h.wrap = B(def + 0x62) != 0;
        h.lo = static_cast<int32_t>(D(def + 0x50)); h.hi = static_cast<int32_t>(D(def + 0x54));
        if (h.lo < 0 || h.hi < h.lo || h.hi > 4095) { b.bad = "frame range"; return false; }
        if (h.adv) AddTrack(b, h.t[pt::T_FRAME], D(def + 0x5C));
        AddTrack(b, h.t[pt::T_ALPHA], D(def + 0x38));
        AddTrack(b, h.t[pt::T_R], D(def + 0x3C)); AddTrack(b, h.t[pt::T_G], D(def + 0x40)); AddTrack(b, h.t[pt::T_B], D(def + 0x44));
        if (!axial) { AddTrack(b, h.t[pt::T_ROT], D(def + 0x84)); AddTrack(b, h.t[pt::T_SIZE], D(def + 0x88)); }
        else {
            h.velAxis = B(def + 0x80) != 0; h.mode = D(def + 0xA0);
            for (u32 i = 0; i < 3; ++i) h.axis[i] = F(def + 0x94 + 4 * i);
            AddTrack(b, h.t[pt::T_W], D(def + 0x8C)); AddTrack(b, h.t[pt::T_H], D(def + 0x90));
            if (h.velAxis) { AddTrack(b, h.t[pt::T_VEL], D(def + 0x2C)); AddTrack(b, h.t[pt::T_CAM], D(def + 0x30)); AddTrack(b, h.t[pt::T_GLOB], D(def + 0x34)); }
        }
        if (b.bad) return false;
        h.atlas = b.n; h.atlasCount = static_cast<u32>(h.hi) + 1;
        if (b.n + h.atlasCount * 2 > pt::kMaxBlob / 4) { b.bad = "atlas too big"; return false; }
        const u32 atlas = D(def + 0x68);
        for (u32 i = 0; i < h.atlasCount; ++i) memcpy(b.w + b.n + 2 * i, P(atlas + 28 * i + 0x10), 8);
        b.n += h.atlasCount * 2;
        h.dwords = b.n;
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) { b.bad = "read fault"; return false; }
}
struct SrwHold { SrwHold() { AcquireSRWLockExclusive(&g_defLock); } ~SrwHold() { ReleaseSRWLockExclusive(&g_defLock); } };
u32 DefIdSlow(u32 def, u32 frame) {
    SrwHold hold;
    if (!g_def) g_def = new std::unordered_map<u32, DefEntry>;
    DefEntry& e = (*g_def)[def];
    if (e.frame != frame) {
        const bool fresh = e.frame == 0;
        if (fresh) e.id = static_cast<u32>(g_def->size()) - 1;
        const u32 emit = D(D(def) + 0x28), size = emit == kAxial ? 0xA4 : emit == kFloating ? 0x8C : 0x90;   // B00D6F, B00DD3, B00D1A: size of the type's object
        if (fresh || memcmp(e.sig, P(def), size) || frame - e.full >= 16) {
            static Builder b;   // under g_defLock
            memcpy(e.sig, P(def), size);
            const bool room = e.id < pt::kMaxDefs;
            if (!room || !BuildDef(b, def)) {
                if (fresh || e.ok) Refuse(W_TYPE, def, e.id, room ? b.bad : "too many types");
                e.ok = false;
            } else if (!e.ok || e.blob.size() != b.n || memcmp(e.blob.data(), b.w, b.n * 4)) {
                e.blob.assign(b.w, b.w + b.n);
                const pt::DefRec r{e.id, b.n * 4};
                e.ok = ultra::r4shadow::PtSend(pt::OP_PT_DEF, &r, sizeof r, e.blob.data(), r.bytes, nullptr, 0, nullptr);
                if (e.ok) ++g_defs; else ++g_sendFail;
            }
            e.full = frame;
        }
        e.frame = frame;
    }
    return e.ok ? e.id + 1 : 0;
}
// id + 1 of the type, 0 = not drawn. The record with the blob is in the ring before this returns.
inline u32 DefId(u32 def, u32 frame) {
    struct Hit { u32 def, frame, id; };
    thread_local Hit t_hit[64];
    Hit& hit = t_hit[(def >> 4) & 63];
    if (hit.def != def || hit.frame != frame) hit = {def, frame, DefIdSlow(def, frame)};
    return hit.id;
}

// ---- the model this thread is building
struct Span { u32 first, raw; pt::QuadsRec q; };   // first quad in the model's range; raw records [raw, raw + q.count)
struct Range { u32 base = 0; std::vector<Span> span; std::vector<pt::Raw> raw; };   // base = write address of its first quad, 0 = the model has none
struct Work { u32 frame = 0; bool floatLost = false; Range k[kKinds]; };   // frame 0 = the host is not ready
thread_local Work t_w[2]; thread_local u32 t_depth;   // vectors keep their memory; 2 = an object particle could build a model of its own

float Track(u32 tr, float t) {   // integral over the life so far, the game's own keys
    const u32 type = W(tr + 0xA);
    if (!type) return F(tr + 4) * t;
    const bool cubic = type != 1;
    u32 k = D(tr + 4);
    while (t > F(k + 4)) k += cubic ? 28 : 20;
    return pt::EvalKey(static_cast<const float*>(P(k)), cubic, true, t);
}
float Value(u32 tr, float t) {   // AFFA70 / AFFAE0: value now
    const u32 type = W(tr + 0xA);
    if (!type) return F(tr + 4);
    const bool cubic = type != 1;
    u32 k = D(tr + 4);
    while (t > F(k + 4)) k += cubic ? 28 : 20;
    return pt::EvalKey(static_cast<const float*>(P(k)), cubic, false, t);
}
// B08210: position of a floating particle; true = it is drawn (then it lies on the water plane, y = 0)
bool FloatPosition(u32 p, u32 def, float t, float opacity, float* out) {
    const float x = Track(D(def + 0x2C), t) * (F(p + 0x44) / 100.0f);
    for (u32 i = 0; i < 3; ++i) out[i] = F(p + 0x18 + 4 * i) * x + F(p + 0xC + 4 * i);
    if (0.004000000189989805f > (F(p + 0x5C) * Value(D(def + 0x38), t)) * opacity) return false;
    out[1] = 0.0f;
    return true;
}
// B09510: the light of a sprite (p+60h) gets its place, colour and radius when the sprite is drawn
void LightOf(u32 m, u32 p, u32 def, float t, const float* pos, float opacity, float scale, const float* viewZ) {
    const float alpha = (F(p + 0x5C) * Value(D(def + 0x38), t)) * opacity, size = F(p + 0x58) * Value(D(def + 0x88), t);
    const float depth = ((pos[0] * viewZ[0] + pos[1] * viewZ[1]) + pos[2] * viewZ[2]) + viewZ[3];
    float ratio = (size * scale) / depth;
    if (0.0f > ratio) ratio = 0.0f; else if (ratio > 1.0f) ratio = 1.0f;
    const float base = 1.0f - ratio;
    if (!B(def + 0x65) && 0.007000000216066837 > base * base * alpha) return;
    const bool moved = B(m + 0x1B0) != 0;
    if (moved && !(B(m + 0x5C) & 2)) This<void>(0xB6DB70, m);
    const u32 light = D(p + 0x60);
    const float at[3] = {moved ? pos[0] + F(m + 0x120) : pos[0], moved ? pos[1] + F(m + 0x124) : pos[1], moved ? pos[2] + F(m + 0x128) : pos[2]};
    const float colour[4] = {Value(D(def + 0x3C), t), Value(D(def + 0x40), t), Value(D(def + 0x44), t), 1.0f}, radius = size > 0.01f ? size : 0.01f;
    for (u32 i = 0; i < 3; ++i) F(light + 0x1EC + 4 * i) = at[i];
    This<void>(0x4B62E0, light, A(colour));
    F(light + 0x1F8) = radius;
}
void Position(u32 p, u32 def, bool sprite, float t, const float* cam, float* out) {   // B09510 / B06B10: position of this frame
    const float life = F(p + 0x44) / 100.0f;
    const float vel = Track(D(def + 0x2C), t) * life, along = Track(D(def + 0x30), t);
    const float glob = (Track(D(def + 0x34), t) * life) * F(p + 0x4C);
    for (u32 i = 0; i < 3; ++i) out[i] = (F(p + 0x18 + 4 * i) * vel + ((along * cam[i]) * life) * F(p + 0x48)) + glob * F(0xE13028 + 4 * i);
    if (const u32 extra = sprite ? D(def + 0x48) : 0) {
        const float x = Track(extra, t) * life;
        for (u32 i = 0; i < 3; ++i) out[i] += x * F(p + 0x24 + 4 * i);
    }
    for (u32 i = 0; i < 3; ++i) out[i] += F(p + 0xC + 4 * i);
}
void Pack(pt::Raw& r, u32 p, const float* pos, u32 flags) {
    memcpy(r.pos, pos, 12); r.flags = flags;
    const auto at = [](u32 a) { return static_cast<const __m128i*>(P(a)); };
    __m128i* const d = reinterpret_cast<__m128i*>(&r);
    _mm_storeu_si128(d + 1, _mm_loadu_si128(at(p + 0x30)));   // frame base next rate
    _mm_storeu_si128(d + 2, _mm_loadu_si128(at(p + 0x40)));   // age life camSpread globSpread
    _mm_storeu_si128(d + 3, _mm_loadu_si128(at(p + 0x50)));   // rot rotRate size alpha
    _mm_storeu_si128(d + 4, _mm_loadu_si128(at(p + 0x18)));   // dir
}

// B05550 of container c. matrix = view (or world * view when the model moves as a whole), opacity = emitter +24h
void Container(Work& w, u32 m, u32 c, u32 matrix, float scale, float opacity) {
    D(c + 0x28) = 0;
    if (!D(c + 0x18)) return;
    const u32 set = D(D(c + 8) + 0xC);
    if (!B(set + 0x2C)) return;
    const int count = static_cast<int>(D(c + 0x1C));
    if (count <= 0) return;
    const u32 rows = D(c + 0xC), parts = D(c + 0x14);
    if (B(set + 0x24)) {   // B05586: depth by last frame's positions, then the exe's own sort
        for (int i = 0; i < count; ++i) {
            const u32 row = rows + 8 * i, p = parts + 0x6C * W(row);
            F(row + 4) = ((F(p + 4) * F(matrix + 0x18) + F(p) * F(matrix + 8)) + F(p + 8) * F(matrix + 0x28)) + F(matrix + 0x38);
        }
        if (static_cast<int>(D(c + 0x10)) > 1 && count >= 2) reinterpret_cast<void(__fastcall*)(int, int, u32)>(0xB05420)(0, count - 1, rows);
    }
    alignas(16) float axes[16] = {}, rhs[16];   // B055F0: what the emitters get as "camera"
    if (!B(m + 0x1B0) && !B(m + 0x1B1)) {
        memcpy(rhs, P(m + 0x298), 64);
        This<u32>(0x413920, This<u32>(0xB6DB60, m), A(axes), A(rhs));
    } else axes[0] = axes[5] = axes[10] = axes[15] = 1.0f;
    const float* const cam = axes + 4;
    pt::QuadsRec q{};
    const u32 view = This<u32>(0xB6FCB0, D(D(0xF8C274) + 0x1C));
    for (u32 k = 0; k < 4; ++k) q.viewZ[k] = F(view + 8 + 16 * k);
    for (u32 k = 0; k < 3; ++k) { q.cam[k] = cam[k]; q.glob[k] = F(0xE13028 + 4 * k); }
    q.scale = scale; q.opacity = opacity;

    struct Out { u32 first = 0, raw = 0, n = 0; int room = 0; bool open = false; pt::Raw* at = nullptr; } out[kKinds];
    const auto open = [&](u32 k) {
        Range& r = w.k[k]; Out& o = out[k];
        o.open = true; o.room = static_cast<int>(D(m + kLeft[k]));
        if (!w.frame || (k < 2 ? !r.base : w.floatLost)) o.room = 0;
        o.first = r.base ? (D(m + kCursor[k]) - r.base) / kQuad[k] : 0; o.raw = static_cast<u32>(r.raw.size());
        r.raw.resize(o.raw + static_cast<u32>(count));
        o.at = r.raw.data() + o.raw;
    };
    u32 emitted = 0, lights = 0, loops = 0, objects = 0, tracers = 0;
    for (int i = 0; i < count; ++i) {
        const u32 p = parts + 0x6C * W(rows + 8 * i), def = D(p + 0x64), emit = D(D(def) + 0x28);
        if (i + 2 < count) _mm_prefetch(static_cast<const char*>(P(parts + 0x6C * W(rows + 8 * (i + 2)))), _MM_HINT_T0);
        const float t = pt::LifePercent(F(p + 0x40), F(p + 0x44));
        if (emit == kObject || emit == kTracer) {   // no quads: the exe moves the attached object / trace line (its own models)
            emitted += This<u32>(emit, def, p, t, 0u, A(axes), scale);
            ++(emit == kObject ? objects : tracers);
            continue;
        }
        if (emit != kSprite && emit != kAxial && emit != kFloating) { Refuse(W_EMITTER, def, emit); continue; }   // B00CE0 makes five classes, all named above
        const bool floating = emit == kFloating, loop = B(def + 0x4C) && B(def + 0x61);
        const u32 k = floating ? 2 : B(def + 0x65) ? 1 : 0;
        Out& o = out[k];
        if (!o.open) open(k);
        if (static_cast<int>(o.n) >= o.room) { ++g_why[W_NO_ROOM]; continue; }   // 122F4xx: the exe leaves the particle alone, too
        const u32 id = DefId(def, w.frame);
        if (!id) { ++g_why[W_TYPE]; continue; }
        u32 flags = id - 1;
        float pos[3];
        bool drawn = true;
        if (floating) drawn = FloatPosition(p, def, t, opacity, pos); else Position(p, def, emit == kSprite, t, cam, pos);
        memcpy(P(p), pos, 12);
        if (loop) { (void)This<float>(0xB0C8B0, p); flags |= pt::RF_FRAME_DONE; ++loops; }
        if (!drawn) continue;
        if (emit == kSprite && D(p + 0x60)) { LightOf(m, p, def, t, pos, opacity, scale, q.viewZ); ++lights; }
        ++emitted;
        Pack(o.at[o.n++], p, pos, flags);
    }
    for (u32 k = 0; k < kKinds; ++k) {
        Out& o = out[k];
        if (!o.open) continue;
        Range& r = w.k[k];
        g_kind[k] += o.n; g_parts += o.n;
        if (k < 2 || r.base) D(m + kCursor[k]) += o.n * kQuad[k];
        D(m + kLeft[k]) -= o.n;
        const bool send = o.n && r.base;
        r.raw.resize(o.raw + (send ? o.n : 0));
        if (!send) continue;
        Span s{o.first, o.raw, q};
        s.q.count = o.n;
        if (k == 2) s.q.flags |= pt::QF_FLOAT;
        r.span.push_back(s);
    }
    D(c + 0x28) = emitted;
    ++g_containers; g_lights += lights; g_loops += loops; g_objects += objects; g_tracers += tracers;
}

std::atomic<u32> g_lastFrame;
void LogLine(const char* why) {
    char reasons[384] = ""; int n = 0;
    for (int i = 0; i < W_COUNT; ++i) n += sprintf_s(reasons + n, sizeof reasons - n, "%s%s %u", i ? ", " : "", kWhy[i], g_why[i].load());
    ultra::Log("particles64%s: models %u, containers %u, particles %u (main %u, alternate stream %u, floating %u; lights %u, looping frames %u) | objects moved %u, tracers moved %u | emitters skipped: model faded %u, too far %u | types sent %u, send failed %u | not drawn: %s",
               why, g_models.load(), g_containers.load(), g_parts.load(), g_kind[0].load(), g_kind[1].load(), g_kind[2].load(), g_lights.load(), g_loops.load(), g_objects.load(), g_tracers.load(),
               g_faded.load(), g_far.load(), g_defs.load(), g_sendFail.load(), reasons);
    ultra::Log("BSPCHECK particles64_bad=%u particles64_containers=%u", g_sendFail.load() + g_why[W_EMITTER].load() + g_why[W_TYPE].load() + g_why[W_OTHER_MODEL].load() + g_why[W_FLOAT_RANGE].load(), g_containers.load());
}
void AtExit() { LogLine(" (end)"); }
void Tick(u32 frame) {   // first build of a frame, any thread
    u32 last = g_lastFrame.load(std::memory_order_relaxed);
    if (last == frame || !g_lastFrame.compare_exchange_strong(last, frame)) return;
    if (!last) {
        ultra::CompRegister("particles64", "replace", [](ultra::CompStats& s) { s.calls = g_containers.load(); s.fallback = 0; s.bad = g_sendFail.load(); });
        ultra::AddFlush(&AtExit);
    }
    if (frame % 1200 == 0) LogLine("");
}

// the records of one range. src = its first byte on this side, at = its offset in vb
void FlushRange(const Range& r, u32 kind, const void* vb, u32 at, const uint8_t* src) {
    const u32 quad = kQuad[kind];
    for (const Span& s : r.span)
        for (u32 i = 0; i < s.q.count; i += pt::kChunk) {
            pt::QuadsRec q = s.q;
            const u32 first = (s.first + i) * quad;
            q.count = s.q.count - i < pt::kChunk ? s.q.count - i : pt::kChunk;
            q.offset = at + first;
            if (!ultra::r4shadow::PtSend(pt::OP_PT_QUADS, &q, sizeof q, r.raw.data() + s.raw + i, q.count * static_cast<u32>(sizeof(pt::Raw)), nullptr, 0, vb)) ++g_sendFail;
            else if (kind == 2) ultra::r4shadow::BufClaim(src + first, q.count * quad);
        }
}
void Emitters(Work& w, u32 m, u32 matrix, float scale) {   // AF5E90 -> AFF7F0 -> B05550
    for (int i = 0; i < static_cast<int>(D(m + 0x198)); ++i) {
        const u32 em = D(D(m + 0x194) + 4 * i), c = D(em + 0x10);
        if (!c) continue;
        const float limit = F(D(em + 8) + 0x1D8);
        if (0.004f > limit) { F(em + 0x24) = limit; ++g_faded; continue; }   // the model itself is faded out (most builds): the distance fade can only lower it, nothing is drawn either way
        const float fade = This<float>(0xAFAA20, D(em + 0xC), F(m + 0x1E0));
        const float v = limit > fade ? fade : limit;
        F(em + 0x24) = v;
        if (0.004f > v) { ++g_far; continue; }
        if (D(em + 8) != m) { Refuse(W_OTHER_MODEL, D(em + 8), m); continue; }
        Container(w, m, c, matrix, scale, v);
    }
}
void SetCount(u32 geometry, u32 quads) {   // AF671F..AF6777
    D(This<u32>(0xB732C0, geometry, 0u) + 0x10) = quads * 4;
    D(This<u32>(0xB732C0, geometry, 0u) + 0x18) = quads * 2;
}
}  // namespace

// AF63A0 thiscall(model, camera), ret 4
extern "C" void __cdecl pt_frame(unsigned m, unsigned camera) {
    const float lod = This<float>(0xAF6300, m, camera) * F(m + 0x1DC);
    for (const u32 count : {0x1F4u, 0x1F0u}) if (static_cast<int>(D(m + count)) > 10000) D(m + count) = 10000;   // 122F3F0
    F(m + 0x1D8) = lod;
    D(m + 0x1C0) = 0; D(m + 0x1D0) = 0;
    const u32 manager = D(0xF8C274), floats = D(m + 0x1F8), quads[2] = {D(m + 0x1F4), D(m + 0x1F0)};
    ultra::fastpt::Range taken[2] = {};
    const bool have = (quads[0] || quads[1]) && ultra::fastpt::Take(m, &taken[0], &taken[1]);
    if (!have && (quads[0] || quads[1])) Refuse(W_RANGE, quads[0], quads[1]);
    D(m + 0x1C4) = floats ? D(manager + 0x28) : 0;
    D(m + 0x1CC) = quads[1]; D(m + 0x1B8) = quads[0]; D(m + 0x1BC) = floats;

    Work& w = t_w[t_depth++ & 1];
    w.floatLost = false;
    w.frame = ultra::r4shadow::PtReady();
    if (w.frame) Tick(w.frame); else Refuse(W_NOT_READY, 0, 0);
    for (u32 k = 0; k < kKinds; ++k) { w.k[k].base = k < 2 && have ? D(m + kCursor[k]) : 0; w.k[k].span.clear(); w.k[k].raw.clear(); }
    const void* floatVb = nullptr; u32 floatAt = 0;
    if (const u32 at = D(m + 0x1C4); at && static_cast<int>(floats) > 0) {   // AF0C90 holds the range of all models locked (main thread)
        floatVb = ultra::r4shadow::BufLockedAt(P(at), floats * kQuad[2], &floatAt);
        if (floatVb) w.k[2].base = at; else { w.floatLost = true; Refuse(W_FLOAT_RANGE, at, floats); }
    }
    alignas(16) float local[16];
    u32 matrix;
    if (B(m + 0x1B0)) {
        if (!(B(m + 0x5C) & 2)) This<void>(0xB6DB70, m);
        matrix = This<u32>(0x413920, m + 0xF0, A(local), This<u32>(0xB6FCB0, camera));
    } else matrix = This<u32>(0xB6FCB0, camera);
    Emitters(w, m, matrix, 1.0f / F(camera + 0x1C4));
    B(m + 0x1D4) = 1;
    for (u32 k = 0; have && k < 2; ++k) {
        if (!quads[k]) continue;
        FlushRange(w.k[k], k, P(taken[k].vb), taken[k].at, nullptr);
        ultra::fastpt::Release(taken[k]);
    }
    if (w.k[2].base) FlushRange(w.k[2], 2, floatVb, floatAt, static_cast<const uint8_t*>(P(w.k[2].base)));
    ++g_models; --t_depth;

    const u32 used = floats - D(m + 0x1BC);
    D(m + 0x1F8) = used;
    if (used) This<void>(0xAF0540, manager, used * 4);
    SetCount(D(m + 0x1B4), quads[0] - D(m + 0x1B8));
    SetCount(D(m + 0x1C8), quads[1] - D(m + 0x1CC));
}
