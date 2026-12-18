// shader_text_line.h - what the shader builders share: the builder's fields, the name of a table entry, and one step they repeat:
// a text of the game's read-only data becomes a string, goes into the shader source as one line, and the string's block goes back
// to the pool.
#pragma once
#include "own/shared/game.h"
#include "own/shared/exe_frame.h"
#include "own/shared/strings.h"

namespace render_shader_text {
using namespace ::game;

struct Named { u32 unknown0; Ref<char> name; };                           // an entry of a name table: its name is the word at 4
struct SlotPair { u8 entry, component; };                                 // a slot: the table entry and the letter's index
struct Flagged { u8 unknown00[0x30]; u8 flag30; };
struct Builder {
    u8 unknown00[0x28];
    Ref<Ref<Named>> table;                                               // 28
    u8 unknown2C[0x20];
    u8 source[4];                                                        // 4C: the shader source the lines go into (its address is used)
    u8 unknown50[4];
    Ref<SlotPair> inputs;                                                // 54
    u32 inputCount;                                                      // 58
    u8 unknown5C[4];
    Ref<SlotPair> outputs;                                               // 60
    u32 outputCount;                                                     // 64
    u8 unknown68[4];
    u8 lastInput;                                                        // 6C: 0xFF = none
    u8 unknown6D[3];
    Ref<Flagged> flagsA;                                                 // 70
    Ref<Flagged> flagsB;                                                 // 74
    u8 unknown78[0x20];
    u8 lastInputOption;                                                  // 98
};
static_assert(offsetof(Builder, table) == 0x28 && offsetof(Builder, source) == 0x4C && offsetof(Builder, inputs) == 0x54);
static_assert(offsetof(Builder, inputCount) == 0x58 && offsetof(Builder, outputs) == 0x60 && offsetof(Builder, outputCount) == 0x64);
static_assert(offsetof(Builder, lastInput) == 0x6C && offsetof(Builder, flagsA) == 0x70 && offsetof(Builder, flagsB) == 0x74);
static_assert(offsetof(Builder, lastInputOption) == 0x98);

inline u32 sourceOf(const Builder* self) { return addressOf(self) + 0x4C; }

// the name of a table entry; the game's own empty name when it has none
inline u32 nameIn(const Ref<Ref<Named>>& table, u32 index) {
    const u32 name = table.get()[index].get()->name.address;
    return name != 0 ? name : ::game::exe::var::data::data_108D6F2;
}

// `entry` = the game's esp at the builder's entry. The string lies at entry - 0x14 as in the exe, so the callees see its address;
// the esp is entry - before while the string is made and entry - after while it is given to the source and released (the exe
// pushes one saved register in between in one place). The text lies at `textAddress` and is `length` letters long. The answer
// is the eax the exe has after the last call.
inline u32 appendTextLine(u32 entry, u32 before, u32 after, u32 source, u32 length, u32 textAddress) {
    Cpu& machine = cpu();
    String& text = frameWord<String>(entry, -0x14);
    text.length = 0;
    text.characters.address = 0;
    machine.esp = entry - before;
    call(::game::exe::fn::other::BSP_NativeString_Resize, &text, {length, 1});
    const Ref<char> letters = text.characters;
    const u32 stored = static_cast<u32>(text.length);
    if (letters) call(::game::exe::fn::other::memcpy, 0, {letters, textAddress, stored + 1});
    machine.esp = entry - after;
    u32 answer = call(::game::exe::fn::render::BSP_ShaderSource_AppendStringLine, source, {&text});
    if (letters) {
        const u32 pool = call(::game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, 0, {letters, stored + 1, 1});
        answer = call(::game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, pool, {letters, stored + 1, 1});
    }
    return answer;
}
}  // namespace render_shader_text
