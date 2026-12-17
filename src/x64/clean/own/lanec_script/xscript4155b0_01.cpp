// xscript4155b0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript4155b0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscript4155b0 {
namespace {
// 4155B0
float Float_ClampByPointer(Float* self, float* low, float* high) {
    const float x_0 = self->field_0;
    const float low2 = *low;
    if (low2 > x_0) return low2;
    const float high2 = *high;
    if (!(x_0 > high2)) return x_0;
    return high2;
}

// 4845D0
RetainedReference* RetainedReference_Assign(RetainedReference* self, Ref<Object_37>* source) {
    auto* source2 = (*source).get();
    auto* child_0 = self->field_0.get();
    if (child_0 != source2) {
        self->field_0.address = addressOf(source2);
        hold(source2);
        if (child_0 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_0->field_4}) == 0) callVirtual(child_0, 0);
    }
    return self;
}

// A67230
Object_32* index2adr(Object_31* self, s32 extra) {
    if (extra <= 0) {
        if (extra > -10000) return pointer<Object_32>(extra * 16 + s32(self->field_8));
        if (extra == -10002) {
            auto* object = &self->field_48;
            return object;
        }
        if (extra == -10001) {
            auto* object2 = &self->field_58;
            object2->field_0 = part<s32>((*self->field_14->field_4.get())->items_8, 4);
            object2->field_8 = 5;
            return object2;
        }
        if (extra == -10000) return pointer<Object_32>(self->field_10 + 96);
        auto* object3 = (*self->field_14->field_4.get()).get();
        const s32 value = -10002 - extra;
        if (value <= object3->field_7) return as<Object_32>(advance(object3, value * 16 + 8));
    }
    else {
        Object_32* object4 = pointer<Object_32>(self->field_C + extra * 16 - 16);
        if (addressOf(object4) < self->field_8) return object4;
    }
    return pointer<Object_32>(game::exe::var::rdata::rdata_D583A0);
}

// A68CD0
// to be polished: plain form, because: BUG TypeError('can only concatenate str (not "NoneType") to str')
void enter_A68CD0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    word4 = ebp;
    ebp = (entry - 4);
    word8 = ecx;
    wordC = ebx;
    word10 = esi;
    word14 = edi;
    edi = edx;
    esi = ecx;
    edx = memory<u32>(esi + 0x28);
    eax = edi + 1;
    { const u32 left = eax, right = 0xAAAAAAAu, result = u32(left - right); carry = left < right; zero = result == 0; }
    word8 = edx;
    if (!carry && !zero) goto atA68D0B;
    eax = memory<u32>(esi + 0x30);
    eax = eax + eax * 2;
    ecx = edi + edi * 2;
    ecx += ecx;
    ecx += ecx;
    eax += eax;
    ecx += ecx;
    eax += eax;
    word18 = ecx;
    eax += eax;
    word1C = eax;
    ecx = esi;
    enter(c, entry - 0x1C, game::exe::fn::script::luaM_realloc, game::exe::fn::script::luaD_reallocCI + 0x39);  // luaM_realloc_
    goto atA68D10;
atA68D0B:
    enter(c, entry - 0x14, game::exe::fn::script::luaM_toobig, game::exe::fn::script::luaD_reallocCI + 0x40);  // luaM_toobig
atA68D10:
    ecx = memory<u32>(esi + 0x14);
    ecx -= word8;
    ebx = eax;
    eax = 0x2AAAAAABu;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 2);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    ecx = eax + eax * 2;
    edx = ebx + ecx * 8;
    eax = edi + edi * 2;
    memory<u32>(esi + 0x30) = edi;
    ecx = ebx + eax * 8 - 0x18;
    edi = word14;
    memory<u32>(esi + 0x28) = ebx;
    memory<u32>(esi + 0x14) = edx;
    memory<u32>(esi + 0x24) = ecx;
    esi = word10;
    ebx = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
}

// A68D70
// to be polished: plain form, because: BUG TypeError('can only concatenate str (not "NoneType") to str')
void enter_A68D70(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool zero = false, less = false;
    push(c, ebp);
    ebp = esp;
    esp -= 0x68u;
    push(c, esi);
    esi = ecx;
    eax = memory<u32>(esi + 0x40);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(ebp - 4) = eax;
    if (zero) goto atA68E2A;
    if (memory<u8>(esi + 0x37) == 0) goto atA68E2A;
    ecx = memory<u32>(esi + 0x20);
    eax = memory<u32>(esi + 0x14);
    push(c, ebx);
    ebx = memory<u32>(eax + 8);
    push(c, edi);
    edi = memory<u32>(esi + 8);
    edi -= ecx;
    ebx -= ecx;
    { const u32 left = edx, right = 4, result = u32(left - right); zero = result == 0; }
    ecx = memory<u32>(ebp + 8);
    memory<u32>(ebp - 0x68) = edx;
    memory<u32>(ebp - 0x54) = ecx;
    if (!zero) goto atA68DBA;
    memory<u32>(ebp - 8) = 0;
    goto atA68DD3;
atA68DBA:
    eax -= memory<u32>(esi + 0x28);
    ecx = eax;
    eax = 0x2AAAAAABu;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 2);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    memory<u32>(ebp - 8) = eax;
atA68DD3:
    ecx = memory<u32>(esi + 0x1C);
    ecx -= memory<u32>(esi + 8);
    if (s32(ecx) > 320) goto atA68DF6;
    eax = memory<u32>(esi + 0x2C);
    { const u32 left = eax, right = 0x14u, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    ecx = esi;
    edx = eax + eax;
    if (!less) goto atA68DF1;
    edx = eax + 0x14;
atA68DF1:
    enter(c, esp, game::exe::fn::script::luaD_reallocstack, game::exe::fn::script::luaD_callhook + 0x86);  // luaD_reallocstack
atA68DF6:
    edx = memory<u32>(esi + 8);
    eax = memory<u32>(esi + 0x14);
    edx += 0x140u;
    memory<u32>(eax + 8) = edx;
    edx = ebp - 0x68;
    ecx = esi;
    memory<u8>(esi + 0x37) = u8(0);
    enter(c, esp, memory<u32>(ebp - 4), game::exe::fn::script::luaD_callhook + 0xA1);
    ecx = memory<u32>(esi + 0x20);
    edx = memory<u32>(esi + 0x14);
    ecx += ebx;
    memory<u8>(esi + 0x37) = u8(1);
    memory<u32>(edx + 8) = ecx;
    eax = memory<u32>(esi + 0x20);
    eax += edi;
    edi = pop(c);
    memory<u32>(esi + 8) = eax;
    ebx = pop(c);
atA68E2A:
    esi = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 8; return;
}

