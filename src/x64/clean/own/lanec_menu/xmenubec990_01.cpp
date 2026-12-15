// xmenubec990_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenubec990_calls.h"

namespace game::xmenubec990 {
namespace {
// BEC990
Object_2* TextQueue_EraseIterator(TextQueue* self, Object_2* result, s32 where, Object_3* sink) {
    auto* child_0 = sink->field_0.get();
    if (sink != self->field_4.get()) {
        (*sink->field_4.get()).address = addressOf(child_0);
        sink->field_0->field_4.address = sink->field_4.address;
        exe::free(sink);
        --self->field_8;
    }
    result->field_4.address = addressOf(child_0);
    result->field_0 = where;
    return result;
}

// BEDF80
void function_BEDF80(u32) {

}

x32::Rep rows[] = {
    {0xBEC990, "lanec_menu", "TextQueue_EraseIterator", GAME_MEMBER(TextQueue_EraseIterator)},
    {0xBEDF80, "lanec_menu", "function_BEDF80", GAME_STDCALL(function_BEDF80)},
};
const bool installed = install(rows);
}  // namespace
}
