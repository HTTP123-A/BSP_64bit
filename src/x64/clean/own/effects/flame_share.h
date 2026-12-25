// flame_share.h - a running effect drawn smaller than the game has it ([crew] fire_shrink, ships/deck_crew.cpp: a fire under the hoses' water).
// The game's own scalar on an effect (815370 EffectGroup_SetScalar -> ParticleModel::intensity) only fades: it is a factor on the alpha / the
// brightness of every particle (particle_layers.cpp buildFrame -> Layer::opacity), the flames stay as tall and as wide. Here each particle model
// has a share: when buildFrame has written the corners of its pictures, they are drawn in towards the model's place (the foot of the fire) and
// made smaller by the share, flames, smoke and hot air alike. The particles themselves (births, places, random numbers) are not touched.
// A model without a share costs one read of `used`. Not made smaller: the glow on the deck (its light), the sound, pictures flat on the water.
#pragma once
#include <atomic>
#include <cstdint>
#include <mutex>

namespace effects::flame_share {
constexpr int kMost = 128;                                                // models with a share at once: 2 burning ships x a few fires
struct Row { std::atomic<std::uint32_t> model{0}; std::atomic<float> share{1.0f}; };
inline Row rows[kMost];
inline std::atomic<int> used{0};
inline std::mutex writing;

inline float of(std::uint32_t model) {
    if (used.load(std::memory_order_acquire) == 0) return 1.0f;
    for (const Row& r : rows) if (r.model.load(std::memory_order_acquire) == model) return r.share.load(std::memory_order_relaxed);
    return 1.0f;
}
inline void set(std::uint32_t model, float share) {                       // 1 or more: the game's size, the row is free again
    if (model == 0) return;
    std::lock_guard<std::mutex> hold(writing);
    Row* free = nullptr;
    for (Row& r : rows) {
        const std::uint32_t is = r.model.load(std::memory_order_relaxed);
        if (is == 0 && !free) free = &r;
        if (is != model) continue;
        r.share.store(share, std::memory_order_relaxed);
        if (share >= 1.0f) { r.model.store(0, std::memory_order_release); used.fetch_sub(1, std::memory_order_release); }
        return;
    }
    if (share >= 1.0f || !free) return;
    free->share.store(share, std::memory_order_relaxed);
    free->model.store(model, std::memory_order_release);
    used.fetch_add(1, std::memory_order_release);
}
inline void forget(std::uint32_t model) { if (used.load(std::memory_order_acquire) != 0) set(model, 1.0f); }   // a model ends: its memory is used again

// the corners of a picture (particle_model.h SpriteCorner). `across` is a size only in a streak (elsewhere it holds the turn of the picture)
template <class Corner> void drawIn(Corner* corner, int count, float x, float y, float z, float share) {
    for (int i = 0; corner && i < count; ++i, ++corner) {
        corner->centre.x = x + (corner->centre.x - x) * share;
        corner->centre.y = y + (corner->centre.y - y) * share;
        corner->centre.z = z + (corner->centre.z - z) * share;
        corner->along *= share;
        if (corner->isStreak) corner->across *= share;
    }
}
// particle_layers.cpp: the share of every particle model of an effect (its address), the fading ones too; answers how many there are. The caller
// holds the game's effect lock and knows that the effect lives
int ofEffect(std::uint32_t effect, float share);
}  // namespace effects::flame_share