// A68E40
// to polish: 8 places without a name
Object_14* adjust_varargs(Object_12* self, Object_13* object, s32 arg1) {
    s32 value_49 = self->field_49;
    if (arg1 < value_49) {
        s32 value = value_49 - arg1;
        arg1 += value;
        for (;;) {
            object->field_8->field_8 = 0;
            object->field_8.address = addressOf(advance(object->field_8.get(), 16));
            const s32 value2 = value - 1;
            if (value == 1) break;
            value = value2;
        }
    }
    s32 result{};
    if (!(self->field_4A & 4)) {
        result = 0;
    }
    else {
        auto* child_10 = object->field_10.get();
        const s32 value3 = arg1 - value_49;
        if (child_10->field_44 >= child_10->field_40) exe::function_A6CEE0(object);
        result = exe::function_A6F380(object, value3, 1);
        s32 value4 = -value3 * 16;
        s32 value5 = 0;
        while (value5 < value3) {
            ++value5;
            auto* object2 = as<Object_15>(advance(object->field_8.get(), value4));
            auto* setnum = exe::luaH_setnum(object, result, value5);
            value4 += 16;
            setnum->field_0 = object2->field_0;
            setnum->field_4 = object2->field_4;
            setnum->field_8 = object2->field_8;
        }
        auto* setstr = exe::luaH_setstr(object, result, exe::function_A6FD10(object, s32(game::exe::var::rdata::rdata_D580CC), 1));
        setstr->field_8 = 3;
        setstr->field_0 = double(value3);
    }
    auto* child_8 = object->field_8.get();
    const s32 value6 = s32(addressOf(child_8)) - arg1 * 16;
    if (value_49 > 0) {
        Object_19* object3 = pointer<Object_19>(value6 + 8);
        for (;;) {
            auto* child_82 = object->field_8.get();
            object->field_8.address = addressOf(advance(child_82, 16));
            at<s32>(child_82, 0) = at<s32>(object3, -8);
            child_82->field_4 = at<s32>(object3, -4);
            child_82->field_8 = object3->field_0;
            object3->field_0 = 0;
            object3 = advance(object3, 16);
            const s32 value7 = value_49 - 1;
            if (value_49 == 1) break;
            value_49 = value7;
        }
    }
    if (result != 0) {
        auto* child_83 = object->field_8.get();
        object->field_8.address = addressOf(advance(child_83, 16));
        at<s32>(child_83, 0) = result;
        child_83->field_8 = 5;
    }
    return child_8;
}

// A68F80
// to be polished: plain form, because: BUG AttributeError("'Node' object has no attribute 'length'")
void enter_A68F80(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false, less = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    word4 = ebp;
    ebp = (entry - 4);
    word8 = ecx;
    wordC = ebx;
    word10 = 0x10u;
    edx = edi;
    ecx = esi;
    enter(c, entry - 0x10, game::exe::fn::script::luaT_gettmbyobj, game::exe::fn::other::tryfuncTM + 0x10);  // luaT_gettmbyobj
    ebx = eax;
    eax = edi;
    eax -= memory<u32>(esi + 0x20);
    { const u32 left = memory<u32>(ebx + 8), right = 6, result = u32(left - right); zero = result == 0; }
    word8 = eax;
    if (zero) goto atA68FAE;
    word10 = game::exe::var::text::call;  // "call"
    edx = edi;
    ecx = esi;
    enter(c, entry - 0x10, game::exe::fn::script::fn_A6B900, game::exe::fn::other::tryfuncTM + 0x2E);
atA68FAE:
    ecx = memory<u32>(esi + 8);
    if (ecx <= edi) goto atA68FD2;
    eax = ecx - 0x10;
atA68FB8:
    edx = memory<u32>(eax);
    memory<u32>(ecx) = edx;
    edx = memory<u32>(eax + 4);
    memory<u32>(ecx + 4) = edx;
    edx = memory<u32>(eax + 8);
    memory<u32>(eax + 0x18) = edx;
    ecx -= 0x10u;
    eax -= 0x10u;
    if (ecx > edi) goto atA68FB8;
atA68FD2:
    eax = memory<u32>(esi + 0x1C);
    eax -= memory<u32>(esi + 8);
    if (s32(eax) > 16) goto atA68FF2;
    eax = memory<u32>(esi + 0x2C);
    { const u32 left = eax, right = 1, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    ecx = esi;
    edx = eax + eax;
    if (!less) goto atA68FED;
    edx = eax + 1;
atA68FED:
    enter(c, entry - 0xC, game::exe::fn::script::luaD_reallocstack, game::exe::fn::other::tryfuncTM + 0x72);  // luaD_reallocstack
atA68FF2:
    memory<u32>(esi + 8) += 0x10u;
    eax = memory<u32>(esi + 0x20);
    ecx = memory<u32>(ebx);
    eax += word8;
    memory<u32>(eax) = ecx;
    edx = memory<u32>(ebx + 4);
    memory<u32>(eax + 4) = edx;
    ecx = memory<u32>(ebx + 8);
    memory<u32>(eax + 8) = ecx;
    ebx = wordC;
    ebp = word4;
    c.esp = entry + 4; return;
}

// A69080
// to polish: 3 places without a name
s32 luaD_poscall(Object_1* self, Object_2* callrethooks) {
    if (self->field_36 & 2) callrethooks = exe::callrethooks(callrethooks, self);
    auto* child_14 = self->field_14.get();
    auto* object = advance(child_14, -24);
    self->field_14.address = addressOf(object);
    const s32 value_10 = child_14->field_10;
    auto* child_4 = child_14->field_4.get();
    self->field_C = object->field_0;
    self->field_18 = at<s32>(child_14, -12);
    s32 value{};
    Object_4* object2{};
    if (value_10 == 0) {
        value = value_10;
        object2 = child_4;
        if (value <= 0) {
            self->field_8.address = addressOf(object2);
            return value_10 + 1;
        }
    }
    else {
        s32 value2 = value_10;
        bool leave = false;
        for (;;) {
            if (addressOf(callrethooks) >= addressOf(self->field_8.get())) {
                leave = true;
                break;
            }
            auto* object3 = advance(callrethooks, 16);
            child_4->field_0 = callrethooks->field_0;
            child_4->field_4 = callrethooks->field_4;
            object2 = as<Object_4>(&child_4->field_10);
            value = value2 - 1;
            child_4->field_8 = callrethooks->field_8;
            if (value2 == 1) break;
            callrethooks = object3;
            child_4 = object2;
            value2 = value;
        }
        if (!leave) {
            if (value <= 0) {
                self->field_8.address = addressOf(object2);
                return value_10 + 1;
            }
        }
        else {
            value = value2;
            object2 = child_4;
            if (value <= 0) {
                self->field_8.address = addressOf(object2);
                return value_10 + 1;
            }
        }
    }
    for (;;) {
        --value;
        object2->field_8 = 0;
        object2 = advance(object2, 16);
        if (value <= 0) {
            self->field_8.address = addressOf(object2);
            return value_10 + 1;
        }
    }
}

// A6C0F0
// to be polished: plain form, because: switch without a limit
void enter_A6C0F0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = edx;
    eax = memory<u8>(esi + 4);
    memory<u8>(esi + 5) = u8(memory<u8>(esi + 5) & 0xFCu);
    eax -= 4;
    { const u32 left = eax, right = 6, result = u32(left - right); carry = left < right; zero = result == 0; }
    word8 = edi;
    edi = ecx;
    if (!carry && !zero) goto atA6C1A1;
    ebx = ebx;
atA6C110:
    switch (eax) {
    case 0: goto atA6C1A1;
    case 1: goto atA6C180;
    case 2: goto atA6C174;
    case 3: goto atA6C117;
    case 4: goto atA6C18C;
    case 5: goto atA6C198;
    case 6: goto atA6C14B;
    default: x32::trap(c, game::exe::fn::other::reallymarkobject + 0x20); return;
    }
atA6C117:
    edx = memory<u32>(esi + 8);
    memory<u8>(esi + 5) = u8(memory<u8>(esi + 5) | 4);
    if (edx == 0) goto atA6C12F;
    if ((memory<u8>(edx + 5) & 3) == 0) goto atA6C12F;
    ecx = edi;
    enter(c, entry - 8, game::exe::fn::other::reallymarkobject, game::exe::fn::other::reallymarkobject + 0x3F);  // reallymarkobject
atA6C12F:
    esi = memory<u32>(esi + 0xC);
    if ((memory<u8>(esi + 5) & 3) == 0) goto atA6C1A1;
    memory<u8>(esi + 5) = u8(memory<u8>(esi + 5) & 0xFCu);
    eax = memory<u8>(esi + 4);
    eax -= 4;
    if (eax <= 6) goto atA6C110;
    edi = word8;
    esi = word4;
    c.esp = entry + 4; return;
atA6C14B:
    eax = memory<u32>(esi + 8);
    if (s32(memory<u32>(eax + 8)) < 4) goto atA6C165;
    eax = memory<u32>(eax);
    if ((memory<u8>(eax + 5) & 3) == 0) goto atA6C165;
    edx = eax;
    ecx = edi;
    enter(c, entry - 8, game::exe::fn::other::reallymarkobject, game::exe::fn::other::reallymarkobject + 0x75);  // reallymarkobject
atA6C165:
    eax = esi + 0x10;
    if (memory<u32>(esi + 8) != eax) goto atA6C1A1;
    memory<u8>(esi + 5) = u8(memory<u8>(esi + 5) | 4);
    edi = word8;
    esi = word4;
    c.esp = entry + 4; return;
atA6C174:
    ecx = memory<u32>(edi + 0x24);
    memory<u32>(esi + 8) = ecx;
    memory<u32>(edi + 0x24) = esi;
    edi = word8;
    esi = word4;
    c.esp = entry + 4; return;
atA6C180:
    edx = memory<u32>(edi + 0x24);
    memory<u32>(esi + 0x18) = edx;
    memory<u32>(edi + 0x24) = esi;
    edi = word8;
    esi = word4;
    c.esp = entry + 4; return;
atA6C18C:
    eax = memory<u32>(edi + 0x24);
    memory<u32>(esi + 0x6C) = eax;
    memory<u32>(edi + 0x24) = esi;
    edi = word8;
    esi = word4;
    c.esp = entry + 4; return;
atA6C198:
    ecx = memory<u32>(edi + 0x24);
    memory<u32>(esi + 0x44) = ecx;
    memory<u32>(edi + 0x24) = esi;
atA6C1A1:
    edi = word8;
    esi = word4;
    c.esp = entry + 4; return;
}

