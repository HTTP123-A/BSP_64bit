// by hand: fix_ai, 15.12.2026; the judge: weak
#include "h96beb0_calls.h"

namespace game::h96beb0 {
namespace {
// 96BEB0
// adds the number of steps from the first place to the last one; both are iterators given by value
void TreeIterator_AddDistance(Tree* tree, TreeNode* first, Tree* /*sameTree*/, TreeNode* last, s32* distance) {
    TreeIterator place{};
    place.tree.address = addressOf(tree);
    place.node.address = addressOf(first);
    while (place.node.get() != last) {
        ++*distance;
        exe::TreeIterator_Next(&place);
    }
}

x32::Rep rows[] = {
    {0x96BEB0, "auto_mission", "TreeIterator_AddDistance", GAME_CDECL(TreeIterator_AddDistance)},
};
const bool installed = install(rows);
}  // namespace
}
