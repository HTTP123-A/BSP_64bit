// xhud5cf010_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xhud5cf010_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xlayout5cf010 {
namespace {
// 5ED5C0
void HudObjectivesScreen_Exit() {

}

// 5EDFE0
void HudObjectivesScreen_OnListboxActivateNoOp(u32, u32) {

}

// 5EDFF0
void HudObjectivesScreen_OnListboxSelectionChangedNoOp(u32, u32) {

}

// 5EE510
s32 HudObjectivesScreen_CollectChildren(HudObjectivesScreen* self, s32 arg1) {
    return exe::function_4D6790(arg1, &self->field_10);
}


x32::Rep rows[] = {
    {EXE_ROW(fn::network::HudObjectivesScreen_Exit), "lanec_shared_hud", "HudObjectivesScreen_Exit", GAME_STDCALL(HudObjectivesScreen_Exit)},
    {EXE_ROW(fn::network::HudObjectivesScreen_OnListboxActivateNoOp), "lanec_shared_hud", "HudObjectivesScreen_OnListboxActivateNoOp", GAME_STDCALL(HudObjectivesScreen_OnListboxActivateNoOp)},
    {EXE_ROW(fn::network::HudObjectivesScreen_OnListboxSelectionChangedNoO), "lanec_shared_hud", "HudObjectivesScreen_OnListboxSelectionChangedNoOp", GAME_STDCALL(HudObjectivesScreen_OnListboxSelectionChangedNoOp)},
    {EXE_ROW(fn::network::HudObjectivesScreen_CollectChildren), "lanec_shared_hud", "HudObjectivesScreen_CollectChildren", GAME_MEMBER(HudObjectivesScreen_CollectChildren)},
};
const bool installed = install(rows);
}  // namespace
}
