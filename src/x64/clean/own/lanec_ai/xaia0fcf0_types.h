// xaia0fcf0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xaia0fcf0 {
#pragma pack(push, 1)
struct AiCommand;
struct AiGroup;

struct AiCommand {
    s32 type;
    s32 ownerGroup;
    float field_8;
    float targetPosition;
    float field_10;
};
static_assert(sizeof(AiCommand) == 0x14);
struct AiGroup {
    s32 vtable;
};
static_assert(sizeof(AiGroup) == 0x4);
#pragma pack(pop)
}
