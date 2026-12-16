// xsceneb19e40_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsceneb19e40_calls.h"

namespace game::xsceneb19e40 {
namespace {
// B19E40
String* ResourceCache_CopyRequestedName(String* string, String* string2, u32) {
    string->length = 0;
    string->characters.address = 0;
    string->assign(*string2);
    return string;
}

// B1BFC0
s32 RenderBatchPool_AllocateSlot(RenderBatchPool* self) {
    const s32 result = exe::function_1252783(self, &self->field_4);
    return self->field_0 + result * 40 - 40;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::ResourceCache_CopyRequestedName), "lanec_scene", "ResourceCache_CopyRequestedName", GAME_STDCALL(ResourceCache_CopyRequestedName)},
    {EXE_ROW(fn::scene::RenderBatchPool_AllocateSlot), "lanec_scene", "RenderBatchPool_AllocateSlot", GAME_MEMBER(RenderBatchPool_AllocateSlot)},
};
const bool installed = install(rows);
}  // namespace
}
