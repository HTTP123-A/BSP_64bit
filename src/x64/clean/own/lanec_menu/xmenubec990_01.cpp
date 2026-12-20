// xmenubec990_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenubec990_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenubec990 {
namespace {
// BEC990
Object_2* TextQueue_EraseIterator(TextQueue* self, Object_2* result, s32 where, Object_3* sink) {
    checked::checkIteratorNode(where, addressOf(sink));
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
    {EXE_ROW(fn::hud::BSP_TextQueue_EraseIterator), "lanec_menu", "TextQueue_EraseIterator", GAME_MEMBER(TextQueue_EraseIterator)},
    {EXE_ROW(fn::menu::function_BEDF80), "lanec_menu", "function_BEDF80", GAME_STDCALL(function_BEDF80)},
};
extern "C" const x32::Fn k3a_00BEC990 = GAME_MEMBER(TextQueue_EraseIterator); extern "C" void k3_00BEC990(x32::Cpu& c) { k3a_00BEC990(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
