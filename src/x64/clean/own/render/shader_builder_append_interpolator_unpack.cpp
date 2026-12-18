// shader_builder_append_interpolator_unpack.cpp - the shader builder writes the code that reads the interpolator pack back: the lines
// for the inputs and outputs (a component letter x, y, z, w per slot), the last input, and a line when one of two parts is flagged.
#include "own/shared/game.h"
#include "own/shared/exe_frame.h"
#include "own/render/shader_text_line.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace render_shader_builder_append_interpolator_unpack {
namespace {
using namespace ::game;
using namespace render_shader_text;

// the lines of one list: the letters x y z w are written over the exe's argument slot (the callee is handed the values only)
void appendSlotLines(u32 entry, const Builder* self, const Ref<SlotPair>& slots, const u32& count, const Ref<Ref<Named>>* const& names, u32 format) {
    const u32 source = sourceOf(self);
    char* letters = &frameWord<char>(entry, 4);
    letters[0] = 'x'; letters[1] = 'y'; letters[2] = 'z'; letters[3] = 'w';
    for (u32 index = 0; index < count; ++index) {
        const SlotPair& slot = slots.get()[index];
        const u32 name = nameIn(*names, slot.entry);
        const s32 component = static_cast<int8_t>(frameWord<char>(entry, 4 + slot.component));
        const s32 own = static_cast<int8_t>(letters[index & 3]);
        call(::game::exe::fn::render::BSP_ShaderSource_AppendFormattedLine, index >> 2, {source, format, name, component, index >> 2, own});
    }
}

// B37000
// `names` is the caller's table of names (a pointer to the pointer of the table)
u32 appendUnpack(Builder* self, const Ref<Ref<Named>>* names) {
    const u32 entry = cpu().esp;
    ExeFrame frame(0x24);
    const u32 source = sourceOf(self);
    using namespace ::game::exe::var;
    appendTextLine(entry, 0x20, 0x24, source, 49, rdata::rdata_D5F690);
    appendTextLine(entry, 0x24, 0x24, source, 1, rdata::rdata_CE4D38);
    call(::game::exe::fn::render::BSP_ShaderSource_AppendCStringLine, source, {rdata::rdata_D5F678});
    const Ref<Ref<Named>>* const table = names;
    if (self->inputCount != 0) appendSlotLines(entry, self, self->inputs, self->inputCount, table, rdata::rdata_D5F650);
    if (self->outputCount != 0) appendSlotLines(entry, self, self->outputs, self->outputCount, table, rdata::rdata_D5F62C);
    if (self->lastInput != 0xFF) {
        const u32 format = self->lastInputOption != 0 ? rdata::rdata_D5F618 : rdata::rdata_D5F600;
        call(::game::exe::fn::render::BSP_ShaderSource_AppendFormattedLine, 0, {source, format, nameIn(*table, self->lastInput)});
    }
    if (self->flagsA.get()->flag30 != 0 || self->flagsB.get()->flag30 != 0)
        call(::game::exe::fn::render::BSP_ShaderSource_AppendFormattedLine, 0, {source, rdata::rdata_D5F5E4});
    call(::game::exe::fn::render::BSP_ShaderSource_AppendCStringLine, source, {rdata::rdata_D5F5D0});
    return appendTextLine(entry, 0x24, 0x24, source, 1, rdata::rdata_CE4CD4);
}

x32::Rep rows[] = {
    {0xB37000, "render_shader_builder_append_interpolator_unpack", "appendUnpack", GAME_MEMBER(appendUnpack)},
};
const bool installed = install(rows);
extern "C" const x32::Fn k3a_00B37000 = GAME_MEMBER(appendUnpack); extern "C" void k3_00B37000(x32::Cpu& c) { k3a_00B37000(c); }   // K3 direct target
}  // namespace
}  // namespace render_shader_builder_append_interpolator_unpack
