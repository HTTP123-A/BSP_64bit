// xshared96f240e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared96f240e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xshared96f240e {
namespace {
// 96F240
float function_96F240() {
    return 15.0f;
}

// 973CE0
float function_973CE0() {
    return 3e+01f;
}

// 975D00
void* function_975D00(Object_1* self, u32* to) {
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
    Object_2 local{};
    Object_3 local2{};
    if (child_4 == self->field_4.get() || *to < child_4->field_C) {
        local.field_8 = -1e+10f;
        local.field_C = -1e+10f;
        local.field_10 = 0;
        local2.field_0 = *to;
        local2.field_4 = -1e+10f;
        local2.field_8 = -1e+10f;
        local2.field_C.address = 0;
        auto* result = exe::function_973410(self, &local, self, child_4, &local2);
        auto* child_C = local2.field_C.get();
        self = result->field_0.get();
        child_4 = result->field_4.get();
        if (child_C && call<s32>(imported(kImport_InterlockedDecrement), 0, {advance(child_C, 4)}) == 0) callVirtual(child_C, 0);
    }
    return &child_4->field_10;
}

// 9792B0
Object_8* function_9792B0(Object_7* self, Object_8* object, s32* to) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_11 == 0) {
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
        } while (child_42->field_11 == 0);
    }
    auto* child_43 = self->field_4.get();
    Object_9 local{};
    local.field_4.address = addressOf(child_4);
    local.field_0.address = addressOf(self);
    Object_9 local2{};
    Object_9* object2{};
    if (child_4 != child_43 && *to >= child_4->field_C) {
        object2 = &local;
    }
    else {
        local2.field_0.address = addressOf(self);
        local2.field_4.address = addressOf(child_43);
        object2 = &local2;
    }
    auto* child_44 = object2->field_4.get();
    object->field_0.address = object2->field_0.address;
    object->field_4.address = addressOf(child_44);
    return object;
}

// 979320
s32 function_979320(KillSubscription* self, s32 arg1) {
    if (self->conditions != 0) {
        auto* child_4 = self->values.field_4.get();
        auto* object = &self->values;
        Object_8 local{};
        auto* result = exe::function_9792B0(object, &local, arg1 + 4);
        if (result->field_4.get() == child_4) return 0;
    }
    return 1;
}

// 979490
Object_13* function_979490(Object_12* self, Object_13* object, Object_14* object2) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_E == 0) {
        const u32 value_0 = object2->field_0;
        do {
            if (child_42->field_C >= u8(value_0)) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_E == 0);
    }
    auto* child_43 = self->field_4.get();
    Object_15 local{};
    local.field_4.address = addressOf(child_4);
    local.field_0.address = addressOf(self);
    Object_15 local2{};
    Object_15* object3{};
    if (child_4 != child_43 && object2->field_0 >= child_4->field_C) {
        object3 = &local;
    }
    else {
        local2.field_4.address = addressOf(child_43);
        local2.field_0.address = addressOf(self);
        object3 = &local2;
    }
    auto* child_44 = object3->field_4.get();
    object->field_0.address = object3->field_0.address;
    object->field_4.address = addressOf(child_44);
    return object;
}

// 979510
// to polish: 3 places without a name
s32 function_979510(ExitZoneSubscription* self, Object_18* object) {
    struct { Object_14 part; u8 rest[3]; } local2_{};
    Object_14& local2 = local2_.part;
    at<s32>(&local2, 0) = addressOf(object);
    if (self->entity != 0) {
        auto* child_4 = self->values.field_4.get();
        auto* object2 = &self->values;
        local2.field_0 = at<s32>(pointer<u8>(at<s32>(&local2, 0)), 4) != 0;
        Object_13 local{};
        auto* result = exe::function_979490(object2, &local, &local2);
        if (result->field_4.get() == child_4) return 0;
    }
    return 1;
}

// 97BC70
s32 function_97BC70(HitSubscription* self, s32 arg1) {
    if (self->target != 0) {
        const s32 value_8 = self->field_8;
        void* p = &self->values;
        u32 local[2]{};
        auto* find = exe::NativeStringSet_Find(p, local, arg1 + 4);
        if (find->field_4 == value_8) return 0;
    }
    return 1;
}

// 98DDE0
SystemOptions* function_98DDE0(SystemOptions* self, u32 arg1) {
    self->field_0 = kTable_SystemOptions;
    exe::function_BF5EC3(self);
    if (arg1 & 1) exe::free(self);
    return self;
}

// 98E850
// to polish: 2 places without a name
Object_23* function_98E850(Vtable_D1D20C* self, u32 arg1) {
    auto* object = as<Object_23>(advance(self, -8));
    auto* systemOptions = &object->field_8;
    at<s32>(systemOptions, object->field_0->field_4 + -8) = kTable_vtable_D1D20C;
    systemOptions->field_0 = kTable_SystemOptions;
    exe::function_BF5EC3(systemOptions);
    if (arg1 & 1) exe::free(object);
    return object;
}

