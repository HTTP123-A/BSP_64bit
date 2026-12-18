// gui_widgets.h - the widgets that hold something: texts, list boxes, meshes; and the containers of the game's library they use.
#pragma once
#include "game_objects.h"

namespace gui {

// ---------------------------------------------------------------- texts
struct WideString {
    uint32_t length;
    Ptr32<uint16_t> text;
};
static_assert(sizeof(WideString) == 8);

struct Glyph {
    uint8_t unknown00[0x12];
    uint16_t advance;                // +12
    uint8_t unknown14[4];
    uint32_t textures[2];            // +18
};
static_assert(sizeof(Glyph) == 0x20 && offsetof(Glyph, advance) == 0x12 && offsetof(Glyph, textures) == 0x18);
struct Font {
    uint32_t unknown00;
    uint32_t glyphMapHead;           // the map from letter to glyph starts here
    uint8_t unknown08[0xC];
    uint16_t lineHeight;             // +14 (name guessed)
    uint8_t unknown16[0x32];
    uint8_t upperCaseOnly;           // +48
    uint8_t unknown49[3];
    Glyph space;                     // +4C
    Glyph missing;                   // +6C: for letters the font does not have
    Glyph carriageReturn;            // +8C
};
static_assert(offsetof(Font, lineHeight) == 0x14 && offsetof(Font, upperCaseOnly) == 0x48 && offsetof(Font, space) == 0x4C && offsetof(Font, carriageReturn) == 0x8C);

struct GuiText : GuiWidget {
    uint32_t unknownE4;
    float clipEnabled;               // +E8
    WideString text;                 // +EC: what is shown
    NativeString source;             // +F4: text or key list it was made from
    uint8_t flagFC;
    uint8_t unknownFD[3];
    int32_t alignment;               // +100: 1 = centred, 2 = right
    uint32_t value104;
    Ptr32<Font> font;                // +108
    float value10C;
    uint32_t value110;
    float width;                     // +114: in pixels of a 960 wide screen
    uint8_t flag118;
    uint8_t unknown119[3];
    uint32_t values11C[12];
    Colour colour14C;
    uint8_t flag15C;
    uint8_t unknown15D[3];
    uint32_t value160;
    float value164;
    uint32_t value168, value16C, value170;
    float alphaFactor;               // +174: of the second node
    float value178;
    uint32_t value17C, value180, value184;
    Ptr32<SceneNode> secondNode;     // +188: shadow or outline drawn behind the text (guess), may be missing
    float firstGlyphX;               // +18C
    float value190;
    Vector<uint8_t> vector194;
    WideString wide1A4;
    uint32_t values1AC[2];
    uint8_t flag1B4;
    uint8_t unknown1B5[0xB];
    NativeString name1C0, name1C8;
    uint32_t value1D0;
    uint8_t unknown1D4[4];
    float glyphScale;                // +1D8
    uint8_t unknown1DC[0x10];
    Ptr32<Counted> shared1EC;
    uint8_t flag1F0;
    uint8_t unknown1F1[3];
    uint32_t poolBlock;              // +1F4
};
static_assert(offsetof(GuiText, text) == 0xEC && offsetof(GuiText, source) == 0xF4 && offsetof(GuiText, alignment) == 0x100 && offsetof(GuiText, width) == 0x114);
static_assert(offsetof(GuiText, colour14C) == 0x14C && offsetof(GuiText, alphaFactor) == 0x174 && offsetof(GuiText, secondNode) == 0x188 && offsetof(GuiText, vector194) == 0x194);
static_assert(offsetof(GuiText, name1C0) == 0x1C0 && offsetof(GuiText, glyphScale) == 0x1D8 && offsetof(GuiText, shared1EC) == 0x1EC && sizeof(GuiText) == 0x1F8);
inline float textWidth(const GuiWidget* text) { return static_cast<const GuiText*>(text)->width / 960.0f; }

// ---------------------------------------------------------------- list boxes
struct GuiListbox : GuiWidget {
    uint8_t unknownE4[0x20];
    int32_t rowCount;                // +104
    uint8_t unknown108[0x41];
    uint8_t flag149, flag14A;
    uint8_t unknown14B[9];
    int32_t itemCount;               // +154 (guess: rows of all pages)
};
static_assert(offsetof(GuiListbox, rowCount) == 0x104 && offsetof(GuiListbox, flag149) == 0x149 && offsetof(GuiListbox, itemCount) == 0x154);
inline void clearRows(const GuiWidget* list) { game::guiListboxClearRows(list); }
inline void insertRow(const GuiWidget* list, const GuiWidget* row) { game::guiListboxInsertRow(list, row, 0, 0); }
inline void setListener(const GuiWidget* list, const void* listener) { game::guiListboxSetListener(list, listener); }
inline void resetHighlight(const GuiWidget* list) { game::guiListboxResetHighlight(list, 1, 1); }

// ---------------------------------------------------------------- a red-black tree of the game's library
// head = end(); head->parent = root, head->left = first node, head->right = last node
template <class Node> struct Tree {
    uint32_t unknown00;
    Ptr32<Node> head;
    uint32_t size;
};
template <class Node> struct TreeIterator {
    Ptr32<Tree<Node>> tree;
    Ptr32<Node> node;
};
template <class Node> inline void makeEmpty(Tree<Node>* tree) {
    tree->head->parent = tree->head;
    tree->size = 0;
    tree->head->left = tree->head;
    tree->head->right = tree->head;
}

// ---------------------------------------------------------------- meshes of the widgets
// vertices or indices of a mesh
struct VertexStream : Counted {
    uint32_t memory;                 // +08: address while locked
    int32_t vertexSize;              // +0C
    int32_t positionOffset;          // +10
    uint8_t unknown14[0x14];
    int32_t texCoordOffset;          // +28
    uint8_t unknown2C[8];
    int32_t packedColourOffset;      // +34: negative = the colour is four floats
    int32_t colourOffset[4];         // +38
};
static_assert(offsetof(VertexStream, positionOffset) == 0x10 && offsetof(VertexStream, texCoordOffset) == 0x28 && offsetof(VertexStream, packedColourOffset) == 0x34);
inline VertexStream* vertexStream(const void* mesh, int32_t index) { return game::geometryGetVertexStream<VertexStream*>(mesh, index); }

}  // namespace gui
