// font_glyphs.cpp - the pictures of a font by character. The font object begins with a std::map: character -> glyph (its size and its place in the texture).
// Asked for every letter that is drawn (AD4480 selectGlyph); space, line end and "no such character" have glyphs of their own in the font and are not looked up.
#include "own/shared/containers.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace text_font_glyphs {
namespace {
using namespace ::game;

struct CharacterGlyph {
    u16 character, unused;
    Ref<void> glyph;
};
using GlyphMap = Tree<CharacterGlyph>;
using GlyphPlace = TreePlace<CharacterGlyph>;                             // the library's iterator: the map and the node
AT(GlyphMap::Node, value, 0xC); AT(GlyphMap::Node, isEnd, 0x15);
static_assert(sizeof(GlyphMap::Node) == 0x18);

struct ByCharacter {
    bool operator()(const CharacterGlyph& a, u16 b) const { return a.character < b; }
    bool operator()(u16 a, const CharacterGlyph& b) const { return a < b.character; }
};

// map::find: the end node when the font has no such character
GlyphPlace* find(GlyphMap* map, GlyphPlace* place, const u16* character) {
    GlyphMap::Node* const node = map->find(*character, ByCharacter{});
    setRef(place->tree, map);
    setRef(place->node, node);
    return place;
}

// iterator::operator-> of the checked library: it complains (the game ends) about an iterator without a map and about the end node
void complain() { call(::game::exe::fn::crt::invalidParameter, 0); }
CharacterGlyph* valueAt(const GlyphPlace* place) {
    if (!place->tree) complain();
    if (place->node.address == place->tree->head.address) complain();
    return &place->node->value;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::STL_Tree_LboundU16_00ad4370), "text_font_glyphs", "find", GAME_MEMBER(find)},
    {EXE_ROW(fn::script::function_AD3E70), "text_font_glyphs", "valueAt", GAME_MEMBER(valueAt)},
};
extern "C" const x32::Fn k3a_00AD4370 = GAME_MEMBER(find); extern "C" void k3_00AD4370(x32::Cpu& c) { k3a_00AD4370(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace text_font_glyphs
