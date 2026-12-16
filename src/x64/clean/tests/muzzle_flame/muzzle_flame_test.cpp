// muzzle_flame_test.cpp - the flame of a shot must lie along the barrel (own/weapons/muzzle_flame.h, used by spawnShot in gun_fire.h), offline.
//   Bug (owner, B10.26): the muzzle flames of AA machine guns stood straight up, about 90 degrees off the barrel. spawnShot made the flames
//   with upright axes; the game turns them a quarter about x (a static matrix made at start-up), so their up axis lies along the barrel.
//   1. the game: Gun_SpawnShotAndEffects copies one static matrix for both flames; its start-up code fills it with the rotation about x
//      by the angle it reads (a quarter turn). The test reads both from bsp_hybrid.exe and compares the axes with flameAxes().
//   2. the flame in the world: for many barrels (yaw all round, elevation -10..88 degrees, ship roll +-20 degrees), the streak of a flame
//      (machinegun_shot_20mm / 30mm / 57mm.pes: Speed 0.1, VerticalSpeed 2, FollowDirection 1, any emitted direction) must lie within
//      5 degrees of the barrel's forward axis. The upright axes of B10.26 must fail this (the test would have caught the bug).
// Build and run: python -B src/x64/clean/tests/muzzle_flame/run.py [path of bsp_hybrid.exe]
#define _CRT_SECURE_NO_WARNINGS
#include "../../own/weapons/muzzle_flame.h"
#include <cstdio>
#include <cstring>
#include <vector>

