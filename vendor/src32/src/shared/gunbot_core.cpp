// copied by L from MOD\migrate\ai\b8_gunbot (bit-exact harness there); edit there, not here.
// 08/12 claude2 ai_replace: + gb_score_pc53 / gb_better_pc53 / gb_trigger_pc53 (PC53 variants, native selftest ai_replace_selftest.cpp).
// B8 GunBot core (08/12, session L). Written from the exe disassembly; x87 at PC24 = one float rounding per operation.
// Branches follow FCOMI/COMISS: jbe/jb are taken on unordered (NaN).
#include "gunbot_core.h"
#include <math.h>

template <typename T> static float dist_t(const float* ownerPos, const float* candPos) {
    const float dx = ownerPos[0] - candPos[0];
    const float dy = ownerPos[1] - candPos[1];
    const float dz = ownerPos[2] - candPos[2];
    const float len2 = (float)(((T)dy * dy + (T)dx * dx) + (T)dz * dz);   // 0x42B2F0: chain in ST, fstp float
    return (static_cast<double>(len2) > 1e-10) ? sqrtf(len2) : 0.0f;
}
// dist is asked only after the early returns (dist = a float, or a function object that reads the positions)
template <typename D> static void score_t(GbScoreIo* io, D distOf) {
    io->accepted = io->askedZone2 = io->askedWeapon = io->flag = 0;
    if (!io->kind6) return;
    if (io->zone) {
        io->askedZone2 = 1;
        if (io->zone2) return;
    }
    int idx = 1, i = 0;
    for (; i < io->count; ++i, ++idx)                    // dead: every entry fails
        if (!io->dead && ((io->matchMask >> i) & 1u)) break;
    if (i >= io->count) return;
    const float dist = distOf();
    if (!(io->range > dist)) return;                     // fcompi range, dist; jbe rejects
    const int n = io->count - idx;
    const float score = static_cast<float>(n) * 10000.0f - dist;   // fild; fmul 10000.0; fsubrp
    if (!(score > io->best)) return;
    io->askedWeapon = 1;
    if (!io->weaponOk) return;
    io->accepted = 1;
    io->best = score;
    io->flag = io->attackFlag;
}

void gb_score(GbScoreIo* io) { score_t(io, [io] { return dist_t<float>(io->ownerPos, io->candPos); }); }
void gb_score_pc53(GbScoreIo* io) { score_t(io, [io] { return dist_t<double>(io->ownerPos, io->candPos); }); }
float gb_dist(const float* ownerPos, const float* candPos, int pc53) { return pc53 ? dist_t<double>(ownerPos, candPos) : dist_t<float>(ownerPos, candPos); }
void gb_score_dist(GbScoreIo* io, float dist) { score_t(io, [dist] { return dist; }); }

uint8_t gb_better(float score, float retained) {
    return (retained * 0.8f > score) ? 1 : 0;           // fmul qword 0.8f; fcompi; jbe -> 0
}
uint8_t gb_better_pc53(float score, float retained) {
    return ((double)retained * (double)0.8f > (double)score) ? 1 : 0;   // 24 x 24 bit product: exact in 53 bits
}

void gb_trigger(GbTriggerIo* io, uint8_t want, float dt) {
    if (io->req != want) {
        io->req = want;
        io->timer = want ? 0.1f : 0.3f;
        return;
    }
    const float t = io->timer;
    if (t >= 0.0f) io->timer = t - dt;                   // comiss t, 0; jb (t < 0 or NaN) skips
    if (io->timer <= 0.0f) io->committed = io->req;      // comiss 0, timer; jb (0 < timer or NaN) skips
}
void gb_trigger_pc53(GbTriggerIo* io, uint8_t want, float dt) { gb_trigger(io, want, dt); }
