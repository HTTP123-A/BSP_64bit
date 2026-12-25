// missile_look_marks.h - the board between the missiles and the picture. missile_look.cpp writes which scene nodes are the model of a missile and which running
// particle model is the fire at its tail; the walk over the scene (scene/scene_walk.cpp) and the particles (effects/particle_layers.cpp) say here that they
// have really drawn them, and the particles read which glow to add (missile_look.h). No game calls: tests/missile_look runs it as it is.
// Threads: a row is written by the job of its rocket; the walk and the particle jobs run after those jobs and only read, or set one flag. A question about a
// node that nobody watches costs one read when no missile flies, else a few. Memory of the game is never looked at from here: an address is only a name.
#pragma once
#include "missile_look.h"
#include <atomic>
#include <cstdint>
#include <mutex>

namespace weapons::missile::look {
// address -> number of a row. find() takes no lock. Open places, the next one when a place is taken
template <int kPlaces> class AddressMap {
    static_assert((kPlaces & (kPlaces - 1)) == 0);
public:
    int find(uint32_t address) const {                                     // -1: not in it
        if (used_.load(std::memory_order_acquire) == 0) return -1;
        for (int i = 0, at = first(address); i < kPlaces; ++i, at = (at + 1) & (kPlaces - 1)) {
            const uint64_t place = places_[at].load(std::memory_order_acquire);
            if (place == kEmpty) return -1;
            if (static_cast<uint32_t>(place >> 32) == address) return static_cast<int>(static_cast<uint32_t>(place));
        }
        return -1;
    }
    bool put(uint32_t address, int row) {                                  // false: full. An address that is there already gets the new row
        if (address <= kGoneAddress) return false;
        const std::lock_guard<std::mutex> guard(writing_);
        int open = -1;
        const uint64_t mine = static_cast<uint64_t>(address) << 32 | static_cast<uint32_t>(row);
        for (int i = 0, at = first(address); i < kPlaces; ++i, at = (at + 1) & (kPlaces - 1)) {
            const uint64_t place = places_[at].load(std::memory_order_relaxed);
            if (place != kEmpty && static_cast<uint32_t>(place >> 32) == address) { places_[at].store(mine, std::memory_order_release); return true; }
            if (open < 0 && (place == kEmpty || place == kGone)) open = at;
            if (place == kEmpty) break;
        }
        if (open < 0 || used_.load(std::memory_order_relaxed) >= kPlaces / 4 * 3) return false;
        places_[open].store(mine, std::memory_order_release);
        used_.fetch_add(1, std::memory_order_release);
        return true;
    }
    static constexpr int kAnyRow = -1;
    void drop(uint32_t address, int row = kAnyRow) {                        // with a row: only while it is that row's. The game uses memory again: the address may be another shot's by now
        if (used_.load(std::memory_order_acquire) == 0) return;
        const std::lock_guard<std::mutex> guard(writing_);
        for (int i = 0, at = first(address); i < kPlaces; ++i, at = (at + 1) & (kPlaces - 1)) {
            const uint64_t place = places_[at].load(std::memory_order_relaxed);
            if (place == kEmpty) return;
            if (static_cast<uint32_t>(place >> 32) != address) continue;
            if (row != kAnyRow && static_cast<int>(static_cast<uint32_t>(place)) != row) return;
            places_[at].store(kGone, std::memory_order_release);           // who looks further must pass here, unless nothing follows
            if (places_[(at + 1) & (kPlaces - 1)].load(std::memory_order_relaxed) == kEmpty)
                for (; places_[at].load(std::memory_order_relaxed) == kGone; at = (at - 1) & (kPlaces - 1)) places_[at].store(kEmpty, std::memory_order_release);
            if (used_.fetch_sub(1, std::memory_order_release) == 1)        // the last one: the places of the gone ones are open again
                for (auto& p : places_) p.store(kEmpty, std::memory_order_release);
            return;
        }
    }
    int used() const { return used_.load(std::memory_order_acquire); }
private:
    static constexpr uint32_t kGoneAddress = 1;
    static constexpr uint64_t kEmpty = 0, kGone = static_cast<uint64_t>(kGoneAddress) << 32;
    static int first(uint32_t address) { return static_cast<int>((address >> 4) * 2654435761u >> 16) & (kPlaces - 1); }
    std::atomic<uint64_t> places_[kPlaces]{};
    std::atomic<int> used_{0};
    std::mutex writing_;
};

inline constexpr int kMostShots = 256, kNodesPerShot = 12;                  // more burning rockets at once than that fly without a glow of ours
struct Marks {
    std::atomic<uint8_t> flame{0};                                         // Flame: what glows now
    std::atomic<uint8_t> isBehindLand{0};                                  // seen from the camera
    std::atomic<uint8_t> modelDrawn{0}, glowDrawn{0};                      // since the last picture
    std::atomic<float> toTail[3]{};                                        // metres, world axes: from the place of the shot (its middle) to its tail, where the fire is
};
inline Marks marks[kMostShots];
inline AddressMap<4096> modelNodes;                                        // nodes with a mesh of ours
inline AddressMap<1024> glowModels;                                        // particle models with a glow of ours
inline std::atomic<bool> night{false};

inline bool isModelNode(uint32_t node) { return modelNodes.find(node) >= 0; }
// scene_walk.cpp: an entry of this node went into the main picture
inline void nodeDrawn(uint32_t node) { if (const int row = modelNodes.find(node); row >= 0) marks[row].modelDrawn.store(1, std::memory_order_relaxed); }

// ---- particle_layers.cpp. The glow is two pictures more at the end of a model's sprites: a wide one in the colour of the fire and a white core
inline constexpr int kGlowPictures = 2;
inline constexpr float kPictureShare = 0.33f;                               // of the side of p_glow_add.tga is brighter than a half of its middle
struct GlowPicture { float size; uint32_t colour; };                       // size: from the middle to a corner, metres; colour: as the additive sprites have it
struct Glows { int count = 0; GlowPicture picture[kGlowPictures]; };
inline uint32_t additiveColour(float red, float green, float blue, float brightness) {   // hot::sprite::packColour for additive ones: the alpha byte is 1
    const auto byte = [brightness](float v) { return static_cast<uint32_t>(std::clamp(v * brightness, 0.0f, 1.0f) * 255.0f + 0.5f); };
    return 1u << 24 | byte(red) << 16 | byte(green) << 8 | byte(blue);
}
// share: of the way to the fire at which the glow is drawn (1 = there); haze: what the haze takes there
inline Glows glowsOf(Flame flame, float depth, float focal, bool atNight, float share = 1.0f, float haze = 0.0f) {
    Glow glow = glowOf(flame, depth, focal, atNight);
    glow.metres *= share;
    glow.brightness = throughHaze(glow.brightness, haze);
    if (!(glow.brightness > 0.0f)) return {};
    constexpr float kSideToCorner = 0.70710678f, kHalo = 2.4f, kHaloShare = 0.45f;
    const float core = glow.metres / kPictureShare * kSideToCorner;
    Glows out;
    out.count = kGlowPictures;
    out.picture[0] = {core * kHalo, additiveColour(1.0f, 0.62f, 0.30f, glow.brightness * kHaloShare)};
    out.picture[1] = {core, additiveColour(1.0f, 0.93f, 0.80f, glow.brightness)};
    return out;
}
inline int glowRowOf(uint32_t model) { return glowModels.find(model); }    // -1: no glow
inline void forgetModel(uint32_t model) { glowModels.drop(model); }        // a particle model ends: its memory is used again
}  // namespace weapons::missile::look