namespace {
using namespace weapon_cpp;
using u8 = unsigned char;
using u32 = unsigned int;
int bad = 0, checks = 0;
void expect(bool ok, const char* what) { ++checks; if (!ok) { ++bad; printf("FAIL %s\n", what); } }

// ---- the game's file
struct Exe {
    std::vector<u8> bytes;
    struct Section { u32 va, size, raw, rawSize; };
    std::vector<Section> sections;
    u32 base = 0;
    bool load(const char* path) {
        FILE* f = fopen(path, "rb");
        if (!f) return false;
        fseek(f, 0, SEEK_END); bytes.resize(static_cast<size_t>(ftell(f))); fseek(f, 0, SEEK_SET);
        const bool read = fread(bytes.data(), 1, bytes.size(), f) == bytes.size(); fclose(f);
        if (!read) return false;
        const u32 pe = word(0x3C), count = half(pe + 6), optional = half(pe + 20);
        base = word(pe + 52);
        for (u32 i = 0, o = pe + 24 + optional; i < count; ++i, o += 40) sections.push_back({word(o + 12), word(o + 8), word(o + 20), word(o + 16)});
        return true;
    }
    u32 word(u32 offset) const { u32 v; memcpy(&v, &bytes[offset], 4); return v; }
    u32 half(u32 offset) const { return bytes[offset] | bytes[offset + 1] << 8; }
    const u8* at(u32 address, u32 length = 1) const {                     // nullptr: not in the file (a static that is zero at load)
        for (const Section& s : sections) {
            const u32 r = address - base;
            if (r >= s.va && r - s.va + length <= s.rawSize) return &bytes[s.raw + r - s.va];
        }
        return nullptr;
    }
    u32 wordAt(u32 address) const { u32 v; memcpy(&v, at(address, 4), 4); return v; }
    float floatAt(u32 address) const { float v; memcpy(&v, at(address, 4), 4); return v; }
    bool has(u32 address, std::initializer_list<u8> code) const {
        const u8* p = at(address, static_cast<u32>(code.size()));
        return p && memcmp(p, code.begin(), code.size()) == 0;
    }
};
constexpr u32 kSpawnShot = 0x72F830, kSpawnShotLength = 0x320;           // Gun_SpawnShotAndEffects, up to the flames

// the static matrix both flames are copied from: mov ecx, 16; mov esi, static; ...; rep movsd
std::vector<u32> flameStatics(const Exe& exe) {
    std::vector<u32> found;
    for (u32 a = kSpawnShot; a < kSpawnShot + kSpawnShotLength; ++a)
        if (exe.has(a, {0xB9, 0x10, 0, 0, 0, 0xBE})) found.push_back(exe.wordAt(a + 6));
    return found;
}
// the start-up code: movss xmm0, [angle]; lea edx, [esp]; mov ecx, static; movss [esp], xmm0; call rotation
struct StartUp { u32 angle = 0, rotation = 0; };
StartUp startUpOf(const Exe& exe, u32 matrix) {
    for (const auto& s : exe.sections) {
        for (u32 o = 0; o + 24 <= s.rawSize; ++o) {
            const u8* p = &exe.bytes[s.raw + o];
            if (p[0] != 0xF3 || p[1] != 0x0F || p[2] != 0x10 || p[3] != 0x05 || p[8] != 0x8D || p[9] != 0x14 || p[10] != 0x24 || p[11] != 0xB9) continue;
            u32 target; memcpy(&target, p + 12, 4);
            if (target != matrix || p[21] != 0xE8) continue;
            const u32 here = exe.base + s.va + o;
            u32 angle, relative; memcpy(&angle, p + 4, 4); memcpy(&relative, p + 22, 4);
            return {angle, here + 26 + relative};
        }
    }
    return {};
}
// the rotation, transcribed from its machine code (capstone, 16/12): s = fsin(a), c = fcos(a), z = a zero constant;
// row 0 (1 0 0), row 1 (0 c s), row 2 (0 z-s c), place 0, w 1. The test checks the bytes that store each row element.
bool rotationIs(const Exe& exe, u32 f, float angle, Axes* out) {
    const bool code = exe.has(f + 0x11, {0xD9, 0xFE}) && exe.has(f + 0x25, {0xD9, 0xFF})                       // fsin, fcos
                   && exe.has(f + 0x4C, {0xF3, 0x0F, 0x11, 0x08})                                                     // [eax]      = 1
                   && exe.has(f + 0x64, {0xF3, 0x0F, 0x11, 0x50, 0x14}) && exe.has(f + 0x69, {0xF3, 0x0F, 0x11, 0x58, 0x18})   // c, s
                   && exe.has(f + 0x78, {0xF3, 0x0F, 0x11, 0x60, 0x24}) && exe.has(f + 0x7D, {0xF3, 0x0F, 0x11, 0x50, 0x28}); // z-s, c
    if (!code) return false;
    const float zero = exe.floatAt(exe.wordAt(f + 0x44));                  // movss xmm4, [zero] at +0x40
    const float s = std::sin(angle), c = std::cos(angle);
    *out = {{1, 0, 0}, {0, c, s}, {0, zero - s, c}};
    return true;
}

// ---- the flame in the world
float degreesBetween(const Vec3& a, const Vec3& b) {
    const float cosine = dot(a, b) / (rootOf(length2(a)) * rootOf(length2(b)));
    return std::acos(cosine > 1.0f ? 1.0f : cosine < -1.0f ? -1.0f : cosine) / kDegree;
}
Axes rolled(float angle) { const float s = std::sin(angle), c = std::cos(angle); return {{c, s, 0}, {-s, c, 0}, {0, 0, 1}}; }
// the axes of the muzzle node in the world: elevation (about x), yaw (about y), then the roll of the ship
Axes barrel(float yaw, float elevation, float roll) { return turned(turned(turnAroundX(-elevation), turnAroundY(yaw)), rolled(roll)); }
// drawAxial with FollowDirection: the streak lies along direction * Speed + up * VerticalSpeed (the up of the effect's space)
Vec3 streak(const Axes& effect, const Vec3& emitted, float speed, float vertical) { return unitOf(turned(emitted, effect) * speed + effect.up * vertical); }
struct Worst { float degrees = 0.0f; float yaw = 0, elevation = 0, roll = 0; };
Worst worstFlame(const Axes& flame) {
    constexpr float kSpeed = 0.1f, kVertical = 2.0f;                       // machinegun_shot_20mm / 30mm / 57mm.pes, AxialParticle
    Worst worst;
    for (int y = 0; y < 24; ++y)
        for (int e = -10; e <= 88; e += 7)
            for (int r = -20; r <= 20; r += 10) {
                const float yaw = static_cast<float>(y) * 15.0f * kDegree, elevation = static_cast<float>(e) * kDegree, roll = static_cast<float>(r) * kDegree;
                const Axes muzzle = barrel(yaw, elevation, roll), effect = turned(flame, muzzle);
                for (int d = 0; d < 26; ++d) {                             // emitted directions all round (sphere emitter)
                    const float a = static_cast<float>(d % 13) * 0.4833f, b = (static_cast<float>(d / 13) - 0.5f) * 2.0f;
                    const Vec3 emitted = unitOf(Vec3{std::cos(a), b * 0.7f, std::sin(a)});
                    const float degrees = degreesBetween(streak(effect, emitted, kSpeed, kVertical), muzzle.forward);
                    if (degrees > worst.degrees) worst = {degrees, yaw / kDegree, elevation / kDegree, roll / kDegree};
                }
            }
    return worst;
}
bool near(const Vec3& a, const Vec3& b, float within) { return std::fabs(a.x - b.x) <= within && std::fabs(a.y - b.y) <= within && std::fabs(a.z - b.z) <= within; }
}  // namespace

