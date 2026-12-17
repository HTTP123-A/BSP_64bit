// terrain_blend_sample.cpp - a terrain value between two map places: each place is sampled through the terrain's sampler
// (plus the object's offset), then the two are mixed by t.
#include "own/shared/game.h"
#include "own/shared/exe_frame.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace scene_terrain_blend_sample {
namespace {
using namespace ::game;

struct BlendSampler { Ref<void> terrain; float offset; };
static_assert(offsetof(BlendSampler, offset) == 0x4);
struct Place { u32 x, z; };                                   // passed on by value as two words
constexpr int kSample = 2;                                    // table slot of the sampler: sample(float* to, x, z)
constexpr u32 kFrameBytes = 12;                               // push ecx (the first sample), esi, edi

// AEAFA0
// the two samples live where the exe has them: the first in its push ecx slot (it starts as the sampler's address), the
// second in the argument slot of the first place; the result is left there, too
float sample(BlendSampler* self, const Place* from, const Place* to, float t) {
    const u32 entry = cpu().esp;
    float& first = frameWord<float>(entry, -4);
    float& second = frameWord<float>(entry, 4);
    first = std::bit_cast<float>(addressOf(self));
    ExeFrame frame(kFrameBytes);
    void* sampler = call<void*>(::game::exe::fn::scene::fn_ADEA70, self->terrain);
    callVirtual(sampler, kSample, {&first, from->x, from->z});
    first = first + self->offset;
    sampler = call<void*>(::game::exe::fn::scene::fn_ADEA70, self->terrain);
    callVirtual(sampler, kSample, {&second, to->x, to->z});
    second = second + self->offset;
    const float mixed = static_cast<float>(double(second) * t + (1.0 - double(t)) * double(first));
    second = mixed;
    return mixed;
}

x32::Rep rows[] = {
    {0xAEAFA0, "scene_terrain_blend_sample", "sample", GAME_MEMBER(sample)},
};
const bool installed = install(rows);
extern "C" const x32::Fn k3a_00AEAFA0 = GAME_MEMBER(sample); extern "C" void k3_00AEAFA0(x32::Cpu& c) { k3a_00AEAFA0(c); }   // K3 direct target
}  // namespace
}  // namespace scene_terrain_blend_sample
