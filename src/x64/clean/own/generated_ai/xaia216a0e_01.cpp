// xaia216a0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xaia216a0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xaia216a0e {
namespace {
// A216A0
// to polish: block left with break, long
Object_2* function_A216A0(Out_of_range_std* self, Object_2* object, s32 arg2, Object_3* object2) {
    Object_6& local = argumentObject<Object_6>(2);
    auto* child_4 = local.field_4.get();
    CharacterString characterString{};
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    if (child_4->field_1D != 0) {
        characterString.field_18 = 15;
        characterString.field_14 = 0;
        characterString.field_4 = 0;
        exe::CharacterString_AssignCounted(&characterString, kText_invalid_map_set_T_iterator, 27);
        child_4 = exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
        logic_error_std.field_0 = kTable_out_of_range_std;
        exe::throwException(&logic_error_std, s32(game::exe::var::rdata::logicErrorThrowInfo));
    }
    Object_3* child_8{};
    Object_3* child_43{};
    do {
        exe::function_A1B130(&local);
        auto* child_0 = child_4->field_0.get();
        if (child_0->field_1D == 0) {
            if (child_4->field_8->field_1D == 0) {
                auto* child_42 = local.field_4.get();
                child_8 = child_42->field_8.get();
                if (child_42 != child_4) {
                    child_0->field_4.address = addressOf(child_42);
                    child_42->field_0.address = child_4->field_0.address;
                    if (child_42 == child_4->field_8.get()) {
                        child_43 = child_42;
                    }
                    else {
                        child_43 = child_42->field_4.get();
                        if (child_8->field_1D == 0) child_8->field_4.address = addressOf(child_43);
                        child_43->field_0.address = addressOf(child_8);
                        child_42->field_8.address = child_4->field_8.address;
                        child_4->field_8->field_4.address = addressOf(child_42);
                    }
                    auto* child_44 = self->field_4.get();
                    if (child_44->field_4.get() == child_4) {
                        child_44->field_4.address = addressOf(child_42);
                    }
                    else {
                        auto* child_45 = child_4->field_4.get();
                        if (child_45->field_0.get() == child_4) {
                            child_45->field_0.address = addressOf(child_42);
                        }
                        else {
                            child_45->field_8.address = addressOf(child_42);
                        }
                    }
                    child_42->field_4.address = child_4->field_4.address;
                    const s32 value_1C = child_42->field_1C;
                    child_42->field_1C = child_4->field_1C;
                    child_4->field_1C = u8(value_1C);
                    break;
                }
            }
            else {
                child_8 = child_0;
            }
        }
        else {
            child_8 = child_4->field_8.get();
        }
        child_43 = child_4->field_4.get();
        if (child_8->field_1D == 0) child_8->field_4.address = addressOf(child_43);
        auto* child_46 = self->field_4.get();
        if (child_46->field_4.get() == child_4) {
            child_46->field_4.address = addressOf(child_8);
        }
        else if (child_43->field_0.get() == child_4) {
            child_43->field_0.address = addressOf(child_8);
        }
        else {
            child_43->field_8.address = addressOf(child_8);
        }
        auto* child_47 = self->field_4.get();
        if (child_47->field_0.get() == child_4) {
            Object_3* result{};
            if (child_8->field_1D == 0) {
                result = exe::function_A197A0(child_8);
            }
            else {
                result = child_43;
            }
            child_47->field_0.address = addressOf(result);
        }
        auto* child_48 = self->field_4.get();
        if (child_48->field_8.get() == child_4) {
            if (child_8->field_1D == 0) {
                child_48->field_8.address = addressOf(exe::function_A19780(child_8));
            }
            else {
                child_48->field_8.address = addressOf(child_43);
            }
        }
    } while (false);
    if (child_4->field_1C == 1) {
        if (child_8 == self->field_4->field_4.get()) {
            child_8->field_1C = 1;
        }
        else {
            bool leave = false;
            Object_3* child_82{};
            Object_3* child_02{};
            Object_3* child_03{};
            while (child_8->field_1C == 1) {
                do {
                    child_02 = child_43->field_0.get();
                    if (child_8 == child_02) {
                        child_02 = child_43->field_8.get();
                        if (child_02->field_1C == 0) {
                            child_02->field_1C = 1;
                            child_43->field_1C = 0;
                            exe::function_A1B0D0(self, child_43);
                            child_02 = child_43->field_8.get();
                        }
                        if (child_02->field_1D != 0) break;
                        child_03 = child_02->field_0.get();
                        if (child_03->field_1C != 1 || child_02->field_8->field_1C != 1) {
                            if (child_02->field_8->field_1C == 1) {
                                child_03->field_1C = 1;
                                child_02->field_1C = 0;
                                exe::function_A19200(self, child_02);
                                child_02 = child_43->field_8.get();
                            }
                            child_02->field_1C = child_43->field_1C;
                            child_43->field_1C = 1;
                            child_02->field_8->field_1C = 1;
                            exe::function_A1B0D0(self, child_43);
                            child_8->field_1C = 1;
                            leave = true;
                            break;
                        }
                    }
                    else {
                        if (child_02->field_1C == 0) {
                            child_02->field_1C = 1;
                            child_43->field_1C = 0;
                            exe::function_A19200(self, child_43);
                            child_02 = child_43->field_0.get();
                        }
                        if (child_02->field_1D != 0) break;
                        child_82 = child_02->field_8.get();
                        if (child_82->field_1C != 1 || child_02->field_0->field_1C != 1) {
                            if (child_02->field_0->field_1C == 1) {
                                child_82->field_1C = 1;
                                child_02->field_1C = 0;
                                exe::function_A1B0D0(self, child_02);
                                child_02 = child_43->field_0.get();
                            }
                            child_02->field_1C = child_43->field_1C;
                            child_43->field_1C = 1;
                            child_02->field_0->field_1C = 1;
                            exe::function_A19200(self, child_43);
                            child_8->field_1C = 1;
                            leave = true;
                            break;
                        }
                    }
                    child_02->field_1C = 0;
                } while (false);
                if (leave) break;
                auto* child_49 = child_43->field_4.get();
                if (child_43 == self->field_4->field_4.get()) {
                    child_8 = child_43;
                    child_8->field_1C = 1;
                    leave = true;
                    break;
                }
                child_8 = child_43;
                child_43 = child_49;
            }
            if (!leave) child_8->field_1C = 1;
        }
    }
    exe::function_A16B60(&child_4->field_10);
    exe::free(child_4);
    const s32 value_8 = self->field_8;
    if (value_8 != 0) self->field_8 = value_8 - 1;
    auto* child_410 = local.field_4.get();
    object->field_0 = local.field_0;
    object->field_4.address = addressOf(child_410);
    return object;
}

// A21960
// to polish: block left with break, long
Object_8* function_A21960(Out_of_range_std* self, Object_8* object, s32 arg2, Object_3* object2) {
    Object_9& local = argumentObject<Object_9>(2);
    auto* child_4 = local.field_4.get();
    CharacterString characterString{};
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    if (child_4->field_1D != 0) {
        characterString.field_18 = 15;
        characterString.field_14 = 0;
        characterString.field_4 = 0;
        exe::CharacterString_AssignCounted(&characterString, kText_invalid_map_set_T_iterator, 27);
        child_4 = exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
        logic_error_std.field_0 = kTable_out_of_range_std;
        exe::throwException(&logic_error_std, s32(game::exe::var::rdata::logicErrorThrowInfo));
    }
    Object_3* child_43{};
    Object_3* child_8{};
    do {
        exe::function_A1B360(&local);
        auto* child_0 = child_4->field_0.get();
        if (child_0->field_1D == 0) {
            if (child_4->field_8->field_1D == 0) {
                auto* child_42 = local.field_4.get();
                child_8 = child_42->field_8.get();
                if (child_42 != child_4) {
                    child_0->field_4.address = addressOf(child_42);
                    child_42->field_0.address = child_4->field_0.address;
                    if (child_42 == child_4->field_8.get()) {
                        child_43 = child_42;
                    }
                    else {
                        child_43 = child_42->field_4.get();
                        if (child_8->field_1D == 0) child_8->field_4.address = addressOf(child_43);
                        child_43->field_0.address = addressOf(child_8);
                        child_42->field_8.address = child_4->field_8.address;
                        child_4->field_8->field_4.address = addressOf(child_42);
                    }
                    auto* child_44 = self->field_4.get();
                    if (child_44->field_4.get() == child_4) {
                        child_44->field_4.address = addressOf(child_42);
                    }
                    else {
                        auto* child_45 = child_4->field_4.get();
                        if (child_45->field_0.get() == child_4) {
                            child_45->field_0.address = addressOf(child_42);
                        }
                        else {
                            child_45->field_8.address = addressOf(child_42);
                        }
                    }
                    child_42->field_4.address = child_4->field_4.address;
                    const s32 value_1C = child_42->field_1C;
                    child_42->field_1C = child_4->field_1C;
                    child_4->field_1C = u8(value_1C);
                    break;
                }
            }
            else {
                child_8 = child_0;
            }
        }
        else {
            child_8 = child_4->field_8.get();
        }
        child_43 = child_4->field_4.get();
        if (child_8->field_1D == 0) child_8->field_4.address = addressOf(child_43);
        auto* child_46 = self->field_4.get();
        if (child_46->field_4.get() == child_4) {
            child_46->field_4.address = addressOf(child_8);
        }
        else if (child_43->field_0.get() == child_4) {
            child_43->field_0.address = addressOf(child_8);
        }
        else {
            child_43->field_8.address = addressOf(child_8);
        }
        auto* child_47 = self->field_4.get();
        if (child_47->field_0.get() == child_4) {
            Object_3* result{};
            if (child_8->field_1D == 0) {
                result = exe::function_A198A0(child_8);
            }
            else {
                result = child_43;
            }
            child_47->field_0.address = addressOf(result);
        }
        auto* child_48 = self->field_4.get();
        if (child_48->field_8.get() == child_4) {
            if (child_8->field_1D == 0) {
                child_48->field_8.address = addressOf(exe::function_A19880(child_8));
            }
            else {
                child_48->field_8.address = addressOf(child_43);
            }
        }
    } while (false);
    if (child_4->field_1C == 1) {
        if (child_8 == self->field_4->field_4.get()) {
            child_8->field_1C = 1;
        }
        else {
            bool leave = false;
            Object_3* child_82{};
            Object_3* child_02{};
            Object_3* child_03{};
            while (child_8->field_1C == 1) {
                do {
                    child_02 = child_43->field_0.get();
                    if (child_8 == child_02) {
                        child_02 = child_43->field_8.get();
                        if (child_02->field_1C == 0) {
                            child_02->field_1C = 1;
                            child_43->field_1C = 0;
                            exe::function_A1B2E0(self, child_43);
                            child_02 = child_43->field_8.get();
                        }
                        if (child_02->field_1D != 0) break;
                        child_03 = child_02->field_0.get();
                        if (child_03->field_1C != 1 || child_02->field_8->field_1C != 1) {
                            if (child_02->field_8->field_1C == 1) {
                                child_03->field_1C = 1;
                                child_02->field_1C = 0;
                                exe::function_A19410(self, child_02);
                                child_02 = child_43->field_8.get();
                            }
                            child_02->field_1C = child_43->field_1C;
                            child_43->field_1C = 1;
                            child_02->field_8->field_1C = 1;
                            exe::function_A1B2E0(self, child_43);
                            child_8->field_1C = 1;
                            leave = true;
                            break;
                        }
                    }
                    else {
                        if (child_02->field_1C == 0) {
                            child_02->field_1C = 1;
                            child_43->field_1C = 0;
                            exe::function_A19410(self, child_43);
                            child_02 = child_43->field_0.get();
                        }
                        if (child_02->field_1D != 0) break;
                        child_82 = child_02->field_8.get();
                        if (child_82->field_1C != 1 || child_02->field_0->field_1C != 1) {
                            if (child_02->field_0->field_1C == 1) {
                                child_82->field_1C = 1;
                                child_02->field_1C = 0;
                                exe::function_A1B2E0(self, child_02);
                                child_02 = child_43->field_0.get();
                            }
                            child_02->field_1C = child_43->field_1C;
                            child_43->field_1C = 1;
                            child_02->field_0->field_1C = 1;
                            exe::function_A19410(self, child_43);
                            child_8->field_1C = 1;
                            leave = true;
                            break;
                        }
                    }
                    child_02->field_1C = 0;
                } while (false);
                if (leave) break;
                auto* child_49 = child_43->field_4.get();
                if (child_43 == self->field_4->field_4.get()) {
                    child_8 = child_43;
                    child_8->field_1C = 1;
                    leave = true;
                    break;
                }
                child_8 = child_43;
                child_43 = child_49;
            }
            if (!leave) child_8->field_1C = 1;
        }
    }
    exe::function_A16B60(&child_4->field_10);
    exe::free(child_4);
    const s32 value_8 = self->field_8;
    if (value_8 != 0) self->field_8 = value_8 - 1;
    auto* child_410 = local.field_4.get();
    object->field_0 = local.field_0;
    object->field_4.address = addressOf(child_410);
    return object;
}

// A21C20
void function_A21C20(s32 value, Object_10* object) {
    if (object->field_1D == 0) {
        Object_11* child_02{};
        for (;;) {
            exe::function_A21C20(value, object->field_8);
            auto* child_14 = object->field_14.get();
            auto* child_0 = child_14->field_0.get();
            auto* child_03 = object->field_0.get();
            child_14->field_0.address = addressOf(child_14);
            auto* child_142 = object->field_14.get();
            child_142->field_4.address = addressOf(child_142);
            object->field_18 = 0;
            if (child_0 != object->field_14.get()) {
                for (;;) {
                    child_02 = child_0->field_0.get();
                    exe::free(child_0);
                    if (child_02 == object->field_14.get()) break;
                    child_0 = child_02;
                }
            }
            exe::free(object->field_14);
            object->field_14.address = 0;
            exe::free(object);
            if (child_03->field_1D != 0) break;
            object = child_03;
        }
    }
}

// A21D90
Object_12* function_A21D90(Object_12* self, Object_12* object) {
    if (self != object) {
        const s32 value_4 = object->field_4;
        if (value_4 != 0) {
            const s32 value_8 = object->field_8;
            const u32 value = value_8 - value_4 >> 5;
            if (value != 0u) {
                const s32 value_42 = self->field_4;
                const u32 value2 = value_42 != 0 ? u32(self->field_8 - value_42 >> 5) : 0u;
                if (value <= value2) {
                    exe::function_A025A0(value_4, value_8, value_42);
                    const s32 value_43 = object->field_4;
                    if (value_43 == 0) {
                        self->field_8 = self->field_4;
                        return self;
                    }
                    const s32 value3 = (object->field_8 - value_43 >> 5) * 32 + self->field_4;
                    self->field_8 = value3;
                    return self;
                }
                const u32 value4 = value_42 != 0 ? u32(self->field_C - value_42 >> 5) : 0u;
                if (value <= value4) {
                    const s32 value5 = value_42 != 0 ? self->field_8 - value_42 >> 5 : 0;
                    const s32 value6 = value5 * 32 + value_4;
                    exe::function_A025A0(value_4, value6, value_42);
                    self->field_8 = exe::function_A1DAC0(self, value6, object->field_8, self->field_8);
                    return self;
                }
                if (value_42 != 0) exe::free(value_42);
                const s32 value_44 = object->field_4;
                const s32 value7 = value_44 != 0 ? object->field_8 - value_44 >> 5 : 0;
                if (exe::function_A05480(self, value7)) {
                    self->field_8 = exe::function_A1DAC0(self, object->field_4, object->field_8, self->field_4);
                }
                return self;
            }
        }
        exe::function_A1F9C0(self);
    }
    return self;
}

// A22D10
void* function_A22D10(Object_13* self, u32* to) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_15 == 0) {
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
        } while (child_42->field_15 == 0);
    }
    struct { Object_14 part; u8 rest[4]; } local_{};
    Object_14& local = local_.part;
    if (child_4 == self->field_4.get() || *to < child_4->field_C) {
        local.field_0 = *to;
        local.field_4 = 0.0f;
        auto* result = exe::function_A21FB0(self, &local.field_8, self, child_4, &local);
        self = result->field_0.get();
        child_4 = result->field_4.get();
    }
    return &child_4->field_10;
}

