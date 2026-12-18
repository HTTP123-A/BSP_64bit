// error_contexts.h - map of the places named in error messages
#pragma once
#include "../gui_common.h"
#include "frame_box.h"

namespace gui::frame_font_scanner {

// ---- map of error contexts: a std::map of the game's library (red-black tree); the head is end(), its parent link is the root
enum NodeColour : uint8_t { RED_NODE = 0, BLACK_NODE = 1 };
struct StringArray { Ptr32<NativeString> data; int32_t size, capacity; };
struct ContextNode {
    Ptr32<ContextNode> left, parent, right;
    uint32_t key;                    // +0C
    StringArray texts;               // +10
    uint8_t colour;                  // +1C
    uint8_t isNil;                   // +1D: the head, which also stands for "no child"
};
static_assert(offsetof(ContextNode, texts) == 0x10 && offsetof(ContextNode, colour) == 0x1C && offsetof(ContextNode, isNil) == 0x1D);
struct ContextMap {
    uint32_t unknown00;
    Ptr32<ContextNode> head;         // +04: left = first node, parent = root, right = last node
    uint32_t size;
};
struct ContextIterator {
    Ptr32<ContextMap> map;
    Ptr32<ContextNode> node;
};
static_assert(sizeof(ContextIterator) == 8);

inline void rotateLeft(ContextMap* map, ContextNode* node) { game::errorContextMapRotateLeft(map, node); }
inline void rotateRight(ContextMap* map, ContextNode* node) { game::errorContextMapRotateRight(map, node); }

inline bool __fastcall iteratorEquals(const ContextIterator* self, int /*edx*/, const ContextIterator* other) {
    return addressOf(self->node) == addressOf(other->node);
}

// the library's answer to end() as the node to erase: throws std::out_of_range("invalid map/set<T> iterator"), does not come back
inline void throwInvalidIterator() {
    struct { uint32_t unknown00; char inlineText[16]; uint32_t length, capacity; } message;          // std::string
    uint32_t error[10];                                                              // std::out_of_range
    message.capacity = 15;
    message.length = 0;
    message.inlineText[0] = 0;
    game::characterStringAssignCounted(&message, "invalid map/set<T> iterator", 27);
    game::nativeLegacyLogicErrorConstruct(error, &message);
    error[0] = game::kLogicErrorVtable;
    game::throwException(error, ptr<const void>(game::kLogicErrorThrowInfo));                      // _CxxThrowException
}

// after a black node went away: 'node' (perhaps nil, hence its parent beside it) lacks one black; repaired by new colours and rotations
inline void rebalanceAfterErase(ContextMap* map, ContextNode* node, ContextNode* parent) {
    for (; node != map->head->parent && node->colour == BLACK_NODE; parent = node->parent) {
        if (node == parent->left) {
            ContextNode* sibling = parent->right;
            if (sibling->colour == RED_NODE) {
                sibling->colour = BLACK_NODE;
                parent->colour = RED_NODE;
                rotateLeft(map, parent);
                sibling = parent->right;
            }
            if (!sibling->isNil) {
                if (sibling->left->colour != BLACK_NODE || sibling->right->colour != BLACK_NODE) {
                    if (sibling->right->colour == BLACK_NODE) {
                        sibling->left->colour = BLACK_NODE;
                        sibling->colour = RED_NODE;
                        rotateRight(map, sibling);
                        sibling = parent->right;
                    }
                    sibling->colour = parent->colour;
                    parent->colour = BLACK_NODE;
                    sibling->right->colour = BLACK_NODE;
                    rotateLeft(map, parent);
                    break;
                }
                sibling->colour = RED_NODE;
            }
        } else {
            ContextNode* sibling = parent->left;
            if (sibling->colour == RED_NODE) {
                sibling->colour = BLACK_NODE;
                parent->colour = RED_NODE;
                rotateRight(map, parent);
                sibling = parent->left;
            }
            if (!sibling->isNil) {
                if (sibling->right->colour != BLACK_NODE || sibling->left->colour != BLACK_NODE) {
                    if (sibling->left->colour == BLACK_NODE) {
                        sibling->right->colour = BLACK_NODE;
                        sibling->colour = RED_NODE;
                        rotateLeft(map, sibling);
                        sibling = parent->left;
                    }
                    sibling->colour = parent->colour;
                    parent->colour = BLACK_NODE;
                    sibling->left->colour = BLACK_NODE;
                    rotateRight(map, parent);
                    break;
                }
                sibling->colour = RED_NODE;
            }
        }
        node = parent;
    }
    node->colour = BLACK_NODE;
}

// takes a node out of the map and gives the iterator of the next one
inline ContextIterator* __fastcall eraseIterator(ContextMap* self, int /*edx*/, ContextIterator* out, ContextMap* map, ContextNode* erased) {
    if (erased->isNil) throwInvalidIterator();
    ContextIterator next{map, erased};
    game::errorContextMapIteratorAdvance(&next);

    ContextNode* moved = erased;                                                     // the node whose place in the tree becomes empty
    ContextNode* child;                                                              // what comes into that place
    if (erased->left->isNil) child = erased->right;
    else if (erased->right->isNil) child = erased->left;
    else { moved = next.node; child = moved->right; }

    ContextNode* childParent;
    if (moved == erased) {                                                           // at most one child: it takes the place of the node
        childParent = erased->parent;
        if (!child->isNil) child->parent = childParent;
        if (self->head->parent == erased) self->head->parent = child;
        else if (childParent->left == erased) childParent->left = child;
        else childParent->right = child;
        ContextNode* head = self->head;
        if (head->left == erased) head->left = child->isNil ? childParent : game::errorContextMapMinimum(child);      // leftmost node
        head = self->head;
        if (head->right == erased) head->right = child->isNil ? childParent : game::errorContextMapMaximum(child);    // rightmost node
    } else {                                                                         // two children: the next node takes the place and the colour
        erased->left->parent = moved;
        moved->left = erased->left;
        if (moved == erased->right) {
            childParent = moved;
        } else {
            childParent = moved->parent;
            if (!child->isNil) child->parent = childParent;
            childParent->left = child;
            moved->right = erased->right;
            erased->right->parent = moved;
        }
        if (self->head->parent == erased) self->head->parent = moved;
        else if (erased->parent->left == erased) erased->parent->left = moved;
        else erased->parent->right = moved;
        moved->parent = erased->parent;
        const uint8_t colour = erased->colour;
        erased->colour = moved->colour;
        moved->colour = colour;
    }
    if (erased->colour == BLACK_NODE) rebalanceAfterErase(self, child, childParent);

    game::nativeStringVectorResize(&erased->texts, 0);
    releaseArray(erased->texts.data);
    releaseObject(erased);
    if (self->size != 0) --self->size;
    out->node = next.node;
    out->map = next.map;
    return out;
}

}  // namespace gui::frame_font_scanner