int main(int argc, char** argv) {
    constexpr float kMostDegrees = 5.0f;
    // 1. against the game
    Exe exe;
    if (argc > 1 && exe.load(argv[1])) {
        const std::vector<u32> statics = flameStatics(exe);
        expect(statics.size() == 2, "spawnShot copies a static matrix for both flames (steady fire and fire effect)");
        if (!statics.empty()) {
            expect(statics.size() < 2 || statics[0] == statics[1], "both flames use the same static matrix");
            expect(exe.at(statics[0]) == nullptr, "the static matrix is zero in the file: made at start-up");
            const StartUp start = startUpOf(exe, statics[0]);
            expect(start.rotation != 0, "the start-up code that fills the static matrix is found");
            if (start.rotation != 0) {
                const float angle = exe.floatAt(start.angle);
                Axes game{};
                expect(std::fabs(angle - kHalfPi) < 1e-6f, "the start-up angle is a quarter turn");
                expect(rotationIs(exe, start.rotation, angle, &game), "the start-up rotation is the rotation about x (machine code as transcribed)");
                const Axes ours = flameAxes();
                expect(near(game.right, ours.right, 1e-6f) && near(game.up, ours.up, 1e-6f) && near(game.forward, ours.forward, 1e-6f),
                       "flameAxes() equals the game's flame matrix");
                printf("game: static %08X, angle %.7f at %08X, rotation %08X; up (%g %g %g)\n", statics[0], angle, start.angle, start.rotation, game.up.x, game.up.y, game.up.z);
            }
        }
    } else {
        printf("no bsp_hybrid.exe given: the comparison with the game is left out\n");
    }
    // 2. in the world
    const Axes flame = flameAxes();
    expect(near(flame.up, Vec3{0, 0, 1}, 1e-6f) && near(flame.forward, Vec3{0, -1, 0}, 1e-6f), "the flame's up lies along the barrel, its forward points down");
    const Matrix inMuzzle = flameInMuzzle(Vec3{0.25f, 0.1f, 1.5f});
    expect(inMuzzle.place.x == 0.25f && inMuzzle.place.y == 0.1f && inMuzzle.place.z == 1.5f && inMuzzle.value3C == 1.0f, "the flame stands at the barrel's place");
    const Worst now = worstFlame(flame), upright = worstFlame(kUpright);
    printf("flame against barrel: worst %.2f degrees (yaw %.0f, elevation %.0f, roll %.0f); upright axes (B10.26): worst %.1f degrees\n",
           now.degrees, now.yaw, now.elevation, now.roll, upright.degrees);
    expect(now.degrees <= kMostDegrees, "every flame lies within 5 degrees of its barrel");
    expect(upright.degrees > 45.0f, "the upright axes of B10.26 fail (the test sees the bug)");
    printf("%s: %d of %d checks\n", bad ? "FAIL" : "PASS", checks - bad, checks);
    return bad ? 1 : 0;
}