// A6C1F0
s32 luaC_separateudata(Object_42* self, s32 extra) {
    auto* child_10 = self->field_10.get();
    auto* child_70 = child_10->field_70.get();
    auto* child_0 = child_70->field_0.get();
    if (!child_0) return 0;
    s32 value = 0;
    for (;;) {
        const u32 value_5 = child_0->field_5;
        if ((value_5 & 3 || extra != 0) && !(value_5 & 8)) {
            auto* child_8 = child_0->field_8.get();
            if (child_8 && !(at<u8>(child_8, 6) & 4) && exe::luaT_gettm(child_8, 2, self->field_10->field_C4)) {
                child_0->field_5 = u8(child_0->field_5 | 8);
                value = value + child_0->field_10 + 24;
                child_70->field_0.address = child_0->field_0.address;
                auto* child_30 = child_10->field_30.get();
                if (!child_30) {
                    child_0->field_0.address = addressOf(child_0);
                }
                else {
                    child_0->field_0.address = child_30->field_0.address;
                    child_10->field_30->field_0.address = addressOf(child_0);
                }
                child_10->field_30.address = addressOf(child_0);
            }
            else {
                child_0->field_5 = u8(child_0->field_5 | 8);
                child_70 = child_0;
            }
        }
        else {
            child_70 = child_0;
        }
        child_0 = child_70->field_0.get();
        if (!child_0) return value;
    }
}

// A6C2A0
// to be polished: plain form, because: BUG TypeError('can only concatenate str (not "NoneType") to str')
void enter_A6C2A0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    u32 &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28);
    word4 = ebp;
    ebp = (entry - 4);
    edx = memory<u32>(ebx + 8);
    word14 = esi;
    esi = 0;
    { const u32 left = edx, right = esi, result = u32(left - right); zero = result == 0; }
    word18 = edi;
    word8 = esi;
    wordC = esi;
    if (zero) goto atA6C2C5;
    if ((memory<u8>(edx + 5) & 3) == 0) goto atA6C2C5;
    ecx = arg1;
    enter(c, entry - 0x18, game::exe::fn::other::reallymarkobject, game::exe::fn::other::traversetable + 0x25);  // reallymarkobject
atA6C2C5:
    ecx = memory<u32>(ebx + 8);
    if (ecx == esi) goto atA6C373;
    if ((memory<u8>(ecx + 6) & 8) != 0) goto atA6C373;
    eax = arg1;
    edx = memory<u32>(eax + 0xC8);
    word1C = edx;
    edx = 3;
    enter(c, entry - 0x1C, game::exe::fn::script::luaT_gettm, game::exe::fn::other::traversetable + 0x4E);  // luaT_gettm
    esi = eax;
    if (esi == 0) goto atA6C373;
    if (memory<u32>(esi + 8) != 4) goto atA6C373;
    eax = memory<u32>(esi);
    eax += 0x10u;
    word1C = 0x6Bu;
    word20 = eax;
    enter(c, entry - 0x20, game::exe::fn::other::strchr, game::exe::fn::other::traversetable + 0x67);  // _strchr
    ecx = memory<u32>(esi);
    { const u32 old = eax, result = u32(0 - old); eax = result; carry = old != 0; }
    eax = carry ? 0xFFFFFFFFu : 0;
    ecx += 0x10u;
    eax = 0 - eax;
    word24 = 0x76u;
    word28 = ecx;
    word8 = eax;
    enter(c, entry - 0x28, game::exe::fn::other::strchr, game::exe::fn::other::traversetable + 0x7D);  // _strchr
    ecx = word8;
    { const u32 old = eax, result = u32(0 - old); eax = result; carry = old != 0; }
    eax = carry ? 0xFFFFFFFFu : 0;
    eax = 0 - eax;
    { const u32 result = u32(ecx); zero = result == 0; }
    wordC = eax;
    if (!zero) goto atA6C334;
    if (eax == 0) goto atA6C35A;
