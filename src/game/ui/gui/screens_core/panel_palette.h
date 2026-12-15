// panel_palette.h - rolling digits and the palette of the panels
#pragma once
#include "../gui_common.h"

namespace gui::screens_core {

// ---------------------------------------------------------------- rolling digits of the HUD
struct DigitGauge {
    Vector<Ptr32<void>> digits;      // +0: digit icons, lowest place first
    float shown;                     // +10
    float lag;                       // +14: smoothed distance to the target
    uint8_t started;                 // +18
};
static_assert(offsetof(DigitGauge, shown) == 0x10 && offsetof(DigitGauge, started) == 0x18);

// nearest whole number, a half goes down
inline float __stdcall roundValue(float value) {
    const float whole = floorOf(value);
    const float rest = value - whole;                                            // never negative
    return rest > 0.5f ? whole + 1.0f : whole;
}

// every digit icon rolls to its place of |value|
inline void __fastcall writeDigits(DigitGauge* self, int /*edx*/, float value) {
    uint32_t bits;
    std::memcpy(&bits, &value, 4);
    bits &= 0x7FFFFFFF;
    float size;
    std::memcpy(&size, &bits, 4);
    for (uint32_t i = 0; i < game::hintCount(self); ++i) {
        void* const icon = self->digits.first[i];
        game::hudDigitIconRollUv(ptr<void>(i), icon, size);
    }
    self->shown = value;
    self->started = 0;
}

// the shown number runs after the target
inline void __fastcall updateGauge(DigitGauge* self, int /*edx*/, float target, float frameTime) {
    const float whole = game::hudDigitGaugeRoundValue(self, target);
    if (self->started == 0) {
        self->shown = whole;
        game::hudDigitGaugeWriteDigits(self, whole);
        self->lag = 0.0f;
        self->started = 1;
        return;
    }
    const float distance = whole - self->shown;
    const float change = distance - self->lag;
    float t = frameTime * 4.0f;
    if (t < 0.0f) t = 0.0f;
    else if (t > 1.0f) t = 1.0f;
    const float lag = (t * change + self->lag) * 0.875f;
    self->lag = lag;
    const float shown = lag * t + self->shown;
    self->shown = shown;
    game::hudDigitGaugeWriteDigits(self, shown);
    self->started = 1;
}

// by its layout the constructor of a DigitGauge with three digit icons, the last one = lowest place
inline DigitGauge* __fastcall constructGauge(DigitGauge* self, int /*edx*/, uint32_t hundreds, uint32_t tens, uint32_t ones) {
    self->digits.first = nullptr;
    self->digits.last = nullptr;
    self->digits.capacityEnd = nullptr;
    game::addOnes(self, &ones);
    game::addOnes(self, &tens);
    game::addOnes(self, &hundreds);
    self->started = 0;
    return self;
}

// ---------------------------------------------------------------- red-black trees of the game's library: std::map<int, ..> of the panel palette
struct PaletteNode {
    Ptr32<PaletteNode> left, parent, right;
    int32_t key;                     // +C
    uint8_t unknown10[0x10];
    uint8_t colour;                  // +20
    uint8_t isHead;                  // +21: the sentinel, also the end of every branch
};
static_assert(offsetof(PaletteNode, key) == 0xC && offsetof(PaletteNode, isHead) == 0x21);
struct PaletteMap {
    uint32_t unknown00;
    Ptr32<PaletteNode> head;         // +4: left = first, parent = root, right = last
    uint32_t size;                   // +8
};
struct PaletteIterator {
    Ptr32<PaletteMap> owner;
    Ptr32<PaletteNode> node;
};
static_assert(sizeof(PaletteIterator) == 8);

inline void __fastcall rotateRight(PaletteMap* self, int /*edx*/, PaletteNode* node) {
    PaletteNode* const top = node->left;
    node->left = top->right;
    PaletteNode* const moved = top->right;
    if (moved->isHead == 0) moved->parent = node;
    top->parent = node->parent;
    PaletteNode* const head = self->head;
    if (node == head->parent) {
        head->parent = top;
    } else {
        PaletteNode* const parent = node->parent;
        if (node == parent->right) parent->right = top;
        else parent->left = top;
    }
    top->right = node;
    node->parent = top;
}

inline void __fastcall rotateLeft(PaletteMap* self, int /*edx*/, PaletteNode* node) {
    PaletteNode* const top = node->right;
    node->right = top->left;
    PaletteNode* const moved = top->left;
    if (moved->isHead == 0) moved->parent = node;
    top->parent = node->parent;
    PaletteNode* const head = self->head;
    if (node == head->parent) {
        head->parent = top;
    } else {
        PaletteNode* const parent = node->parent;
        if (node == parent->left) parent->left = top;
        else parent->right = top;
    }
    top->left = node;
    node->parent = top;
}

// the node with the next higher key
inline void __fastcall iteratorNext(PaletteIterator* self, int /*edx*/) {
    const PaletteNode* const start = self->node;
    if (start->isHead != 0) return;                                              // past the end: the library ends the game here
    PaletteNode* node = start->right;
    if (node->isHead == 0) {
        while (node->left->isHead == 0) node = node->left;
        self->node = node;
        return;
    }
    node = start->parent;
    while (node->isHead == 0 && self->node == node->right) {
        self->node = node;
        node = node->parent;
    }
    self->node = node;
}

inline void __fastcall destroySubtree(PaletteMap* self, int /*edx*/, PaletteNode* root) {
    PaletteNode* node = root;
    while (node->isHead == 0) {
        game::panelPaletteDestroySubtree(self, static_cast<PaletteNode*>(node->right));
        PaletteNode* const next = node->left;
        freeMemory(node);
        node = next;
    }
}

// insert next to the hint when the key belongs there, otherwise the normal search
inline PaletteIterator* __fastcall insertHint(PaletteMap* self, int /*edx*/, PaletteIterator* out, PaletteMap* hintOwner, PaletteNode* hint, const int32_t* key) {
    const auto link = [&](bool left, PaletteNode* parent) {
        game::panelPaletteLinkAndRebalance(self, out, static_cast<uint32_t>(left), parent, key);
        return out;
    };
    if (self->size == 0) return link(true, self->head);
    if (hint == self->head->left) {                                              // before the first
        if (*key < hint->key) return link(true, hint);
    } else if (hint == self->head) {                                             // after the last
        PaletteNode* const last = self->head->right;
        if (last->key < *key) return link(false, last);
    } else {
        if (*key < hint->key) {                                                  // between the one before and the hint?
            PaletteIterator before = {hintOwner, hint};
            game::panelPaletteIteratorPrevious(&before);
            if (before.node->key < *key) return before.node->right->isHead != 0 ? link(false, before.node) : link(true, hint);
        }
        if (hint->key < *key) {                                                  // between the hint and the one after?
            const PaletteIterator end = {self, self->head};
            PaletteIterator after = {hintOwner, hint};
            game::panelPaletteIteratorNext(&after);
            if (game::hintIteratorEquals(&after, &end) || *key < after.node->key) return hint->right->isHead != 0 ? link(false, hint) : link(true, after.node);
        }
    }
    struct { PaletteIterator position; uint32_t inserted; } result;
    const PaletteIterator* const found = game::panelPaletteInsertUnique(self, &result, key);
    *out = *found;
    return out;
}

}  // namespace gui::screens_core
