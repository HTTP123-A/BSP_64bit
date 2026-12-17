// squadron_number_planes.cpp - a squadron numbers its planes and gives each a place in the formation: the leader the middle
// (0), the others alternately to the left (odd) and the right (even), each keeping its old side when it can.
#include "own/shared/game.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace planes_squadron_number_planes {
namespace {
using namespace ::game;

struct Plane { u8 unknown000[0x9D0]; s32 place; u8 unknown9D4[4]; s32 number; };
static_assert(offsetof(Plane, place) == 0x9D0 && offsetof(Plane, number) == 0x9D8);
struct Squadron { u8 unknown000[0x3CC]; s32 count; Ref<Plane> planes[1]; };
static_assert(offsetof(Squadron, count) == 0x3CC && offsetof(Squadron, planes) == 0x3D0);

constexpr s32 kTaken = -1;
constexpr u32 kTableBelowReturnAddress = 20;                              // bytes

// 7ED260
void numberPlanes(Squadron* self) {
    // the exe's table of places lies on its stack, 0x14 below the return address, 5 words long. A place number past 4 (or
    // below 0) reaches the exe's own frame and its caller's: the same guest words are used here, so it acts the same
    s32* const places = x32::gp<s32>(cpu().esp - kTableBelowReturnAddress);
    for (int i = 0; i < 5; ++i) places[i] = 0;
    for (s32 i = 0; i < self->count; ++i) {
        Plane* plane = self->planes[i].get();
        plane->number = i;
        places[self->planes[i].get()->place] = 1;
    }
    for (s32 i = 0; i < self->count; ++i) {
        if (i == 0) {
            self->planes[0].get()->place = 0;
            places[0] = kTaken;
            continue;
        }
        Plane* plane = self->planes[i].get();
        const s32 old = plane->place;
        s32 left = 1, right = 2;                                               // the first free place on each side
        if (places[1] < 0) do left += 2; while (places[left] < 0);
        if (places[2] < 0) do right += 2; while (places[right] < 0);
        if (left == right - 1 && old > 0 && old % 2 == 0) left += 2;           // both free at the same depth: a plane on the right stays there
        const s32 place = left < right ? left : right;
        plane->place = place;
        places[place] = kTaken;
    }
}

x32::Rep rows[] = {
    {0x7ED260, "planes_squadron_number_planes", "numberPlanes", GAME_MEMBER(numberPlanes)},
};
const bool installed = install(rows);
extern "C" const x32::Fn k3a_007ED260 = GAME_MEMBER(numberPlanes); extern "C" void k3_007ED260(x32::Cpu& c) { k3a_007ED260(c); }   // K3 direct target
}  // namespace
}  // namespace planes_squadron_number_planes
