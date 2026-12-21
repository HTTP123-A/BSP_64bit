// cloud_puffs.cpp - CloudPuffs: how the puffs of one kind of cloud are added, sorted, lit and drawn (the exe's maths and order, unchanged).
// Native 64-bit code (cloud_puffs.h): no address of the exe, no call by address, no 32-bit pointer field, no address arithmetic; tools/checks/native64_done.tsv keeps it so.
// Where the exe loops by index, so does this (BC3F0D); the sort is the game's own qsort (BC3430 pushes BC2FE0 to BFC350) over plain indices.
#include "cloud_puffs.h"
#include "own/native64/marshal_cloud_puffs.h"
#include "own/crt/crt2008_shim.h"
#include <algorithm>
#include <climits>

namespace effects {
namespace {
Vec3 unitOrNothing(Vec3 v) { const float size = lengthAsExe(v); return v * (size > 0.0f ? 1.0f / size : 0.0f); }
// the exe's smaller / larger of two (481C90, 481D40, BC4053): not std::min / std::max, a not-a-number "have" gives the other
float lowerOf(float have, float other) { return other > have ? have : other; }
float higherOf(float have, float other) { return have > other ? have : other; }
bool isNear(Vec3 offset, float reach) {                                   // BC32F0: inside the box of half side reach, then inside the ball (the squares as floats, 4193E0)
    for (const float v : {offset.x, offset.y, offset.z}) if (std::fabs(v) > reach) return false;
    const float xx = offset.x * offset.x, yy = offset.y * offset.y, zz = offset.z * offset.z;
    const float squared = static_cast<float>(static_cast<double>(xx) + yy + zz), reachSquared = static_cast<float>(static_cast<double>(reach) * reach);
    return reachSquared >= squared;
}
// BC2FE0: the farthest first; the answer is cut to a whole number, so puffs less than 1 m apart count as equal and the sort leaves them where the exe's qsort does
int fartherFirst(void*, const void* first, const void* second) {
    const Puff* a = *static_cast<Puff* const*>(first);
    const Puff* b = *static_cast<Puff* const*>(second);
    const float delta = b->distance - a->distance;                        // BC2FE0, BF7435: the difference cut to a whole number; not-a-number and a difference too large turn into INT_MIN
    return delta >= -2147483648.0f && delta < 2147483648.0f ? static_cast<int>(delta) : INT_MIN;
}
}  // namespace

void CloudPuffs::addPuff(Vec3 place, float angle, float size) {
    constexpr double kNearPart = 0.45f;                                   // a double in the exe (CF1748)
    const float half = size * 0.5f;
    for (std::size_t i = 0; i < puffs.size(); ++i)                       // BC3F0D: an index loop as the exe
        if (isNear(place - puffs[i]->place, static_cast<float>(puffs[i]->size * kNearPart + half))) return;
    Puff* made = bridge::makePuff(static_cast<s32>(puffs.size()), place, angle, size);
    if (!made) return;
    if (static_cast<s32>(puffs.size()) == room) room = std::max(static_cast<s32>(2u * static_cast<u32>(room)), 1);   // the game's growth: twice its room, at least 1
    puffs.push_back(made);
    if (publishPuff) publishPuff(*this, made);
    shell->radius = higherOf(shell->radius, length(place) + size);
    shell->lowest = {lowerOf(shell->lowest.x, place.x - size), lowerOf(shell->lowest.y, place.y - size), lowerOf(shell->lowest.z, place.z - size)};
    shell->highest = {higherOf(shell->highest.x, place.x + size), higherOf(shell->highest.y, place.y + size), higherOf(shell->highest.z, place.z + size)};
}

void CloudPuffs::scatterPuffs(const Vec3* middle, float nearest, float farthest, float count, float size) {
    constexpr float kAny = 100.0f;
    for (s32 i = 0; static_cast<double>(i) < static_cast<double>(count); ++i) {                          // BC42BA: count as a double against i
        Vec3 way;
        way.x = bridge::random(-kAny, kAny);
        way.y = bridge::random(-kAny, kAny);
        way.z = bridge::random(-kAny, kAny);
        way = unitOrNothing(way);
        const float distance = bridge::random(nearest, farthest);
        const Vec3 place = *middle + way * distance;
        addPuff(place, bridge::random(0.0f, kFullTurn), size);
    }
}

void CloudPuffs::sortFrom(Vec3 way) {
    const Vec3 eye = normalizedAsExe(way) * shell->radius;
    for (std::size_t i = 0; i < puffs.size(); ++i) puffs[i]->distance = length(eye - puffs[i]->place);
    if (puffs.size() < 2) return;
    crt2008::qsort_ctx(puffs.data(), puffs.size(), sizeof(Puff*), &fartherFirst, nullptr);
}

float CloudPuffs::lightThrough(s32 number, float thinness, const Matrix& view) const {                                        // the puffs before it stand nearer to the light
    const auto onScreen = [&view](const Puff& puff) { return view.pose().toWorld(puff.place); };
    const Puff& puff = *puffs[static_cast<std::size_t>(number)];
    const Vec3 here = onScreen(puff);
    float light = 1.0f;
    for (s32 i = 0; i < number; ++i) {
        const Puff& other = *puffs[static_cast<std::size_t>(i)];
        const Vec3 there = onScreen(other);
        const float dx = here.x - there.x, dy = here.y - there.y;
        const float apart = std::sqrt(dy * dy + dx * dx);
        light *= std::clamp(apart / (other.size + puff.size) + thinness, 0.0f, 1.0f);
    }
    return light;
}

void CloudPuffs::blurLight(int which, float blur) {                      // the mean of the light of all puffs nearby; its own counts twice
    for (Puff* puff : puffs) {
        float sum = puff->light[which], count = 1.0f;
        for (const Puff* other : puffs) {
            if (!(puff->size * blur > length(other->place - puff->place))) continue;     // fcompi / jbe of BC3BD2: a not-a-number distance does not count
            sum += other->light[which];
            count += 1.0f;
        }
        puff->shade[which] = sum / count;
    }
}

float CloudPuffs::computeLight(int which, Vec3 toLight, float thinness, float blur) {
    if (puffs.empty()) return 0.0f;                                       // guard (changes/effects_clean.tsv): the exe divides 0 by 0 here (BC3AC2) and the light of a cloud without puffs is not-a-number
    constexpr float kLightDistance = 1000.0f;
    sortFrom(Vec3{} - toLight);
    const Vec3 eye = toLight * kLightDistance, middle{0, 0, 0}, up = dot(Vec3{0, 1, 0}, toLight) > 0.9f ? Vec3{0, 0, 1} : Vec3{0, 1, 0};
    Matrix view;
    bridge::lookAt(&view, eye, middle, up);
    float sum = 0.0f;
    for (s32 i = 0; i < static_cast<s32>(puffs.size()); ++i) {
        Puff& puff = *puffs[static_cast<std::size_t>(i)];
        const float light = lightThrough(i, thinness, view);
        sum += light;
        puff.light[which] = light;
        puff.opacity = static_cast<u8>(static_cast<s32>(bridge::random(0.6f, 0.75f) * 255.0f));
    }
    const float brightness = sum / static_cast<float>(puffs.size());       // BC3AC2, before the blur
    blurLight(which, blur);
    const float half = (shell->highest.y - shell->lowest.y) * 0.5f, middleHeight = shell->lowest.y + half;                                         // the lower half gets dark
    for (Puff* puff : puffs) {
        const float depth = std::clamp(higherOf(middleHeight - puff->place.y, 0.0f) / half, 0.0f, 1.0f);
        puff->shade[0] *= 1.0f - depth;
        puff->shade[1] = depth;
    }
    return brightness;
}

void CloudPuffs::writeQuads(u32 buffer) const {
    for (std::size_t i = 0; i < puffs.size(); ++i) bridge::writeQuad(shell, puffs[i], buffer);
}

void CloudPuffs::writeIndices(u16* index) const {
    for (const Puff* puff : puffs)
        for (int corner : {0, 1, 2, 2, 3, 0}) *index++ = static_cast<u16>(puff->number * 4 + corner);
}

bool CloudPuffs::numberAt(s32 i, u32& number) const {
    if (i < 0 || static_cast<std::size_t>(i) >= puffs.size()) return false;
    number = static_cast<u32>(puffs[static_cast<std::size_t>(i)]->number);
    return true;
}

void CloudPuffs::end() {
    for (Puff* puff : puffs) if (puff) bridge::letGoPuff(puff);           // the exe's loop of BC4660: the objects go, each place is emptied
    puffs.clear();
}

// ---- the owners of the kinds
Owners<CloudPuffs>& cloudKinds() { static Owners<CloudPuffs> owners; return owners; }

// the owner of a kind; a kind made before its owner could be (the game makes it, a captured state) is taken over: from then on the shell holds no second list
CloudPuffs& puffsOf(Legacy32_CloudKind* shell) {
    CloudPuffs& puffs = *cloudKinds().adopt(native64::shellAddress(shell), [shell](CloudPuffs& taken) {
        native64::Check game;
        native64::CloudPuffsMarshal::importFrom(*shell, taken, game);
        const u32 block = shell->puffs.items.address;
        native64::CloudPuffsMarshal::emptyPointers(*shell);
        if (block) bridge::releaseBlock(block);                            // the exe's block of the list is no use any more
    });
    puffs.shell = shell;
    return puffs;
}
}  // namespace effects
