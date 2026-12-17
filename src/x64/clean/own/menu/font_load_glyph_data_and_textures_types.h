#pragma once
#include "../auto/auto_support.h"

namespace game::menu_font_load_glyph_data_and_textures {
#pragma pack(push, 1)
struct Glyph {
    float edges[4];
    u16 offset;
    u16 width;
    u16 height;
    u16 unknown_16;
    s32 firstImage;
    s32 secondImage;
};
static_assert(sizeof(Glyph) == 0x20);
struct GlyphEntry {
    u16 letter;
    u16 unknown_2;
    Ref<Glyph> glyph;
};
static_assert(sizeof(GlyphEntry) == 0x8);
struct GlyphNode {
    u8 unknown_0[0xC];
    GlyphEntry entry;
};
static_assert(sizeof(GlyphNode) == 0x14);
struct GlyphPlace {
    Ref<void> map;
    Ref<GlyphNode> node;
};
static_assert(sizeof(GlyphPlace) == 0x8);
struct GlyphMap {
    u32 unknown_0;
    Ref<GlyphNode> end;
    u32 count;
};
static_assert(sizeof(GlyphMap) == 0xC);
struct Font {
    GlyphMap glyphs;
    u8 unknown_C[0x8];
    u16 lineHeight;
    u8 unknown_16[0x2];
    float scale;
    u8 unknown_1C[0x4];
    String glyphFile;
    String secondTexture;
    String texture;
    String folder;
    String prefix;
    u8 unknown_48[0x4];
    Glyph space;
    Glyph missing;
    Glyph carriageReturn;
};
static_assert(sizeof(Font) == 0xAC);
struct GlyphFile {
    u32 table;
    s32 references;
};
static_assert(sizeof(GlyphFile) == 0x8);
struct TextureLoader {
    u32 table;
};
static_assert(sizeof(TextureLoader) == 0x4);
struct FileSystem {
    u32 table;
};
static_assert(sizeof(FileSystem) == 0x4);
#pragma pack(pop)
}
