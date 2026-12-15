// particle_packet.h (particles64_1412 / finish6_fx_1412, 14/12/2026): particles cross to the 64-bit host as RECORDS instead of finished vertices.
// The 32-bit side (features\particles64.cpp) keeps what the game reads back: draw order (sort), position p+0..8, texture frames of looping types (random numbers),
// attached lights. The host evaluates the rest (size, rotation, colour, alpha, distance fade, atlas frames) and writes the 4 vertices per quad (224 bytes) into the
// range of the dynamic vertex buffer the game has taken. The game's own vertex shader widens the quad (corner angle + size are vertex data), so draws, shaders and blend
// state stay the game's. No exe pointers cross: particle types ("definitions") are sent once as blobs with ids.
// Math: B09510 ParticleSprite_EmitQuad / B06B10 ParticleAxial_EmitQuad, in float (main thread PC24 = the same roundings; pool helpers PC53 differ in the last bits).
#pragma once
#include <cmath>
#include <cstdint>
#include <cstring>

namespace pt {

constexpr uint16_t OP_PT_DEF = 0x1B0;      // DefRec + blob: particle type `id` is now this (sent before its first use, again when it changed)
constexpr uint16_t OP_PT_QUADS = 0x1B1;    // QuadsRec + Raw[count]
constexpr uint32_t kHostCapParticles = 64; // (32 = draft 1 of the packet, without floating types and the alternate stream) R4Header::reserved[r7s::kHostCapsIndex]
constexpr uint32_t kMaxDefs = 4096, kMaxBlob = 65536, kQuadBytes = 224, kVertBytes = 56;
constexpr uint32_t kFloatQuadBytes = 144, kFloatVertBytes = 36;   // B08210 (particles that float on the water)
constexpr uint32_t kChunk = 4096;          // particles per OP_PT_QUADS

enum : uint32_t { QF_FLOAT = 2 };   // QF_FLOAT: every particle of the record is of a floating type, quads of 144 bytes
enum : uint32_t { RF_DEF_MASK = 0xFFFF, RF_FRAME_DONE = 0x10000 };   // frame / next already advanced on the 32-bit side
enum Track : uint32_t { T_ROT, T_FRAME, T_ALPHA, T_SIZE, T_R, T_G, T_B, T_W, T_H, T_VEL, T_CAM, T_GLOB, T_COUNT };

#pragma pack(push, 4)
struct DefRec { uint32_t id, bytes; };
struct TrackDesc { uint32_t type, value /*float bits*/, first /*dword index in the blob*/, keys; };   // type 0 constant, 1 linear (5 floats per key), else cubic (7)
struct DefHead {
    uint32_t dwords;                       // blob size in dwords, head included
    uint32_t axial, floating, alt, blend, adv, loop, wrap, velAxis, mode;   // alt: alternate stream (type +65h)
    int32_t lo, hi;
    float axis[3];
    uint32_t atlas, atlasCount;            // dword index of {u16 u0, u16 v1(+12h), u16 u1(+14h), u16 v0(+16h)} per frame
    TrackDesc t[T_COUNT];
};
struct Raw {                               // 80 bytes per particle
    float pos[3]; uint32_t flags;          // final position of this frame, RF_*
    float frame, base, next, rate;         // +30h +34h +38h +3Ch
    float age, life, camSpread, globSpread;// +40h +44h +48h +4Ch
    float rot, rotRate, size, alpha;       // +50h +54h +58h +5Ch
    float dir[3]; uint32_t pad;            // +18h
};
struct QuadsRec {
    uint32_t vb, offset, count, flags;     // r4 buffer id, byte offset of the first quad, particles = quads of the range
    uint32_t pad[2];
    float viewZ[4];                        // view matrix column z (m13 m23 m33 m43)
    float cam[3], scale;                   // the axis B05550 hands to the emitter (+10h), projection factor
    float glob[3], opacity;                // E13028, emitter +24h
};
#pragma pack(pop)
static_assert(sizeof(Raw) == 80 && sizeof(QuadsRec) == 72 && sizeof(DefRec) == 8, "particle packet layout");

// ---- key tracks (AFFD20 / AFFCB0 integral, AFFA70 / AFFAE0 value). key: {start, end, value, c3, c4, c5, c6}
inline float EvalKey(const float* k, bool cubic, bool integral, float t) {
    if (!integral && t == k[0]) return k[2];
    const float x = t - k[0];
    float v = k[3] * x;
    if (!cubic) return integral ? (v * 0.5f + k[2]) * x + k[4] : v + k[2];
    if (integral) {
        v = v * 0.25f + k[4] * (1.0f / 3.0f);
        v = v * x + k[5] * 0.5f;
        v = v * x + k[6];
        return v * x + k[2];
    }
    v = v + k[4];
    v = v * x + k[5];
    return v * x + k[6];
}
inline float LifePercent(float age, float life) {
    const float t = (age * 100.0f) / life;
    return t > 100.0f ? 100.0f : t;
}

struct Def {                               // a checked blob (host side)
    const uint32_t* w; const DefHead* h;
    static bool Check(const uint32_t* w, uint32_t bytes) {
        if (bytes < sizeof(DefHead) || (bytes & 3)) return false;
        const DefHead& h = *reinterpret_cast<const DefHead*>(w);
        const uint32_t n = bytes / 4;
        if (h.dwords != n || !h.atlasCount || h.atlas > n || h.atlasCount > (n - h.atlas) / 2) return false;
        for (const TrackDesc& t : h.t)
            if (t.type && (!t.keys || t.first > n || t.keys > (n - t.first) / (t.type == 1 ? 5u : 7u))) return false;
        return true;
    }
    float Eval(Track i, bool integral, float t) const {
        const TrackDesc& d = h->t[i];
        float c; memcpy(&c, &d.value, 4);
        if (!d.type) return integral ? c * t : c;
        const bool cubic = d.type != 1;
        const uint32_t step = cubic ? 7 : 5;
        const float* k = reinterpret_cast<const float*>(w + d.first);
        for (uint32_t n = 1; n < d.keys && t > k[1]; ++n) k += step;
        return EvalKey(k, cubic, integral, t);
    }
};

inline int32_t Trunc(float v) { return v >= -2147483648.0f && v < 2147483648.0f ? static_cast<int32_t>(v) : INT32_MIN; }   // cvttss2si
inline uint32_t Channel(float v) { return 0.0f > v ? 0u : v > 255.0f ? 255u : v != v ? 0u : static_cast<uint32_t>(v); }
inline uint32_t FrameIndex(const DefHead& h, float frame) {   // floor, then B06A90
    const int32_t f = Trunc(std::floor(frame));
    int32_t i;
    if (h.wrap) { const int32_t n = static_cast<int32_t>(static_cast<uint32_t>(h.hi) - static_cast<uint32_t>(h.lo) + 1u); i = n > 0 ? h.lo + static_cast<int32_t>((static_cast<int64_t>(f) - h.lo) % n) : h.lo; }
    else i = f < h.lo ? h.lo : f > h.hi ? h.hi : f;
    return i < 0 ? 0u : static_cast<uint32_t>(i) >= h.atlasCount ? h.atlasCount - 1 : static_cast<uint32_t>(i);
}

// B08210: one floating particle -> 144 bytes. The 32-bit side sends only the ones the game draws (it needs the count itself), so there is no cut here.
inline void ExpandFloat(const Def& d, const QuadsRec& q, const Raw& p, uint8_t* out) {
    const DefHead& h = *d.h;
    const float t = LifePercent(p.age, p.life), life = p.life / 100.0f;
    float frame = p.frame, next = p.next;
    if (h.adv && !(p.flags & RF_FRAME_DONE)) { frame = ((d.Eval(T_FRAME, true, t) * life) * p.rate) + p.base; next = frame + 1.0f; }
    const float rotation = ((p.rotRate * 0.017453288659453392f) * d.Eval(T_ROT, true, t)) * life + p.rot;
    const float alpha = ((p.alpha * d.Eval(T_ALPHA, false, t)) * q.opacity) * 255.0f, size = p.size * d.Eval(T_SIZE, false, t);
    const uint32_t colour = Channel(d.Eval(T_B, false, t) * alpha) | Channel(d.Eval(T_G, false, t) * alpha) << 8 | Channel(d.Eval(T_R, false, t) * alpha) << 16 |
                            (h.blend == 1 ? 1u : Channel(alpha)) << 24;
    const uint16_t* const atlas = reinterpret_cast<const uint16_t*>(d.w + h.atlas);
    const uint16_t* const a = atlas + 4 * FrameIndex(h, frame), * const b = atlas + 4 * FrameIndex(h, next);
    const float mix = std::fmod(frame, 1.0f);
    const float angle[4] = {rotation + 3.1415927410125732f, rotation - 1.5707963705062866f, rotation + 1.5707963705062866f, rotation};
    for (int i = 0; i < 4; ++i, out += kFloatVertBytes) {
        const int u = (i & 1) ? 0 : 2, v = i < 2 ? 3 : 1;
        struct { float pos[3], angle; uint32_t colour; uint16_t uv[4]; float mix, size; } x = {{p.pos[0], p.pos[1], p.pos[2]}, angle[i], colour, {a[u], a[v], b[u], b[v]}, mix, size};
        static_assert(sizeof x == kFloatVertBytes, "vertex");
        memcpy(out, &x, kFloatVertBytes);
    }
}

// One particle -> 224 bytes at `out`. false = the game writes no quad for it (too faint).
inline bool Expand(const Def& d, const QuadsRec& q, const Raw& p, uint8_t* out) {
    const DefHead& h = *d.h;
    if (0.004f > q.opacity) return false;
    const float t = LifePercent(p.age, p.life), life = p.life / 100.0f;
    float frame = p.frame, next = p.next;
    if (h.adv && !(p.flags & RF_FRAME_DONE)) { frame = ((d.Eval(T_FRAME, true, t) * life) * p.rate) + p.base; next = frame + 1.0f; }   // B0C8B0 without looping
    float alpha = (p.alpha * d.Eval(T_ALPHA, false, t)) * q.opacity;
    float angle[4] = {}, horizontal[2], vertical[2], axis[3] = {1.0f, 1.0f, 1.0f};
    if (!h.axial) {
        const float size = p.size * d.Eval(T_SIZE, false, t);
        const float turn = static_cast<float>(d.Eval(T_ROT, true, t) * 0.017453288659453392);
        const float rotation = (p.rotRate * turn) * life + p.rot;
        const float depth = ((p.pos[0] * q.viewZ[0] + p.pos[1] * q.viewZ[1]) + p.pos[2] * q.viewZ[2]) + q.viewZ[3];
        float ratio = (size * q.scale) / depth;
        if (0.0f > ratio) ratio = 0.0f; else if (ratio > 1.0f) ratio = 1.0f;
        const float base = 1.0f - ratio;
        if (!h.alt && 0.007000000216066837 > base * base * alpha) return false;
        constexpr float pi = 3.1415927410125732f, half = 1.5707963705062866f, quarter = 0.7853981852531433f;
        angle[0] = (rotation - pi) + quarter; angle[1] = (rotation - half) + quarter; angle[2] = (half + rotation) + quarter; angle[3] = quarter + rotation;
        horizontal[0] = horizontal[1] = size;
        vertical[0] = vertical[1] = rotation;
    } else {
        if (alpha < 0.004f) return false;
        if (h.velAxis) {
            const float vel = d.Eval(T_VEL, false, t) * life, cam = d.Eval(T_CAM, false, t), glob = (d.Eval(T_GLOB, false, t) * life) * p.globSpread;
            for (int i = 0; i < 3; ++i) axis[i] = (vel * p.dir[i] + ((cam * q.cam[i]) * life) * p.camSpread) + glob * q.glob[i];
            const float len = std::sqrt((axis[0] * axis[0] + axis[1] * axis[1]) + axis[2] * axis[2]), s = len > 0 ? 1.0f / len : 0.0f;
            for (float& v : axis) v *= s;
        } else for (int i = 0; i < 3; ++i) axis[i] = h.axis[i];
        horizontal[0] = p.size * d.Eval(T_W, false, t); vertical[0] = p.size * d.Eval(T_H, false, t);
        horizontal[1] = vertical[1] = 0.0f;
        switch (h.mode) {
        case 0: horizontal[1] = -horizontal[0]; vertical[1] = -vertical[0]; break;
        case 1: horizontal[0] += horizontal[0]; vertical[1] = -vertical[0]; break;
        case 2: horizontal[1] = -horizontal[0] - horizontal[0]; horizontal[0] = 0; vertical[1] = -vertical[0]; break;
        }
    }
    alpha *= 255.0f;
    const uint32_t colour = Channel(d.Eval(T_B, false, t) * alpha) | Channel(d.Eval(T_G, false, t) * alpha) << 8 | Channel(d.Eval(T_R, false, t) * alpha) << 16 |
                            (h.blend == 1 ? 1u : Channel(alpha)) << 24;
    const uint16_t* const atlas = reinterpret_cast<const uint16_t*>(d.w + h.atlas);
    const uint16_t* const a = atlas + 4 * FrameIndex(h, frame), * const b = atlas + 4 * FrameIndex(h, next);
    const float mix = std::fmod(frame, 1.0f);
    for (int i = 0; i < 4; ++i, out += kVertBytes) {
        const int u = (i & 1) ? 2 : 0, v = ((i < 2) == !h.axial) ? 3 : 1;
        struct { float pos[3], angle; uint32_t colour; float axis[3], mix; uint16_t uv[4]; float w, h; uint16_t flag[2]; } x = {
            {p.pos[0], p.pos[1], p.pos[2]}, angle[i], colour, {axis[0], axis[1], axis[2]}, mix, {a[u], a[v], b[u], b[v]},
            horizontal[i / 2], vertical[i % 2], {static_cast<uint16_t>(h.axial ? 0x3C00 : 0), static_cast<uint16_t>(h.blend == 1 ? 0x3C00 : 0)}};
        static_assert(sizeof x == kVertBytes, "vertex");
        memcpy(out, &x, kVertBytes);
    }
    return true;
}

}  // namespace pt
