// by hand: fix_scene, 15.12.2026; the judge: weak
#include "own/auto/checked_iterators.h"
#include "hbddaa0_calls.h"

namespace game::hbddaa0 {
namespace {
// BDDAA0
// tries all prefixes (folders) that are known for the extension
bool VFS_TryExtensionPrefixes(VFS* self, String* found, const String* name, const String* extension) {
    ExtensionIndex* index = &self->extensions;
    const IndexNode* last = exe::VFS_ExtensionPrefixUpperBound(index, extension);
    ::game::checked::checkIterator(index != nullptr);
    IndexIterator place{};
    place.node.address = addressOf(exe::PhysicalDirectory_LowerBoundIndexedName(index, extension));
    if (!index) {
        ::game::checked::checkIterator(false);
        ::game::checked::checkIterator(index != nullptr);
    }
    if (place.node.get() == last) return false;
    place.index.address = addressOf(index);
    for (;; exe::PhysicalDirectory_AdvanceIndexIterator(&place)) {
        ::game::checked::checkIteratorOwner(place.index.address, addressOf(index));
        if (place.node.get() == last) break;
        auto* end = index->end.get();
        ::game::checked::checkIteratorOwner(place.index.address, addressOf(index));
        if (place.node.get() == end) break;
        ::game::checked::checkIteratorNode(place.index.address, place.node.address);
        OwnedString candidate;
        candidate.assign(place.node->prefix);
        if (!exe::VFS_TryConstructedCandidate(self, &candidate, name, extension)) continue;
        found->assign(candidate);
        return true;
    }
    return false;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::VFS_TryExtensionPrefixes), "auto_scene", "VFS_TryExtensionPrefixes", GAME_MEMBER(VFS_TryExtensionPrefixes)},
};
const bool installed = install(rows);
}  // namespace
}
