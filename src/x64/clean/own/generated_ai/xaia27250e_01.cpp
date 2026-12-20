// xaia27250e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xaia27250e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xaia27250e {
namespace {
// A27250
s32 function_A27250(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    const s32 allocate2 = addressOf(allocate(52u));
    if (allocate2 != 0) exe::function_A26BC0(allocate2, arg1, arg2, arg3, arg4, arg5);
    return allocate2;
}

// A27350
// to polish: 5 places without a name
s32 function_A27350(s32 value, s32 extra) {
    const s32 value2 = (extra - value) / 52;
    const s32 value3 = value2;
    if (value3 <= 1) return value3;
    const s32 value4 = 40 - value;
    Object_2* object = pointer<Object_2>(extra - 40);
    Object_1 local{};
    for (;;) {
        local.field_0 = at<s32>(object, -12);
        local.field_4 = at<float>(object, -8);
        auto* p = as<s32>(advance(object, -12));
        local.field_8 = at<float>(object, -4);
        local.field_C = part<float>(object->items_0, 0);
        local.field_10 = part<float>(object->items_0, 4);
        local.field_14 = part<float>(object->items_0, 8);
        local.field_18 = part<float>(object->items_0, 12);
        local.field_1C = part<float>(object->items_0, 16);
        exe::function_A214F0(&local.field_20, &object->field_14);
        local.field_30 = object->field_24;
        const s32 value_0 = local.field_0;
        const s32 value_4 = bitsOf(local.field_4);
        const s32 value_8 = bitsOf(local.field_8);
        const s32 value_C = bitsOf(local.field_C);
        const s32 value_10 = bitsOf(local.field_10);
        const s32 value_14 = bitsOf(local.field_14);
        const s32 value_18 = bitsOf(local.field_18);
        const s32 value_1C = bitsOf(local.field_1C);
        const s32 value_20 = local.field_20;
        const s32 value_24 = local.field_24;
        const s32 value_28 = local.field_28;
        const s32 value_2C = local.field_2C;
        const s32 value_30 = bitsOf(local.field_30);
        exe::function_A24F90(value, p, p, value_0, value_4, value_8, value_C, value_10, value_14, value_18, value_1C, value_20, value_24, value_28, value_2C, value_30, 0);
        object = advance(object, -52);
        const s32 value5 = s32(addressOf(&object->items_0[value4])) / 52;
        const s32 value6 = value5;
        if (value6 <= 1) return value6;
    }
}

// A27A00
void* function_A27A00(Object_3* self, u32* to) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_1D == 0) {
        const u32 to2 = *to;
        do {
            if (child_42->field_C >= to2) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_1D == 0);
    }
    struct { Object_4 part; u8 rest[8]; } local_{};
    Object_4& local = local_.part;
    if (child_4 == self->field_4.get() || *to < child_4->field_C) {
        local.field_C = exe::function_A168A0();
        local.field_10 = 0;
        local.field_14 = *to;
        exe::STL_list_copy_construct(&local.field_18, &local.field_8);
        auto* result = exe::function_A27410(self, &local, self, child_4, &local.field_14);
        self = result->field_0.get();
        child_4 = result->field_4.get();
        exe::function_A16B60(&local.field_18);
        exe::function_A16B60(&local.field_8);
    }
    checked::checkIteratorNode(addressOf(self), addressOf(child_4));
    return &child_4->field_10;
}

// A27AE0
void* function_A27AE0(Object_7* self, u32* to) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_1D == 0) {
        const u32 to2 = *to;
        do {
            if (child_42->field_C >= to2) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_1D == 0);
    }
    struct { Object_8 part; u8 rest[8]; } local_{};
    Object_8& local = local_.part;
    if (child_4 == self->field_4.get() || *to < child_4->field_C) {
        local.field_C = exe::function_A168A0();
        local.field_10 = 0;
        local.field_14 = *to;
        exe::STL_list_copy_construct(&local.field_18, &local.field_8);
        auto* result = exe::function_A275D0(self, &local, self, child_4, &local.field_14);
        self = result->field_0.get();
        child_4 = result->field_4.get();
        exe::function_A16B60(&local.field_18);
        exe::function_A16B60(&local.field_8);
    }
    checked::checkIteratorNode(addressOf(self), addressOf(child_4));
    return &child_4->field_10;
}