atA6C334:
    setLow(edx, u8(eax));
    setLow(edx, u8(edx) + u8(edx));
    setLow(edx, u8(edx) | u8(ecx));
    setLow(ecx, memory<u8>(ebx + 5));
    setLow(edx, u8(edx) + u8(edx));
    setLow(edx, u8(edx) + u8(edx));
    setLow(ecx, u8(ecx) & 0xE7u);
    setLow(edx, u8(edx) + u8(edx));
    setLow(edx, u8(edx) | u8(ecx));
    ecx = arg1;
    memory<u8>(ebx + 5) = u8(u8(edx));
    edx = memory<u32>(ecx + 0x2C);
    memory<u32>(ebx + 0x18) = edx;
    memory<u32>(ecx + 0x2C) = ebx;
    ecx = word8;
atA6C35A:
    if (ecx == 0) goto atA6C36F;
    if (eax == 0) goto atA6C373;
atA6C362:
    edi = word18;
    eax = 1;
    esi = word14;
    ebp = word4;
    c.esp = entry + 8; return;
atA6C36F:
    if (eax != 0) goto atA6C3A7;
atA6C373:
    edi = memory<u32>(ebx + 0x1C);
    if (edi == 0) goto atA6C3A7;
    esi = edi;
    esi = esi << 4;
atA6C380:
    eax = memory<u32>(ebx + 0xC);
    esi -= 0x10u;
    eax += esi;
    edi -= 1;
    if (s32(memory<u32>(eax + 8)) < 4) goto atA6C3A3;
    eax = memory<u32>(eax);
    if ((memory<u8>(eax + 5) & 3) == 0) goto atA6C3A3;
    ecx = arg1;
    edx = eax;
    enter(c, entry - 0x18, game::exe::fn::other::reallymarkobject, game::exe::fn::other::traversetable + 0x103);  // reallymarkobject
atA6C3A3:
    if (edi != 0) goto atA6C380;
atA6C3A7:
    setLow(ecx, memory<u8>(ebx + 7));
    edi = 1;
    edi = edi << (ecx & 31);
    if (edi == 0) goto atA6C428;
    eax = edi;
    eax = eax << 5;
    ebx = ebx;
atA6C3C0:
    esi = memory<u32>(ebx + 0x10);
    eax -= 0x20u;
    esi += eax;
    edi -= 1;
    { const u32 left = memory<u32>(esi + 8), right = 0, result = u32(left - right); zero = result == 0; }
    word10 = eax;
    if (!zero) goto atA6C3E3;
    if (s32(memory<u32>(esi + 0x18)) < 4) goto atA6C424;
    memory<u32>(esi + 0x18) = 0xBu;
    goto atA6C424;
atA6C3E3:
    if (word8 != 0) goto atA6C403;
    if (s32(memory<u32>(esi + 0x18)) < 4) goto atA6C403;
    edx = memory<u32>(esi + 0x10);
    if ((memory<u8>(edx + 5) & 3) == 0) goto atA6C403;
    ecx = arg1;
    enter(c, entry - 0x18, game::exe::fn::other::reallymarkobject, game::exe::fn::other::traversetable + 0x160);  // reallymarkobject
    eax = word10;
atA6C403:
    if (wordC != 0) goto atA6C424;
    if (s32(memory<u32>(esi + 8)) < 4) goto atA6C424;
    esi = memory<u32>(esi);
    if ((memory<u8>(esi + 5) & 3) == 0) goto atA6C424;
    ecx = arg1;
    edx = esi;
    enter(c, entry - 0x18, game::exe::fn::other::reallymarkobject, game::exe::fn::other::traversetable + 0x181);  // reallymarkobject
    eax = word10;
atA6C424:
    if (edi != 0) goto atA6C3C0;
atA6C428:
    if (word8 != 0) goto atA6C362;
    if (wordC != 0) goto atA6C362;
    edi = word18;
    eax = 0;
    esi = word14;
    ebp = word4;
    c.esp = entry + 8; return;
}

// A6C450
// to be polished: plain form, because: BUG AttributeError("'Node' object has no attribute 'length'")
void enter_A6C450(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    word4 = ebp;
    ebp = (entry - 4);
    if (memory<u32>(esi + 0x20) == 0) goto atA6C460;
    eax = memory<u32>(esi + 0x20);
    memory<u8>(eax + 5) = u8(memory<u8>(eax + 5) & 0xFCu);
atA6C460:
    word8 = edi;
    edi = 0;
    if (s32(memory<u32>(esi + 0x28)) <= s32(edi)) goto atA6C499;
    wordC = ebx;
    ebx = 0;
    goto atA6C470;
atA6C470:
    eax = memory<u32>(esi + 8);
    eax += ebx;
    if (s32(memory<u32>(eax + 8)) < 4) goto atA6C48D;
    eax = memory<u32>(eax);
    if ((memory<u8>(eax + 5) & 3) == 0) goto atA6C48D;
    ecx = arg1;
    edx = eax;
    enter(c, entry - 0xC, game::exe::fn::other::reallymarkobject, game::exe::fn::other::traverseproto + 0x3D);  // reallymarkobject
atA6C48D:
    edi += 1;
    ebx += 0x10u;
    if (s32(edi) < s32(memory<u32>(esi + 0x28))) goto atA6C470;
    ebx = wordC;
atA6C499:
    eax = 0;
    if (s32(memory<u32>(esi + 0x24)) <= s32(eax)) goto atA6C4BA;
atA6C4A0:
    ecx = memory<u32>(esi + 0x1C);
    if (memory<u32>(ecx + eax * 4) == 0) goto atA6C4B2;
    edx = ecx;
    ecx = memory<u32>(edx + eax * 4);
    memory<u8>(ecx + 5) = u8(memory<u8>(ecx + 5) & 0xFCu);
atA6C4B2:
    eax += 1;
    if (s32(eax) < s32(memory<u32>(esi + 0x24))) goto atA6C4A0;
atA6C4BA:
    edi = 0;
    if (s32(memory<u32>(esi + 0x34)) <= s32(edi)) goto atA6C4E7;
atA6C4C1:
    eax = memory<u32>(esi + 0x10);
    { const u32 left = memory<u32>(eax + edi * 4), right = 0, result = u32(left - right); zero = result == 0; }
    eax = eax + edi * 4;
    if (zero) goto atA6C4DF;
    eax = memory<u32>(eax);
    if ((memory<u8>(eax + 5) & 3) == 0) goto atA6C4DF;
    ecx = arg1;
    edx = eax;
    enter(c, entry - 8, game::exe::fn::other::reallymarkobject, game::exe::fn::other::traverseproto + 0x8F);  // reallymarkobject
atA6C4DF:
    edi += 1;
    if (s32(edi) < s32(memory<u32>(esi + 0x34))) goto atA6C4C1;
atA6C4E7:
    edi = 0;
    if (s32(memory<u32>(esi + 0x38)) <= s32(edi)) goto atA6C516;
    eax = 0;
atA6C4F0:
    ecx = memory<u32>(esi + 0x18);
    if (memory<u32>(eax + ecx) == 0) goto atA6C50B;
    edx = ecx;
    ecx = edx + eax;
    edx = memory<u32>(ecx);
    setLow(edx, memory<u8>(edx + 5));
    ecx = memory<u32>(ecx);
    setLow(edx, u8(edx) & 0xFCu);
    memory<u8>(ecx + 5) = u8(u8(edx));
atA6C50B:
    edi += 1;
    eax += 0xCu;
    if (s32(edi) < s32(memory<u32>(esi + 0x38))) goto atA6C4F0;
atA6C516:
    edi = word8;
    ebp = word4;
    c.esp = entry + 8; return;
}