// A22F60
void* function_A22F60(Object_17* self, u32* to) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_31 == 0) {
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
        } while (child_42->field_31 == 0);
    }
    struct { Object_18 part; u8 rest[28]; } local_{};
    Object_18& local = local_.part;
    if (child_4 == self->field_4.get() || *to < child_4->field_C) {
        local.field_28 = *to;
        local.field_8 = 0;
        local.field_C = 0;
        local.field_10 = 0;
        local.field_14 = 0;
        local.field_18 = 0;
        local.field_1C = 0;
        local.field_20 = 0;
        local.field_24 = 0;
        std::memcpy(&local.field_2C, &local.field_8, 32u);
        auto* result = exe::function_A223E0(self, &local, self, child_4, &local.field_28);
        self = result->field_0.get();
        child_4 = result->field_4.get();
    }
    return &child_4->field_10;
}

// A23320
void function_A23320(s32 value, s32 extra, u32, u32) {
    Object_21* object = pointer<Object_21>(value + 36);
    for (; value != extra; value += 52) {
        const s32 value_0 = object->field_0;
        if (value_0 != 0) exe::free(value_0);
        object->field_0 = 0;
        object->field_4 = 0;
        object->field_8 = 0;
        object = advance(object, 52);
    }
}

// A23360
Object_22* function_A23360(Object_22* self, Object_23* object) {
    self->field_0 = object->field_0;
    self->field_4 = object->field_4;
    self->field_8 = object->field_8;
    self->field_C = object->field_C;
    self->field_10 = object->field_10;
    self->field_14 = object->field_14;
    self->field_18 = object->field_18;
    self->field_1C = object->field_1C;
    exe::function_A21D90(&self->field_20, &object->field_20);
    self->field_20.field_10 = object->field_20.field_10;
    return self;
}