// A27BC0
void function_A27BC0(Object_11* self, u32, s32 arg2, u32 arg3, Object_12* object) {
    Object_13 local{};
    local.field_38.address = addressOf(self);
    const s32 value_0 = object->field_0;
    local.field_4 = object->field_4;
    local.field_8 = object->field_8;
    local.field_C = object->field_C;
    local.field_10 = object->field_10;
    local.field_14 = object->field_14;
    local.field_18 = object->field_18;
    const float x_1C = object->field_1C;
    local.field_0 = value_0;
    local.field_1C = x_1C;
    exe::function_A214F0(&local.field_20, &object->field_20);
    local.field_30 = object->field_30;
    const s32 value_4 = self->field_4;
    u32 value{};
    if (value_4 == 0) {
        value = 0u;
    }
    else {
        const u32 value2 = (self->field_C - value_4) / 52;
        value = value2;
    }
    if (arg3 != 0u) {
        s32 value3{};
        if (value_4 == 0) {
            value3 = 0;
        }
        else {
            const s32 value4 = (self->field_8 - value_4) / 52;
            value3 = value4;
        }
        if (u32(s32(maxItems(52)) - value3) < arg3) exe::function_A20200();
        s32 value5{};
        if (value_4 == 0) {
            value5 = 0;
        }
        else {
            const s32 value6 = (self->field_8 - value_4) / 52;
            value5 = value6;
        }
        if (value >= u32(value5 + s32(arg3))) {
            const s32 value_8 = self->field_8;
            const u32 value7 = (value_8 - arg2) / 52;
            if (value7 >= arg3) {
                const s32 value8 = arg3 * 52;
                const s32 value9 = value_8 - value8;
                self->field_8 = exe::function_A279C0(self, value9, value_8, value_8);
                exe::function_A26C50(arg2, value9, value_8);
                exe::function_A24B10(arg2, value8 + arg2, &local);
            }
            else {
                const s32 value10 = arg3 * 52;
                exe::function_A279C0(self, arg2, value_8, value10 + arg2);
                const s32 value_82 = self->field_8;
                const s32 value11 = (value_82 - arg2) / 52;
                exe::function_A27090(self, value_82, s32(arg3) - value11, &local);
                self->field_8 += value10;
                exe::function_A24B10(arg2, self->field_8 - value10, &local);
            }
        }
        else {
            const s32 value12 = value >> 1;
            auto* bad_alloc_std = u32(s32(maxItems(52)) - value12) >= value ? pointer<Bad_alloc_std>(s32(value) + value12) : nullptr;
            s32 value13{};
            if (value_4 == 0) {
                value13 = 0;
            }
            else {
                const s32 value14 = (self->field_8 - value_4) / 52;
                value13 = value14;
            }
            if (addressOf(bad_alloc_std) < u32(value13 + s32(arg3))) {
                bad_alloc_std = pointer<Bad_alloc_std>(exe::function_A186F0(self) + s32(arg3));
            }
            const s32 result = exe::function_A19DC0(bad_alloc_std);
            const s32 value_42 = self->field_4;
            local.field_34 = 0;
            const s32 result2 = exe::function_A27090(self, exe::function_A24EC0(value_42, arg2, result, self, result, at<s32>(&local, 52)), arg3, &local);
            const s32 value_83 = self->field_8;
            local.field_34 = 0;
            exe::function_A24EC0(arg2, value_83, result2, self, result2, at<s32>(&local, 52));
            const s32 value_43 = self->field_4;
            s32 value15{};
            if (value_43 == 0) {
                value15 = 0;
            }
            else {
                const s32 value16 = (self->field_8 - value_43) / 52;
                value15 = value16;
            }
            const s32 value17 = s32(arg3) + value15;
            if (value_43 != 0) {
                exe::function_A23320(value_43, self->field_8, self, result2);
                exe::free(self->field_4);
            }
            self->field_C = s32(addressOf(bad_alloc_std)) * 52 + result;
            self->field_8 = value17 * 52 + result;
            self->field_4 = result;
        }
    }
    const s32 value_24 = local.field_24;
    if (value_24 != 0) exe::free(value_24);
}

