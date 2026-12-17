// by hand: fix_menu, 15.12.2026; the judge: proven
#include "font_load_glyph_data_and_textures_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::menu_font_load_glyph_data_and_textures {
namespace {
// AD4C30
void Font_LoadGlyphDataAndTextures(Font* self, String* folder, String* glyphFile, String* texture, String* secondTexture, String* prefix) {
    String textureName{};
    textureName.assign(*texture);
    String path{};
    String fullPath{};
    String glyphFolder{};
    auto* textures = g_F8D394.get();
    const s32 firstImage = callVirtual<s32>(textures, 25, {exe::NativeString_Concat(exe::NativeString_Concat(folder, &path, prefix), &fullPath, &textureName), 0});
    fullPath.destroy();
    path.destroy();
    self->folder.assign(*folder);
    self->prefix.assign(*prefix);
    self->glyphFile.assign(*glyphFile);
    self->texture.assign(*texture);
    self->secondTexture.assign(*secondTexture);
    s32 secondImage{};
    if (secondTexture->length != 0) {
        auto* loader = g_F8D394.get();
        secondImage = callVirtual<s32>(loader, 25, {exe::NativeString_Concat(folder, &path, secondTexture), 0});
        path.destroy();
    }
    else {
        exe::NativeString_Assign(&fullPath, game::exe::var::text::white_tga);
        secondImage = callVirtual<s32>(g_F8D394.get(), 25, {&fullPath, 0});
        fullPath.destroy();
    }
    auto* files = g_109CEEC.get();
    auto* file = callVirtual<GlyphFile*>(files, 1 /* Open */, {exe::NativeString_Concat(exe::NativeString_Concat(folder, &glyphFolder, prefix), &path, glyphFile), 2});
    path.destroy();
    glyphFolder.destroy();
    const u32 count = callVirtual<u32>(file, 14, {0});
    self->lineHeight = u16(s32(float(s16(callVirtual<s32>(file, 16, {0}))) * self->scale));
    for (u32 i = 0; i < count; ++i) {
        const u16 letter = u16(callVirtual<s32>(file, 16, {0}));
        auto* glyph = as<Glyph>(allocate(sizeof(Glyph)));
        for (float& edge : glyph->edges) edge = callVirtualFloat(file, 17, {0});
        glyph->offset = u16(callVirtual<s32>(file, 15, {0}));
        glyph->width = u16(callVirtual<s32>(file, 15, {0}));
        glyph->width = u16(s32(float(glyph->width) * self->scale));
        glyph->height = u16(callVirtual<s32>(file, 16, {0}));
        glyph->firstImage = firstImage;
        glyph->secondImage = secondImage;
        glyph->height = u16(s32(float(glyph->height) * self->scale));
        const auto* end = self->glyphs.end.get();
        GlyphPlace place{};
        if (exe::STL_Tree_LboundU16(&self->glyphs, &place, &letter)->node.get() == end) {
            GlyphEntry entry{};
            entry.letter = letter;
            entry.glyph.address = addressOf(glyph);
            u32 inserted[3]{};
            exe::STL_Tree_InsertUnique(&self->glyphs, inserted, &entry);
        }
        else {
            exe::free(glyph);                                              // this letter came before
        }
    }
    letGo(file);
    self->space = Glyph{};
    self->space.width = u16(s16(self->lineHeight) / 4);
    self->space.firstImage = firstImage;
    self->space.secondImage = secondImage;
    const u32 missingLetter = 145;
    GlyphPlace missing{};
    exe::STL_Tree_LboundU16(&self->glyphs, &missing, &missingLetter);
    self->missing = *missing.node->entry.glyph.get();
    self->carriageReturn = Glyph{};
    self->carriageReturn.firstImage = firstImage;
    self->carriageReturn.secondImage = secondImage;
    textureName.destroy();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_Font_LoadGlyphDataAndTextures), "menu_font_load_glyph_data_and_textures", "Font_LoadGlyphDataAndTextures", GAME_MEMBER(Font_LoadGlyphDataAndTextures)},
};
extern "C" const x32::Fn k3a_00AD4C30 = GAME_MEMBER(Font_LoadGlyphDataAndTextures); extern "C" void k3_00AD4C30(x32::Cpu& c) { k3a_00AD4C30(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
