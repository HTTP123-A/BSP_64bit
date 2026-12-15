// math_geom_transform_types.h - direct-memory Transform node walks (mg_game32.cpp [clean_matrices] path).
// stage11_math_1412 (14/12/2026, CHUA THU trong game): Node is now the typed view mgf::TransformNode (mgf_xform.h, named
// fields + offset static_asserts); the flag rules come from the pure mgf:: functions. nodeAt() goes through mgf::at():
// on x86 the address is the pointer, on x64 the Legacy32 base is added.
#pragma once
#include <cstddef>
#include <cstdint>
#include <cstring>
#include "mg_core.h"
#include "../src/mgf_xform.h"
namespace transform_clean {
using Node = mgf::TransformNode;
inline Node* nodeAt(uint32_t address) { return mgf::at(mgf::GPtr<Node>{address}); }
inline Node* nodeAt(mgf::GPtr<Node> p) { return p.addr ? mgf::at(p) : nullptr; }
// 0xB6DA30
inline void invalidate(Node& parent) {
    for (auto* n = nodeAt(parent.first_child); n; n = nodeAt(n->next_sibling)) {
        if (!mgf::child_needs_invalidate(n->flags)) continue;
        n->derived_flags = mgf::derived_after_world_change(n->derived_flags);
        n->flags = mgf::flags_after_parent_world_change(n->flags);
        if (n->first_child.addr) invalidate(*n);
    }
}
// 0xB6DB10. A group callback can replace the child list.
template <class Notify> void setLocal(Node& node, const uint32_t* source, Notify notify) {
    for (unsigned i = 0; i < 16; ++i) {
        const uint32_t b = mg::xcopy(source[i]);
        std::memcpy(&node.local.m[i], &b, 4);
    }
    if (!mgf::local_change_invalidates(node.flags & 0xFFu)) return;
    const auto group = node.group;
    node.derived_flags = mgf::derived_after_world_change(node.derived_flags);
    node.flags = mgf::kFlagsAfterLocalChange;
    if (group) notify(group);
    invalidate(node);
}
}  // namespace transform_clean
