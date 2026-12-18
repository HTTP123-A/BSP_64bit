// key_tree_insert_hint.cpp - the game's ordered tree of AI keys (the library's map): an entry is put in with a hint, the place
// where the caller thinks it belongs. A good hint (just before, or at an end) saves the search; a wrong one falls back to
// the plain insert. The answer is an iterator (container, node) handed back through a result slot.
#include "own/shared/game.h"
#include "own/shared/exe_frame.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace ai_key_tree_insert_hint {
namespace {
using namespace ::game;
namespace exe = ::game::exe;

struct Node { u32 left, parent, right; u8 key[21]; u8 isNil; };            // the key lies at +0xC; the head node of the tree is a nil node
static_assert(offsetof(Node, right) == 8 && offsetof(Node, key) == 0xC && offsetof(Node, isNil) == 0x21);
struct Tree { u8 unknown00[4]; u32 head; s32 size; };
static_assert(offsetof(Tree, head) == 4 && offsetof(Tree, size) == 8);
struct Iterator { u32 container, node; };

constexpr s32 kLocalsBytes = 12, kSavedBytes = 8;                          // the exe's locals; ebp and ebx pushed after the empty case
constexpr s32 kWhereSlot = 8, kResultLocal = -12;                          // argument slots 2 and 3 hold the iterator; the plain insert's answer lies in the locals
constexpr u32 kKeyAt = 12;

Node& nodeAt(u32 address) { return *x32::gp<Node>(address); }
bool less(Tree* tree, u32 a, u32 b) { return (call(exe::fn::other::BSP_AiKey4_Less, tree, {a, b}) & 0xFF) != 0; }
// puts the entry before (toLeft) or after the node; fills the result iterator
void insertAt(Tree* tree, u32 result, bool toLeft, u32 node, u32 value) { call(exe::fn::other::fn_A050A0, tree, {result, toLeft, node, value}); }
// the debug iterators of the library: an iterator of another tree (or none) is a complaint
void checkIterator(Tree* tree, u32 container) { if (container == 0 || container != addressOf(tree)) call(exe::fn::crt::invalidParameter, 0); }

// A063A0
// result = insert(where, value) with `where` as the hint. The iterator `where` lies in the argument slots; stepping it
// changes them in place, as the library's code does
u32 insertWithHint(Tree* self, u32 result, u32 whereContainer, u32 whereNode, u32 value) {
    const u32 entry = cpu().esp;
    ExeFrame frame(kLocalsBytes + 8);                                      // locals, saved esi and edi
    if (self->size == 0) {
        insertAt(self, result, true, self->head, value);
        return result;
    }
    ExeFrame saved(kSavedBytes);
    Iterator& where = frameWord<Iterator>(entry, kWhereSlot);
    Iterator& last = frameWord<Iterator>(entry, kResultLocal);             // the end iterator that the exe builds in its locals
    const u32 head = self->head;
    const u32 firstNode = nodeAt(head).left;
    checkIterator(self, whereContainer);
    if (whereNode == firstNode) {                                           // at the front: smaller than the first entry
        if (less(self, value, whereNode + kKeyAt)) {
            insertAt(self, result, true, whereNode, value);
            return result;
        }
    } else {
        checkIterator(self, whereContainer);
        if (whereNode == head) {                                            // at the end: bigger than the last entry
            const u32 lastNode = nodeAt(head).right;
            if (less(self, lastNode + kKeyAt, value)) {
                insertAt(self, result, false, lastNode, value);
                return result;
            }
        } else {
            if (less(self, value, whereNode + kKeyAt)) {                    // before `where`: after its predecessor?
                where = {whereContainer, whereNode};
                call(exe::fn::other::fn_9FF140, &where);                    // step back
                if (less(self, where.node + kKeyAt, value)) {
                    if (nodeAt(nodeAt(where.node).right).isNil) insertAt(self, result, false, where.node, value);
                    else insertAt(self, result, true, whereNode, value);
                    return result;
                }
            }
            if (less(self, whereNode + kKeyAt, value)) {                    // after `where`: before its successor?
                where = {whereContainer, whereNode};
                last = {addressOf(self), self->head};
                call(exe::fn::other::fn_9FEF90, &where);                    // step forward
                const bool atEnd = (call(exe::fn::other::fn_9FEC90, &where, {&last}) & 0xFF) != 0;
                const u32 next = where.node;
                if (atEnd || less(self, value, next + kKeyAt)) {
                    if (nodeAt(nodeAt(whereNode).right).isNil) insertAt(self, result, false, whereNode, value);
                    else insertAt(self, result, true, next, value);
                    return result;
                }
            }
        }
    }
    // the hint did not fit: the plain insert, and its iterator is the answer
    const u32 pair = call(exe::fn::AI::fn_A05870, self, {&last, value});
    x32::m32(result) = x32::m32(pair);
    x32::m32(result + 4) = x32::m32(pair + 4);
    return result;
}

x32::Rep rows[] = {
    {0xA063A0, "ai_key_tree_insert_hint", "insertWithHint", GAME_MEMBER(insertWithHint)},
};
const bool installed = install(rows);
extern "C" const x32::Fn k3a_00A063A0 = GAME_MEMBER(insertWithHint); extern "C" void k3_00A063A0(x32::Cpu& c) { k3a_00A063A0(c); }   // K3 direct target
}  // namespace
}  // namespace ai_key_tree_insert_hint
