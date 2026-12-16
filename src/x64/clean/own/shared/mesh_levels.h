// mesh_levels.h - which parts of a mesh are drawn at which size on the screen (LOD), any number of levels.
//
// The game's mesh has room for 4 levels. A mesh of the file with more keeps in that place 4 levels that serve every reader that knows no better: the 4th one
// reaches as far as all the rest. The whole list stands outside of the game's memory, and the mesh holds its number in three bytes the game does not use.
// Lists are never changed and never thrown away: equal lists are kept once, and copies of a mesh share the number. So reading needs no lock.
//
// Size on the screen: 0 = fills it, 1 = a point. The first level that fits is drawn.
#pragma once
#include "game.h"
#include "limits.h"
#include <algorithm>
#include <atomic>
#include <cstring>
#include <mutex>
#include <span>
#include <vector>

namespace game {
struct MeshLevel {
    float from, to;
    s32 firstSection, lastSection;
    bool operator==(const MeshLevel&) const = default;
};
static_assert(sizeof(MeshLevel) == 16);
inline constexpr s32 kLevelsInMesh = limits::kLevelsInMesh;                 // shared/limits.h

class LongLevelLists {
public:
    // 0 = no room any more: the mesh then has its 4 levels only
    u32 keep(std::span<const MeshLevel> levels) {
        const std::lock_guard guard(lock_);
        for (u32 i = 1; i <= count_; ++i)
            if (std::ranges::equal(*lists_[i].load(std::memory_order_relaxed), levels)) return i;
        if (count_ + 1 >= kMost) return 0;
        lists_[count_ + 1].store(new std::vector<MeshLevel>(levels.begin(), levels.end()), std::memory_order_release);
        return ++count_;
    }
    std::span<const MeshLevel> get(u32 number) const {
        const auto* list = number < kMost ? lists_[number].load(std::memory_order_acquire) : nullptr;
        return list ? std::span<const MeshLevel>(*list) : std::span<const MeshLevel>();
    }
private:
    static constexpr u32 kMost = 1 << 16;                                 // different lists, not meshes
    std::mutex lock_;
    u32 count_ = 0;
    std::atomic<std::vector<MeshLevel>*> lists_[kMost] = {};
};
inline LongLevelLists longLevelLists;

struct MeshLevels {                                                       // the game's place for them, at +10 of the mesh
    MeshLevel level[kLevelsInMesh];
    s32 count;
    u8 otherFields[0x2D];
    u8 longList[3];                                                       // means something only when count is 4

    static MeshLevels& of(void* mesh) { return *reinterpret_cast<MeshLevels*>(static_cast<u8*>(mesh) + 0x10); }
    static const MeshLevels& of(const void* mesh) { return *reinterpret_cast<const MeshLevels*>(static_cast<const u8*>(mesh) + 0x10); }
    std::span<const MeshLevel> all() const {
        const std::span<const MeshLevel> own{level, static_cast<size_t>(std::clamp(count, 0, kLevelsInMesh))};
        if (count < kLevelsInMesh) return own;
        const auto list = longLevelLists.get(longList[0] | longList[1] << 8 | longList[2] << 16);
        // the bytes hold anything when the mesh was filled by the game itself: the number counts only when the 4th level is the one that set() makes
        return list.size() > kLevelsInMesh && level[kLevelsInMesh - 1] == fourthOf(list) ? list : own;
    }
    void set(std::span<const MeshLevel> levels) {
        count = static_cast<s32>(std::min<size_t>(levels.size(), kLevelsInMesh));
        std::copy_n(levels.begin(), count, level);
        u32 number = 0;
        if (levels.size() > kLevelsInMesh) {
            level[kLevelsInMesh - 1] = fourthOf(levels);
            number = longLevelLists.keep(levels);
        }
        for (int i = 0; i < 3; ++i) longList[i] = static_cast<u8>(number >> (8 * i));
    }
    void copy(const MeshLevels& from) {                                   // meshes are copied often: the number goes along, nothing is looked up
        if (from.all().size() <= kLevelsInMesh) return set(from.all());
        std::copy_n(from.level, kLevelsInMesh, level);
        count = from.count;
        std::copy_n(from.longList, 3, longList);
    }
private:
    static MeshLevel fourthOf(std::span<const MeshLevel> levels) {
        MeshLevel fourth = levels[kLevelsInMesh - 1];
        for (const MeshLevel& l : levels.subspan(kLevelsInMesh)) fourth.from = std::min(fourth.from, l.from), fourth.to = std::max(fourth.to, l.to);
        return fourth;
    }
};
static_assert(offsetof(MeshLevels, count) == 0x40 && offsetof(MeshLevels, longList) == 0x71);
inline std::span<const MeshLevel> levelsOf(const void* mesh) { return MeshLevels::of(mesh).all(); }
}  // namespace game