// A28290
void function_A28290(s32 value, Object_15* object) {
    Object_18 local{};
    if (object->field_24.field_C.field_1 == 0) {
        for (;;) {
            exe::function_A28290(value, object->field_8);
            auto* child_4 = object->field_24.field_4.get();
            auto* child_0 = object->field_0.get();
            auto* object2 = &object->field_24;
            exe::function_A215D0(object2, &local, object2, child_4->field_0, object2, child_4);
            exe::free(object2->field_4);
            object2->field_4.address = 0;
            object2->field_8 = 0;
            exe::free(object);
            if (child_0->field_24.field_C.field_1 != 0) break;
            object = child_0;
        }
    }
}

// A28430
Object_20* function_A28430(Object_11* self, Object_20* object, s32 arg2, s32 arg3, Object_12* object2) {
    const s32 value_4 = self->field_4;
    s32 value_42{};
    s32 value{};
    s32 value2{};
    if (value_4 != 0) {
        const s32 value_8 = self->field_8;
        const s32 value3 = (value_8 - value_4) / 52;
        if (value3 != 0) {
            checked::checkIteratorRange(value_4, value_8);
            checked::checkIteratorOwner(arg2, addressOf(self));
            const s32 value4 = (arg3 - value_4) / 52;
            value2 = value4;
            exe::function_A27BC0(self, arg2, arg3, 1, object2);
            value_42 = self->field_4;
            checked::checkIteratorRange(value_42, self->field_8);
            value = s32(u32(value2) * 52 + value_42);
            checked::checkIteratorPoint(self, value);
            object->field_0.address = addressOf(self);
            object->field_4 = value;
            return object;
        }
    }
    value2 = 0;
    exe::function_A27BC0(self, arg2, arg3, 1, object2);
    value_42 = self->field_4;
    checked::checkIteratorRange(value_42, self->field_8);
    value = s32(u32(value2) * 52 + value_42);
    checked::checkIteratorPoint(self, value);
    object->field_0.address = addressOf(self);
    object->field_4 = value;
    return object;
}

// A31730
AiController* AiController_Construct(AiController* self) {
    exe::SceneNode_Construct(self);
    auto* tickRegistration = &self->field_170;
    exe::TickRegistration_Construct(tickRegistration, self, 0);
    self->vtable = game::exe::var::rdata::rdata_D231A0;
    self->field_10 = kTable_AiController;
    self->field_24 = kTable_AiController_;
    tickRegistration->field_0 = kTable_AiController__;
    self->field_C4 = 75;
    g_F8AB04.address = addressOf(self);
    exe::Ai_InitPartyThinkSchedule();
    self->field_1A4 = 0;
    return self;
}

// A32460
void AiController_DestructBody(AiController* self) {
    auto* tickRegistration = &self->field_170;
    self->vtable = game::exe::var::rdata::rdata_D231A0;
    self->field_10 = kTable_AiController;
    self->field_24 = kTable_AiController_;
    tickRegistration->field_0 = kTable_AiController__;
    g_F8AB04.address = 0;
    exe::Ai_DestroyPartyBrains();
    exe::Ai_ForcedTargetWeightClear();
    if (g_F8AB60 != 0u) g_F8AB60 = 0u;
    exe::UnitTickElement_Destruct(tickRegistration);
    exe::Entity_DestructBase(self);
}

