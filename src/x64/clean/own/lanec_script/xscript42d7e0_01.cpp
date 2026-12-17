// xscript42d7e0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript42d7e0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript42d7e0 {
namespace {
// 42D7E0
void* EntityPose_GetWorldMatrix(EntityPose* self, s32 extra) {
    if (self->worldValid == 0) exe::EntityPose_RefreshWorld(self, extra);
    return &self->world;
}

// 72AD40
// to polish: 3 places without a name
void Gun_AgePendingTimers(Gun* self, float dt) {
    auto* runtimeBindings = self->runtimeBindings.get();
    if (runtimeBindings != advance(runtimeBindings, self->icon * 12)) {
        do {
            const float x = runtimeBindings->field_8 - dt;
            runtimeBindings->field_8 = x;
            if (0.0f > x) {
                auto* object = as<Object_40>(advance(self->runtimeBindings.get(), self->icon * 12 + -12));
                runtimeBindings->field_0 = object->field_0;
                runtimeBindings->field_4 = object->field_4;
                runtimeBindings->field_8 = floatOf(object->field_8);
                --self->icon;
            }
            else {
                runtimeBindings = advance(runtimeBindings, 12);
            }
        } while (runtimeBindings != advance(self->runtimeBindings.get(), self->icon * 12));
    }
}

// A4C2AE
void function_A4C2AE(s32 arg1, s32 arg2, s32 arg3) {
    call(imported(kImport_D3DXFloat16To32Array), 0, {arg1, arg2, arg3});
}

// A68BE0
// to polish: 27 places without a name
void correctstack(Object_1* self, s32 extra) {
    Object_2* object = pointer<Object_2>((s32(self->field_8.address) - extra >> 4) * 16 + self->field_20);
    self->field_8.address = addressOf(object);
    auto* child_68 = self->field_68.get();
    while (child_68) {
        const s32 value = (child_68->field_8 - extra >> 4) * 16 + self->field_20;
        child_68->field_8 = value;
        child_68 = child_68->field_0.get();
    }
    auto* child_28 = self->field_28.get();
    while (addressOf(child_28) <= addressOf(self->field_14.get())) {
        const s32 value2 = (child_28->field_8 - extra >> 4) * 16 + self->field_20;
        child_28 = advance(child_28, 24);
        at<s32>(child_28, -16) = value2;
        const s32 value3 = (at<s32>(child_28, -24) - extra >> 4) * 16 + self->field_20;
        at<s32>(child_28, -24) = value3;
        const s32 value4 = (at<s32>(child_28, -20) - extra >> 4) * 16 + self->field_20;
        at<s32>(child_28, -20) = value4;
    }
    const s32 value5 = (self->field_C - extra >> 4) * 16 + self->field_20;
    self->field_C = value5;
}

// A68C70
void luaD_reallocstack(Object_1* self, s32 extra) {
    const s32 value = extra + 6;
    const s32 value_20 = self->field_20;
    s32 toobig{};
    if (u32(value + 1) > 0xFFFFFFFu) {
        toobig = exe::luaM_toobig(self);
    }
    else {
        toobig = exe::luaM_realloc(self, self->field_2C * 16, value * 16);
    }
    self->field_20 = toobig;
    self->field_2C = value;
    self->field_1C = extra * 16 + toobig;
    exe::correctstack(self, value_20);
}

// A68D50
void luaD_growstack(Object_1* self, s32 extra) {
    const s32 value_2C = self->field_2C;
    const s32 value = extra > value_2C ? extra + value_2C : value_2C * 2;
    const s32 value2 = value + 6;
    const s32 value_20 = self->field_20;
    s32 toobig{};
    if (u32(value2 + 1) > 0xFFFFFFFu) {
        toobig = exe::luaM_toobig(self);
    }
    else {
        toobig = exe::luaM_realloc(self, self->field_2C * 16, value2 * 16);
    }
    self->field_20 = toobig;
    self->field_2C = value2;
    self->field_1C = value * 16 + toobig;
    exe::correctstack(self, value_20);
}

// A69020
s32 callrethooks(s32 extra, Object_1* object) {
    const s32 value = extra - object->field_20;
    exe::luaD_callhook(object, 1, -1);
    auto* child_14 = object->field_14.get();
    if ((*child_14->field_4.get())->field_6 == 0) {
        if (child_14->field_14 != 0) {
            do {
                auto* child_142 = object->field_14.get();
                --child_142->field_14;
                exe::luaD_callhook(object, 4, -1);
            } while (object->field_14->field_14 != 0);
        }
        auto* child_143 = object->field_14.get();
        --child_143->field_14;
    }
    return object->field_20 + value;
}

// A69370
Object_5* function_A69370(Object_1* object) {
    const s32 value_30 = object->field_30;
    if (value_30 <= 20000) {
        exe::luaD_reallocCI(object, value_30 * 2);
        if (object->field_30 > 20000) exe::function_A6B6D0(object, kText_stack_overflow);
        object->field_14.address = addressOf(advance(object->field_14.get(), 24));
        return object->field_14.get();
    }
    auto* child_70 = object->field_70.get();
    if (child_70) {
        child_70->field_44 = 5;
        exe::function_C03570(&object->field_70->field_4, 1);
        return {};
    }
    object->field_6 = 5;
    if (object->field_10->field_58 != 0) {
        exe::resetstack(object, 5);
        call(u32(object->field_10->field_58), object);
    }
    exe::function_BFBDBB(1);
    return {};
}

// A693B0
s32 function_A693B0(Object_1* self, Object_9* tryfuncTM, s32 arg1) {
    if (tryfuncTM->field_8 != 6) tryfuncTM = exe::tryfuncTM(self, tryfuncTM);
    const s32 value = s32(addressOf(tryfuncTM)) - self->field_20;
    auto* child_0 = tryfuncTM->field_0.get();
    self->field_14->field_C = self->field_18;
    if (child_0->field_6 != 0) {
        if (self->field_1C - s32(self->field_8.address) <= 320) {
            const s32 value_2C = self->field_2C;
            s32 value2 = value_2C * 2;
            if (value_2C < 20) value2 = value_2C + 20;
            exe::luaD_reallocstack(self, value2);
        }
        auto* child_14 = self->field_14.get();
        Object_5* result{};
        if (child_14 == self->field_24.get()) {
            result = exe::function_A69370(self);
        }
        else {
            result = advance(child_14, 24);
            self->field_14.address = addressOf(result);
        }
        Ref<Object_11>* p = pointer<Ref<Object_11>>(self->field_20 + value);
        result->field_4.address = addressOf(p);
        const s32 value3 = addressOf(p + 4);
        result->field_0 = value3;
        self->field_C = value3;
        result->field_8.address = addressOf(advance(self->field_8.get(), 320));
        result->field_10 = arg1;
        if (self->field_36 & 1) exe::luaD_callhook(self, 0, -1);
        const s32 result2 = call<s32>(u32((*self->field_14->field_4.get())->field_10), self);
        if (result2 < 0) return 2;
        exe::luaD_poscall(self, s32(self->field_8.address) - result2 * 16);
        return 1;
    }
    auto* child_10 = child_0->field_10.get();
    const s32 value_4B = child_10->field_4B;
    if (self->field_1C - s32(self->field_8.address) <= value_4B * 16) {
        const s32 value_2C2 = self->field_2C;
        s32 value4 = value_2C2 * 2;
        if (value_4B > value_2C2) value4 = value_2C2 + value_4B;
        exe::luaD_reallocstack(self, value4);
    }
    Ref<Object_11>* p2 = pointer<Ref<Object_11>>(self->field_20 + value);
    s32 varargs{};
    if (child_10->field_4A == 0) {
        varargs = addressOf(p2 + 4);
        Object_2* object = pointer<Object_2>(child_10->field_49 * 16 + varargs);
        if (self->field_8.get() > object) self->field_8.address = addressOf(object);
    }
    else {
        varargs = exe::adjust_varargs(child_10, self, (s32(self->field_8.address - addressOf(p2)) >> 4) - 1);
        p2 = pointer<Ref<Object_11>>(self->field_20 + value);
    }
    auto* child_142 = self->field_14.get();
    Object_5* result3{};
    if (child_142 == self->field_24.get()) {
        result3 = exe::function_A69370(self);
    }
    else {
        result3 = advance(child_142, 24);
        self->field_14.address = addressOf(result3);
    }
    result3->field_4.address = addressOf(p2);
    result3->field_0 = varargs;
    self->field_C = varargs;
    result3->field_8.address = child_10->field_4B * 16 + varargs;
    self->field_18 = child_10->field_C;
    result3->field_14 = 0;
    result3->field_10 = arg1;
    for (auto* child_8 = self->field_8.get(); child_8 < result3->field_8.get(); child_8 = advance(child_8, 16)) child_8->field_8 = 0;
    self->field_8.address = result3->field_8.address;
    if (self->field_36 & 1) {
        self->field_18 += 4;
        exe::luaD_callhook(self, 0, -1);
        self->field_18 -= 4;
    }
    return 0;
}

// A6CC00
void markmt(Object_22* object) {
    auto* object2 = as<Object_24>(advance(object, 152));
    s32 value = 9;
    for (;;) {
        auto* child_0 = object2->field_0.get();
        if (child_0 && child_0->field_5 & 3) exe::reallymarkobject(object, child_0);
        object2 = advance(object2, 4);
        const s32 value2 = value - 1;
        if (value == 1) return;
        value = value2;
    }
}

// A6CC30
void markroot(Object_21* object) {
    auto* child_10 = object->field_10.get();
    auto* child_70 = child_10->field_70.get();
    child_10->field_24 = 0;
    child_10->field_28 = 0;
    child_10->field_2C = 0;
    if (child_70->field_5 & 3) exe::reallymarkobject(child_10, child_70);
    auto* child_702 = child_10->field_70.get();
    if (child_702->field_50 >= 4) {
        auto* child_48 = child_702->field_48.get();
        if (child_48->field_5 & 3) exe::reallymarkobject(child_10, child_48);
    }
    auto* child_102 = object->field_10.get();
    if (child_102->field_68 >= 4) {
        auto* child_60 = child_102->field_60.get();
        if (child_60->field_5 & 3) exe::reallymarkobject(child_10, child_60);
    }
    exe::markmt(child_10);
    child_10->field_15 = 1;
}

// A6CCA0
void remarkupvals(Object_22* object) {
    auto* child_14 = object->field_78.field_14.get();
    auto* object2 = &object->field_78;
    while (child_14 != object2) {
        if (!(child_14->field_5 & 7)) {
            auto* child_8 = child_14->field_8.get();
            if (child_8->field_8 >= 4) {
                auto* child_0 = child_8->field_0.get();
                if (child_0->field_5 & 3) exe::reallymarkobject(object, child_0);
            }
        }
        child_14 = child_14->field_14.get();
    }
}

// A6CCE0
void atomic(Object_21* object) {
    auto* child_10 = object->field_10.get();
    exe::remarkupvals(child_10);
    while (child_10->field_24 != 0) exe::propagatemark(child_10);
    child_10->field_24 = child_10->field_2C;
    child_10->field_2C = 0;
    if (object->field_5 & 3) exe::reallymarkobject(child_10, object);
    exe::markmt(child_10);
    while (child_10->field_24 != 0) exe::propagatemark(child_10);
    const s32 value_28 = child_10->field_28;
    child_10->field_24 = value_28;
    child_10->field_28 = 0;
    if (value_28 != 0) {
        do {
            exe::propagatemark(child_10);
        } while (child_10->field_24 != 0);
    }
    const s32 separateudata = exe::luaC_separateudata(object, 0);
    auto* child_30 = child_10->field_30.get();
    if (child_30) {
        do {
            child_30 = child_30->field_0.get();
            const s32 value = (child_30->field_5 & 0xF8u) | (child_10->field_14 & 3);
            child_30->field_5 = u8(value);
            exe::reallymarkobject(child_10, child_30);
        } while (child_30 != child_10->field_30.get());
    }
    s32 value2{};
    if (child_10->field_24 == 0) {
        value2 = 0;
    }
    else {
        value2 = 0;
        do {
            value2 += exe::propagatemark(child_10);
        } while (child_10->field_24 != 0);
    }
    exe::cleartable(child_10->field_2C);
    child_10->field_14 = u8(child_10->field_14 ^ 3);
    child_10->field_18 = 0;
    child_10->field_20.address = addressOf(&child_10->field_1C);
    child_10->field_15 = 2;
    child_10->field_48 = child_10->field_44 - value2 - separateudata;
}

// A6CDE0
s32 singlestep(Object_21* object) {
    auto* child_10 = object->field_10.get();
    const s32 value_15 = child_10->field_15;
    switch (value_15) {
    case 0: {
        exe::markroot(object, object);
        return 0;
    }
    case 1: {
        if (child_10->field_24 != 0) return exe::propagatemark(child_10);
        exe::atomic(object, object);
        return 0;
    }
    case 2: {
        const s32 value_18 = child_10->field_18;
        const s32 value_44 = child_10->field_44;
        child_10->field_18 = value_18 + 1;
        exe::sweeplist(object, child_10->field_0 + value_18 * 4, -3);
        if (child_10->field_18 >= child_10->field_8) child_10->field_15 = 3;
        child_10->field_48 = s32(child_10->field_48) + child_10->field_44 - value_44;
        return 10;
    }
    case 3: {
        const s32 value_442 = child_10->field_44;
        auto* sweeplist = exe::sweeplist(object, child_10->field_20, 40);
        child_10->field_20.address = addressOf(sweeplist);
        if (*sweeplist == 0) {
            exe::checkSizes(object);
            child_10->field_15 = 4;
        }
        child_10->field_48 = s32(child_10->field_48) + child_10->field_44 - value_442;
        return 400;
    }
    case 4: {
        if (!child_10->field_30) {
            child_10->field_15 = 0;
            child_10->field_4C = 0u;
            return 0;
        }
        exe::GCTM(object);
        const u32 value_48 = child_10->field_48;
        if (value_48 > 100u) child_10->field_48 = value_48 - 100;
        return 100;
    }
    default: {
        return 0;
    }
    }
}

// A6CEE0
u32 function_A6CEE0(Object_21* self) {
    auto* child_10 = self->field_10.get();
    s32 value = child_10->field_54 * 10;
    if (value == 0) value = 0x7ffffffe;
    const u32 value2 = s32(child_10->field_4C) + child_10->field_44 - child_10->field_40;
    child_10->field_4C = value2;
    u32 value_48{};
    do {
        value -= exe::singlestep(self);
        if (child_10->field_15 == 0) {
            value_48 = child_10->field_48;
            child_10->field_40 = s32(highProductUnsigned(0x51EB851Fu, value_48) >> 5) * child_10->field_50;
            return value_48 * 0x51EB851Fu;
        }
    } while (value > 0);
    if (child_10->field_15 == 0) {
        value_48 = child_10->field_48;
        child_10->field_40 = s32(highProductUnsigned(0x51EB851Fu, value_48) >> 5) * child_10->field_50;
        return value_48 * 0x51EB851Fu;
    }
    const u32 value_4C = child_10->field_4C;
    if (value_4C < 1024u) {
        child_10->field_40 = child_10->field_44 + 1024;
        return value_4C;
    }
    const u32 value3 = value_4C - 1024;
    child_10->field_4C = value3;
    child_10->field_40 = child_10->field_44;
    return value3;
}

// A6CFD0
void luaC_barrierf(Object_49* self, Object_50* object, Object_21* object2) {
    auto* child_10 = self->field_10.get();
    if (child_10->field_15 == 1) {
        exe::reallymarkobject(child_10, object2);
        return;
    }
    const s32 value = (child_10->field_14 & 3) | (object->field_5 & 0xF8u);
    object->field_5 = u8(value);
}

// A6D000
void luaC_barrierback(Object_43* self, Object_44* object) {
    auto* child_10 = self->field_10.get();
    object->field_5 = u8(object->field_5 & 0xFBu);
    object->field_18.address = child_10->field_28.address;
    child_10->field_28.address = addressOf(object);
}

// A6D020
// luaC_link (void in Lua 5.1); eax as the exe leaves it: the global state with the white bits in the low byte
u32 function_A6D020(Object_46* self, Object_47* object, s32 arg1) {
    auto* child_10 = self->field_10.get();
    object->field_0.address = child_10->field_1C.address;
    child_10->field_1C.address = addressOf(object);
    const u8 white = u8(child_10->field_14 & 3);
    object->field_5 = white;
    object->field_4 = u8(arg1);
    return (addressOf(child_10) & ~0xFFu) | white;
}

// A6D100
Object_29* luaT_gettm(Object_28* self, u32 extra, s32 arg1) {
    auto* getstr = exe::luaH_getstr(self, arg1);
    if (getstr->field_8 != 0) return getstr;
    self->field_6 = u8(self->field_6 | u8(1u << s32(extra & 0x1Fu)));
    return nullptr;
}

// A6D130
// to polish: 2 places without a name
Object_29* luaT_gettmbyobj(Object_30* self, Object_31* object, s32 arg1) {
    const s32 value_8 = object->field_8;
    const s32 value = value_8 - 5;
    Object_28* child_8{};
    if (value_8 != 5 && value != 2) {
        child_8 = pointer<Object_28>(at<s32>(self->field_10, value_8 * 4 + 152));
    }
    else {
        child_8 = object->field_0->field_8.get();
    }
    if (!child_8) return pointer<Object_29>(game::exe::var::rdata::rdata_D583A0);
    return exe::luaH_getstr(child_8, self->field_10->items_BC[arg1]);
}

// A6D190
Object_41* function_A6D190(Object_41* self, Object_41* object) {
    const s32 value_8 = self->field_8;
    if (value_8 == 3) return self;
    double local{};
    if (value_8 != 4 || exe::luaO_str2d(part<s32>(self->field_0, 0) + 16, &local) == 0) return nullptr;
    const double local2 = local;
    object->field_8 = 3;
    object->field_0 = local2;
    return object;
}

// A6D1E0
// to polish: 2 places without a name
s32 luaV_tostring(s32 value, Object_7* object) {
    if (object->field_8 != 3) return 0;
    const double value_0 = object->field_0;
    struct { Object_8 part; u8 rest[31]; } local_{};
    Object_8& local = local_.part;
    exe::sprintf(&local, kText__14g, lowWord(value_0), highWord(value_0));
    auto* object2 = &local;
    for (;;) {
        auto* object3 = advance(object2, 1);
        if (object2->field_0 == 0) {
            part<s32>(object->field_0, 0) = exe::function_A6FD10(value, &local, s32(addressOf(object3) - addressOf(advance(&local, 1))));
            object->field_8 = 4;
            return 1;
        }
        object2 = object3;
    }
}

// A6D2E0
void callTMres(Object_34* self, Object_35* object, s32 extra, Object_16* object2, Object_36* object3) {
    const s32 value = extra - object2->field_20;
    auto* child_8 = object2->field_8.get();
    child_8->field_0 = object3->field_0;
    child_8->field_4 = object3->field_4;
    child_8->field_8 = object3->field_8;
    auto* child_82 = object2->field_8.get();
    child_82->field_10.field_0 = object->field_0;
    auto* object4 = &child_82->field_10;
    object4->field_4 = object->field_4;
    object4->field_8 = object->field_8;
    auto* object5 = &object2->field_8->field_20;
    object5->field_0 = self->field_0;
    object5->field_4 = self->field_4;
    object5->field_8 = self->field_8;
    if (object2->field_1C - s32(object2->field_8.address) <= 48) exe::luaD_growstack(object2, 3);
    object2->field_8.address = addressOf(advance(object2->field_8.get(), 48));
    exe::function_A69580(object2, advance(object2->field_8.get(), -48), 1);
    object2->field_8.address = addressOf(advance(object2->field_8.get(), -16));
    auto* child_83 = object2->field_8.get();
    Object_37* object6 = pointer<Object_37>(object2->field_20 + value);
    object6->field_0 = child_83->field_0;
    object6->field_4 = child_83->field_4;
    object6->field_8 = child_83->field_8;
}

// A6D380
void callTM(Object_13* self, Object_14* object, Object_15* object2, Object_16* object3, Object_17* object4) {
    auto* child_8 = object3->field_8.get();
    child_8->field_0 = object4->field_0;
    child_8->field_4 = object4->field_4;
    child_8->field_8 = object4->field_8;
    auto* child_82 = object3->field_8.get();
    child_82->field_10.field_0 = object2->field_0;
    child_82->field_10.field_4 = object2->field_4;
    child_82->field_10.field_8 = object2->field_8;
    auto* child_83 = object3->field_8.get();
    child_83->field_20.field_0 = object->field_0;
    child_83->field_20.field_4 = object->field_4;
    child_83->field_20.field_8 = object->field_8;
    auto* object5 = advance(object3->field_8.get(), 48);
    object5->field_0 = self->field_0;
    object5->field_4 = self->field_4;
    object5->field_8 = self->field_8;
    if (object3->field_1C - s32(object3->field_8.address) <= 64) exe::luaD_growstack(object3, 4);
    object3->field_8.address = addressOf(advance(object3->field_8.get(), 64));
    exe::function_A69580(object3, advance(object3->field_8.get(), -64), 0);
}

// A81860
void* SoundSample_GetOptions(SoundSample* self) {
    return &self->mounts;
}

// ---- functions whose arguments come in registers
void enter_42D7E0(Cpu& c) { enterPrivate(c, 0, [&] { return EntityPose_GetWorldMatrix(incoming<EntityPose*>(c.ecx), incoming<s32>(c.eax)); }); }
void enter_A69020(Cpu& c) { enterPrivate(c, 0, [&] { return callrethooks(incoming<s32>(c.eax), incoming<Object_1*>(c.esi)); }); }
void enter_A69370(Cpu& c) { enterPrivate(c, 0, [&] { return function_A69370(incoming<Object_1*>(c.esi)); }); }
void enter_A6CC00(Cpu& c) { enterPrivate(c, 0, [&] { return markmt(incoming<Object_22*>(c.ebx)); }); }
void enter_A6CC30(Cpu& c) { enterPrivate(c, 0, [&] { return markroot(incoming<Object_21*>(c.edi)); }); }
void enter_A6CCA0(Cpu& c) { enterPrivate(c, 0, [&] { return remarkupvals(incoming<Object_22*>(c.edi)); }); }
void enter_A6CCE0(Cpu& c) { enterPrivate(c, 0, [&] { return atomic(incoming<Object_21*>(c.eax)); }); }
void enter_A6CDE0(Cpu& c) { enterPrivate(c, 0, [&] { return singlestep(incoming<Object_21*>(c.eax)); }); }
void enter_A6D2E0(Cpu& c) { enterPrivate(c, 2, [&] { return callTMres(incoming<Object_34*>(c.ecx), incoming<Object_35*>(c.edx), incoming<s32>(c.eax), incomingArgument<Object_16*>(c, 0), incomingArgument<Object_36*>(c, 1)); }); }
void enter_A6D380(Cpu& c) { enterPrivate(c, 1, [&] { return callTM(incoming<Object_13*>(c.ecx), incoming<Object_14*>(c.edx), incoming<Object_15*>(c.eax), incoming<Object_16*>(c.esi), incomingArgument<Object_17*>(c, 0)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_EntityPose_GetWorldMatrix), "lanec_script", "EntityPose_GetWorldMatrix", enter_42D7E0},
    {EXE_ROW(fn::script::Gun_AgePendingTimers), "lanec_script", "Gun_AgePendingTimers", GAME_MEMBER(Gun_AgePendingTimers)},
    {EXE_ROW(fn::script::function_A4C2AE), "lanec_script", "function_A4C2AE", GAME_STDCALL(function_A4C2AE)},
    {EXE_ROW(fn::other::correctstack), "lanec_script", "correctstack", GAME_REGISTERS(correctstack)},
    {EXE_ROW(fn::script::luaD_reallocstack), "lanec_script", "luaD_reallocstack", GAME_REGISTERS(luaD_reallocstack)},
    {EXE_ROW(fn::script::luaD_growstack), "lanec_script", "luaD_growstack", GAME_REGISTERS(luaD_growstack)},
    {s32(game::exe::fn::other::callrethooks), "lanec_script", "callrethooks", enter_A69020},
    {s32(game::exe::fn::script::fn_A69370), "lanec_script", "function_A69370", enter_A69370},
    {EXE_ROW(fn::script::fn_A693B0), "lanec_script", "function_A693B0", GAME_REGISTERS(function_A693B0)},
    {s32(game::exe::fn::other::markmt), "lanec_script", "markmt", enter_A6CC00},
    {s32(game::exe::fn::other::markroot), "lanec_script", "markroot", enter_A6CC30},
    {s32(game::exe::fn::other::remarkupvals), "lanec_script", "remarkupvals", enter_A6CCA0},
    {s32(game::exe::fn::other::atomic), "lanec_script", "atomic", enter_A6CCE0},
    {s32(game::exe::fn::other::singlestep), "lanec_script", "singlestep", enter_A6CDE0},
    {EXE_ROW(fn::script::fn_A6CEE0), "lanec_script", "function_A6CEE0", GAME_MEMBER(function_A6CEE0)},
    {EXE_ROW(fn::script::luaC_barrierf), "lanec_script", "luaC_barrierf", GAME_REGISTERS(luaC_barrierf)},
    {EXE_ROW(fn::script::luaC_barrierback), "lanec_script", "luaC_barrierback", GAME_REGISTERS(luaC_barrierback)},
    {EXE_ROW(fn::script::fn_A6D020), "lanec_script", "function_A6D020", GAME_REGISTERS(function_A6D020)},
    {EXE_ROW(fn::script::luaT_gettm), "lanec_script", "luaT_gettm", GAME_REGISTERS(luaT_gettm)},
    {EXE_ROW(fn::script::luaT_gettmbyobj), "lanec_script", "luaT_gettmbyobj", GAME_REGISTERS(luaT_gettmbyobj)},
    {EXE_ROW(fn::script::fn_A6D190), "lanec_script", "function_A6D190", GAME_REGISTERS(function_A6D190)},
    {EXE_ROW(fn::script::luaV_tostring), "lanec_script", "luaV_tostring", GAME_REGISTERS(luaV_tostring)},
    {s32(game::exe::fn::other::callTMres), "lanec_script", "callTMres", enter_A6D2E0},
    {s32(game::exe::fn::other::callTM), "lanec_script", "callTM", enter_A6D380},
    {EXE_ROW(fn::sound::BSP_SoundSample_GetOptions), "lanec_script", "SoundSample_GetOptions", GAME_MEMBER(SoundSample_GetOptions)},
};
extern "C" const x32::Fn k3a_00A6CEE0 = GAME_MEMBER(function_A6CEE0); extern "C" void k3_00A6CEE0(x32::Cpu& c) { k3a_00A6CEE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A81860 = GAME_MEMBER(SoundSample_GetOptions); extern "C" void k3_00A81860(x32::Cpu& c) { k3a_00A81860(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A68BE0 = GAME_REGISTERS(correctstack); extern "C" void k3_00A68BE0(x32::Cpu& c) { k3a_00A68BE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A68C70 = GAME_REGISTERS(luaD_reallocstack); extern "C" void k3_00A68C70(x32::Cpu& c) { k3a_00A68C70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A693B0 = GAME_REGISTERS(function_A693B0); extern "C" void k3_00A693B0(x32::Cpu& c) { k3a_00A693B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A6D000 = GAME_REGISTERS(luaC_barrierback); extern "C" void k3_00A6D000(x32::Cpu& c) { k3a_00A6D000(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A6D020 = GAME_REGISTERS(function_A6D020); extern "C" void k3_00A6D020(x32::Cpu& c) { k3a_00A6D020(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A6D100 = GAME_REGISTERS(luaT_gettm); extern "C" void k3_00A6D100(x32::Cpu& c) { k3a_00A6D100(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A6D130 = GAME_REGISTERS(luaT_gettmbyobj); extern "C" void k3_00A6D130(x32::Cpu& c) { k3a_00A6D130(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A6D190 = GAME_REGISTERS(function_A6D190); extern "C" void k3_00A6D190(x32::Cpu& c) { k3a_00A6D190(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A6D1E0 = GAME_REGISTERS(luaV_tostring); extern "C" void k3_00A6D1E0(x32::Cpu& c) { k3a_00A6D1E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
