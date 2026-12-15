#pragma once
#include "../auto/auto_support.h"

namespace game::h8d8a70 {
#pragma pack(push, 1)
struct SceneTokenizer {
    u8 unknown_0[0x4];
    u8 quoted;
    char token[0x800];
    u8 tokenReady;
    char current;
    char next;
    u8 hasNext;
    u8 atEnd;
    u8 field_80A;                                                         // atEnd as it was before this token
    u8 unknown_80B[0xD];
    s32 delimiters;
    s32 line;
    u8 unknown_820[0xC];
    Ref<char> text;
    s32 length;
    s32 position;
};
static_assert(sizeof(SceneTokenizer) == 0x838);
#pragma pack(pop)
}