// A32500
// to polish: 7 places without a name, block left with break
void Ai_ForcedTargetWeightInsert(Ai* self, s32 extra, s32 effectiveGameModeIndex) {
    if (u8(extra) == 0) {
        if (effectiveGameModeIndex < 0) effectiveGameModeIndex = exe::Ai_EffectiveGameModeIndex();
        const s32 value = effectiveGameModeIndex * 3;
        auto* entry_F8AB08 = table_F8AB08[value].get();
        if (entry_F8AB08 != entry_F8AB08 + table_F8AB0C[value]) {
            const s32 value_0 = self->field_0;
            auto* object = entry_F8AB08 + table_F8AB0C[value];
            bool leave = false;
            for (;;) {
                if (part<s32>(entry_F8AB08->items_0, 0) == value_0 && part<s32>(entry_F8AB08->items_0, 4) == self->field_4 && s32(entry_F8AB08->items_0[8]) == self->field_8) {
                    const s32 value_02 = entry_F8AB08->items_0[16];
                    if (u8(value_02) == self->field_10 && s32(entry_F8AB08->items_0[29]) == self->field_1D && s32(entry_F8AB08->items_0[30]) == self->field_1E) {
                        if (u8(value_02) == 0 || (part<s32>(entry_F8AB08->items_0, 20) == self->field_14 && part<s32>(entry_F8AB08->items_0, 24) == self->field_18 && s32(entry_F8AB08->items_0[28]) == self->field_1C)) {
                            break;
                        }
                    }
                }
                ++entry_F8AB08;
                if (entry_F8AB08 == object) {
                    leave = true;
                    break;
                }
            }
            if (!leave) {
                auto* object2 = advance(table_F8AB08[value].get(), table_F8AB0C[value] * 32 + -32);
                if (entry_F8AB08 != object2) {
                    for (;;) {
                        auto* object3 = advance(entry_F8AB08, 32);
                        std::memcpy(entry_F8AB08, object3, 32u);
                        auto* object4 = advance(table_F8AB08[value].get(), table_F8AB0C[value] * 32 + -32);
                        if (object3 == object4) break;
                        entry_F8AB08 = object3;
                    }
                }
                --table_F8AB0C[value];
            }
        }
        const s32 entry_F8AB10 = table_F8AB10[value];
        u32* p = pointer<u32>(value * 4 + game::exe::var::data::data_F8AB0C);
        if (table_F8AB0C[value] == entry_F8AB10) {
            const s32 value2 = entry_F8AB10 * 2 + 2;
            table_F8AB10[value] = value2;
            auto* new_ = exe::operator_new(value2 * 32);
            auto* object5 = new_;
            const s32 value3 = 0;
            for (u32 i = 0u; i < *p; ++i) {
                if (object5) std::memcpy(object5 + i, table_F8AB08[value].get() + i, 32u);
            }
            auto* entry_F8AB082 = table_F8AB08[value].get();
            if (entry_F8AB082) exe::free_BF6989(entry_F8AB082);
            table_F8AB08[value].address = addressOf(new_);
        }
        void* p2 = as<void>(table_F8AB08[value].get() + s32(*p));
        if (p2) std::memcpy(p2, self, 32u);
        ++*p;
        exe::Ai_ForcedTargetWeightClear();
        return;
    }
    Object_28* object_28{};
    do {
        object_28 = g_F8AB5C.get();
        auto* object6 = object_28 + s32(g_F8AB60);
        u32 global_F8AB64{};
        if (object_28 == object6) {
            global_F8AB64 = g_F8AB64;
            if (g_F8AB60 != global_F8AB64) break;
        }
        else {
            const s32 value_03 = self->field_0;
            auto* object7 = object_28;
            bool leave2 = false;
            for (;;) {
                if (part<s32>(object7->items_0, 0) == value_03 && part<s32>(object7->items_0, 4) == self->field_4 && s32(object7->items_0[8]) == self->field_8) {
                    const s32 value_04 = object7->items_0[16];
                    if (u8(value_04) == self->field_10 && s32(object7->items_0[29]) == self->field_1D && s32(object7->items_0[30]) == self->field_1E) {
                        if (u8(value_04) == 0 || (part<s32>(object7->items_0, 20) == self->field_14 && part<s32>(object7->items_0, 24) == self->field_18 && s32(object7->items_0[28]) == self->field_1C)) {
                            break;
                        }
                    }
                }
                ++object7;
                if (object7 == object6) {
                    leave2 = true;
                    break;
                }
            }
            if (!leave2) {
                if (object7 != advance(object6, -32)) {
                    for (;;) {
                        auto* object8 = advance(object7, 32);
                        std::memcpy(object7, object8, 32u);
                        object_28 = g_F8AB5C.get();
                        if (object8 == advance(object_28, s32(g_F8AB60) * 32 + -32)) break;
                        object7 = object8;
                    }
                }
                --g_F8AB60;
                global_F8AB64 = g_F8AB64;
                if (g_F8AB60 != global_F8AB64) break;
            }
            else {
                global_F8AB64 = g_F8AB64;
                if (g_F8AB60 != global_F8AB64) break;
            }
        }
        const u32 value4 = global_F8AB64 * 2 + 2;
        g_F8AB64 = value4;
        object_28 = as<Object_28>(exe::operator_new(value4 * 32));
        auto* object9 = object_28;
        const s32 value5 = 0;
        for (u32 j = 0u; j < g_F8AB60; ++j) {
            if (object9) std::memcpy(object9 + j, g_F8AB5C.get() + j, 32u);
        }
        auto* object_282 = g_F8AB5C.get();
        if (object_282) exe::free_BF6989(object_282);
        g_F8AB5C.address = addressOf(object_28);
    } while (false);
    void* p3 = as<void>(object_28 + s32(g_F8AB60));
    if (p3) std::memcpy(p3, self, 32u);
    ++g_F8AB60;
    exe::Ai_ForcedTargetWeightClear();
}

