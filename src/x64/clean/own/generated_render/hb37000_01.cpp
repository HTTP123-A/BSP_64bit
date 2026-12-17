// by hand: fix_scene, 15.12.2026; the judge: proven
#include "hb37000_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::hb37000 {
namespace {
// B37000
constexpr u32 kText_open = game::exe::var::rdata::rdata_CE4D38;    // "{"
constexpr u32 kText_close = game::exe::var::rdata::rdata_CE4CD4;   // "}"
constexpr char kComponents[] = {'x', 'y', 'z', 'w'};

void appendLine(String& source, u32 text) {
    OwnedString line;
    line.construct(pointer<char>(text));
    exe::ShaderSource_AppendStringLine(&source, &line);
}
u32 textOf(const String& string) { return string.characters ? string.characters.address : game::exe::var::data::data_108D6F2; }

void ShaderBuilder_AppendInterpolatorUnpack(ShaderBuilder* self, const Ref<Ref<VertexElement>>* elements) {
    String& source = self->source;
    appendLine(source, kText_sPixelIn_UnpackInterpolators_sInterpolat);
    appendLine(source, kText_open);
    exe::ShaderSource_AppendCStringLine(&source, kText_sPixelIn_PixelIn);
    const auto unpack = [&](const Interpolators& list, u32 format) {
        for (u32 i = 0; i < list.count; ++i) {
            const Interpolator to = list.items[i];
            exe::ShaderSource_AppendFormattedLine(&source, format, textOf((*elements)[to.element]->name), kComponents[to.component], i / 4, kComponents[i % 4]);
        }
    };
    unpack(self->texCoords, kText_PixelIn_s_c_INT_TexCoord_i_c);
    unpack(self->colors, kText_PixelIn_s_c_INT_Color_i_c);
    if (self->fogElement != 255) {
        const u32 format = self->withoutFog ? kText_PixelIn_s_0 : kText_PixelIn_s_INT_Fog;
        exe::ShaderSource_AppendFormattedLine(&source, format, textOf((*elements)[self->fogElement]->name));
    }
    if (self->field_70->usesPosition || self->field_74->usesPosition) exe::ShaderSource_AppendFormattedLine(&source, kText_PixelIn_vPos_INT_vPos);
    exe::ShaderSource_AppendCStringLine(&source, kText_return_PixelIn);
    appendLine(source, kText_close);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_ShaderBuilder_AppendInterpolatorUnpack), "auto_render", "ShaderBuilder_AppendInterpolatorUnpack", GAME_MEMBER(ShaderBuilder_AppendInterpolatorUnpack)},
};
extern "C" const x32::Fn k3a_00B37000 = GAME_MEMBER(ShaderBuilder_AppendInterpolatorUnpack); extern "C" void k3_00B37000(x32::Cpu& c) { k3a_00B37000(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