// A233F0
// to polish: 8 places without a name
Object_25* function_A233F0(Object_24* object, Object_24* object2, Object_25* object3) {
    if (object != object2) {
        auto* object4 = as<Object_26>(advance(object3, 12));
        auto* object5 = as<Object_27>(advance(object2, 12));
        do {
            at<s32>(object3, -52) = at<s32>(object2, -52);
            at<float>(object4, -60) = at<float>(object5, -60);
            object5 = advance(object5, -52);
            object4 = advance(object4, -52);
            at<float>(object4, -4) = at<float>(object5, -4);
            object2 += -13;
            object3 += -13;
            object4->field_0 = object5->field_0;
            object4->field_4 = object5->field_4;
            object4->field_8 = object5->field_8;
            object4->field_C = object5->field_C;
            object4->field_10 = object5->field_10;
            exe::function_A21D90(&object4->field_14, &object5->field_14);
            object4->field_14.field_10 = object5->field_14.field_10;
        } while (object2 != object);
    }
    return object3;
}

// A23470
void function_A23470(Object_22* self, Object_23* object) {
    const s32 value_0 = self->field_0;
    const float x_4 = self->field_4;
    const float x_8 = self->field_8;
    const float x_C = self->field_C;
    const float x_10 = self->field_10;
    const float x_14 = self->field_14;
    const float x_18 = self->field_18;
    const float x_1C = self->field_1C;
    Object_12 local{};
    exe::function_A214F0(&local, &self->field_20);
    local.field_10 = self->field_20.field_10;
    exe::function_A23360(self, object);
    object->field_0 = value_0;
    object->field_4 = x_4;
    object->field_8 = x_8;
    object->field_C = x_C;
    object->field_10 = x_10;
    object->field_14 = x_14;
    object->field_18 = x_18;
    object->field_1C = x_1C;
    exe::function_A21D90(&object->field_20, &local);
    const s32 value_4 = local.field_4;
    object->field_20.field_10 = local.field_10;
    if (value_4 != 0) exe::free(value_4);
}