// A6C520
// to be polished: plain form, because: BUG TypeError('can only concatenate str (not "NoneType") to str')
void enter_A6C520(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    word4 = ebp;
    ebp = (entry - 4);
    edx = memory<u32>(esi + 0xC);
    if ((memory<u8>(edx + 5) & 3) == 0) goto atA6C534;
    ecx = arg1;
    enter(c, entry - 4, game::exe::fn::other::reallymarkobject, game::exe::fn::other::traverseclosure + 0x14);  // reallymarkobject
atA6C534:
    { const u8 left = memory<u8>(esi + 6), right = 0, result = u8(left - right); zero = result == 0; }
    word8 = ebx;
    wordC = edi;
    if (zero) goto atA6C570;
    ebx = 0;
    if (memory<u8>(esi + 7) <= u8(ebx)) goto atA6C5AE;
    edi = esi + 0x18;
atA6C546:
    if (s32(memory<u32>(edi + 8)) < 4) goto atA6C55C;
    edx = memory<u32>(edi);
    if ((memory<u8>(edx + 5) & 3) == 0) goto atA6C55C;
    ecx = arg1;
    enter(c, entry - 0xC, game::exe::fn::other::reallymarkobject, game::exe::fn::other::traverseclosure + 0x3C);  // reallymarkobject
atA6C55C:
    eax = memory<u8>(esi + 7);
    ebx += 1;
    edi += 0x10u;
    if (s32(ebx) < s32(eax)) goto atA6C546;
    edi = wordC;
    ebx = word8;
    ebp = word4;
    c.esp = entry + 8; return;
atA6C570:
    edx = memory<u32>(esi + 0x10);
    if ((memory<u8>(edx + 5) & 3) == 0) goto atA6C581;
    ecx = arg1;
    enter(c, entry - 0xC, game::exe::fn::other::reallymarkobject, game::exe::fn::other::traverseclosure + 0x61);  // reallymarkobject
atA6C581:
    edi = 0;
    if (memory<u8>(esi + 7) <= 0) goto atA6C5AE;
    ebx = esi + 0x14;
atA6C590:
    edx = memory<u32>(ebx);
    if ((memory<u8>(edx + 5) & 3) == 0) goto atA6C5A0;
    ecx = arg1;
    enter(c, entry - 0xC, game::exe::fn::other::reallymarkobject, game::exe::fn::other::traverseclosure + 0x80);  // reallymarkobject
atA6C5A0:
    ecx = memory<u8>(esi + 7);
    edi += 1;
    ebx += 4;
    if (s32(edi) < s32(ecx)) goto atA6C590;
atA6C5AE:
    edi = wordC;
    ebx = word8;
    ebp = word4;
    c.esp = entry + 8; return;
}

// A6C630
// to be polished: plain form, because: BUG TypeError('can only concatenate str (not "NoneType") to str')
void enter_A6C630(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    word4 = ebp;
    ebp = (entry - 4);
    if (s32(memory<u32>(edi + 0x50)) < 4) goto atA6C64A;
    edx = memory<u32>(edi + 0x48);
    if ((memory<u8>(edx + 5) & 3) == 0) goto atA6C64A;
    ecx = arg1;
    enter(c, entry - 4, game::exe::fn::other::reallymarkobject, game::exe::fn::other::traversestack + 0x1A);  // reallymarkobject
atA6C64A:
    eax = memory<u32>(edi + 0x28);
    edx = memory<u32>(edi + 8);
    word8 = ebx;
    wordC = esi;
    esi = memory<u32>(edi + 0x14);
    { const u32 left = eax, right = esi, result = u32(left - right); carry = left < right; zero = result == 0; }
    ebx = edx;
    if (!carry && !zero) goto atA6C66F;
    goto atA6C660;
atA6C660:
    ecx = memory<u32>(eax + 8);
    if (ebx < ecx) ebx = ecx;
    eax += 0x18u;
    if (eax <= esi) goto atA6C660;
atA6C66F:
    esi = memory<u32>(edi + 0x20);
    if (esi >= edx) goto atA6C694;
atA6C676:
    if (s32(memory<u32>(esi + 8)) < 4) goto atA6C68C;
    edx = memory<u32>(esi);
    if ((memory<u8>(edx + 5) & 3) == 0) goto atA6C68C;
    ecx = arg1;
    enter(c, entry - 0xC, game::exe::fn::other::reallymarkobject, game::exe::fn::other::traversestack + 0x5C);  // reallymarkobject
atA6C68C:
    esi += 0x10u;
    if (esi < memory<u32>(edi + 8)) goto atA6C676;
atA6C694:
    if (esi > ebx) goto atA6C6AA;
    eax = 0;
    ebx = ebx;
atA6C6A0:
    memory<u32>(esi + 8) = eax;
    esi += 0x10u;
    if (esi <= ebx) goto atA6C6A0;
atA6C6AA:
    ebx -= memory<u32>(edi + 0x20);
    esi = memory<u32>(edi + 0x30);
    ebx = u32(s32(ebx) >> 4);
    if (s32(esi) > 20000) goto atA6C710;
    ecx = memory<u32>(edi + 0x14);
    ecx -= memory<u32>(edi + 0x28);
    eax = 0x2AAAAAABu;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 2);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    eax += eax;
    eax += eax;
    if (s32(eax) >= s32(esi)) goto atA6C6EF;
    if (s32(esi) <= 16) goto atA6C6EF;
    eax = esi;
    edx = u32(s32(eax) >> 31);
    eax -= edx;
    edx = eax;
    edx = u32(s32(edx) >> 1);
    ecx = edi;
    enter(c, entry - 0xC, game::exe::fn::script::luaD_reallocCI, game::exe::fn::other::traversestack + 0xBF);  // luaD_reallocCI
atA6C6EF:
    eax = memory<u32>(edi + 0x2C);
    ecx = ebx * 4;
    if (s32(ecx) >= s32(eax)) goto atA6C710;
    if (s32(eax) <= 90) goto atA6C710;
    edx = u32(s32(eax) >> 31);
    eax -= edx;
    edx = eax;
    edx = u32(s32(edx) >> 1);
    ecx = edi;
    enter(c, entry - 0xC, game::exe::fn::script::luaD_reallocstack, game::exe::fn::other::traversestack + 0xE0);  // luaD_reallocstack
atA6C710:
    esi = wordC;
    ebx = word8;
    ebp = word4;
    c.esp = entry + 8; return;
}