// A32D50
void AiCoordinator_FixedStepAdvance(u32) {
    if (g_E0E34C != 0) {
        exe::AiGroups_ComposePass();
        exe::AiParties_Think();
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::function_A27250), "auto_ai", "function_A27250", GAME_STDCALL(function_A27250)},
    {EXE_ROW(fn::AI::fn_A27350), "auto_ai", "function_A27350", GAME_REGISTERS(function_A27350)},
    {EXE_ROW(fn::ai::function_A27A00), "auto_ai", "function_A27A00", GAME_MEMBER(function_A27A00)},
    {EXE_ROW(fn::ai::function_A27AE0), "auto_ai", "function_A27AE0", GAME_MEMBER(function_A27AE0)},
    {EXE_ROW(fn::AI::fn_A27BC0), "auto_ai", "function_A27BC0", GAME_MEMBER(function_A27BC0)},
    {EXE_ROW(fn::AI::fn_A28290), "auto_ai", "function_A28290", GAME_MEMBER(function_A28290)},
    {EXE_ROW(fn::ai::function_A28430), "auto_ai", "function_A28430", GAME_MEMBER(function_A28430)},
    {EXE_ROW(fn::ai::AiController_Construct), "auto_ai", "AiController_Construct", GAME_MEMBER(AiController_Construct)},
    {EXE_ROW(fn::hud::BSP_AiController_DestructBody), "auto_ai", "AiController_DestructBody", GAME_MEMBER(AiController_DestructBody)},
    {EXE_ROW(fn::ai::BSP_Ai_ForcedTargetWeightInsert), "auto_ai", "Ai_ForcedTargetWeightInsert", GAME_REGISTERS(Ai_ForcedTargetWeightInsert)},
    {EXE_ROW(fn::ai::AiCoordinator_FixedStepAdvance), "auto_ai", "AiCoordinator_FixedStepAdvance", GAME_STDCALL(AiCoordinator_FixedStepAdvance)},
};
extern "C" const x32::Fn k3a_00A27350 = GAME_REGISTERS(function_A27350); extern "C" void k3_00A27350(x32::Cpu& c) { k3a_00A27350(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A27BC0 = GAME_MEMBER(function_A27BC0); extern "C" void k3_00A27BC0(x32::Cpu& c) { k3a_00A27BC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A28290 = GAME_MEMBER(function_A28290); extern "C" void k3_00A28290(x32::Cpu& c) { k3a_00A28290(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A32500 = GAME_REGISTERS(Ai_ForcedTargetWeightInsert); extern "C" void k3_00A32500(x32::Cpu& c) { k3a_00A32500(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
