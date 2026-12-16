// by hand: fix_scene, 15.12.2026; the judge: proven
#include "hb05420_calls.h"

namespace game::hb05420 {
namespace {
// B05420
// quicksort of the rows first to last
void ParticleRows_SortDescending(s32 first, s32 last, ParticleRow* rows) {
    while (true) {
        const ParticleRow* middle = &rows[(first + last) >> 1];
        s32 low = first, high = last;
        do {
            const float depth = middle->depth;
            while (rows[low].depth > depth) ++low;
            while (depth > rows[high].depth) --high;
            if (low > high) break;
            std::swap(rows[low].particle, rows[high].particle);
            std::swap(rows[low].depth, rows[high].depth);
            ++low;
            --high;
        } while (low <= high);
        if (first < high) exe::ParticleRows_SortDescending(first, high, rows);
        if (low >= last) return;
        first = low;
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::effects::BSP_ParticleRows_SortDescending), "auto_effects", "ParticleRows_SortDescending", GAME_REGISTERS(ParticleRows_SortDescending)},
};
const bool installed = install(rows);
}  // namespace
}
