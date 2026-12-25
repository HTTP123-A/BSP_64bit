#pragma once
#include <cmath>
#include <mutex>
#include <unordered_map>

namespace fx::blast {
constexpr int kFirstEffect = 1150, kLastEffect = 1159;
inline int quality(int value) { return value == 1 || value == 2 ? value : 0; }

struct Pool {
    std::mutex guard;
    std::unordered_map<const void*, float> calibres;
    float starts[9]{};
    int count = 0;

    template<class Water, class Emit>
    void shot(int level, float now, const void* key, float mm, float x, float y, float z,
              float dx, float dy, float dz, Water water, Emit emit) {
        if (!level) return;
        int band;
        {
            std::lock_guard lock(guard);
            if (key) {
                const auto it = calibres.find(key);
                if (it != calibres.end() && it->second > 0) mm = it->second;
            }
            if (!(mm >= 127 && dy >= -1 && dy <= 1)) return;
            for (int i = count; i-- > 0;) {
                const float age = now - starts[i];
                if (!(age >= 0 && age < 0.75f)) starts[i] = starts[--count];
            }
            if (count >= (level == 1 ? 6 : 9)) return;
            band = (mm >= 155) + (mm >= 203) + (mm >= 356) + (mm >= 450);
            // Reserve before crossing into the engine. A failed start costs one slot.
            starts[count++] = now;
        }
        const float len = std::sqrt(dx * dx + dz * dz);
        if (!(len > 0.001f)) return;
        dx /= len;
        dz /= len;
        x += dx * (3 + band);
        z += dz * (3 + band);
        const float surface = water(x, z);
        if (!(y >= surface && y <= surface + 30)) return;
        emit(kFirstEffect + 5 * (level - 1) + band, x, surface, z, dx, dz);
    }
};

int mode();
void remember(const void* shot, float mm);
void fire(float now, const void* shot, float mm, float x, float y, float z, float dx, float dy, float dz);
}
