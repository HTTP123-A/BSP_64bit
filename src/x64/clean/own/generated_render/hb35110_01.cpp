// by hand: fix_menu, 15.12.2026; the judge: proven
#include "hb35110_calls.h"

namespace game::hb35110 {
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
    exe::vsprintf(kLineBuffer, x32::m32(arguments + 4), arguments + 8);
    append(source, pointer<char>(kLineBuffer));
    append(source, "\n");
    c.esp += 4;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::render::BSP_ShaderSource_AppendFormattedLine), "auto_render", "ShaderSource_AppendFormattedLine", ShaderSource_AppendFormattedLine},
};
const bool installed = install(rows);
}  // namespace
}
