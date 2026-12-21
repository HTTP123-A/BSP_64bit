// xcontainers572640e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcontainers572640e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xlayout572640e {
namespace {
// 5732C0
void* IntMap_FindOrInsertZero(Object_5* self, s32* to) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_15 == 0) {
        const s32 to2 = *to;
        do {
            if (child_42->field_C >= to2) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_15 == 0);
    }
    struct { Object_6 part; u8 rest[4]; } local_{};
    Object_6& local = local_.part;
    if (child_4 == self->field_4.get() || *to < child_4->field_C) {
        local.field_0 = *to;
        local.field_4 = 0;
        auto* result = exe::function_572B00(self, &local.field_8, self, child_4, &local);
        self = result->field_0.get();
        child_4 = result->field_4.get();
    }
    return &child_4->field_10;
}

// 573410
void* IntTree_FindOrInsertZero(Object_9* self, s32* to) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_15 == 0) {
        const s32 to2 = *to;
        do {
            if (child_42->field_C >= to2) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_15 == 0);
    }
    struct { Object_10 part; u8 rest[4]; } local_{};
    Object_10& local = local_.part;
    if (child_4 == self->field_4.get() || *to < child_4->field_C) {
        local.field_0 = *to;
        local.field_4 = 0;
        auto* result = exe::function_572D00(self, &local.field_8, self, child_4, &local);
        self = result->field_0.get();
        child_4 = result->field_4.get();
    }
    return &child_4->field_10;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::network::fn_5732C0), "auto_shared_containers", "IntMap_FindOrInsertZero", GAME_MEMBER(IntMap_FindOrInsertZero)},
    {EXE_ROW(fn::network::fn_573410), "auto_shared_containers", "IntTree_FindOrInsertZero", GAME_MEMBER(IntTree_FindOrInsertZero)},
};
extern "C" const x32::Fn k3a_005732C0 = GAME_MEMBER(IntMap_FindOrInsertZero); extern "C" void k3_005732C0(x32::Cpu& c) { k3a_005732C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00573410 = GAME_MEMBER(IntTree_FindOrInsertZero); extern "C" void k3_00573410(x32::Cpu& c) { k3a_00573410(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