// A235A0
// to polish: 3 places without a name
void function_A235A0(Object_28* self, s32 extra, s32 arg1, s32 arg2, float x3, float x4, float x5, float x6, float x7, float x8, float x9, s32 arg10, s32 arg11, s32 arg12, s32 arg13, s32 arg14) {
    Object_12& local = argumentObject<Object_12>(10);
    const s32 value = extra - 1;
    s32 value2 = value - (value >> 31) >> 1;
    bool leave = false;
    if (arg1 < extra) {
        for (;;) {
            const s32 value3 = value2 * 52;
            auto* object = as<Object_30>(&self->items_0[value3]);
            if (!(at<float>(self, value3 + 4) > 0.0f) || !(object->field_8 > x4)) break;
            const s32 value4 = extra * 52;
            at<s32>(self, value4) = object->field_0;
            auto* object2 = as<Object_29>(&self->items_0[value4]);
            object2->field_4 = object->field_4;
            object2->field_8 = object->field_8;
            object2->field_C = object->field_C;
            object2->field_10 = object->field_10;
            object2->field_14 = object->field_14;
            object2->field_18 = object->field_18;
            object2->field_1C = object->field_1C;
            exe::function_A21D90(&object2->field_20, &object->field_20);
            const s32 value5 = value2 - 1;
            object2->field_20.field_10 = object->field_20.field_10;
            const s32 value6 = value5 - (value5 >> 31) >> 1;
            if (arg1 >= value2) {
                leave = true;
                break;
            }
            extra = value2;
            value2 = value6;
        }
    }
    if (!leave) value2 = extra;
    auto* object3 = as<Object_31>(advance(self, value2 * 52));
    object3->field_0 = arg2;
    object3->field_4 = x3;
    object3->field_8 = x4;
    object3->field_C = x5;
    object3->field_10 = x6;
    object3->field_14 = x7;
    object3->field_18 = x8;
    object3->field_1C = x9;
    exe::function_A21D90(&object3->field_20, &local);
    const s32 value_4 = local.field_4;
    object3->field_20.field_10 = local.field_10;
    if (value_4 != 0) exe::free(value_4);
}

