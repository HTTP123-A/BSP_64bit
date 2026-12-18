// shader_builder_append_interpolator_pack.cpp - the shader builder writes the declaration of the interpolator pack: the lines for the
// pack's inputs and outputs (a component letter x, y, z, w per slot) and the optional last input.
#include "own/shared/game.h"
#include "own/shared/exe_frame.h"
#include "own/render/shader_text_line.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace render_shader_builder_append_interpolator_pack {
namespace {
using namespace ::game;
using namespace render_shader_text;

// the lines "slot / letter" of one list: the letters x y z w lie in the exe's frame (the callee is handed the values only)
void appendSlotLines(u32 entry, Builder* self, const Ref<SlotPair>& slots, const u32& count, u32 format) {
    const u32 source = sourceOf(self);
    char* letters = &frameWord<char>(entry, -0x14);
    letters[0] = 'x'; letters[1] = 'y'; letters[2] = 'z'; letters[3] = 'w';
    for (u32 index = 0; index < count; ++index) {
        const SlotPair& slot = slots.get()[index];
        const u32 name = nameIn(self->table, slot.entry);
        const s32 own = static_cast<int8_t>(letters[index & 3]);
        const s32 component = static_cast<int8_t>(frameWord<char>(entry, -0x14 + slot.component));
        call(::game::exe::fn::render::BSP_ShaderSource_AppendFormattedLine, index >> 2, {source, format, index >> 2, own, name, component});
    }
}

// B35540
u32 appendPack(Builder* self) {
    const u32 entry = cpu().esp;
    ExeFrame frame(0x24);
    const u32 source = sourceOf(self);
    using namespace ::game::exe::var;
    appendTextLine(entry, 0x24, 0x24, source, 49, rdata::rdata_D5F3C0);
    appendTextLine(entry, 0x24, 0x24, source, 1, rdata::rdata_CE4D38);
    call(::game::exe::fn::render::BSP_ShaderSource_AppendCStringLine, source, {rdata::rdata_D5F3A8});
    call(::game::exe::fn::render::BSP_ShaderSource_AppendCStringLine, source, {rdata::rdata_D5F380});
    if (self->inputCount != 0) appendSlotLines(entry, self, self->inputs, self->inputCount, rdata::rdata_D5F35C);
    if (self->outputCount != 0) appendSlotLines(entry, self, self->outputs, self->outputCount, rdata::rdata_D5F33C);
    if (self->lastInput != 0xFF) call(::game::exe::fn::render::BSP_ShaderSource_AppendFormattedLine, 0, {source, rdata::rdata_D5F328, nameIn(self->table, self->lastInput)});
    call(::game::exe::fn::render::BSP_ShaderSource_AppendCStringLine, source, {rdata::rdata_D5F318});
    return appendTextLine(entry, 0x24, 0x24, source, 1, rdata::rdata_CE4CD4);
}

x32::Rep rows[] = {
    {0xB35540, "render_shader_builder_append_interpolator_pack", "appendPack", GAME_MEMBER(appendPack)},
};
const bool installed = install(rows);
extern "C" const x32::Fn k3a_00B35540 = GAME_MEMBER(appendPack); extern "C" void k3_00B35540(x32::Cpu& c) { k3a_00B35540(c); }   // K3 direct target
}  // namespace
}  // namespace render_shader_builder_append_interpolator_pack
