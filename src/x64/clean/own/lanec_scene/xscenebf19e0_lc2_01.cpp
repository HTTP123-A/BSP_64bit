// xscenebf19e0_lc2_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscenebf19e0_lc2_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscenebf19e0_lc2 {
namespace {
// BF19E0
Object_2* ErrorContextMap_FindThread(ErrorContextMap* self, Object_2* result, u32* thread) {
    auto* head = self->head.get();
    auto* child_4 = head->field_4.get();
    if (child_4->field_1D == 0) {
        const u32 thread2 = *thread;
        do {
            if (child_4->field_C >= thread2) {
                auto* child_0 = child_4->field_0.get();
                head = child_4;
                child_4 = child_0;
            }
            else {
                child_4 = child_4->field_8.get();
            }
        } while (child_4->field_1D == 0);
    }
    auto* head2 = self->head.get();
    Object_3 local{};
    local.field_4.address = addressOf(head);
    local.errorContextMap_0.address = addressOf(self);
    Object_3 local2{};
    Object_3* object{};
    if (head != head2 && *thread >= head->field_C) {
        object = &local;
    }
    else {
        local2.errorContextMap_0.address = addressOf(self);
        local2.field_4.address = addressOf(head2);
        object = &local2;
    }
    auto* child_42 = object->field_4.get();
    result->errorContextMap_0.address = object->errorContextMap_0.address;
    result->field_4.address = addressOf(child_42);
    return result;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::hud::BSP_ErrorContextMap_FindThread), "lanec_scene", "ErrorContextMap_FindThread", GAME_MEMBER(ErrorContextMap_FindThread)},
};
extern "C" const x32::Fn k3a_00BF19E0 = GAME_MEMBER(ErrorContextMap_FindThread); extern "C" void k3_00BF19E0(x32::Cpu& c) { k3a_00BF19E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