// A6C720
// to be polished: plain form, because: BUG TypeError('can only concatenate str (not "NoneType") to str')
void enter_A6C720(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    word4 = esi;
    esi = memory<u32>(eax + 0x24);
    ecx = memory<u8>(esi + 4);
    memory<u8>(esi + 5) = u8(memory<u8>(esi + 5) | 4);
    ecx += u32(-5);
    if (ecx > 4) goto atA6C7F2;
    switch (ecx) {
    case 0: goto atA6C73F;
    case 1: goto atA6C76D;
    case 2: goto atA6C7F2;
    case 3: goto atA6C794;
    case 4: goto atA6C7C5;
    default: x32::trap(c, game::exe::fn::other::propagatemark + 0x18); return;
    }
atA6C73F:
    ecx = memory<u32>(esi + 0x18);
    word8 = ebx;
    wordC = eax;
    ebx = esi;
    memory<u32>(eax + 0x24) = ecx;
    enter(c, entry - 0xC, game::exe::fn::other::traversetable, game::exe::fn::other::propagatemark + 0x2E);  // traversetable
    { const u32 result = u32(eax); zero = result == 0; }
    ebx = word8;
    if (zero) goto atA6C757;
    memory<u8>(esi + 5) = u8(memory<u8>(esi + 5) & 0xFBu);
atA6C757:
    setLow(ecx, memory<u8>(esi + 7));
    eax = memory<u32>(esi + 0x1C);
    edx = 1;
    edx = edx << (ecx & 31);
    esi = word4;
    eax = eax + edx * 2 + 2;
    eax = eax << 4;
    c.esp = entry + 4; return;
atA6C76D:
    ecx = memory<u32>(esi + 8);
    word8 = eax;
    memory<u32>(eax + 0x24) = ecx;
    enter(c, entry - 8, game::exe::fn::other::traverseclosure, game::exe::fn::other::propagatemark + 0x59);  // traverseclosure
    { const u8 left = memory<u8>(esi + 6), right = 0, result = u8(left - right); zero = result == 0; }
    eax = memory<u8>(esi + 7);
    if (zero) goto atA6C78B;
    eax = eax << 4;
    eax += 0x18u;
    esi = word4;
    c.esp = entry + 4; return;
atA6C78B:
    eax = eax * 4 + 0x14;
    esi = word4;
    c.esp = entry + 4; return;
atA6C794:
    edx = memory<u32>(esi + 0x6C);
    ecx = memory<u32>(eax + 0x28);
    word8 = edi;
    memory<u32>(eax + 0x24) = edx;
    memory<u32>(esi + 0x6C) = ecx;
    memory<u32>(eax + 0x28) = esi;
    memory<u8>(esi + 5) = u8(memory<u8>(esi + 5) & 0xFBu);
    wordC = eax;
    edi = esi;
    enter(c, entry - 0xC, game::exe::fn::other::traversestack, game::exe::fn::other::propagatemark + 0x90);  // traversestack
    eax = memory<u32>(esi + 0x30);
    eax += 5;
    edx = eax + eax * 2;
    eax = memory<u32>(esi + 0x2C);
    eax = eax << 4;
    edi = word8;
    eax = eax + edx * 8;
    esi = word4;
    c.esp = entry + 4; return;
atA6C7C5:
    ecx = memory<u32>(esi + 0x44);
    word8 = eax;
    memory<u32>(eax + 0x24) = ecx;
    enter(c, entry - 8, game::exe::fn::other::traverseproto, game::exe::fn::other::propagatemark + 0xB1);  // traverseproto
    eax = memory<u32>(esi + 0x38);
    edx = eax + eax * 2;
    eax = memory<u32>(esi + 0x28);
    eax = edx + eax * 4;
    eax += memory<u32>(esi + 0x34);
    eax += memory<u32>(esi + 0x30);
    eax += memory<u32>(esi + 0x2C);
    eax += memory<u32>(esi + 0x24);
    esi = word4;
    eax = eax * 4 + 0x4C;
    c.esp = entry + 4; return;
atA6C7F2:
    eax = 0;
    esi = word4;
    c.esp = entry + 4; return;
}

// A6C870
// to polish: block left with break
void cleartable(Object_47* child_182) {
    Object_48* child_0{};
    u32 value_5{};
    s32 value2{};
    s32 value_18{};
    Object_51* object2{};
    Object_49* object{};
    Object_52* child_10{};
    Object_50* child_C{};
    bool leave{};
    u32 value_52{};
    Object_53* child_02{};
    s32 value_8{};
    while (child_182) {
        s32 value_1C = child_182->field_1C;
        if (child_182->field_5 & 0x10u && value_1C != 0) {
            s32 value = value_1C * 16;
            do {
                child_C = child_182->field_C.get();
                value -= 16;
                value2 = at<s32>(child_C, value + 8);
                object = as<Object_49>(&child_C->items_0[value]);
                --value_1C;
                if (value2 >= 4) {
                    if (value2 == 4) {
                        child_0 = object->field_0.get();
                        child_0->field_5 = u8(child_0->field_5 & 0xFCu);
                    }
                    else {
                        value_5 = object->field_0->field_5;
                        if (value_5 & 3 || (value2 == 7 && value_5 & 8)) object->field_8 = 0;
                    }
                }
            } while (value_1C != 0);
        }
        s32 value3 = 1u << s32(child_182->field_7 & 0x1Fu);
        s32 value4 = value3 * 32;
        while (value3 != 0) {
            value4 -= 32;
            object2 = pointer<Object_51>(child_182->field_10 + value4);
            --value3;
            if (object2->field_8 != 0) {
                leave = false;
                do {
                    value_18 = object2->field_18;
                    if (value_18 >= 4) {
                        child_10 = object2->field_10.get();
                        if (value_18 == 4) {
                            child_10->field_5 = u8(child_10->field_5 & 0xFCu);
                        }
                        else if (child_10->field_5 & 3) break;
                    }
                    value_8 = object2->field_8;
                    if (value_8 < 4) {
                        leave = true;
                        break;
                    }
                    if (value_8 == 4) {
                        child_02 = object2->field_0.get();
                        child_02->field_5 = u8(child_02->field_5 & 0xFCu);
                        leave = true;
                        break;
                    }
                    value_52 = object2->field_0->field_5;
                    if (!(value_52 & 3) && (value_8 != 7 || !(value_52 & 8))) {
                        leave = true;
                        break;
                    }
                } while (false);
                if (!leave) {
                    object2->field_8 = 0;
                    if (object2->field_18 >= 4) object2->field_18 = 11;
                }
            }
        }
        child_182 = child_182->field_18.get();
    }
}

