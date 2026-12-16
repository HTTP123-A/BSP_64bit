// by hand: fix_ai, 15.12.2026; the judge: proven
#include "h7ed260_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h7ed260 {
namespace {
// 7ED260
// every plane keeps its place in the formation if it can: the leader 0, left odd, right even numbers, the smallest free ones first
void PlaneSquadron_AssignFormationIndices(PlaneSquadron* self) {
    s32 places[8]{};        // 1 asked for, -1 given away; five planes at most, the search looks one pair further
    for (s32 i = 0; i < self->planeCount; ++i) {
        Unit* plane = self->planes[i].get();
        plane->squadronIndex = i;
        places[plane->formationIndex] = 1;
    }
    for (s32 i = 0; i < self->planeCount; ++i) {
        Unit* plane = self->planes[i].get();
        s32 place = 0;
        if (i != 0) {
            s32 odd = 1, even = 2;
            while (places[odd] < 0) odd += 2;
            while (places[even] < 0) even += 2;
            const s32 before = plane->formationIndex;
            if (odd == even - 1 && before > 0 && before % 2 == 0) odd += 2;        // both sides are free: it stays on the right
            place = odd < even ? odd : even;
        }
        plane->formationIndex = place;
        places[place] = -1;
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::numberPlanes), "auto_ai", "PlaneSquadron_AssignFormationIndices", GAME_MEMBER(PlaneSquadron_AssignFormationIndices)},
};
extern "C" const x32::Fn k3a_007ED260 = GAME_MEMBER(PlaneSquadron_AssignFormationIndices); extern "C" void k3_007ED260(x32::Cpu& c) { k3a_007ED260(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
