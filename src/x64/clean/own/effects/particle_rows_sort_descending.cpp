// by hand: fix_scene, 15.12.2026; the judge: proven
#include "particle_rows_sort_descending_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::effects_particle_rows_sort_descending {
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
    {EXE_ROW(fn::effects::BSP_ParticleRows_SortDescending), "effects_particle_rows_sort_descending", "ParticleRows_SortDescending", GAME_REGISTERS(ParticleRows_SortDescending)},
};
extern "C" const x32::Fn k3a_00B05420 = GAME_REGISTERS(ParticleRows_SortDescending); extern "C" void k3_00B05420(x32::Cpu& c) { k3a_00B05420(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
