// by hand: fix_menu, 15.12.2026; the judge: proven
#include "shader_source_append_formatted_line_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::render_shader_source_append_formatted_line {
namespace {
void append(String* source, const char* text) {
    String part{};
    part.construct(text);
    if (part.length != 0) {
        const s32 before = source->length;
        exe::NativeString_Resize(source, before + part.length, 1);
        std::memcpy(source->characters.get() + before, part.characters.get(), part.length);
    }
    part.destroy();
}

// B35110
// void (String* source, const char* format, ...): what stands for the dots is only known to the format, so it is read from the caller's stack
void ShaderSource_AppendFormattedLine(Cpu& c) {
    const u32 arguments = c.esp + 4;
    auto* source = pointer<String>(x32::m32(arguments));
    exe::vsprintf(game::exe::var::data::data_108D6F8, x32::m32(arguments + 4), arguments + 8);
    append(source, pointer<char>(game::exe::var::data::data_108D6F8));
    append(source, "\n");
    c.esp += 4;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::render::BSP_ShaderSource_AppendFormattedLine), "render_shader_source_append_formatted_line", "ShaderSource_AppendFormattedLine", ShaderSource_AppendFormattedLine},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00B35110 = &::game::render_shader_source_append_formatted_line::ShaderSource_AppendFormattedLine; extern "C" void k3_00B35110(x32::Cpu& c) { k3a_00B35110(c); }   // K3 direct target (batch 6: adapter of this module)
