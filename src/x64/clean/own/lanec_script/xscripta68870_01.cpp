// xscripta68870_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscripta68870_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscripta68870 {
namespace {
// A68870
Object_2* function_A68870(Object_1* self) {
    auto* result = exe::luaM_realloc(self, 0, 120);
    exe::function_A6D020(self, result, 8);
    result->field_10 = self->field_10;
    result->field_20 = 0;
    result->field_2C = 0;
    result->field_70 = 0;
    result->field_40 = 0;
    result->field_36 = 0;
    result->field_38 = 0;
    result->field_37 = 1;
    result->field_3C = 0;
    result->field_68 = 0;
    result->field_30 = 0;
    result->field_34 = 0;
    result->field_6 = 0;
    result->field_14 = 0;
    result->field_28 = 0;
    result->field_18 = 0;
    result->field_74 = 0;
    result->field_50 = 0;
    exe::stack_init(result, self);
    result->field_48 = self->field_48;
    result->field_4C = self->field_4C;
    result->field_50 = self->field_50;
    result->field_36 = self->field_36;
    const s32 value_38 = self->field_38;
    result->field_38 = value_38;
    result->field_40 = self->field_40;
    result->field_3C = value_38;
    return result;
}

// A68A80
void callallgcTM(Object_3* self) {
    while (self->field_10->field_30 != 0) exe::GCTM(self);
}

// A69110
s32 resume_error(s32 extra, Object_5* object) {
    auto* object2 = (*object->field_14.get()).get();
    object->field_8.address = addressOf(object2);
    object2->field_0 = exe::function_A6FD10(object, extra, s32(std::strlen(as<char>(pointer<void>(extra)))));
    object2->field_8 = 4;
    if (object->field_1C - s32(object->field_8.address) <= 16) {
        const s32 value_2C = object->field_2C;
        s32 value = value_2C * 2;
        if (value_2C < 1) value = value_2C + 1;
        exe::luaD_reallocstack(object, value);
    }
    object->field_8.address = addressOf(advance(object->field_8.get(), 16));
    return 2;
}

// A692B0
void resetstack(Object_7* object, s32 arg1) {
    auto* child_28 = object->field_28.get();
    object->field_14.address = addressOf(child_28);
    const s32 child_282 = *child_28;
    object->field_C = child_282;
    exe::luaF_close(object, child_282);
    exe::luaD_seterrorobj(object, arg1, object->field_C);
    object->field_34 = 0;
    object->field_37 = 1;
    if (object->field_30 > 20000) {
        const s32 value = s32(object->field_14.address - object->field_28.address) / 24;
        if (value + 1 < 20000) exe::luaD_reallocCI(object, 20000);
    }
    object->field_74 = 0;
    object->field_70 = 0;
}

// A69B80
void adjuststack(Object_10* object) {
    if (object->field_4 <= 1) return;
    const s32 value_8 = object->field_8;
    u32 objlen = exe::lua_objlen(value_8, -1);
    s32 value = -2;
    s32 value2 = 1;
    s32 value_4{};
    do {
        const u32 objlen2 = exe::lua_objlen(value_8, value);
        value_4 = object->field_4;
        if (value_4 - value2 + 1 < 10 && objlen <= objlen2) break;
        objlen += objlen2;
        ++value2;
        --value;
    } while (value2 < value_4);
    exe::function_A683D0(value_8, value2);
    object->field_4 = object->field_4 + 1 - value2;
}

// A69C00
Object_11* luaL_prepbuffer(Object_10* self) {
    const s32 value = s32(self->field_0.address - addressOf(self));
    const s32 value2 = value - 12;
    if (value == 12) return &self->field_C;
    auto* object = &self->field_C;
    exe::function_A67A10(self->field_8, object, value2);
    ++self->field_4;
    self->field_0.address = addressOf(object);
    exe::adjuststack(self);
    return &self->field_C;
}

// A69C30
void luaL_addlstring(Object_10* self, Object_12* object, s32 arg1) {
    while (arg1 != 0) {
        auto* child_0 = self->field_0.get();
        --arg1;
        if (addressOf(child_0) >= addressOf(&self->field_20C)) {
            const s32 value = s32(addressOf(child_0) - addressOf(self));
            const s32 value2 = value - 12;
            if (value != 12) {
                auto* object2 = &self->field_C;
                exe::function_A67A10(self->field_8, object2, value2);
                ++self->field_4;
                self->field_0.address = addressOf(object2);
                exe::adjuststack(self);
            }
        }
        self->field_0->field_0 = object->field_0;
        self->field_0.address = addressOf(advance(self->field_0.get(), 1));
        object = advance(object, 1);
    }
}

// A69CC0
void luaL_pushresult(Object_13* self) {
    const s32 value = s32(self->field_0.address - addressOf(self));
    const s32 value2 = value - 12;
    if (value != 12) {
        void* p = &self->field_C;
        exe::function_A67A10(self->field_8, p, value2);
        ++self->field_4;
        self->field_0.address = addressOf(p);
    }
    exe::function_A683D0(self->field_8, self->field_4);
    self->field_4 = 1;
}

// A69D00
void luaL_addvalue(Object_10* self) {
    const s32 value_8 = self->field_8;
    u32 local{};
    const s32 result = exe::function_A67810(value_8, -1, &local);
    auto* child_0 = self->field_0.get();
    const u32 local2 = local;
    if (local2 <= u32(s32(addressOf(self) - addressOf(child_0)) + 524)) {
        const s32 memcpy = addressOf(std::memcpy(child_0, pointer<void>(result), local2));
        self->field_0.address = addressOf(self->field_0.get() + s32(local));
        exe::function_A673E0(value_8, -2, memcpy);
        return;
    }
    const s32 value = s32(addressOf(child_0) - addressOf(self));
    const s32 value2 = value - 12;
    if (value != 12) {
        auto* object = &self->field_C;
        exe::function_A67A10(self->field_8, object, value2);
        ++self->field_4;
        self->field_0.address = addressOf(object);
        exe::lua_insert(value_8, -2);
    }
    ++self->field_4;
    exe::adjuststack(self);
}

// A69D90
void luaL_buffinit(s32 value, Object_14* object) {
    object->field_8 = value;
    object->field_0.address = addressOf(&object->field_C);
    object->field_4 = 0;
}

// A69F10
s32 errfile(s32 extra, s32 extra2, u32) {
    auto* unmatched = exe::unmatched();
    exe::function_BFFA8A(*unmatched);
    exe::function_A67810(extra, extra2, 0);
    exe::function_A67AF0(extra, kText_cannot_s_s_s);
    exe::function_A67430(extra, extra2);
    return 6;
}

// A69F60
// to polish: block left with break
s32 luaL_loadfile(s32 value, s32 extra) {
    const s32 value2 = exe::function_A673D0(value) + 1;
    Object_15 local{};
    local.field_208 = value2;
    local.field_0 = 0;
    s32 result{};
    if (extra == 0) {
        exe::function_A67A10(value, kText_stdin, 6);
        result = exe::function_BFE3F8();
        local.field_4 = result;
    }
    else {
        exe::function_A67AF0(value, kText_s);
        result = exe::fopen(extra, s32(game::exe::var::rdata::rdata_D579B8));
        local.field_4 = result;
        if (result == 0) return exe::errfile(value, value2, kText_open);
    }
    s32 result2{};
    do {
        result2 = exe::function_BFC72E(result);
        if (result2 == 35) {
            local.field_0 = 1;
            bool leave = false;
            do {
                result2 = exe::function_BFC72E(local.field_4);
                if (result2 == -1) {
                    leave = true;
                    break;
                }
            } while (result2 != 10);
            if (leave) break;
            result2 = exe::function_BFC72E(local.field_4);
        }
        if (result2 == 27) {
            const s32 result3 = exe::function_BFE3F8();
            const s32 value_4 = local.field_4;
            if (value_4 != result3) {
                exe::function_BF8081(value_4);
                s32 fopen = exe::fopen(extra, kText_rb);
                local.field_4 = fopen;
                if (fopen == 0) return exe::errfile(value, local.field_208, kText_reopen);
                for (;;) {
                    result2 = exe::function_BFC72E(fopen);
                    if (result2 == -1 || result2 == 27) break;
                    fopen = local.field_4;
                }
                local.field_0 = 0;
            }
        }
    } while (false);
    exe::function_BFCC1B(result2, local.field_4);
    const s32 result4 = exe::function_A681F0(value, kFunction_getF, &local, exe::function_A67810(value, -1, 0));
    const s32 result5 = exe::function_C0315D(local.field_4);
    s32 result6 = exe::function_BFE3F8();
    const s32 value_42 = local.field_4;
    if (value_42 != result6) result6 = exe::function_BF8081(value_42);
    if (result5 == 0) {
        exe::function_A67430(value, local.field_208);
        return result4;
    }
    const s32 value_208 = local.field_208;
    exe::function_A673E0(value, value_208, result6);
    return exe::errfile(value, value_208, kText_read);
}

// A6A1D0
s32 l_alloc(s32 extra, s32 arg1, s32 arg2) {
    s32 allocate2{};
    if (arg2 == 0) {
        allocate2 = 0;
    }
    else {
        allocate2 = exe::GameAllocator_Allocate(arg2);
        if (u32(arg1) < u32(arg2)) arg2 = arg1;
    }
    if (arg2 > 0) std::memcpy(pointer<void>(allocate2), pointer<void>(extra), u32(arg2));
    if (arg1 != 0) exe::GameAllocator_Release(extra, arg1);
    return allocate2;
}

// A6A950
s32 function_A6A950(s32 value, s32 extra, Object_16* result, Object_17* object) {
    if (!result || exe::function_A675A0(value, extra) > 0) result = exe::function_A6A4E0(value, extra, 0);
    auto* child_0 = object->field_0.get();
    s32 value2 = 0;
    s32 value3{};
    bool yes{};
    s32 value_0{};
    s32 value_1{};
    u32 value_12{};
    u32 value_02{};
    while (child_0) {
        auto* object2 = result;
        bool leave = false;
        do {
            value_0 = child_0->field_0;
            value_02 = object2->field_0;
            yes = u8(value_0) < value_02;
            if (u8(value_0) != s32(value_02)) {
                value3 = -yes + 1 - yes;
                leave = true;
                break;
            }
            if (u8(value_0) == 0) break;
            value_1 = child_0->field_1;
            value_12 = object2->field_1;
            yes = u8(value_1) < value_12;
            if (u8(value_1) != s32(value_12)) {
                value3 = -yes + 1 - yes;
                leave = true;
                break;
            }
            child_0 = advance(child_0, 2);
            object2 = advance(object2, 2);
        } while (u8(value_1) != 0);
        if (!leave) value3 = 0;
        if (value3 == 0) return value2;
        child_0 = object->items_4[value2].get();
        ++value2;
    }
    return exe::function_A6A290(value, extra, exe::function_A67AF0(value, kText_invalid_option_s));
}

// A6CBA0
void luaC_callGCTM(Object_3* self) {
    while (self->field_10->field_30 != 0) exe::GCTM(self);
}

// A70330
void luaZ_init(s32 value, Object_19* object, s32 arg1, s32 arg2) {
    object->field_10 = value;
    object->field_8 = arg1;
    object->field_C = arg2;
    object->field_0 = 0;
    object->field_4 = 0;
}

// A70530
void DumpString(Object_20* object, Object_21* object2) {
    s32 local{};
    if (object) {
        const s32 value = addressOf(advance(object, 16));
        if (value != 0) {
            const s32 value_10 = object2->field_10;
            local = object->field_C + 1;
            if (value_10 == 0) {
                object2->field_10 = callRegisters<s32>(u32(object2->field_4), object2->field_0, &local, {4, object2->field_8});
                const s32 local2 = local;
                if (object2->field_10 != 0) return;
                object2->field_10 = callRegisters<s32>(u32(object2->field_4), object2->field_0, value, {local2, object2->field_8});
            }
            return;
        }
    }
    const s32 value_102 = object2->field_10;
    local = 0;
    if (value_102 == 0) {
        object2->field_10 = callRegisters<s32>(u32(object2->field_4), object2->field_0, &local, {4, object2->field_8});
    }
}

// A705B0
// to polish: block left with break
void DumpConstants(Object_21* object, Object_29* object2) {
    const s32 value_10 = object->field_10;
    const s32 value_28 = object2->field_28;
    Object_31 local2{};
    local2.field_0 = value_28;
    if (value_10 == 0) object->field_10 = callRegisters<s32>(u32(object->field_4), object->field_0, &local2, {4, object->field_8});
    if (value_28 > 0) {
        local2.field_0 = value_28;
        s32 value = 0;
        struct { Object_30 part; u8 rest[7]; } local_{};
        Object_30& local = local_.part;
        s32 value_102{};
        s32 value_103{};
        s32 value_0{};
        Object_30* object3{};
        s32 value2{};
        s32 value_8{};
        s32 value_82{};
        s32 value3{};
        s32 value4{};
        do {
            auto* child_8 = object2->field_8.get();
            auto* object4 = as<Object_32>(advance(child_8, value));
            const s32 value_104 = object->field_10;
            local2.field_7.field_0 = child_8->items_8[value];
            if (value_104 == 0) {
                object->field_10 = callRegisters<s32>(u32(object->field_4), object->field_0, &local2.field_7, {1, object->field_8});
            }
            do {
                value_8 = object4->field_8;
                value4 = value_8 - 1;
                if (value_8 == 1) {
                    value_103 = object->field_10;
                    local2.field_7.field_0 = part<u8>(object4->field_0, 0);
                    if (value_103 != 0) break;
                    value_82 = object->field_8;
                    object3 = &local2.field_7;
                    value2 = 1;
                }
                else {
                    value3 = value4 - 2;
                    if (value4 != 2) {
                        if (value3 != 1) break;
                        exe::DumpString(part<s32>(object4->field_0, 0), object);
                        break;
                    }
                    value_102 = object->field_10;
                    at<double>(&local, 0) = object4->field_0;
                    if (value_102 != 0) break;
                    value_82 = object->field_8;
                    object3 = &local;
                    value2 = 8;
                }
                object->field_10 = callRegisters<s32>(u32(object->field_4), object->field_0, object3, {value2, value_82});
            } while (false);
            value += 16;
            value_0 = local2.field_0;
            local2.field_0 = value_0 - 1;
        } while (value_0 != 1);
    }
    const s32 value_105 = object->field_10;
    const s32 value_34 = object2->field_34;
    local2.field_0 = value_34;
    if (value_105 == 0) object->field_10 = callRegisters<s32>(u32(object->field_4), object->field_0, &local2, {4, object->field_8});
    for (s32 i = 0; i < value_34; ++i) exe::DumpFunction(object2->field_10.get()[i], object2->field_20, object);
}

// A706D0
void DumpDebug(Object_21* object, Object_29* object2) {
    const s32 value = object->field_C == 0 ? object2->field_30 : 0;
    const s32 value_10 = object->field_10;
    Object_34 local{};
    local.field_4 = object2->field_14;
    local.field_8 = value;
    if (value_10 == 0) {
        const s32 result = callRegisters<s32>(u32(object->field_4), object->field_0, &local.field_8, {4, object->field_8});
        object->field_10 = result;
        if (result == 0) {
            object->field_10 = callRegisters<s32>(u32(object->field_4), object->field_0, local.field_4, {value * 4, object->field_8});
        }
    }
    s32 value_38{};
    if (object->field_C == 0) {
        value_38 = object2->field_38;
        local.field_8 = value_38;
    }
    else {
        local.field_8 = 0;
        value_38 = 0;
    }
    const s32 value_102 = object->field_10;
    local.field_4 = value_38;
    if (value_102 == 0) {
        object->field_10 = callRegisters<s32>(u32(object->field_4), object->field_0, &local.field_4, {4, object->field_8});
    }
    if (value_38 > 0) {
        local.field_8 = local.field_8;
        s32 value2 = 0;
        s32 value_8{};
        do {
            exe::DumpString(at<s32>(object2->field_18, value2), object);
            const s32 value_103 = object->field_10;
            local.field_4 = at<s32>(object2->field_18, value2 + 4);
            if (value_103 == 0) {
                object->field_10 = callRegisters<s32>(u32(object->field_4), object->field_0, &local.field_4, {4, object->field_8});
            }
            const s32 value_104 = object->field_10;
            local.field_0 = at<s32>(object2->field_18, value2 + 8);
            if (value_104 == 0) object->field_10 = callRegisters<s32>(u32(object->field_4), object->field_0, &local, {4, object->field_8});
            value2 += 12;
            value_8 = local.field_8;
            local.field_8 = value_8 - 1;
        } while (value_8 != 1);
    }
    const s32 value3 = object->field_C == 0 ? object2->field_24 : 0;
    const s32 value_105 = object->field_10;
    local.field_0 = value3;
    if (value_105 == 0) object->field_10 = callRegisters<s32>(u32(object->field_4), object->field_0, &local, {4, object->field_8});
    for (s32 i = 0; i < value3; ++i) exe::DumpString(object2->field_1C.get()[i], object);
}

// A70820
// to polish: 6 places without a name
void DumpFunction(Object_29* self, Object_20* object, Object_21* object2) {
    Object_36 local{};
    at<s32>(&local, 0) = addressOf(object2);
    Object_21* object3 = pointer<Object_21>(at<s32>(&local, 0));
    auto* child_20 = self->field_20.get();
    if (child_20 == object || object3->field_C != 0) child_20 = nullptr;
    exe::DumpString(child_20, object3);
    const s32 value_10 = object3->field_10;
    at<s32>(&local, 0) = self->field_3C.address;
    if (value_10 == 0) object3->field_10 = callRegisters<s32>(u32(object3->field_4), object3->field_0, &local, {4, object3->field_8});
    const s32 value_102 = object3->field_10;
    at<s32>(&local, 0) = self->field_40.address;
    if (value_102 == 0) {
        object3->field_10 = callRegisters<s32>(u32(object3->field_4), object3->field_0, &local, {4, object3->field_8});
    }
    const s32 value_103 = object3->field_10;
    local.field_3 = self->field_48;
    if (value_103 == 0) {
        object3->field_10 = callRegisters<s32>(u32(object3->field_4), object3->field_0, &local.field_3, {1, object3->field_8});
    }
    const s32 value_104 = object3->field_10;
    local.field_3 = self->field_49;
    if (value_104 == 0) {
        object3->field_10 = callRegisters<s32>(u32(object3->field_4), object3->field_0, &local.field_3, {1, object3->field_8});
    }
    const s32 value_105 = object3->field_10;
    local.field_3 = self->field_4A;
    if (value_105 == 0) {
        object3->field_10 = callRegisters<s32>(u32(object3->field_4), object3->field_0, &local.field_3, {1, object3->field_8});
    }
    const s32 value_106 = object3->field_10;
    local.field_3 = self->field_4B;
    if (value_106 == 0) {
        object3->field_10 = callRegisters<s32>(u32(object3->field_4), object3->field_0, &local.field_3, {1, object3->field_8});
    }
    const s32 value_107 = object3->field_10;
    auto* child_2C = self->field_2C.get();
    const s32 value_C = self->field_C;
    at<s32>(&local, 0) = addressOf(child_2C);
    if (value_107 == 0) {
        const s32 result = callRegisters<s32>(u32(object3->field_4), object3->field_0, &local, {4, object3->field_8});
        object3->field_10 = result;
        if (result == 0) {
            object3->field_10 = callRegisters<s32>(u32(object3->field_4), object3->field_0, value_C, {s32(addressOf(child_2C)) * 4, object3->field_8});
        }
    }
    exe::DumpConstants(object3, self);
    exe::DumpDebug(object3, self);
}

// A70990
s32 luaU_dump(s32 value, Object_29* object, s32 arg1, s32 arg2, s32 arg3) {
    Object_21 local{};
    local.field_0 = value;
    local.field_8 = arg2;
    local.field_4 = arg1;
    local.field_C = arg3;
    local.field_10 = 0;
    exe::luaU_header(&local.field_14);
    if (local.field_10 == 0) local.field_10 = callRegisters<s32>(u32(local.field_4), local.field_0, &local.field_14, {12, local.field_8});     // lua_Writer(L, p, size, ud) is __fastcall: the header in edx
    exe::DumpFunction(object, 0, &local);
    return local.field_10;
}

// A759A0
void luaU_header(Object_22* self) {
    self->field_0 = 0x61754c1b;
    self->field_4.field_0 = 81;
    auto* object = &self->field_4;
    object->items_1[0] = 0;
    auto* object2 = as<Object_24>(object->items_1);
    object2->items_1[0] = 1;
    auto* object3 = as<Object_25>(object2->items_1);
    object3->field_1 = 4;
    auto* object4 = &object3->field_2;
    object4->field_0 = 4;
    auto* object5 = as<Object_27>(object4->items_1);
    object5->field_0 = 4;
    auto* object6 = &object5->field_1;
    object6->field_0 = 8;
    object6->field_1 = 0;
}

// A777A0
void StreamedDialogManager_DrawDebug(StreamedDialogManager* self) {
    auto* object = &self->field_8;
    s32 drawDebug = 32;
    s32 value = 2;
    for (;;) {
        auto* soundStream_4 = object->field_0->soundStream_4.get();
        if (soundStream_4) drawDebug = exe::SoundStream_DrawDebug(soundStream_4, 400, drawDebug);
        object = advance(object, 4);
        const s32 value2 = value - 1;
        if (value == 1) return;
        value = value2;
    }
}

// A778C0
StreamedDialogReference* StreamedDialogReference_Construct(StreamedDialogReference* self) {
    self->field_0 = 0;
    return self;
}

// ---- functions whose arguments come in registers
void enter_A69110(Cpu& c) { enterPrivate(c, 0, [&] { return resume_error(incoming<s32>(c.edx), incoming<Object_5*>(c.esi)); }); }
void enter_A692B0(Cpu& c) { enterPrivate(c, 1, [&] { return resetstack(incoming<Object_7*>(c.esi), incomingArgument<s32>(c, 0)); }); }
void enter_A69F10(Cpu& c) { enterPrivate(c, 1, [&] { return errfile(incoming<s32>(c.esi), incoming<s32>(c.edi), incomingArgument<u32>(c, 0)); }); }
void enter_A6A1D0(Cpu& c) { enterPrivate(c, 2, [&] { return l_alloc(incoming<s32>(c.edx), incomingArgument<s32>(c, 0), incomingArgument<s32>(c, 1)); }); }
void enter_A70530(Cpu& c) { enterPrivate(c, 0, [&] { return DumpString(incoming<Object_20*>(c.eax), incoming<Object_21*>(c.esi)); }); }
void enter_A705B0(Cpu& c) { enterPrivate(c, 1, [&] { return DumpConstants(incoming<Object_21*>(c.eax), incomingArgument<Object_29*>(c, 0)); }); }
void enter_A706D0(Cpu& c) { enterPrivate(c, 1, [&] { return DumpDebug(incoming<Object_21*>(c.eax), incomingArgument<Object_29*>(c, 0)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::script::function_A68870), "lanec_script", "function_A68870", GAME_MEMBER(function_A68870)},
    {EXE_ROW(fn::other::callallgcTM), "lanec_script", "callallgcTM", GAME_MEMBER(callallgcTM)},
    {s32(game::exe::fn::other::resume_error), "lanec_script", "resume_error", enter_A69110},
    {s32(game::exe::fn::other::resetstack), "lanec_script", "resetstack", enter_A692B0},
    {EXE_ROW(fn::other::adjuststack), "lanec_script", "adjuststack", GAME_STDCALL(adjuststack)},
    {EXE_ROW(fn::script::luaL_prepbuffer), "lanec_script", "luaL_prepbuffer", GAME_MEMBER(luaL_prepbuffer)},
    {EXE_ROW(fn::script::luaL_addlstring), "lanec_script", "luaL_addlstring", GAME_REGISTERS(luaL_addlstring)},
    {EXE_ROW(fn::script::luaL_pushresult), "lanec_script", "luaL_pushresult", GAME_MEMBER(luaL_pushresult)},
    {EXE_ROW(fn::script::luaL_addvalue), "lanec_script", "luaL_addvalue", GAME_MEMBER(luaL_addvalue)},
    {EXE_ROW(fn::script::luaL_buffinit), "lanec_script", "luaL_buffinit", GAME_REGISTERS(luaL_buffinit)},
    {s32(game::exe::fn::other::errfile), "lanec_script", "errfile", enter_A69F10},
    {EXE_ROW(fn::script::luaL_loadfile), "lanec_script", "luaL_loadfile", GAME_REGISTERS(luaL_loadfile)},
    {s32(game::exe::fn::other::l_alloc), "lanec_script", "l_alloc", enter_A6A1D0},
    {EXE_ROW(fn::shared::fn_A6A950), "lanec_script", "function_A6A950", GAME_REGISTERS(function_A6A950)},
    {EXE_ROW(fn::script::luaC_callGCTM), "lanec_script", "luaC_callGCTM", GAME_MEMBER(luaC_callGCTM)},
    {EXE_ROW(fn::script::luaZ_init), "lanec_script", "luaZ_init", GAME_REGISTERS(luaZ_init)},
    {s32(game::exe::fn::other::DumpString), "lanec_script", "DumpString", enter_A70530},
    {s32(game::exe::fn::other::DumpConstants), "lanec_script", "DumpConstants", enter_A705B0},
    {s32(game::exe::fn::other::DumpDebug), "lanec_script", "DumpDebug", enter_A706D0},
    {EXE_ROW(fn::other::DumpFunction), "lanec_script", "DumpFunction", GAME_REGISTERS(DumpFunction)},
    {EXE_ROW(fn::script::luaU_dump), "lanec_script", "luaU_dump", GAME_REGISTERS(luaU_dump)},
    {EXE_ROW(fn::script::luaU_header), "lanec_script", "luaU_header", GAME_MEMBER(luaU_header)},
    {EXE_ROW(fn::render::BSP_StreamedDialogManager_DrawDebug), "lanec_script", "StreamedDialogManager_DrawDebug", GAME_MEMBER(StreamedDialogManager_DrawDebug)},
    {EXE_ROW(fn::files::BSP_StreamedDialogReference_Construct), "lanec_script", "StreamedDialogReference_Construct", GAME_MEMBER(StreamedDialogReference_Construct)},
};
extern "C" const x32::Fn k3a_00A69B80 = GAME_STDCALL(adjuststack); extern "C" void k3_00A69B80(x32::Cpu& c) { k3a_00A69B80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A69C00 = GAME_MEMBER(luaL_prepbuffer); extern "C" void k3_00A69C00(x32::Cpu& c) { k3a_00A69C00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A69C30 = GAME_REGISTERS(luaL_addlstring); extern "C" void k3_00A69C30(x32::Cpu& c) { k3a_00A69C30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A69CC0 = GAME_MEMBER(luaL_pushresult); extern "C" void k3_00A69CC0(x32::Cpu& c) { k3a_00A69CC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A69D00 = GAME_MEMBER(luaL_addvalue); extern "C" void k3_00A69D00(x32::Cpu& c) { k3a_00A69D00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A69D90 = GAME_REGISTERS(luaL_buffinit); extern "C" void k3_00A69D90(x32::Cpu& c) { k3a_00A69D90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A69F60 = GAME_REGISTERS(luaL_loadfile); extern "C" void k3_00A69F60(x32::Cpu& c) { k3a_00A69F60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A6A950 = GAME_REGISTERS(function_A6A950); extern "C" void k3_00A6A950(x32::Cpu& c) { k3a_00A6A950(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A70820 = GAME_REGISTERS(DumpFunction); extern "C" void k3_00A70820(x32::Cpu& c) { k3a_00A70820(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A759A0 = GAME_MEMBER(luaU_header); extern "C" void k3_00A759A0(x32::Cpu& c) { k3a_00A759A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A777A0 = GAME_MEMBER(StreamedDialogManager_DrawDebug); extern "C" void k3_00A777A0(x32::Cpu& c) { k3a_00A777A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