// A24B10
// to polish: 4 places without a name
void function_A24B10(Object_32* object, Object_32* object2, Object_33* object3) {
    auto* object4 = as<Object_12>(advance(object3, 32));
    auto* object5 = as<Object_34>(advance(object, 12));
    while (object != object2) {
        object->field_0 = object3->field_0;
        at<float>(object5, -8) = object3->field_4;
        at<float>(object5, -4) = object3->field_8;
        object5->field_0 = object3->field_C;
        object5->field_4 = object3->field_10;
        object5->field_8 = object3->field_14;
        object5->field_C = object3->field_18;
        object5->field_10 = object3->field_1C;
        exe::function_A21D90(&object5->field_14, object4);
        object = advance(object, 52);
        object5->field_14.field_10 = object3->field_30;
        object5 = advance(object5, 52);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::function_A216A0), "auto_ai", "function_A216A0", GAME_MEMBER(function_A216A0)},
    {EXE_ROW(fn::ai::function_A21960), "auto_ai", "function_A21960", GAME_MEMBER(function_A21960)},
    {EXE_ROW(fn::AI::fn_A21C20), "auto_ai", "function_A21C20", GAME_MEMBER(function_A21C20)},
    {EXE_ROW(fn::AI::fn_A21D90), "auto_ai", "function_A21D90", GAME_MEMBER(function_A21D90)},
    {EXE_ROW(fn::ai::function_A22D10), "auto_ai", "function_A22D10", GAME_MEMBER(function_A22D10)},
    {EXE_ROW(fn::ai::function_A22F60), "auto_ai", "function_A22F60", GAME_MEMBER(function_A22F60)},
    {EXE_ROW(fn::AI::fn_A23320), "auto_ai", "function_A23320", GAME_REGISTERS(function_A23320)},
    {EXE_ROW(fn::AI::fn_A23360), "auto_ai", "function_A23360", GAME_MEMBER(function_A23360)},
    {EXE_ROW(fn::AI::fn_A233F0), "auto_ai", "function_A233F0", GAME_CDECL(function_A233F0)},
    {EXE_ROW(fn::AI::fn_A23470), "auto_ai", "function_A23470", GAME_REGISTERS(function_A23470)},
    {EXE_ROW(fn::AI::fn_A235A0), "auto_ai", "function_A235A0", GAME_REGISTERS(function_A235A0)},
    {EXE_ROW(fn::AI::fn_A24B10), "auto_ai", "function_A24B10", GAME_CDECL(function_A24B10)},
};
extern "C" const x32::Fn k3a_00A21C20 = GAME_MEMBER(function_A21C20); extern "C" void k3_00A21C20(x32::Cpu& c) { k3a_00A21C20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A21D90 = GAME_MEMBER(function_A21D90); extern "C" void k3_00A21D90(x32::Cpu& c) { k3a_00A21D90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A23320 = GAME_REGISTERS(function_A23320); extern "C" void k3_00A23320(x32::Cpu& c) { k3a_00A23320(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A23360 = GAME_MEMBER(function_A23360); extern "C" void k3_00A23360(x32::Cpu& c) { k3a_00A23360(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A233F0 = GAME_CDECL(function_A233F0); extern "C" void k3_00A233F0(x32::Cpu& c) { k3a_00A233F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A23470 = GAME_REGISTERS(function_A23470); extern "C" void k3_00A23470(x32::Cpu& c) { k3a_00A23470(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A235A0 = GAME_REGISTERS(function_A235A0); extern "C" void k3_00A235A0(x32::Cpu& c) { k3a_00A235A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A24B10 = GAME_CDECL(function_A24B10); extern "C" void k3_00A24B10(x32::Cpu& c) { k3a_00A24B10(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