// A6C960
void freeobj(Object_39* self, Object_40* object) {
    const s32 value = object->field_4 - 4;
    switch (value) {
    case 0: {
        auto* child_10 = self->field_10.get();
        --child_10->field_4;
        exe::luaM_realloc(self, object->field_C + 17, 0);
        return;
    }
    case 1: {
        if (object->field_10.get() != pointer<Object_54>(game::exe::var::rdata::rdata_D586A8)) exe::luaM_realloc(self, (1u << s32(object->field_7 & 0x1Fu)) * 32, 0);
        exe::luaM_realloc(self, object->field_1C * 16, 0);
        exe::luaM_realloc(self, 32, 0);
        return;
    }
    case 2: {
        const u32 value_7 = object->field_7;
        if (object->field_6 == 0) {
            exe::luaM_realloc(self, value_7 * 4 + 20, 0);
            return;
        }
        exe::luaM_realloc(self, value_7 * 16 + 24, 0);
        return;
    }
    case 3: {
        exe::luaM_realloc(self, advance(object->field_10.get(), 24), 0);
        return;
    }
    case 4: {
        exe::luaF_close(object, object->field_20);
        exe::luaM_realloc(self, object->field_30 * 24, 0);
        exe::luaM_realloc(self, object->field_2C * 16, 0);
        exe::luaM_realloc(self, 120, 0);
        return;
    }
    case 5: {
        exe::luaM_realloc(self, object->field_2C * 4, 0);
        exe::luaM_realloc(self, object->field_34 * 4, 0);
        exe::luaM_realloc(self, object->field_28 * 16, 0);
        exe::luaM_realloc(self, object->field_30 * 4, 0);
        exe::luaM_realloc(self, object->field_38 * 12, 0);
        exe::luaM_realloc(self, object->field_24 * 4, 0);
        exe::luaM_realloc(self, 76, 0);
        return;
    }
    case 6: {
        auto* p = &object->field_10;
        if (object->field_8.get() != p) {
            object->field_14->field_10.address = (*p).address;
            (*p)->field_14.address = object->field_14.address;
        }
        exe::luaM_realloc(self, 32, 0);
        return;
    }
    default: {
        return;
    }
    }
}

// A6C9D0
Object_40* sweeplist(Object_39* self, Object_40* object, s32 arg1) {
    auto* child_10 = self->field_10.get();
    auto* child_0 = object->field_0.get();
    const u32 value = child_10->field_14 ^ 3;
    if (child_0) {
        for (;;) {
            const s32 value2 = arg1 - 1;
            if (arg1 == 0) break;
            if (child_0->field_4 == 8) exe::sweeplist(self, advance(child_0, 104), -3);
            const u32 value_5 = child_0->field_5;
            if (!(value & (u8(value_5) ^ 3))) {
                object->field_0.address = child_0->field_0.address;
                if (child_0 == child_10->field_1C.get()) child_10->field_1C.address = child_0->field_0.address;
                exe::freeobj(self, child_0);
            }
            else {
                child_0->field_5 = u8((child_10->field_14 & 3) | (value_5 & 0xF8u));
                object = child_0;
            }
            child_0 = object->field_0.get();
            if (!child_0) break;
            arg1 = value2;
        }
    }
    return object;
}

// A6CA60
void checkSizes(Object_21* object) {
    auto* child_10 = object->field_10.get();
    const s32 value_8 = child_10->field_8;
    if (child_10->field_4 < u32(value_8 + s32((value_8 >> 31) & 3) >> 2) && value_8 > 64) {
        exe::function_A6FBB0(object, value_8 - (value_8 >> 31) >> 1);
    }
    const u32 value_3C = child_10->field_3C;
    if (value_3C <= 64u) return;
    const u32 value = value_3C >> 1;
    if (value + 1 > u32(-3)) {
        const s32 toobig = addressOf(exe::luaM_toobig(object));
        child_10->field_3C = value;
        child_10->field_34 = toobig;
        return;
    }
    const s32 result = addressOf(exe::luaM_realloc(object, value_3C, value));
    child_10->field_3C = value;
    child_10->field_34 = result;
}

// A6CAD0
void GCTM(Object_23* object) {
    auto* child_10 = object->field_10.get();
    auto* child_30 = child_10->field_30.get();
    auto* child_0 = child_30->field_0.get();
    if (child_0 == child_30) {
        child_10->field_30.address = 0;
    }
    else {
        child_30->field_0.address = child_0->field_0.address;
    }
    child_0->field_0.address = (*child_10->field_70.get()).address;
    (*child_10->field_70.get()).address = addressOf(child_0);
    auto* child_8 = child_0->field_8.get();
    const s32 value = (child_10->field_14 & 3) | (child_0->field_5 & 0xF8u);
    child_0->field_5 = u8(value);
    if (child_8 && !(at<u8>(child_8, 6) & 4)) {
        auto* gettm = exe::luaT_gettm(child_8, 2, object->field_10->field_C4);
        if (gettm) {
            const s32 value_37 = object->field_37;
            const s32 value_40 = child_10->field_40;
            object->field_37 = 0;
            child_10->field_40 = child_10->field_44 * 2;
            auto* child_82 = object->field_8.get();
            child_82->field_0 = gettm->field_0;
            child_82->field_4 = gettm->field_4;
            child_82->field_8 = gettm->field_8;
            auto* object2 = &object->field_8->field_10;
            object2->field_0.address = addressOf(child_0);
            object2->field_8 = 7;
            object->field_8.address = addressOf(advance(object->field_8.get(), 32));
            exe::function_A69580(object, advance(object->field_8.get(), -32), 0);
            object->field_37 = u8(u32(u8(value_37) * 0x1000000) >> 24);
            child_10->field_40 = value_40;
        }
    }
}

// A6D250
// to be polished: plain form, because: BUG AttributeError("'Node' object has no attribute 'length'")
void enter_A6D250(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10);
    word4 = ebp;
    ebp = (entry - 4);
    eax = arg1;
    word8 = ebx;
    setLow(ebx, memory<u8>(esi + 0x36));
    { const u8 left = u8(ebx), right = 4, result = u8(left - right); carry = left < right; zero = result == 0; }
    wordC = edi;
    edi = memory<u32>(esi + 0x18);
    memory<u32>(esi + 0x18) = eax;
    if (carry || zero) goto atA6D280;
    if (memory<u32>(esi + 0x3C) != 0) goto atA6D280;
    ecx = memory<u32>(esi + 0x38);
    memory<u32>(esi + 0x3C) = ecx;
    word10 = 0xFFFFFFFFu;
    edx = 3;
    ecx = esi;
    enter(c, entry - 0x10, game::exe::fn::script::luaD_callhook, game::exe::fn::other::traceexec + 0x30);  // luaD_callhook
atA6D280:
    if ((u8(ebx) & 4) == 0) goto atA6D2D7;
    edx = memory<u32>(esi + 0x14);
    eax = memory<u32>(edx + 4);
    ecx = memory<u32>(eax);
    ecx = memory<u32>(ecx + 0x10);
    edx = memory<u32>(ecx + 0xC);
    eax = arg1;
    ecx = memory<u32>(ecx + 0x14);
    eax -= edx;
    eax = u32(s32(eax) >> 2);
    eax -= 1;
    if (ecx == 0) goto atA6D2AA;
    ebx = memory<u32>(ecx + eax * 4);
    goto atA6D2AC;
atA6D2AA:
    ebx = 0;
atA6D2AC:
    if (eax == 0) goto atA6D2CA;
    if (arg1 <= edi) goto atA6D2CA;
    if (ecx == 0) goto atA6D2C4;
    edi -= edx;
    edi = u32(s32(edi) >> 2);
    ecx = memory<u32>(ecx + edi * 4 - 4);
    goto atA6D2C6;
atA6D2C4:
    ecx = 0;
atA6D2C6:
    if (ebx == ecx) goto atA6D2D7;
