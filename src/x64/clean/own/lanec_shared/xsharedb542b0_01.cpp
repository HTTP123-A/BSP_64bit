// xsharedb542b0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedb542b0_calls.h"

namespace game::xsharedb542b0 {
namespace {
// B542B0
void NativeTaggedB5_NoOp_B542B0() {

}

// B544E0
void NativeTaggedB5_NoOp_B544E0() {

}

// B546E0
void NativeTaggedB5_NoOp_B546E0() {

}

// B548B0
void NativeTaggedB5_NoOp_B548B0() {

}

// B54CC0
void BloomOwner_NoOpSlot0C() {

}

// B56A30
void MshdLodPhase_Destruct(MshdLodPhase* self) {
    self->index = kTable_MshdLodPhase;
    for (u32 i = 0u; i < self->field_10; ++i) {
        auto* child_0 = self->versions.field_0.get();
        auto* child_02 = child_0[i].get();
        auto* p = as<s32>(child_0 + i);
        if (child_02) {
            callVirtual(child_02, 0, {1});
            *p = 0;
        }
    }
    auto* mshdVersionPointers = &self->versions;
    exe::MshdVersionPointers_Resize(mshdVersionPointers, 0);
    exe::free(mshdVersionPointers->field_0);
}

x32::Rep rows[] = {
    {0xB542B0, "lanec_shared", "NativeTaggedB5_NoOp_B542B0", GAME_STDCALL(NativeTaggedB5_NoOp_B542B0)},
    {0xB544E0, "lanec_shared", "NativeTaggedB5_NoOp_B544E0", GAME_STDCALL(NativeTaggedB5_NoOp_B544E0)},
    {0xB546E0, "lanec_shared", "NativeTaggedB5_NoOp_B546E0", GAME_STDCALL(NativeTaggedB5_NoOp_B546E0)},
    {0xB548B0, "lanec_shared", "NativeTaggedB5_NoOp_B548B0", GAME_STDCALL(NativeTaggedB5_NoOp_B548B0)},
    {0xB54CC0, "lanec_shared", "BloomOwner_NoOpSlot0C", GAME_STDCALL(BloomOwner_NoOpSlot0C)},
    {0xB56A30, "lanec_shared", "MshdLodPhase_Destruct", GAME_MEMBER(MshdLodPhase_Destruct)},
};
const bool installed = install(rows);
}  // namespace
}
