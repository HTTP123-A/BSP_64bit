// library_trees_test.cpp - every row of library_trees.inc on random red-black trees
#include "library_rows_test.h"
#include "../../own/shared/library_trees.h"
#include <utility>
using namespace test;
using namespace game::library;

namespace {
struct Shape {                                                            // the tree code for one place of the colour byte, chosen at run time
    void (*link)(TreeObject*, TreeNode*, TreeNode*, bool);
    u8& (*black)(TreeNode*);
};
constexpr int kLeast = 0xC, kShapes = 0x800;
template <int... I> const Shape* shapes(std::integer_sequence<int, I...>) {
    static const Shape all[] = {{&link<kLeast + I>, &isBlack<kLeast + I>}...};
    return all;
}
const Shape& shapeOf(int colour) { return shapes(std::make_integer_sequence<int, kShapes>())[colour - kLeast]; }
enum class KeyKind { none, name, number, sign };

struct Made {
    int colour;
    TreeObject* tree;
    std::vector<TreeNode*> nodes;                                         // in order
    TreeNode* end() const { return tree->end.get(); }
    bool isEnd(TreeNode* n) const { return reinterpret_cast<u8*>(n)[colour + 1] != 0; }
    TreeNode* any(Random& r, bool orEnd = false) const { const s32 i = r.below(static_cast<s32>(nodes.size()) + orEnd); return i < static_cast<s32>(nodes.size()) ? nodes[static_cast<size_t>(i)] : end(); }
    std::string dump(TreeNode* n) const {
        if (!n || isEnd(n)) return ".";
        return "(" + say("%X%c", addressOf(n) & 0xFFFFF, shapeOf(colour).black(n) ? 'b' : 'r') + dump(n->left.get()) + dump(n->right.get()) + say("^%X)", n->parent.address & 0xFFFFF);
    }
    std::string dump() const { return say("%d [%X %X] ", tree->count, end()->left.address & 0xFFFFF, end()->right.address & 0xFFFFF) + dump(end()->parent.get()); }
};
void fillKey(u8* element, KeyKind kind, s32 key) {
    if (kind == KeyKind::name) reinterpret_cast<String*>(element)->construct(say("%c%d", key & 1 ? 'k' : 'K', key));
    if (kind == KeyKind::number || kind == KeyKind::sign) *reinterpret_cast<s32*>(element) = kind == KeyKind::sign ? key - 50 : key * 0x3000000;
}
Made makeTree(Random& r, int colour, KeyKind kind, s32 stringAt = 0, s32 atLeast = 0) {
    Made m{colour, fresh<TreeObject>(), {}};
    const s32 bytes = colour + 8;
    auto* end = reinterpret_cast<TreeNode*>(fresh<u8>(bytes));
    end->left.address = end->parent.address = end->right.address = addressOf(end);
    shapeOf(colour).black(end) = 1;
    reinterpret_cast<u8*>(end)[colour + 1] = 1;
    setRef(m.tree->end, end);
    const s32 count = atLeast + (r.chance(10) ? 0 : r.chance(50) ? r.below(5) : r.below(30));
    std::vector<std::pair<std::string, TreeNode*>> order;
    for (s32 i = 0; i < count; ++i) {
        const size_t at = static_cast<size_t>(r.below(static_cast<s32>(m.nodes.size()) + 1));
        auto* node = reinterpret_cast<TreeNode*>(fresh<u8>(bytes));
        node->left = node->right = m.tree->end;
        if (stringAt > 0) reinterpret_cast<String*>(reinterpret_cast<u8*>(node) + stringAt)->construct(r.chance(20) ? "" : "text");
        TreeNode* next = at < m.nodes.size() ? m.nodes[at] : nullptr;     // in front of next, or behind the last one
        TreeNode* parent = end;
        bool toLeft = true;
        if (next && m.isEnd(next->left.get())) parent = next;
        else if (!m.nodes.empty()) { parent = m.nodes[at - 1]; toLeft = false; }
        setRef(node->parent, parent);
        shapeOf(colour).link(m.tree, node, parent, toLeft);
        m.nodes.insert(m.nodes.begin() + static_cast<std::ptrdiff_t>(at), node);
    }
    const s32 step = kind == KeyKind::none ? 1 : 2;                       // names in the order of their text: three digits
    s32 key = 10;
    for (TreeNode* node : m.nodes) fillKey(elementOf<u8>(node), kind, key += step);
    return m;
}
KeyKind kindOf(const std::string& word) { return word == "String" ? KeyKind::name : word == "s32" ? KeyKind::sign : KeyKind::number; }

std::string tryRow(const Row& row, Run& go, Random& r) {
    const std::string& name = row.name;
    const int c = isOneOf(name, {"isSameSpot", "eraseRange", "destroyTree", "valueOfName"}) ? 0 : static_cast<int>(row.number(0));
    const u32 f = row.function;
    auto spotText = [](const TreeSpot& s) { return say("<%X %X>", s.tree.address, s.node.address); };
    if (name == "isSameSpot") {
        auto* a = fresh<TreeSpot>(2);
        a[0].tree.address = a[1].tree.address = 0x1000;
        a[0].node.address = 16 * static_cast<u32>(r.below(3)); a[1].node.address = 16 * static_cast<u32>(r.below(3));
        return say("%d", go(f, &a[0], {&a[1]}) & 0xFF);
    }
    if (name == "destroyTree" || name == "eraseRange" || name == "valueOfName") return "";     // below, they need the colour of their partners
    if (name == "eraseBranch" || name == "eraseOne") {
        const std::string& end = row.words[1];
        const s32 at = end.rfind("EndString<", 0) == 0 ? static_cast<s32>(std::strtoul(end.c_str() + 10, nullptr, 0)) : 0;
        Made m = makeTree(r, c, KeyKind::none, at, 1);
        if (end.rfind("EndTree<", 0) == 0) for (TreeNode* n : m.nodes) {  // an empty tree in each element
            const u32 inner = static_cast<u32>(std::strtoul(end.c_str() + 8, nullptr, 0));
            auto* t = reinterpret_cast<TreeObject*>(reinterpret_cast<u8*>(n) + inner);
            auto* e = reinterpret_cast<TreeNode*>(fresh<u8>(0x80));
            e->left.address = e->parent.address = e->right.address = addressOf(e);
            std::memset(reinterpret_cast<u8*>(e) + 0x0C, 1, 0x74);
            setRef(t->end, e);
        }
        if (name == "eraseBranch") { go(f, m.tree, {m.end()->parent}); return say("next %X", nextBlock()); }
        auto* out = fresh<TreeSpot>();
        TreeNode* gone = m.any(r);
        const bool same = go(f, m.tree, {out, m.tree, gone}) == addressOf(out);
        return m.dump() + spotText(*out) + say("%d", same);
    }
    if (name == "makeEndNode") {
        auto* node = x32::gp<TreeNode>(go(f, fresh<TreeObject>()));
        return say("%X %d %d %X %X %X", addressOf(node), shapeOf(c).black(node), reinterpret_cast<u8*>(node)[c + 1], node->left.address, node->parent.address, node->right.address) + say("next %X", nextBlock());
    }
    if (name == "makeNode") {
        auto* element = fresh<u32>(c / 4 + 4);
        const bool isPlain = row.words[1] == "CopyPlain";
        for (int i = 0; isPlain && i < (c - kElement) / 4; ++i) element[i] = r.next() & 0x3F7FFFFF;
        auto* node = x32::gp<u32>(go(f, fresh<TreeObject>(), {1, 2, 3, element, 1}));
        std::string text;
        for (int i = 0; i < (c + 2) / 4; ++i) text += say("%X ", node[i]);
        return text + say("%d %d next %X", reinterpret_cast<u8*>(node)[c], reinterpret_cast<u8*>(node)[c + 1], nextBlock());
    }
    if (name == "linkNew") {
        Made m = makeTree(r, c, KeyKind::none);
        const size_t at = static_cast<size_t>(r.below(static_cast<s32>(m.nodes.size()) + 1));
        TreeNode* parent = m.end();
        bool toLeft = r.chance(50);
        if (!m.nodes.empty()) {
            toLeft = at < m.nodes.size() && m.isEnd(m.nodes[at]->left.get());
            parent = toLeft ? m.nodes[at] : at > 0 ? m.nodes[at - 1] : nullptr;
            if (!parent || (!toLeft && !m.isEnd(parent->right.get()))) return "no place";
        }
        auto* out = fresh<TreeSpot>();
        go(f, m.tree, {out, toLeft, parent, fresh<u8>(c + 8)});
        return m.dump() + spotText(*out);
    }
    if (name == "insertHint" || name == "insertUnique" || name == "lowerBound") {
        const KeyKind kind = kindOf(row.words[1]);
        Made m = makeTree(r, c, kind);
        auto* element = fresh<u8>(c + 8);
        fillKey(element, kind, 9 + r.below(2 * static_cast<s32>(m.nodes.size()) + 6));
        if (name == "lowerBound") return say("%X", go(f, m.tree, {element}));
        auto* out = fresh<Inserted>();
        if (name == "insertUnique") go(f, m.tree, {out, element});
        else go(f, m.tree, {out, m.tree, r.chance(60) ? m.any(r, true) : r.chance(50) ? m.end() : m.end()->left.get(), element});
        return m.dump() + spotText(out->spot) + say("%d", out->isNew);
    }
    if (isOneOf(name, {"copyBranch", "copyInto", "copyTree"})) {
        Made m = makeTree(r, c, KeyKind::none), to = makeTree(r, c, KeyKind::none);
        to.end()->left = to.end()->parent = to.end()->right = to.tree->end;
        to.tree->count = 0;
        u32 result = 0;
        if (name == "copyBranch") { result = go(f, to.tree, {m.end()->parent, to.end()}); setRef(to.end()->parent, x32::gp<TreeNode>(result)); }
        else if (name == "copyInto") go(f, to.tree, {m.tree});
        else { std::memset(to.tree, 0x55, sizeof *to.tree); result = go(f, to.tree, {m.tree}) == addressOf(to.tree); }
        return to.dump() + say(" %X", result);
    }
    Made m = makeTree(r, c, KeyKind::none, 0, 1);
    TreeNode* node = m.any(r);
    if (name == "leftmost" || name == "rightmost") return say("%X", go(f, node));
    if (name == "rotateLeft" || name == "rotateRight") {
        if (m.isEnd(name == "rotateLeft" ? node->right.get() : node->left.get())) return "none";
        go(f, m.tree, {node});
        return m.dump();
    }
    auto* spot = fresh<TreeSpot>();
    answer(spot, m.tree, name == "stepBack" ? (node == m.end()->left.get() ? m.end() : node) : node);
    go(f, spot);
    return spotText(*spot);
}
int colourOfErase(const std::vector<Row>& rows, u32 function, std::string& end) {
    for (const Row& row : rows) if (row.function == function && row.name == "eraseOne") { end = row.words[1]; return static_cast<int>(row.number(0)); }
    return 0;
}
void run() {
    quickReset = quiet = true;
    const std::vector<Row> rows = readRows("library_trees.inc");
    for (const Row& row : rows) compare(row.name.c_str(), row.function, 25, [&](Run& go, Random& r) { return tryRow(row, go, r); });
    for (const Row& row : rows) if (row.name == "eraseRange") {
        std::string end;
        const int c = colourOfErase(rows, row.number(2), end);
        const s32 at = end.rfind("EndString<", 0) == 0 ? static_cast<s32>(std::strtoul(end.c_str() + 10, nullptr, 0)) : 0;
        if (c != 0 && end.rfind("EndTree", 0) != 0) compare("eraseRange", row.function, 25, [&](Run& go, Random& r) {
            Made m = makeTree(r, c, KeyKind::none, at);
            auto* out = fresh<TreeSpot>();
            size_t from = static_cast<size_t>(r.below(static_cast<s32>(m.nodes.size()) + 1)), to = from + static_cast<size_t>(r.below(static_cast<s32>(m.nodes.size() - from) + 1));
            if (r.chance(30)) { from = 0; to = m.nodes.size(); }
            go(row.function, m.tree, {out, m.tree, from < m.nodes.size() ? m.nodes[from] : m.end(), m.tree, to < m.nodes.size() ? m.nodes[to] : m.end()});
            return m.dump() + say("<%X %X>", out->tree.address, out->node.address); });
    }
    quickReset = quiet = false;
}
Group group("trees", run);
}  // namespace
