// xcontainers574a50e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcontainers574a50e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout574a50e {
namespace {
// 575940
void NestedMap_DestroySubtree(s32 value, Object_4* object) {
    u32 local[2]{};
    if (object->field_10.field_C.field_1 == 0) {
        for (;;) {
            exe::function_575940(value, object->field_8);
            auto* child_4 = object->field_10.field_4.get();
            auto* child_0 = object->field_0.get();
            auto* object2 = &object->field_10;
            exe::function_572270(object2, local, object2, child_4->field_0, object2, child_4);
            exe::free(object2->field_4);
            object2->field_4.address = 0;
            object2->field_8 = 0;
            exe::free(object);
            if (child_0->field_10.field_C.field_1 != 0) break;
            object = child_0;
        }
    }
}

// 5759B0
void NestedTree_DestroySubtree(s32 value, Object_8* object) {
    u32 local[2]{};
    if (object->field_10.field_C.field_1 == 0) {
        for (;;) {
            exe::function_5759B0(value, object->field_8);
            auto* child_4 = object->field_10.field_4.get();
            auto* child_0 = object->field_0.get();
            auto* object2 = &object->field_10;
            exe::function_572400(object2, local, object2, child_4->field_0, object2, child_4);
            exe::free(object2->field_4);
            object2->field_4.address = 0;
            object2->field_8 = 0;
            exe::free(object);
            if (child_0->field_10.field_C.field_1 != 0) break;
            object = child_0;
        }
    }
}

// 575A20
s32 NestedMap_DestroyValues(Object_12* self) {
    auto* child_4 = self->field_10.field_4.get();
    auto* object = &self->field_10;
    u32 local[2]{};
    exe::function_4F02E0(object, local, object, *child_4, object, child_4);
    exe::free(object->field_4);
    object->field_4.address = 0;
    object->field_8 = 0;
    return 0;
}

// 575E80
// to polish: 5 places without a name
Object_5* NestedMap_FindOrInsert(Object_14* self, String* key) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_10.field_C.field_1 == 0) {
        const s32 length2 = key->length;
        do {
            if (child_42->field_C >= length2) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_10.field_C.field_1 == 0);
    }
    u32 local[2]{};
    u32 local2[2]{};
    Object_5 local3{};
    if (child_4 == self->field_4.get() || key->length < child_4->field_C) {
        auto* result = exe::function_56A2F0();
        local3.field_4.address = addressOf(result);
        result->field_15 = 1;
        auto* child_43 = local3.field_4.get();
        child_43->field_4.address = addressOf(child_43);
        auto* child_44 = local3.field_4.get();
        child_44->field_0.address = addressOf(child_44);
        auto* child_45 = local3.field_4.get();
        child_45->field_8.address = addressOf(child_45);
        local3.field_8 = 0;
        at<s32>(&local3.field_C, 0) = key->length;
        exe::function_573340(advance(&local3, 16), &local3);
        auto* result2 = exe::function_575A60(self, local, self, child_4, &local3.field_C);
        self = result2->field_0.get();
        child_4 = result2->field_4.get();
        auto* child_14 = local3.field_14.get();
        exe::function_572270(advance(&local3, 16), local2, advance(&local3, 16), child_14->field_0, advance(&local3, 16), child_14);
        exe::free(local3.field_14);
        auto* child_46 = local3.field_4.get();
        local3.field_14.address = 0;
        local3.field_18 = 0;
        exe::function_572270(&local3, local2, &local3, child_46->field_0, &local3, child_46);
        exe::free(local3.field_4);
        local3.field_4.address = 0;
        local3.field_8 = 0;
    }
    return &child_4->field_10;
}

// 575FD0
// to polish: 5 places without a name
Object_19* NestedTree_FindOrInsert(Object_17* self, String* string) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_1D == 0) {
        const s32 length2 = string->length;
        do {
            if (child_42->field_C >= length2) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_1D == 0);
    }
    u32 local[2]{};
    u32 local2[2]{};
    Object_9 local3{};
    if (child_4 == self->field_4.get() || string->length < child_4->field_C) {
        auto* result = exe::function_56A5A0();
        local3.field_4.address = addressOf(result);
        result->field_15 = 1;
        auto* child_43 = local3.field_4.get();
        child_43->field_4.address = addressOf(child_43);
        auto* child_44 = local3.field_4.get();
        child_44->field_0.address = addressOf(child_44);
        auto* child_45 = local3.field_4.get();
        child_45->field_8.address = addressOf(child_45);
        local3.field_8 = 0;
        at<s32>(&local3.field_C, 0) = string->length;
        exe::function_5735B0(advance(&local3, 16), &local3);
        auto* result2 = exe::function_575C20(self, local, self, child_4, &local3.field_C);
        self = result2->field_0.get();
        child_4 = result2->field_4.get();
        auto* child_14 = local3.field_14.get();
        exe::function_572400(advance(&local3, 16), local2, advance(&local3, 16), child_14->field_0, advance(&local3, 16), child_14);
        exe::free(local3.field_14);
        auto* child_46 = local3.field_4.get();
        local3.field_14.address = 0;
        local3.field_18 = 0;
        exe::function_572400(&local3, local2, &local3, child_46->field_0, &local3, child_46);
        exe::free(local3.field_4);
        local3.field_4.address = 0;
        local3.field_8 = 0;
    }
    return &child_4->field_10;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::network::fn_575940), "auto_shared_containers", "NestedMap_DestroySubtree", GAME_MEMBER(NestedMap_DestroySubtree)},
    {EXE_ROW(fn::network::fn_5759B0), "auto_shared_containers", "NestedTree_DestroySubtree", GAME_MEMBER(NestedTree_DestroySubtree)},
    {EXE_ROW(fn::network::function_575A20), "auto_shared_containers", "NestedMap_DestroyValues", GAME_MEMBER(NestedMap_DestroyValues)},
    {EXE_ROW(fn::network::fn_575E80), "auto_shared_containers", "NestedMap_FindOrInsert", GAME_MEMBER(NestedMap_FindOrInsert)},
    {EXE_ROW(fn::network::fn_575FD0), "auto_shared_containers", "NestedTree_FindOrInsert", GAME_MEMBER(NestedTree_FindOrInsert)},
};
extern "C" const x32::Fn k3a_00575940 = GAME_MEMBER(NestedMap_DestroySubtree); extern "C" void k3_00575940(x32::Cpu& c) { k3a_00575940(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005759B0 = GAME_MEMBER(NestedTree_DestroySubtree); extern "C" void k3_005759B0(x32::Cpu& c) { k3a_005759B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00575E80 = GAME_MEMBER(NestedMap_FindOrInsert); extern "C" void k3_00575E80(x32::Cpu& c) { k3a_00575E80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00575FD0 = GAME_MEMBER(NestedTree_FindOrInsert); extern "C" void k3_00575FD0(x32::Cpu& c) { k3a_00575FD0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
