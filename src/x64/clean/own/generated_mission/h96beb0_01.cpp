// by hand: fix_ai, 15.12.2026; the judge: weak
#include "own/auto/checked_iterators.h"
#include "h96beb0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h96beb0 {
namespace {
// 96BEB0
// adds the number of steps from the first place to the last one; both are iterators given by value
void TreeIterator_AddDistance(Tree* tree, TreeNode* first, Tree* sameTree, TreeNode* last, s32* distance) {
    TreeIterator place{};
    place.tree.address = addressOf(tree);
    place.node.address = addressOf(first);
    for (;;) {
        checked::checkIteratorOwner(place.tree.address, addressOf(sameTree));
        if (place.node.get() == last) break;
        ++*distance;
        exe::TreeIterator_Next(&place);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mission::TreeIterator_AddDistance), "auto_mission", "TreeIterator_AddDistance", GAME_CDECL(TreeIterator_AddDistance)},
};
extern "C" const x32::Fn k3a_0096BEB0 = GAME_CDECL(TreeIterator_AddDistance); extern "C" void k3_0096BEB0(x32::Cpu& c) { k3a_0096BEB0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
