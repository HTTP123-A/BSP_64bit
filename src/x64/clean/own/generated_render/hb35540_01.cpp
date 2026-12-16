// by hand: fix_scene, 15.12.2026; the judge: proven
#include "hb35540_calls.h"

namespace game::hb35540 {
namespace {
// B35540
constexpr u32 kText_open = game::exe::var::rdata::rdata_CE4D38;    // "{"
constexpr u32 kText_close = game::exe::var::rdata::rdata_CE4CD4;   // "}"
constexpr char kComponents[] = {'x', 'y', 'z', 'w'};

void appendLine(String& source, u32 text) {
    OwnedString line;
    line.construct(pointer<char>(text));
    exe::ShaderSource_AppendStringLine(&source, &line);
}
u32 textOf(const String& string) { return string.characters ? string.characters.address : game::exe::var::data::data_108D6F2; }

void ShaderBuilder_AppendInterpolatorPack(ShaderBuilder* self) {
    String& source = self->source;
    appendLine(source, kText_sInterpolators_PackInterpolators_sVertex);
    appendLine(source, kText_open);
    exe::ShaderSource_AppendCStringLine(&source, kText_sInterpolators_INT);
    exe::ShaderSource_AppendCStringLine(&source, kText_INT_Position_OUT_ScreenSpacePos);
    const auto pack = [&](const Interpolators& list, u32 format) {
        for (u32 i = 0; i < list.count; ++i) {
            const Interpolator from = list.items[i];
            exe::ShaderSource_AppendFormattedLine(&source, format, i / 4, kComponents[i % 4], textOf(self->elements[from.element]->name), kComponents[from.component]);
        }
    };
    pack(self->texCoords, kText_INT_TexCoord_i_c_OUT_s_c);
    pack(self->colors, kText_INT_Color_i_c_OUT_s_c);
    if (self->fogElement != 255) exe::ShaderSource_AppendFormattedLine(&source, kText_INT_Fog_OUT_s, textOf(self->elements[self->fogElement]->name));
    exe::ShaderSource_AppendCStringLine(&source, kText_return_INT);
    appendLine(source, kText_close);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_ShaderBuilder_AppendInterpolatorPack), "auto_render", "ShaderBuilder_AppendInterpolatorPack", GAME_MEMBER(ShaderBuilder_AppendInterpolatorPack)},
};
const bool installed = install(rows);
}  // namespace
}