atA6D2CA:
    word10 = ebx;
    edx = 2;
    ecx = esi;
    enter(c, entry - 0x10, game::exe::fn::script::luaD_callhook, game::exe::fn::other::traceexec + 0x87);  // luaD_callhook
atA6D2D7:
    edi = wordC;
    ebx = word8;
    ebp = word4;
    c.esp = entry + 8; return;
}

// A6F3E0
s32 luaH_free(s32 value, Object_56* object) {
    if (object->field_10 != game::exe::var::rdata::rdata_D586A8) exe::luaM_realloc(value, (1u << s32(object->field_7 & 0x1Fu)) * 32, 0);
    exe::luaM_realloc(value, object->field_1C * 16, 0);
    return addressOf(exe::luaM_realloc(value, 32, 0));
}

// A6FB70
Object_18* luaH_setstr(Object_13* self, s32 extra, s32 arg1) {
    auto* getstr = exe::luaH_getstr(extra, arg1);
    if (getstr != pointer<Object_18>(game::exe::var::rdata::rdata_D583A0)) return getstr;
    struct { Object_20 part; u8 rest[4]; } local_{};
    Object_20& local = local_.part;
    local.field_0 = arg1;
    local.field_8 = 4;
    auto* newkey = exe::newkey(self, extra, &local);
    return newkey;
}

// A70A10
s32 luaM_realloc(Object_29* self, s32 arg1, s32 arg2) {
    auto* child_10 = self->field_10.get();
    const s32 result = call<s32>(u32(child_10->field_C), child_10->field_10, {arg1, arg2});
    if (result == 0 && arg2 != 0) exe::function_A69330(self, result + 4);
    child_10->field_44 = child_10->field_44 + arg2 - arg1;
    return result;
}

// ---- functions whose arguments come in registers
void enter_A67230(Cpu& c) { enterPrivate(c, 0, [&] { return index2adr(incoming<Object_31*>(c.ecx), incoming<s32>(c.eax)); }); }
void enter_A68E40(Cpu& c) { enterPrivate(c, 1, [&] { return adjust_varargs(incoming<Object_12*>(c.ecx), incoming<Object_13*>(c.esi), incomingArgument<s32>(c, 0)); }); }
void enter_A6C870(Cpu& c) { enterPrivate(c, 0, [&] { return cleartable(incoming<Object_47*>(c.eax)); }); }
void enter_A6CA60(Cpu& c) { enterPrivate(c, 0, [&] { return checkSizes(incoming<Object_21*>(c.ebx)); }); }
void enter_A6CAD0(Cpu& c) { enterPrivate(c, 0, [&] { return GCTM(incoming<Object_23*>(c.esi)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_Float_ClampByPointer), "lanec_script", "Float_ClampByPointer", GAME_REGISTERS(Float_ClampByPointer)},
    {EXE_ROW(fn::effect::keepEffect), "lanec_script", "RetainedReference_Assign", GAME_MEMBER(RetainedReference_Assign)},
    {s32(game::exe::fn::other::index2adr), "lanec_script", "index2adr", enter_A67230},
    {s32(game::exe::fn::script::luaD_reallocCI), "lanec_script", "luaD_reallocCI", enter_A68CD0},
    {s32(game::exe::fn::script::luaD_callhook), "lanec_script", "luaD_callhook", enter_A68D70},
    {s32(game::exe::fn::other::adjust_varargs), "lanec_script", "adjust_varargs", enter_A68E40},
    {s32(game::exe::fn::other::tryfuncTM), "lanec_script", "tryfuncTM", enter_A68F80},
    {EXE_ROW(fn::script::luaD_poscall), "lanec_script", "luaD_poscall", GAME_REGISTERS(luaD_poscall)},
    {s32(game::exe::fn::other::reallymarkobject), "lanec_script", "reallymarkobject", enter_A6C0F0},
    {EXE_ROW(fn::script::luaC_separateudata), "lanec_script", "luaC_separateudata", GAME_REGISTERS(luaC_separateudata)},
    {s32(game::exe::fn::other::traversetable), "lanec_script", "traversetable", enter_A6C2A0},
    {s32(game::exe::fn::other::traverseproto), "lanec_script", "traverseproto", enter_A6C450},
    {s32(game::exe::fn::other::traverseclosure), "lanec_script", "traverseclosure", enter_A6C520},
    {s32(game::exe::fn::other::traversestack), "lanec_script", "traversestack", enter_A6C630},
    {s32(game::exe::fn::other::propagatemark), "lanec_script", "propagatemark", enter_A6C720},
    {s32(game::exe::fn::other::cleartable), "lanec_script", "cleartable", enter_A6C870},
    {EXE_ROW(fn::other::freeobj), "lanec_script", "freeobj", GAME_REGISTERS(freeobj)},
    {EXE_ROW(fn::other::sweeplist), "lanec_script", "sweeplist", GAME_REGISTERS(sweeplist)},
    {s32(game::exe::fn::other::checkSizes), "lanec_script", "checkSizes", enter_A6CA60},
    {s32(game::exe::fn::other::GCTM), "lanec_script", "GCTM", enter_A6CAD0},
    {s32(game::exe::fn::other::traceexec), "lanec_script", "traceexec", enter_A6D250},
    {EXE_ROW(fn::script::luaH_free), "lanec_script", "luaH_free", GAME_REGISTERS(luaH_free)},
    {EXE_ROW(fn::script::luaH_setstr), "lanec_script", "luaH_setstr", GAME_REGISTERS(luaH_setstr)},
    {EXE_ROW(fn::script::luaM_realloc), "lanec_script", "luaM_realloc", GAME_MEMBER(luaM_realloc)},
};
extern "C" const x32::Fn k3a_004845D0 = GAME_MEMBER(RetainedReference_Assign); extern "C" void k3_004845D0(x32::Cpu& c) { k3a_004845D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A69080 = GAME_REGISTERS(luaD_poscall); extern "C" void k3_00A69080(x32::Cpu& c) { k3a_00A69080(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A6C1F0 = GAME_REGISTERS(luaC_separateudata); extern "C" void k3_00A6C1F0(x32::Cpu& c) { k3a_00A6C1F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A6C9D0 = GAME_REGISTERS(sweeplist); extern "C" void k3_00A6C9D0(x32::Cpu& c) { k3a_00A6C9D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A6FB70 = GAME_REGISTERS(luaH_setstr); extern "C" void k3_00A6FB70(x32::Cpu& c) { k3a_00A6FB70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A70A10 = GAME_MEMBER(luaM_realloc); extern "C" void k3_00A70A10(x32::Cpu& c) { k3a_00A70A10(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00A68CD0 = &::game::xscript4155b0::enter_A68CD0; extern "C" void k3_00A68CD0(x32::Cpu& c) { k3a_00A68CD0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A68D70 = &::game::xscript4155b0::enter_A68D70; extern "C" void k3_00A68D70(x32::Cpu& c) { k3a_00A68D70(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00A6C0F0 = &::game::xscript4155b0::enter_A6C0F0; extern "C" void k3_00A6C0F0(x32::Cpu& c) { k3a_00A6C0F0(c); }   // K3 direct target (batch 6: adapter of this module)