// 98F0C0
s32 function_98F0C0(Object_25* self) {
    const s32 value_0 = self->field_0;
    if (value_0 != -2) const s32 value_02 = self->field_0;
    return self->field_4;
}

// 98FC20
// to polish: 13 places without a name, block left with break, long
s32 function_98FC20(StdBasicStreambuf* self) {
    auto* p = (*self->field_20.get()).get();
    Object_27 local{};
    local.stdBasicStreambuf_8.address = addressOf(self);
    if (p) {
        auto* p2 = (*self->field_20.get()).get();
        if (p2 < p2 + *self->field_30.get()) {
            auto* child_30 = self->field_30.get();
            --*child_30;
            auto* child_20 = self->field_20.get();
            auto* child_202 = (*child_20).get();
            (*child_20).address = addressOf(child_202 + 1);
            return *child_202;
        }
    }
    const s32 value_4C = self->field_4C;
    if (value_4C != 0) {
        if (!self->field_3C) {
            const s32 result = exe::function_BFC5F7(value_4C);
            if (result != -1) return u8(result);
        }
        else {
            local.field_38 = 15u;
            local.field_34 = 0;
            local.field_24.items_0[0] = 0;
            s32 result2 = exe::function_BFC5F7(value_4C);
            if (result2 != -1) {
                Object_29* object{};
                Object_29* object2{};
                Object_29* object3{};
                s32 value{};
                Object_29* object4{};
                Object_29* object5{};
                u32 value_38{};
                Object_29* object6{};
                Object_29* object7{};
                Object_29* object8{};
                u32 value_382{};
                s32 value_34{};
                Object_29* object9{};
                Object_29* object10{};
                Object_29* object11{};
                for (;;) {
                    bool leave = false;
                    do {
                        exe::function_98F9A0(&local.field_20, 1, result2);
                        value_38 = local.field_38;
                        object8 = pointer<Object_29>(at<s32>(&local.field_24, 0));
                        if (value_38 < 16u) {
                            object = &local.field_24;
                        }
                        else {
                            if (!object8) {
                                object = object8;
                                break;
                            }
                            object = object8;
                        }
                        object7 = value_38 >= 16u ? object8 : &local.field_24;
                        if (object7 <= object) {
                            object10 = value_38 >= 16u ? object8 : &local.field_24;
                            value_34 = local.field_34;
                            if (addressOf(object) <= addressOf(&object10->items_0[value_34])) {
                                leave = true;
                                break;
                            }
                        }
                    } while (false);
                    if (!leave) {
                        value_38 = local.field_38;
                        value_34 = local.field_34;
                        object8 = pointer<Object_29>(at<s32>(&local.field_24, 0));
                    }
                    if (&local.field_20 != pointer<LegacySboString>(u32(-2))) {
                        auto* object12 = value_38 >= 16u ? object8 : &local.field_24;
                        if (addressOf(object) >= addressOf(&object12->items_0[value_34])) {
                            value_38 = local.field_38;
                            value_34 = local.field_34;
                            object8 = pointer<Object_29>(at<s32>(&local.field_24, 0));
                        }
                    }
                    bool leave2 = false;
                    do {
                        if (value_38 < 16u) {
                            object5 = &local.field_24;
                        }
                        else {
                            if (!object8) {
                                object5 = object8;
                                break;
                            }
                            object5 = object8;
                        }
                        object11 = value_38 >= 16u ? object8 : &local.field_24;
                        if (object11 <= object5) {
                            object3 = value_38 >= 16u ? object8 : &local.field_24;
                            if (addressOf(object5) <= addressOf(&object3->items_0[value_34])) {
                                leave2 = true;
                                break;
                            }
                        }
                    } while (false);
                    if (!leave2) {
                        value_38 = local.field_38;
                        object8 = pointer<Object_29>(at<s32>(&local.field_24, 0));
                    }
                    if (&local.field_20 != pointer<LegacySboString>(u32(-2)) && value_38 < 16u) object8 = &local.field_24;
                    auto* stdBasicStreambuf_8 = local.stdBasicStreambuf_8.get();
                    const s32 result3 = callVirtual<s32>(stdBasicStreambuf_8->field_3C.get(), 4, {&stdBasicStreambuf_8->field_44, object5, &object->items_0[value_34], &local.field_4, &local.field_3, &local.field_4, &local.field_C});
                    if (result3 < 0) {
                        exe::LegacySboString_Destroy(&local.field_20);
                        return -1;
                    }
                    if (result3 <= 1) {
                        if (local.field_C.get() != &local.field_3) {
                            const s32 value_342 = local.field_34;
                            const s32 result4 = exe::function_98F0C0(exe::function_98F490(&local.field_20, &local.field_18));
                            s32 value2 = result4 + value_342 - s32(local.field_4.address);
                            if (value2 > 0) {
                                for (;;) {
                                    value = value2 - 1;
                                    exe::function_BFCC1B(s8(at<u8>(local.field_4, value2 + -1)), local.stdBasicStreambuf_8->field_4C);
                                    if (value <= 0) break;
                                    value2 = value;
                                }
                            }
                            const s32 value_3 = local.field_3;
                            exe::LegacySboString_Destroy(&local.field_20);
                            return value_3;
                        }
                        bool leave3 = false;
                        do {
                            value_382 = local.field_38;
                            object9 = pointer<Object_29>(at<s32>(&local.field_24, 0));
                            if (value_382 < 16u) {
                                object6 = &local.field_24;
                            }
                            else {
                                if (!object9) {
                                    object6 = object9;
                                    break;
                                }
                                object6 = object9;
                            }
                            object2 = value_382 >= 16u ? object9 : &local.field_24;
                            if (object2 <= object6) {
                                object4 = value_382 >= 16u ? object9 : &local.field_24;
                                if (addressOf(object6) <= addressOf(&object4->items_0[local.field_34])) {
                                    leave3 = true;
                                    break;
                                }
                            }
                        } while (false);
                        if (!leave3) {
                            value_382 = local.field_38;
                            object9 = pointer<Object_29>(at<s32>(&local.field_24, 0));
                        }
                        if (&local.field_20 != pointer<LegacySboString>(u32(-2)) && value_382 < 16u) object9 = &local.field_24;
                        exe::LegacySboString_Erase(&local.field_20, 0, s32(local.field_4.address - addressOf(object6)));
                    }
                    else {
                        if (result3 != 3) {
                            exe::LegacySboString_Destroy(&local.field_20);
                            return -1;
                        }
                        if (local.field_34 != 0) {
                            exe::function_BF672C(&local.field_3, 1, exe::function_98F0C0(exe::function_98F490(&local.field_20, &local.field_10)), 1);
                            const s32 value_32 = local.field_3;
                            exe::LegacySboString_Destroy(&local.field_20);
                            return value_32;
                        }
                    }
                    result2 = exe::function_BFC5F7(stdBasicStreambuf_8->field_4C);
                    if (result2 == -1) {
                        exe::LegacySboString_Destroy(&local.field_20);
                        return -1;
                    }
                }
            }
            exe::LegacySboString_Destroy(&local.field_20);
        }
    }
    return -1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::mixed::function_96F240), "auto_mixed", "function_96F240", GAME_STDCALL(function_96F240)},
    {EXE_ROW(fn::mixed::function_973CE0), "auto_mixed", "function_973CE0", GAME_STDCALL(function_973CE0)},
    {EXE_ROW(fn::mission::raidSoundOf), "auto_mixed", "function_975D00", GAME_MEMBER(function_975D00)},
    {EXE_ROW(fn::shared::fn_9792B0), "auto_mixed", "function_9792B0", GAME_MEMBER(function_9792B0)},
    {EXE_ROW(fn::mixed::function_979320), "auto_mixed", "function_979320", GAME_MEMBER(function_979320)},
    {EXE_ROW(fn::shared::fn_979490), "auto_mixed", "function_979490", GAME_MEMBER(function_979490)},
    {EXE_ROW(fn::mixed::function_979510), "auto_mixed", "function_979510", GAME_MEMBER(function_979510)},
    {EXE_ROW(fn::mixed::function_97BC70), "auto_mixed", "function_97BC70", GAME_MEMBER(function_97BC70)},
    {EXE_ROW(fn::mixed::function_98DDE0), "auto_mixed", "function_98DDE0", GAME_MEMBER(function_98DDE0)},
    {EXE_ROW(fn::mixed::function_98E850), "auto_mixed", "function_98E850", GAME_MEMBER(function_98E850)},
    {EXE_ROW(fn::shared::fn_98F0C0), "auto_mixed", "function_98F0C0", GAME_MEMBER(function_98F0C0)},
    {EXE_ROW(fn::mixed::function_98FC20), "auto_mixed", "function_98FC20", GAME_MEMBER(function_98FC20)},
};
extern "C" const x32::Fn k3a_00975D00 = GAME_MEMBER(function_975D00); extern "C" void k3_00975D00(x32::Cpu& c) { k3a_00975D00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0098F0C0 = GAME_MEMBER(function_98F0C0); extern "C" void k3_0098F0C0(x32::Cpu& c) { k3a_0098F0C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009792B0 = GAME_MEMBER(function_9792B0); extern "C" void k3_009792B0(x32::Cpu& c) { k3a_009792B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00979490 = GAME_MEMBER(function_979490); extern "C" void k3_00979490(x32::Cpu& c) { k3a_00979490(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
