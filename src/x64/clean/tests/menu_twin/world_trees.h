// world_trees.h - std::map / std::set of the game for tests: a tree of any shape whose elements are in order. Walking and searching do not ask for colours.
//   u32 end = tree(count, bytes, [](u32 value, u32 i) {...});   bytes = of one element; the function fills element number i. Gives the end node: left = first, parent = root, right = last
//   u32 set = treeObject(count, bytes, ...);                    {allocator, end node, count}
#pragma once
#include "world.h"
namespace twin {
constexpr u32 kTreeValue = 0xC;                                            // behind left, parent, right; behind the value: colour, end mark
using FillElement = std::function<void(u32 value, u32 i)>;
inline u32 nodeBytes(u32 bytes) { return (kTreeValue + bytes + 5) & ~3u; }
inline u32 treeBranch(u32 end, u32 parent, u32& next, u32 count, u32 bytes, const FillElement& fillElement) {
    if (count == 0) return end;
    const u32 node = arena(nodeBytes(bytes)), left = number(count); fill(node, nodeBytes(bytes)); m8(node + kTreeValue + bytes + 1) = 0;
    m32(node + 4) = parent; m32(node) = treeBranch(end, node, next, left, bytes, fillElement); fillElement(node + kTreeValue, next++);
    m32(node + 8) = treeBranch(end, node, next, count - 1 - left, bytes, fillElement); return node;
}
inline u32 tree(u32 count, u32 bytes, const FillElement& fillElement) {
    const u32 end = arena(nodeBytes(bytes)); m8(end + kTreeValue + bytes + 1) = 1; u32 next = 0; const u32 root = treeBranch(end, end, next, count, bytes, fillElement); m32(end + 4) = root;
    u32 first = root, last = root; while (count && m32(first) != end) first = m32(first); while (count && m32(last + 8) != end) last = m32(last + 8);
    m32(end) = first; m32(end + 8) = last; return end;
}
inline u32 treeObject(u32 at, u32 count, u32 bytes, const FillElement& fillElement) { m32(at + 4) = tree(count, bytes, fillElement); m32(at + 8) = count; return at; }
inline u32 treeNext(u32 node, u32 end) {                                   // the element behind this one
    if (m32(node + 8) != end) { node = m32(node + 8); while (m32(node) != end) node = m32(node); return node; }
    u32 above = m32(node + 4); while (above != end && m32(above + 8) == node) { node = above; above = m32(above + 4); } return above;
}
}  // namespace twin
