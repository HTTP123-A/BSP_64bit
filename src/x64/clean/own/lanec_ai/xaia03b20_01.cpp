// xaia03b20_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xaia03b20_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xaia03b20 {
namespace {
// A03B20
Object_2* function_A03B20(Object_1* self, Object_2* out, u32* key) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_15 == 0) {
        const u32 key2 = *key;
        do {
            if (child_42->field_C >= key2) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_15 == 0);
    }
    auto* child_43 = self->field_4.get();
    Object_3 local{};
    local.field_4.address = addressOf(child_4);
    local.field_0.address = addressOf(self);
    Object_3 local2{};
    Object_3* object{};
    if (child_4 != child_43 && *key >= child_4->field_C) {
        object = &local;
    }
    else {
        local2.field_0.address = addressOf(self);
        local2.field_4.address = addressOf(child_43);
        object = &local2;
    }
    auto* child_44 = object->field_4.get();
    out->field_0.address = object->field_0.address;
    out->field_4.address = addressOf(child_44);
    return out;
}

// A03D60
s32 function_A03D60(Object_5* self, s32 arg1, u32 arg2, void* to) {
    exe::function_A018C0(arg1, arg2, to, self, to, addressOf(self) & 0xFFFFFF00u);
    return arg1 + s32(arg2 * 120);
}

// A03DA0
s32 function_A03DA0(Object_6* self, s32 arg1, u32 arg2, void* to) {
    exe::function_A018F0(arg1, arg2, to, self, to, addressOf(self) & 0xFFFFFF00u);
    return arg1 + s32(arg2 * 120);
}

// A03FB0
s32 function_A03FB0(s32 value, s32 extra) {
    s32 value2 = extra - value;
    const s32 value3 = value2 / 120;
    const s32 value4 = value3;
    if (value4 <= 1) return value4;
    for (;;) {
        exe::function_A01F30(value, extra, 0);
        value2 -= 120;
        const s32 value5 = value2 / 120;
        const s32 value6 = value5;
        extra -= 120;
        if (value6 <= 1) return value6;
    }
}

// A04000
s32 function_A04000(s32 value, s32 extra) {
    s32 value2 = extra - value;
    const s32 value3 = value2 / 120;
    const s32 value4 = value3;
    if (value4 <= 1) return value4;
    for (;;) {
        exe::function_A01FA0(value, extra, 0);
        value2 -= 120;
        const s32 value5 = value2 / 120;
        const s32 value6 = value5;
        extra -= 120;
        if (value6 <= 1) return value6;
    }
}

// A04050
// to polish: block left with break
AiDebug* AiDebug_DescribeClass(AiDebug* self, Ai* ai, VehicleClass* vehicleClass) {
    String string{};
    AiDebug aiDebug{};
    String string3{};
    u32 value{};
    String* concat{};
    char* characters{};
    do {
        if (vehicleClass) {
            auto* record = exe::class_loadout_record(ai, vehicleClass);
            auto* resolveAndActivate = exe::DeviceClass_ResolveAndActivate(record->field_4->field_8->deviceClass_4, 0);
            if (resolveAndActivate) {
                exe::NativeString_Assign(&string, resolveAndActivate->field_54);
                concat = exe::NativeString_Concat(exe::NativeString_Assign(&string3, kText_x), &aiDebug, &string);
                characters = string.characters.get();
                value = 7u;
                break;
            }
        }
        string.length = 0;
        string.characters.address = 0;
        value = 8u;
        concat = &string;
        characters = nullptr;
    } while (false);
    String string2{};
    exe::NativeString_Concat(exe::NativeString_Assign(&string2, ai->field_54), self, concat);
    auto* characters2 = string2.characters.get();
    u32 value2 = u8(value | 0x10u);
    if (characters2) {
        char* p = pointer<char>(string2.length + 1);
        auto* singleton = exe::SizedStoragePool_GetSingleton(p);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters2, p, 1);
    }
    if (value2 & 8) {
        value2 &= 0xF7u;
        if (characters) {
            char* p2 = pointer<char>(string.length + 1);
            auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters, p2, 1);
        }
    }
    if (value2 & 4) {
        auto* sizedStoragePool_4 = aiDebug.sizedStoragePool_4.get();
        value2 &= 0xFBu;
        if (sizedStoragePool_4) {
            char* p3 = pointer<char>(aiDebug.field_0 + 1);
            auto* singleton3 = exe::SizedStoragePool_GetSingleton(sizedStoragePool_4);
            exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, sizedStoragePool_4, p3, 1);
        }
    }
    if (value2 & 2) {
        auto* characters3 = string3.characters.get();
        value2 &= 0xFDu;
        if (characters3) {
            char* p4 = pointer<char>(string3.length + 1);
            auto* singleton4 = exe::SizedStoragePool_GetSingleton(characters3);
            exe::SizedStoragePool_ReturnBlock(singleton4, singleton4, characters3, p4, 1);
        }
    }
    if (value2 & 1) string.destroy();
    return self;
}

// A04A10
void function_A04A10(s32 value, s32 extra, s32 arg1) {
    const s32 value2 = extra - value;
    const s32 value3 = value2 / 120;
    s32 value4 = value3;
    Object_15 local{};
    if (value4 <= 32) {
        if (value4 <= 1) return;
    }
    else {
        bool leave = false;
        do {
            if (arg1 <= 0) {
                leave = true;
                break;
            }
            exe::function_A02730(&local, value, extra);
            const s32 value5 = arg1 - (arg1 >> 31) >> 1;
            arg1 = value5 + (value5 - (value5 >> 31) >> 1);
            const s32 value6 = extra - local.field_4;
            const s32 value7 = value6 / 120;
            const s32 value8 = local.field_0 - value;
            const s32 value9 = value8 / 120;
            if (value9 >= value7) {
                exe::function_A04A10(local.field_4, extra, arg1);
                extra = local.field_0;
            }
            else {
                exe::function_A04A10(value, local.field_0, arg1);
                value = local.field_4;
            }
            const s32 value10 = extra - value;
            const s32 value11 = value10 / 120;
            value4 = value11;
        } while (value4 > 32);
        if (!leave) {
            if (value4 <= 1) return;
        }
        else {
            if (value4 > 32) {
                const s32 value12 = extra - value;
                const s32 value13 = value12 / 120;
                if (value13 > 1) exe::function_A01B30(value, extra, 0, 0);
                exe::function_A03FB0(value, extra);
                return;
            }
            if (value4 <= 1) return;
        }
    }
    exe::function_A01BB0(value, extra, 0);
}

// A04B40
s32 function_A04B40(s32 value, s32 extra, s32 arg1) {
    const s32 value2 = extra - value;
    const s32 value3 = value2 / 120;
    s32 value4 = value3;
    Object_16 local{};
    if (value4 <= 32) {
        if (value4 <= 1) return value4;
    }
    else {
        bool leave = false;
        do {
            if (arg1 <= 0) {
                leave = true;
                break;
            }
            exe::function_A02D90(&local, value, extra);
            const s32 value5 = arg1 - (arg1 >> 31) >> 1;
            arg1 = value5 + (value5 - (value5 >> 31) >> 1);
            const s32 value6 = extra - local.field_4;
            const s32 value7 = value6 / 120;
            const s32 value8 = local.field_0 - value;
            const s32 value9 = value8 / 120;
            if (value9 >= value7) {
                exe::function_A04B40(local.field_4, extra, arg1);
                extra = local.field_0;
            }
            else {
                exe::function_A04B40(value, local.field_0, arg1);
                value = local.field_4;
            }
            const s32 value10 = extra - value;
            const s32 value11 = value10 / 120;
            value4 = value11;
        } while (value4 > 32);
        if (!leave) {
            if (value4 <= 1) return value4;
        }
        else {
            if (value4 > 32) {
                const s32 value12 = extra - value;
                const s32 value13 = value12 / 120;
                if (value13 > 1) exe::function_A01D20(value, extra, 0, 0);
                return exe::function_A04000(value, extra);
            }
            if (value4 <= 1) return value4;
        }
    }
    const s32 result = exe::function_A01DA0(value, extra, 0);
    return result;
}

// A05560
bool STL_Vector120_AllocateStorage_A05560(Object_17* self, Bad_alloc_std* bad_alloc_std) {
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    if (!bad_alloc_std) return false;
    if (bad_alloc_std > pointer<Bad_alloc_std>(0x2222222)) exe::function_A05300();
    const s32 result = exe::function_9FF4F0(bad_alloc_std);
    self->field_4 = result;
    self->field_8 = result;
    self->field_C = result + s32(addressOf(bad_alloc_std)) * 120;
    return true;
}

// A055B0
bool STL_Vector120_AllocateStorage_A055B0(Object_19* self, Bad_alloc_std* bad_alloc_std) {
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    if (!bad_alloc_std) return false;
    if (bad_alloc_std > pointer<Bad_alloc_std>(0x2222222)) exe::function_A05370();
    const s32 result = exe::function_9FF550(bad_alloc_std);
    self->field_4 = result;
    self->field_8 = result;
    self->field_C = result + s32(addressOf(bad_alloc_std)) * 120;
    return true;
}

// A05798
// to be polished: plain form, because: esp from ebp
void enter_A05798(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool carry = false;
    edx = memory<u32>(ebp + 0x14);
    push(c, edx);
    enter(c, esp, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_A05798 + 0x9);  // _free
    esp += 4;
    push(c, 0);
    push(c, 0);
    enter(c, esp, game::exe::fn::other::fn_BF6885, game::exe::fn::shared::fn_A057A4 + 0x9);
    eax = memory<u32>(esi + 8);
    ebx = memory<u32>(ebp + 0xC);
    ecx = eax;
    ecx -= ebx;
    ecx = u32(s32(ecx) >> 5);
    { const u32 left = ecx, right = edi, result = u32(left - right); carry = left < right; }
    memory<u32>(ebp + 0x10) = eax;
    if (!carry) goto atA05821;
    ecx = edi;
    ecx = ecx << 5;
    memory<u32>(ebp + 0x14) = ecx;
    ecx += ebx;
    push(c, ecx);
    push(c, eax);
    push(c, ebx);
    ecx = esi;
    enter(c, esp, game::exe::fn::other::fn_A04450, game::exe::fn::shared::fn_A057A4 + 0x31);
    eax = memory<u32>(esi + 8);
    ecx = eax;
    ecx -= ebx;
    ecx = u32(s32(ecx) >> 5);
    edx = ebp - 0x30;
    push(c, edx);
    edi -= ecx;
    push(c, edi);
    push(c, eax);
    ecx = esi;
    memory<u32>(ebp - 4) = 2;
    enter(c, esp, game::exe::fn::AI::fn_A03CF0, game::exe::fn::shared::fn_A057A4 + 0x51);
    eax = memory<u32>(ebp + 0x14);
    memory<u32>(esi + 8) += eax;
    esi = memory<u32>(esi + 8);
    edx = ebp - 0x30;
    push(c, edx);
    esi -= eax;
    push(c, esi);
    push(c, ebx);
    enter(c, esp, game::exe::fn::AI::fn_A00810, game::exe::fn::shared::fn_A057A4 + 0x67);
    esp += 0xCu;
    ecx = memory<u32>(ebp - 0xC);
    memory<u32>(x32::g_fs) = ecx;
    edi = pop(c);
    esi = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 0x14; return;
atA05821:
    edi = edi << 5;
    ecx = edi;
    push(c, eax);
    edi = eax;
    edi -= ecx;
    push(c, eax);
    memory<u32>(ebp + 0x14) = ecx;
    push(c, edi);
    ecx = esi;
    enter(c, esp, game::exe::fn::other::fn_A04450, game::exe::fn::shared::fn_A057A4 + 0x93);
    memory<u32>(esi + 8) = eax;
    eax = memory<u32>(ebp + 0x10);
    push(c, eax);
    push(c, edi);
    push(c, ebx);
    enter(c, esp, game::exe::fn::AI::fn_A03EA0, game::exe::fn::shared::fn_A057A4 + 0xA1);
    edx = memory<u32>(ebp + 0x14);
    ecx = ebp - 0x30;
    push(c, ecx);
    edx += ebx;
    push(c, edx);
    push(c, ebx);
    enter(c, esp, game::exe::fn::AI::fn_A00810, game::exe::fn::shared::fn_A057A4 + 0xB1);
    esp += 0x18u;
    ecx = memory<u32>(ebp - 0xC);
    edi = pop(c);
    esi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 0x14; return;
}

// A057A4
// to be polished: plain form, because: esp from ebp
void enter_A057A4(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool carry = false;
    push(c, 0);
    push(c, 0);
    enter(c, esp, game::exe::fn::other::fn_BF6885, game::exe::fn::shared::fn_A057A4 + 0x9);
    eax = memory<u32>(esi + 8);
    ebx = memory<u32>(ebp + 0xC);
    ecx = eax;
    ecx -= ebx;
    ecx = u32(s32(ecx) >> 5);
    { const u32 left = ecx, right = edi, result = u32(left - right); carry = left < right; }
    memory<u32>(ebp + 0x10) = eax;
    if (!carry) goto atA05821;
    ecx = edi;
    ecx = ecx << 5;
    memory<u32>(ebp + 0x14) = ecx;
    ecx += ebx;
    push(c, ecx);
    push(c, eax);
    push(c, ebx);
    ecx = esi;
    enter(c, esp, game::exe::fn::other::fn_A04450, game::exe::fn::shared::fn_A057A4 + 0x31);
    eax = memory<u32>(esi + 8);
    ecx = eax;
    ecx -= ebx;
    ecx = u32(s32(ecx) >> 5);
    edx = ebp - 0x30;
    push(c, edx);
    edi -= ecx;
    push(c, edi);
    push(c, eax);
    ecx = esi;
    memory<u32>(ebp - 4) = 2;
    enter(c, esp, game::exe::fn::AI::fn_A03CF0, game::exe::fn::shared::fn_A057A4 + 0x51);
    eax = memory<u32>(ebp + 0x14);
    memory<u32>(esi + 8) += eax;
    esi = memory<u32>(esi + 8);
    edx = ebp - 0x30;
    push(c, edx);
    esi -= eax;
    push(c, esi);
    push(c, ebx);
    enter(c, esp, game::exe::fn::AI::fn_A00810, game::exe::fn::shared::fn_A057A4 + 0x67);
    esp += 0xCu;
    ecx = memory<u32>(ebp - 0xC);
    memory<u32>(x32::g_fs) = ecx;
    edi = pop(c);
    esi = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 0x14; return;
atA05821:
    edi = edi << 5;
    ecx = edi;
    push(c, eax);
    edi = eax;
    edi -= ecx;
    push(c, eax);
    memory<u32>(ebp + 0x14) = ecx;
    push(c, edi);
    ecx = esi;
    enter(c, esp, game::exe::fn::other::fn_A04450, game::exe::fn::shared::fn_A057A4 + 0x93);
    memory<u32>(esi + 8) = eax;
    eax = memory<u32>(ebp + 0x10);
    push(c, eax);
    push(c, edi);
    push(c, ebx);
    enter(c, esp, game::exe::fn::AI::fn_A03EA0, game::exe::fn::shared::fn_A057A4 + 0xA1);
    edx = memory<u32>(ebp + 0x14);
    ecx = ebp - 0x30;
    push(c, ecx);
    edx += ebx;
    push(c, edx);
    push(c, ebx);
    enter(c, esp, game::exe::fn::AI::fn_A00810, game::exe::fn::shared::fn_A057A4 + 0xB1);
    esp += 0x18u;
    ecx = memory<u32>(ebp - 0xC);
    edi = pop(c);
    esi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 0x14; return;
}

// A05C40
void function_A05C40(Object_5* self, u32, s32 arg2, u32 arg3, void* to) {
    const s32 value_4 = self->field_4;
    u32 local[31]{};
    std::memcpy(local, to, 120u);
    u32 value{};
    if (value_4 == 0) {
        value = 0u;
    }
    else {
        const s32 value2 = self->field_C - value_4;
        const u32 value3 = value2 / 120;
        value = value3;
    }
    if (arg3 == 0u) return;
    s32 value_42 = self->field_4;
    if (value_42 != 0) {
        const s32 value4 = self->field_8 - value_42;
        const s32 value5 = value4 / 120;
        value_42 = value5;
    }
    if (u32(s32(maxItems(120)) - value_42) < arg3) exe::function_A05300();
    s32 value_43 = self->field_4;
    if (value_43 != 0) {
        const s32 value6 = self->field_8 - value_43;
        const s32 value7 = value6 / 120;
        value_43 = value7;
    }
    if (value >= u32(value_43 + s32(arg3))) {
        const s32 value_8 = self->field_8;
        const s32 value8 = value_8 - arg2;
        const u32 value9 = value8 / 120;
        if (value9 >= arg3) {
            const s32 value10 = arg3 * 120;
            const s32 value11 = value_8 - value10;
            self->field_8 = exe::function_A044B0(self, value11, value_8, value_8);
            exe::function_A02640(arg2, value11, value_8);
            exe::function_A017E0(arg2, value10 + arg2, local);
            return;
        }
        const s32 value12 = arg3 * 120;
        exe::function_A044B0(self, arg2, value_8, value12 + arg2);
        const s32 value13 = self->field_8 - arg2;
        const s32 value14 = value13 / 120;
        exe::function_A03D60(self, self->field_8, s32(arg3) - value14, local);
        self->field_8 += value12;
        exe::function_A017E0(arg2, self->field_8 - value12, local);
        return;
    }
    const s32 value15 = value >> 1;
    auto* bad_alloc_std = u32(s32(maxItems(120)) - value15) >= value ? pointer<Bad_alloc_std>(s32(value) + value15) : nullptr;
    s32 value_44 = self->field_4;
    if (value_44 != 0) {
        const s32 value16 = self->field_8 - value_44;
        const s32 value17 = value16 / 120;
        value_44 = value17;
    }
    if (addressOf(bad_alloc_std) < u32(value_44 + s32(arg3))) {
        bad_alloc_std = pointer<Bad_alloc_std>(exe::function_9FE940(self) + s32(arg3));
    }
    const s32 result = exe::function_9FF4F0(bad_alloc_std);
    const u32 value18 = arg3 & 0xFFFFFF00u;
    const s32 result2 = exe::function_A03D60(self, exe::function_A00FF0(self->field_4, arg2, result, self, result, value18), arg3, local);
    exe::function_A00FF0(arg2, self->field_8, result2, self, result, value18 & 0xFFFFFF00u);
    s32 value_45 = self->field_4;
    if (value_45 != 0) {
        const s32 value19 = self->field_8 - value_45;
        const s32 value20 = value19 / 120;
        value_45 = value20;
    }
    const s32 value21 = s32(arg3) + value_45;
    const s32 value_46 = self->field_4;
    if (value_46 != 0) exe::free(value_46);
    self->field_C = result + s32(addressOf(bad_alloc_std)) * 120;
    self->field_8 = result + value21 * 120;
    self->field_4 = result;
}

// A05F10
void function_A05F10(Object_6* self, u32, s32 arg2, u32 arg3, void* to) {
    const s32 value_4 = self->field_4;
    u32 local[31]{};
    std::memcpy(local, to, 120u);
    u32 value{};
    if (value_4 == 0) {
        value = 0u;
    }
    else {
        const s32 value2 = self->field_C - value_4;
        const u32 value3 = value2 / 120;
        value = value3;
    }
    if (arg3 == 0u) return;
    s32 value_42 = self->field_4;
    if (value_42 != 0) {
        const s32 value4 = self->field_8 - value_42;
        const s32 value5 = value4 / 120;
        value_42 = value5;
    }
    if (u32(s32(maxItems(120)) - value_42) < arg3) exe::function_A05370();
    s32 value_43 = self->field_4;
    if (value_43 != 0) {
        const s32 value6 = self->field_8 - value_43;
        const s32 value7 = value6 / 120;
        value_43 = value7;
    }
    if (value >= u32(value_43 + s32(arg3))) {
        const s32 value_8 = self->field_8;
        const s32 value8 = value_8 - arg2;
        const u32 value9 = value8 / 120;
        if (value9 >= arg3) {
            const s32 value10 = arg3 * 120;
            const s32 value11 = value_8 - value10;
            self->field_8 = exe::function_A044E0(self, value11, value_8, value_8);
            exe::function_A02680(arg2, value11, value_8);
            exe::function_A01810(arg2, value10 + arg2, local);
            return;
        }
        const s32 value12 = arg3 * 120;
        exe::function_A044E0(self, arg2, value_8, value12 + arg2);
        const s32 value13 = self->field_8 - arg2;
        const s32 value14 = value13 / 120;
        exe::function_A03DA0(self, self->field_8, s32(arg3) - value14, local);
        self->field_8 += value12;
        exe::function_A01810(arg2, self->field_8 - value12, local);
        return;
    }
    const s32 value15 = value >> 1;
    auto* bad_alloc_std = u32(s32(maxItems(120)) - value15) >= value ? pointer<Bad_alloc_std>(s32(value) + value15) : nullptr;
    s32 value_44 = self->field_4;
    if (value_44 != 0) {
        const s32 value16 = self->field_8 - value_44;
        const s32 value17 = value16 / 120;
        value_44 = value17;
    }
    if (addressOf(bad_alloc_std) < u32(value_44 + s32(arg3))) {
        bad_alloc_std = pointer<Bad_alloc_std>(exe::function_9FE9C0(self) + s32(arg3));
    }
    const s32 result = exe::function_9FF550(bad_alloc_std);
    const u32 value18 = arg3 & 0xFFFFFF00u;
    const s32 result2 = exe::function_A03DA0(self, exe::function_A01020(self->field_4, arg2, result, self, result, value18), arg3, local);
    exe::function_A01020(arg2, self->field_8, result2, self, result, value18 & 0xFFFFFF00u);
    s32 value_45 = self->field_4;
    if (value_45 != 0) {
        const s32 value19 = self->field_8 - value_45;
        const s32 value20 = value19 / 120;
        value_45 = value20;
    }
    const s32 value21 = s32(arg3) + value_45;
    const s32 value_46 = self->field_4;
    if (value_46 != 0) exe::free(value_46);
    self->field_C = result + s32(addressOf(bad_alloc_std)) * 120;
    self->field_8 = result + value21 * 120;
    self->field_4 = result;
}

// A06680
// vector<120-byte item>::insert(where, 1, value) with the exe's iterator checks (each failing check = _invalid_parameter_noinfo 0xBF6713, which ends
// the program in the exe): without them a bad iterator went on into A05C40 and wrote past the block (fault sim, guarded heap 16.12).
Object_20* function_A06680(Object_5* self, Object_20* object, Object_5* object2, s32 arg3, void* to) {
    const s32 first = self->field_4;
    s32 index = 0;
    if (first != 0 && (self->field_8 - first) / 120 != 0) {
        if (u32(first) > u32(self->field_8)) call(game::exe::fn::crt::invalidParameter, 0);
        if (object2 == nullptr || addressOf(object2) != addressOf(self)) call(game::exe::fn::crt::invalidParameter, 0);
        index = (arg3 - first) / 120;
    }
    exe::function_A05C40(self, object2, arg3, 1, to);
    const s32 first2 = self->field_4;
    if (u32(first2) > u32(self->field_8)) call(game::exe::fn::crt::invalidParameter, 0);
    const s32 at = first2 + index * 120;
    if (u32(at) > u32(self->field_8) || u32(at) < u32(self->field_4)) call(game::exe::fn::crt::invalidParameter, 0);
    object->field_4 = at;
    object->field_0.address = addressOf(self);
    return object;
}

// A06740
// vector<120-byte item>::insert(where, 1, value) with the exe's iterator checks (each failing check = _invalid_parameter_noinfo 0xBF6713, which ends
// the program in the exe): without them a bad iterator went on into A05F10 and wrote past the block (fault sim, guarded heap 16.12).
Object_21* function_A06740(Object_6* self, Object_21* object, Object_6* object2, s32 arg3, void* to) {
    const s32 first = self->field_4;
    s32 index = 0;
    if (first != 0 && (self->field_8 - first) / 120 != 0) {
        if (u32(first) > u32(self->field_8)) call(game::exe::fn::crt::invalidParameter, 0);
        if (object2 == nullptr || addressOf(object2) != addressOf(self)) call(game::exe::fn::crt::invalidParameter, 0);
        index = (arg3 - first) / 120;
    }
    exe::function_A05F10(self, object2, arg3, 1, to);
    const s32 first2 = self->field_4;
    if (u32(first2) > u32(self->field_8)) call(game::exe::fn::crt::invalidParameter, 0);
    const s32 at = first2 + index * 120;
    if (u32(at) > u32(self->field_8) || u32(at) < u32(self->field_4)) call(game::exe::fn::crt::invalidParameter, 0);
    object->field_4 = at;
    object->field_0.address = addressOf(self);
    return object;
}

// A06840
// to polish: block left with break, long
void AiDebug_ParseClassEquipmentList(AiDebug* self, Object_22* object, void* to, String* string) {
    struct { Object_23 part; u8 rest[4]; } local_{};
    Object_23& local = local_.part;
    local.field_48.address = addressOf(object);
    String string2{};
    string2.length = 0;
    string2.characters.address = 0;
    string2.assign(*as<String>(self));
    exe::NativeString_TrimLeftSet(&string2, kText_x_);
    exe::NativeString_TrimRightSet(&string2, kText_x_);
    u32 value = 0u;
    String string3{};
    char* singleton{};
    char* p{};
    Ai* length2{};
    char* p2{};
    s32 value2{};
    String* substring{};
    String* concat{};
    char* characters{};
    char* singleton2{};
    Ai* length3{};
    char* characters2{};
    char* characters3{};
    Ai* length4{};
    VehicleClass* result{};
    Ai* strcspn{};
    Ai* length5{};
    char* sizedStoragePool_70{};
    Ai* length6{};
    char* p3{};
    char* characters4{};
    String* substring2{};
    char* p4{};
    char* singleton3{};
    String* substring3{};
    char* characters5{};
    String* concat2{};
    char* characters6{};
    char* orCreateFromLuaIndex{};
    VehicleClass* result2{};
    s32 result3{};
    char* sizedStoragePool_A0{};
    String* substring4{};
    char* singleton4{};
    char* p5{};
    Ai* strcspn2{};
    char* singleton5{};
    char* characters7{};
    String* concat3{};
    char* p6{};
    Ai* length7{};
    while (string2.length != 0) {
        do {
            characters4 = string2.characters.get();
            local.field_4.address = 0;
            if (characters4) {
                length5 = pointer<Ai>(string2.length);
                if (length5) {
                    strcspn2 = exe::strcspn(characters4, s32(game::exe::var::rdata::rdata_CE4BFC));
                    if (strcspn2 != length5) {
                        if (strcspn2 == pointer<Ai>(0xFFFFFFFF)) {
                            substring4 = &string2;
                            break;
                        }
                        substring4 = exe::NativeString_Substring(&string2, &local.field_5C, 0, strcspn2);
                        value = u8(value | 1);
                        break;
                    }
                }
            }
            strcspn2 = pointer<Ai>(0xFFFFFFFF);
            substring4 = &string2;
        } while (false);
        string3.length = 0;
        string3.characters.address = 0;
        string3.assign(*substring4);
        if (value & 1) {
            auto* sizedStoragePool_60 = local.sizedStoragePool_60.get();
            value &= 0xFEu;
            if (sizedStoragePool_60) {
                char* p7 = pointer<char>(local.field_5C + 1);
                auto* singleton6 = exe::SizedStoragePool_GetSingleton(sizedStoragePool_60);
                exe::SizedStoragePool_ReturnBlock(singleton6, singleton6, sizedStoragePool_60, p7, 1);
            }
        }
        do {
            if (s32(addressOf(strcspn2)) <= 0) {
                local.field_30.construct(pointer<char>(game::exe::var::strings::empty));
                value = u8(value | 4);
                substring2 = &local.field_30;
            }
            else {
                substring2 = exe::NativeString_Substring(&string2, &local.field_4C, advance(strcspn2, 1), 0x7fffffff);
                value = u8(value | 2);
                if (&string2 == substring2) break;
            }
            exe::NativeString_Resize(&string2, substring2->length, 1);
            characters4 = string2.characters.get();
            if (substring2->length != 0) std::memcpy(characters4, substring2->characters.get(), u32(string2.length));
        } while (false);
        if (value & 4) {
            auto* characters8 = local.field_30.characters.get();
            value &= 0xFBu;
            if (characters8) {
                char* p8 = pointer<char>(local.field_30.length + 1);
                auto* singleton7 = exe::SizedStoragePool_GetSingleton(characters8);
                exe::SizedStoragePool_ReturnBlock(singleton7, singleton7, characters8, p8, 1);
            }
        }
        if (value & 2) {
            auto* sizedStoragePool_50 = local.sizedStoragePool_50.get();
            value &= 0xFDu;
            if (sizedStoragePool_50) {
                char* p9 = pointer<char>(local.field_4C + 1);
                auto* singleton8 = exe::SizedStoragePool_GetSingleton(sizedStoragePool_50);
                exe::SizedStoragePool_ReturnBlock(singleton8, singleton8, sizedStoragePool_50, p9, 1);
            }
        }
        if (characters4) {
            auto* strspn = exe::strspn(characters4, kText_x_);
            if (strspn) {
                Ai* length8 = pointer<Ai>(string2.length);
                if (strspn == length8) {
                    exe::NativeString_Erase(&string2, 0, 0x7fffffff);
                }
                else {
                    Ai* ai = pointer<Ai>(s32(addressOf(length8) - addressOf(strspn)));
                    exe::memmove(characters4, characters4 + s32(addressOf(strspn)), ai);
                    exe::NativeString_Resize(&string2, ai, 1);
                }
                characters4 = string2.characters.get();
            }
            if (characters4) {
                Ai* length9 = pointer<Ai>(string2.length);
                if (length9) {
                    auto* object2 = as<Object_24>(characters4 + s32(addressOf(length9)) + -1);
                    if (addressOf(object2) > addressOf(characters4)) {
                        while (exe::strchr(kText_x_, s8(at<u8>(object2, 0))) != 0) {
                            object2 = advance(object2, -1);
                            if (addressOf(object2) <= addressOf(characters4)) break;
                        }
                    }
                    exe::NativeString_Resize(&string2, s32(addressOf(object2) - addressOf(characters4)) + 1, 1);
                }
            }
        }
        do {
            characters7 = string3.characters.get();
            length4 = pointer<Ai>(string3.length);
            if (!characters7) {
                p3 = pointer<char>(game::exe::var::data::data_F8A728);
            }
            else {
                if (length4) {
                    strcspn = exe::strcspn(characters7, s32(game::exe::var::rdata::rdata_CEED40));
                    if (strcspn != length4 && strcspn != pointer<Ai>(0xFFFFFFFF)) {
                        substring3 = exe::NativeString_Substring(&string3, &local.field_9C, 0, strcspn);
                        characters6 = substring3->characters.get();
                        if (!characters6) characters6 = pointer<char>(game::exe::var::data::data_F8A728);
                        result2 = exe::function_BF8417(characters6);
                        sizedStoragePool_A0 = local.sizedStoragePool_A0.get();
                        local.vehicleClass_0.address = addressOf(result2);
                        if (sizedStoragePool_A0) {
                            p6 = pointer<char>(local.field_9C + 1);
                            singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool_A0);
                            exe::SizedStoragePool_ReturnBlock(singleton, singleton, sizedStoragePool_A0, p6, 1);
                        }
                        substring = exe::NativeString_Substring(&string3, &local.field_6C, advance(strcspn, 1), 0x7fffffff);
                        characters3 = substring->characters.get();
                        if (!characters3) characters3 = pointer<char>(game::exe::var::data::data_F8A728);
                        result = exe::function_BF8417(characters3);
                        sizedStoragePool_70 = local.sizedStoragePool_70.get();
                        local.field_4.address = addressOf(result);
                        if (!sizedStoragePool_70) break;
                        p4 = pointer<char>(local.field_6C + 1);
                        singleton3 = exe::SizedStoragePool_GetSingleton(sizedStoragePool_70);
                        exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, sizedStoragePool_70, p4, 1);
                        break;
                    }
                }
                p3 = characters7;
            }
            local.vehicleClass_0.address = addressOf(exe::function_BF8417(p3));
        } while (false);
        do {
            orCreateFromLuaIndex = exe::VehicleClass_GetOrCreateFromLuaIndex(local.vehicleClass_0);
            if (!orCreateFromLuaIndex) {
                local.field_40.length = addressOf(orCreateFromLuaIndex);
                local.field_40.characters.address = addressOf(orCreateFromLuaIndex);
                exe::NativeString_Resize(&local.field_40, 1, 1);
                characters2 = local.field_40.characters.get();
                if (characters2 != orCreateFromLuaIndex) std::memcpy(characters2, pointer<void>(game::exe::var::rdata::rdata_CE4390), u32(local.field_40.length + 1));
                local.field_20.length = addressOf(orCreateFromLuaIndex);
                local.field_20.characters.address = addressOf(orCreateFromLuaIndex);
                exe::NativeString_Resize(&local.field_20, 29, 1);
                characters5 = local.field_20.characters.get();
                if (characters5 != orCreateFromLuaIndex) {
                    std::memcpy(characters5, pointer<void>(kText_invalid_vehicle_class_index), u32(local.field_20.length + 1));
                }
                concat = exe::NativeString_Concat(exe::NativeString_ConcatInt(&local.field_20, &local.field_7C, local.vehicleClass_0), &local.field_8C, &local.field_40);
                length3 = pointer<Ai>(concat->length);
                if (length3) {
                    length6 = pointer<Ai>(string->length);
                    exe::NativeString_Resize(string, advance(length3, s32(addressOf(length6))), 1);
                    std::memcpy(string->characters.get() + s32(addressOf(length6)), concat->characters.get(), addressOf(length3));
                    characters5 = local.field_20.characters.get();
                }
                as<String>(&local.field_8C)->destroy();
                local.field_7C.destroy();
                if (characters5) {
                    p5 = pointer<char>(local.field_20.length + 1);
                    singleton5 = exe::SizedStoragePool_GetSingleton(0);
                    exe::SizedStoragePool_ReturnBlock(singleton5, singleton5, characters5, p5, 1);
                }
                local.field_40.destroy();
                if (!string3.characters) break;
                p = pointer<char>(string3.length + 1);
                characters7 = string3.characters.get();
            }
            else {
                result3 = exe::function_951F10(orCreateFromLuaIndex);
                if (s32(local.field_4.address) <= result3) {
                    exe::function_442190(local.field_48, &local);
                    exe::function_442190(to, &local.field_4);
                    if (!characters7) break;
                    p = as<char>(advance(length4, 1));
                }
                else {
                    local.field_38.construct(pointer<char>(kText_x__));
                    local.field_8.construct(pointer<char>(kText_x___));
                    value2 = at<s32>(orCreateFromLuaIndex, 84);
                    local.field_28.construct(pointer<char>(value2));
                    local.field_18.construct(pointer<char>(kText_for_vehicle_class));
                    local.field_10.construct(pointer<char>(kText_invalid_equipment_index));
                    characters = local.field_10.characters.get();
                    concat2 = exe::NativeString_Concat(exe::NativeString_Concat(exe::NativeString_Concat(exe::NativeString_ConcatInt(&local.field_10, &local.field_A4, local.field_4), &local.field_94, &local.field_18), &local.field_84, &local.field_28), &local.field_74, &local.field_8);
                    concat3 = exe::NativeString_Concat(exe::NativeString_ConcatInt(concat2, &local.field_64, local.vehicleClass_0), &local.field_54, &local.field_38);
                    length7 = pointer<Ai>(concat3->length);
                    if (length7) {
                        length2 = pointer<Ai>(string->length);
                        exe::NativeString_Resize(string, advance(length7, s32(addressOf(length2))), 1);
                        std::memcpy(string->characters.get() + s32(addressOf(length2)), concat3->characters.get(), addressOf(length7));
                        characters = local.field_10.characters.get();
                    }
                    as<String>(&local.field_54)->destroy();
                    local.field_64.destroy();
                    as<String>(&local.field_74)->destroy();
                    as<String>(&local.field_84)->destroy();
                    as<String>(&local.field_94)->destroy();
                    local.field_A4.destroy();
                    if (characters) {
                        p2 = pointer<char>(local.field_10.length + 1);
                        singleton2 = exe::SizedStoragePool_GetSingleton(0);
                        exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters, p2, 1);
                    }
                    local.field_18.destroy();
                    local.field_28.destroy();
                    local.field_8.destroy();
                    local.field_38.destroy();
                    if (!string3.characters) break;
                    characters7 = string3.characters.get();
                    p = pointer<char>(string3.length + 1);
                }
            }
            singleton4 = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton4, singleton4, characters7, p, 1);
        } while (false);
    }
    string2.destroy();
}

// A072D0
// to polish: block left with break, long
void AiDebug_ParseClassList(AiDebug* self, Object_25* object, Object_26* object2, String* string) {
    struct { Object_27 part; u8 rest[8]; } local_{};
    Object_27& local = local_.part;
    local.field_8.length = 0;
    local.field_8.characters.address = 0;
    local.field_8.assign(*as<String>(self));
    exe::NativeString_TrimLeftSet(&local.field_8, kText_x_);
    exe::NativeString_TrimRightSet(&local.field_8, kText_x_);
    Ai* length2 = pointer<Ai>(local.field_8.length);
    u32 value = 0u;
    String* substring{};
    Ai* strcspn{};
    char* characters{};
    char* characters2{};
    String* substring2{};
    while (length2) {
        do {
            characters = local.field_8.characters.get();
            if (characters && length2) {
                strcspn = exe::strcspn(characters, s32(game::exe::var::rdata::rdata_CE4BFC));
                if (strcspn != length2) {
                    if (strcspn == pointer<Ai>(0xFFFFFFFF)) {
                        substring = &local.field_8;
                        break;
                    }
                    substring = exe::NativeString_Substring(&local.field_8, &local.field_30, 0, strcspn);
                    value = u8(value | 1);
                    break;
                }
            }
            strcspn = pointer<Ai>(0xFFFFFFFF);
            substring = &local.field_8;
        } while (false);
        local.field_10.length = 0;
        local.field_10.characters.address = 0;
        local.field_10.assign(*substring);
        if (value & 1) {
            auto* sizedStoragePool_34 = local.sizedStoragePool_34.get();
            value &= 0xFEu;
            if (sizedStoragePool_34) {
                char* p = pointer<char>(local.field_30 + 1);
                auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool_34);
                exe::SizedStoragePool_ReturnBlock(singleton, singleton, sizedStoragePool_34, p, 1);
            }
        }
        do {
            if (s32(addressOf(strcspn)) <= 0) {
                local.field_18.construct(pointer<char>(game::exe::var::strings::empty));
                characters2 = local.field_18.characters.get();
                value = u8(value | 4);
                substring2 = &local.field_18;
            }
            else {
                substring2 = exe::NativeString_Substring(&local.field_8, &local.field_38, advance(strcspn, 1), 0x7fffffff);
                value = u8(value | 2);
                characters2 = local.field_18.characters.get();
                if (&local.field_8 == substring2) break;
            }
            exe::NativeString_Resize(&local.field_8, substring2->length, 1);
            if (substring2->length != 0) std::memcpy(local.field_8.characters.get(), substring2->characters.get(), u32(local.field_8.length));
        } while (false);
        if (value & 4) {
            value &= 0xFBu;
            if (characters2) {
                char* p2 = pointer<char>(local.field_18.length + 1);
                auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
                exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters2, p2, 1);
            }
        }
        if (value & 2) {
            auto* sizedStoragePool_3C = local.sizedStoragePool_3C.get();
            value &= 0xFDu;
            if (sizedStoragePool_3C) {
                char* p3 = pointer<char>(local.field_38 + 1);
                auto* singleton3 = exe::SizedStoragePool_GetSingleton(sizedStoragePool_3C);
                exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, sizedStoragePool_3C, p3, 1);
            }
        }
        auto* characters3 = local.field_8.characters.get();
        if (characters3) {
            auto* strspn = exe::strspn(characters3, kText_x_);
            if (strspn) {
                Ai* length3 = pointer<Ai>(local.field_8.length);
                if (strspn == length3) {
                    exe::NativeString_Erase(&local.field_8, 0, 0x7fffffff);
                }
                else {
                    Ai* ai = pointer<Ai>(s32(addressOf(length3) - addressOf(strspn)));
                    exe::memmove(characters3, advance(strspn, s32(addressOf(characters3))), ai);
                    exe::NativeString_Resize(&local.field_8, ai, 1);
                }
                characters3 = local.field_8.characters.get();
            }
            if (characters3) {
                Ai* length4 = pointer<Ai>(local.field_8.length);
                if (length4) {
                    auto* object3 = as<Object_28>(characters3 + s32(addressOf(length4)) + -1);
                    if (addressOf(object3) > addressOf(characters3)) {
                        while (exe::strchr(kText_x_, s8(at<u8>(object3, 0))) != 0) {
                            object3 = advance(object3, -1);
                            if (addressOf(object3) <= addressOf(characters3)) break;
                        }
                    }
                    exe::NativeString_Resize(&local.field_8, s32(addressOf(object3) - addressOf(characters3)) + 1, 1);
                }
            }
        }
        auto* characters4 = local.field_10.characters.get();
        if (!characters4) characters4 = pointer<char>(game::exe::var::data::data_F8A728);
        auto* result = exe::function_BF8417(characters4);
        local.vehicleClass_0.address = addressOf(result);
        auto* orCreateFromLuaIndex = exe::VehicleClass_GetOrCreateFromLuaIndex(result);
        if (!orCreateFromLuaIndex) {
            local.field_28.construct(pointer<char>(game::exe::var::rdata::rdata_CE4390));
            local.field_20.construct(pointer<char>(kText_invalid_vehicle_class_index));
            auto* characters5 = local.field_20.characters.get();
            auto* concat = exe::NativeString_Concat(exe::NativeString_ConcatInt(&local.field_20, &local.field_48, result), &local.field_40, &local.field_28);
            Ai* length5 = pointer<Ai>(concat->length);
            if (length5) {
                Ai* length6 = pointer<Ai>(string->length);
                exe::NativeString_Resize(string, advance(length5, s32(addressOf(length6))), 1);
                std::memcpy(string->characters.get() + s32(addressOf(length6)), concat->characters.get(), addressOf(length5));
                characters5 = local.field_20.characters.get();
            }
            as<String>(&local.field_40)->destroy();
            local.field_48.destroy();
            if (characters5) {
                char* p4 = pointer<char>(local.field_20.length + 1);
                auto* singleton4 = exe::SizedStoragePool_GetSingleton(0);
                exe::SizedStoragePool_ReturnBlock(singleton4, singleton4, characters5, p4, 1);
            }
            local.field_28.destroy();
        }
        else {
            const s32 value2 = at<s32>(orCreateFromLuaIndex, 308);
            const s32 value_4 = object->field_4;
            local.field_4 = value2;
            const u32 value3 = value_4 != 0 ? u32(s32(object->field_8.address) - value_4 >> 2) : 0u;
            if (value_4 != 0 && value3 < u32(object->field_C - value_4 >> 2)) {
                auto* child_8 = object->field_8.get();
                child_8->vehicleClass_0.address = addressOf(result);
                object->field_8.address = addressOf(&child_8->field_4);
            }
            else {
                auto* child_82 = object->field_8.get();
                checked::checkIteratorRange(value_4, addressOf(child_82));
                exe::function_441F30(object, &local.field_50, object, child_82, &local);
            }
            const s32 value_42 = object2->field_4;
            const u32 value4 = value_42 != 0 ? u32(s32(object2->field_8.address) - value_42 >> 2) : 0u;
            if (value_42 != 0 && value4 < u32(object2->field_C - value_42 >> 2)) {
                auto* child_83 = object2->field_8.get();
                child_83->field_0 = value2;
                object2->field_8.address = addressOf(&child_83->field_4);
            }
            else {
                auto* child_84 = object2->field_8.get();
                checked::checkIteratorRange(value_42, addressOf(child_84));
                exe::function_441F30(object2, &local.field_58, object2, child_84, &local.field_4);
            }
        }
        local.field_10.destroy();
        length2 = pointer<Ai>(local.field_8.length);
    }
    auto* characters6 = local.field_8.characters.get();
    if (characters6) {
        auto* singleton5 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton5, singleton5, characters6, advance(length2, 1), 1);
    }
}

// A07AB0
void function_A07AB0(Object_5* self, void* to) {
    const s32 value_4 = self->field_4;
    u32 value{};
    if (value_4 == 0) {
        value = 0u;
    }
    else {
        const s32 value2 = self->field_8 - value_4;
        const u32 value3 = value2 / 120;
        value = value3;
    }
    Object_20 local{};
    if (value_4 != 0) {
        const s32 value4 = self->field_C - value_4;
        const u32 value5 = value4 / 120;
        if (value < value5) {
            const s32 value_8 = self->field_8;
            part<u8>(local.field_0, 0) = 0;
            exe::function_A018C0(value_8, 1, to, self, to, local.field_0);
            self->field_8 = value_8 + 120;
            return;
        }
    }
    const s32 value_82 = self->field_8;
    checked::checkIteratorRange(value_4, value_82);
    exe::function_A06680(self, &local, self, value_82, to);
}

// A07B60
void function_A07B60(Object_6* self, void* to) {
    const s32 value_4 = self->field_4;
    u32 value{};
    if (value_4 == 0) {
        value = 0u;
    }
    else {
        const s32 value2 = self->field_8 - value_4;
        const u32 value3 = value2 / 120;
        value = value3;
    }
    Object_21 local{};
    if (value_4 != 0) {
        const s32 value4 = self->field_C - value_4;
        const u32 value5 = value4 / 120;
        if (value < value5) {
            const s32 value_8 = self->field_8;
            part<u8>(local.field_0, 0) = 0;
            exe::function_A018F0(value_8, 1, to, self, to, local.field_0);
            self->field_8 = value_8 + 120;
            return;
        }
    }
    const s32 value_82 = self->field_8;
    checked::checkIteratorRange(value_4, value_82);
    exe::function_A06740(self, &local, self, value_82, to);
}

// A07FB0
float AiGroup_MinSpeed(AiGroup* self) {
    AiGroupRecords aiGroupRecords{};
    aiGroupRecords.field_4 = 0;
    aiGroupRecords.field_8 = 0;
    aiGroupRecords.field_C = 0;
    exe::AiGroup_BuildEntityRecords(self, &aiGroupRecords, 0);
    const float minSpeed = exe::AiGroupRecords_MinSpeed(&aiGroupRecords);
    const s32 value_4 = aiGroupRecords.field_4;
    if (value_4 != 0) exe::free(value_4);
    return minSpeed;
}

// A09810
// to polish: 38 places without a name, long
void AiDebug_WriteVsTable(AiDebug* self) {
    auto* fopen = exe::fopen(kText_aiVStable_txt, kText_wt);
    const s32 value_0 = self->field_0;
    auto* sizedStoragePool_4 = self->sizedStoragePool_4.get();
    struct { String part; u8 rest[4]; } string2_{};
    String& string2 = string2_.part;
    at<s32>(&string2, 8) = addressOf(fopen);
    if (!sizedStoragePool_4) sizedStoragePool_4 = pointer<char>(game::exe::var::data::data_F8A728);
    exe::function_BFB08B(sizedStoragePool_4, value_0, 1, fopen);
    exe::function_BFB08B(kText_x____, 2, 1, fopen);
    struct { Object_22 part; u8 rest[304]; } local_{};
    Object_22& local = local_.part;
    local.field_4.address = 0;
    local.field_8 = 0;
    local.field_C = 0;
    local.field_14.address = 0;
    local.field_18 = 0;
    local.field_1C = 0;
    String string6{};
    string6.length = 0;
    string6.characters.address = 0;
    exe::AiDebug_ParseClassEquipmentList(self, &local, &local.field_10, &string6);
    auto* characters = string6.characters.get();
    if (!characters) characters = pointer<char>(game::exe::var::data::data_F8A728);
    exe::function_BFB08B(characters, string6.length, 1, fopen);
    exe::function_BFB08B(s32(game::exe::var::rdata::rdata_CE4390), 1, 1, fopen);
    string2.length = 0;
    string2.characters.address = 0;
    struct { String part; u8 rest[4]; } string_{};
    String& string = string_.part;
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 9, 1);
    auto* characters2 = string.characters.get();
    Ai* length2 = pointer<Ai>(string.length);
    if (characters2) std::memcpy(characters2, pointer<void>(kText_x_____), addressOf(advance(length2, 1)));
    if (length2) {
        exe::NativeString_Resize(&string2, length2, 1);
        std::memcpy(string2.characters.get(), characters2, addressOf(length2));
    }
    if (characters2) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters2, advance(length2, 1), 1);
    }
    at<s32>(&string, 8) = 0;
    VehicleClass* vehicleClass = nullptr;
    AiDebug aiDebug{};
    String string3{};
    struct { String part; u8 rest[4]; } string4_{};
    String& string4 = string4_.part;
    String string5{};
    AiDebug aiDebug2{};
    AiDebug aiDebug3{};
    for (;;) {
        auto* child_4 = local.field_4.get();
        if (!child_4 || addressOf(vehicleClass) >= u32(local.field_8 - s32(addressOf(child_4)) >> 2)) break;
        auto* child_14 = local.field_14.get();
        auto* child_42 = advance(child_4, s32(addressOf(vehicleClass) << 2))->get();
        at<s32>(&string4, 8) = addressOf(child_42);
        checked::checkIndex<4>(&local.field_10, addressOf(vehicleClass));
        auto* child_142 = advance(child_14, s32(at<u32>(&string, 8) << 2))->get();
        exe::sprintf(&local.field_28, kText__6d_d, child_42, child_142);
        string5.length = 0;
        string5.characters.address = 0;
        exe::NativeString_Resize(&string5, s32(std::strlen(as<char>(&local.field_28))), 1);
        auto* characters3 = string5.characters.get();
        Ai* length3 = pointer<Ai>(string5.length);
        if (characters3) std::memcpy(characters3, &local.field_28, addressOf(advance(length3, 1)));
        if (length3) {
            Ai* length4 = pointer<Ai>(string2.length);
            exe::NativeString_Resize(&string2, advance(length3, s32(addressOf(length4))), 1);
            std::memcpy(string2.characters.get() + s32(addressOf(length4)), characters3, addressOf(length3));
            child_42 = pointer<VehicleClass>(at<s32>(&string4, 8));
        }
        if (characters3) {
            auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters3, advance(length3, 1), 1);
        }
        string3.construct(pointer<char>(game::exe::var::rdata::rdata_CE4390));
        string.construct(pointer<char>(kText_x______));
        auto* describeClass = exe::AiDebug_DescribeClass(&local.field_20, exe::VehicleClass_GetOrCreate(child_42, 1, child_142), child_142, child_142);
        string4.length = 0;
        string4.characters.address = 0;
        exe::NativeString_Resize(&string4, s32(std::strlen(as<char>(&local.field_28))), 1);
        auto* characters4 = string4.characters.get();
        Ai* length5 = pointer<Ai>(string4.length);
        if (characters4) std::memcpy(characters4, &local.field_28, addressOf(advance(length5, 1)));
        exe::NativeString_Concat(exe::NativeString_Concat(exe::NativeString_Concat(&string4, &aiDebug3, &string), &aiDebug2, describeClass), &aiDebug, &string3);
        as<String>(&aiDebug2)->destroy();
        as<String>(&aiDebug3)->destroy();
        if (characters4) {
            auto* singleton3 = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, characters4, advance(length5, 1), 1);
        }
        as<String>(&local.field_20)->destroy();
        string.destroy();
        string3.destroy();
        auto* sizedStoragePool_42 = aiDebug.sizedStoragePool_4.get();
        if (!sizedStoragePool_42) sizedStoragePool_42 = pointer<char>(game::exe::var::data::data_F8A728);
        exe::function_BFB08B(sizedStoragePool_42, aiDebug.field_0, 1, at<s32>(&string2, 8));
        as<String>(&aiDebug)->destroy();
        ++at<s32>(&string, 8);
        fopen = pointer<VehicleClass>(at<s32>(&string2, 8));
        vehicleClass = pointer<VehicleClass>(at<s32>(&string, 8));
    }
    aiDebug.field_0 = 0;
    aiDebug.sizedStoragePool_4.address = 0;
    exe::NativeString_Resize(&aiDebug, 1, 1);
    auto* sizedStoragePool_43 = aiDebug.sizedStoragePool_4.get();
    const s32 value_02 = aiDebug.field_0;
    if (sizedStoragePool_43) std::memcpy(sizedStoragePool_43, pointer<void>(game::exe::var::rdata::rdata_CE4390), u32(value_02 + 1));
    if (value_02 != 0) {
        Ai* length6 = pointer<Ai>(string2.length);
        exe::NativeString_Resize(&string2, advance(length6, value_02), 1);
        std::memcpy(string2.characters.get() + s32(addressOf(length6)), sizedStoragePool_43, u32(value_02));
        fopen = pointer<VehicleClass>(at<s32>(&string2, 8));
    }
    if (sizedStoragePool_43) {
        auto* singleton4 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton4, singleton4, sizedStoragePool_43, value_02 + 1, 1);
    }
    auto* characters5 = string2.characters.get();
    if (!characters5) characters5 = pointer<char>(game::exe::var::data::data_F8A728);
    exe::function_BFB08B(characters5, string2.length, 1, fopen);
    string4.length = 0;
    Ai* length7 = nullptr;
    char* singleton5{};
    Ref<VehicleClass>* child_43{};
    float x{};
    Ai* length8{};
    char* sizedStoragePool_44{};
    s32 value_03{};
    float x2{};
    char* singleton6{};
    char* sizedStoragePool_45{};
    Ai* length9{};
    Ai* orCreate{};
    s32 value_04{};
    for (;;) {
        auto* child_44 = local.field_4.get();
        if (!child_44 || addressOf(length7) >= u32(local.field_8 - s32(addressOf(child_44)) >> 2)) break;
        auto* child_143 = local.field_14.get();
        auto* child_442 = advance(child_44, s32(addressOf(length7) << 2))->get();
        checked::checkIndex<4>(&local.field_10, addressOf(length7));
        auto* child_1432 = advance(child_143, s32(addressOf(length7) << 2))->get();
        at<s32>(&string4, 8) = addressOf(child_1432);
        exe::sprintf(&local.field_28, kText__6d_d, child_442, child_1432);
        string.construct(as<char>(&local.field_28));
        string3.length = addressOf(exe::VehicleClass_GetOrCreate(child_442, 1, 0));
        string5.length = 0;
        Ai* length10 = nullptr;
        for (;;) {
            child_43 = local.field_4.get();
            if (!child_43 || addressOf(length10) >= u32(local.field_8 - s32(addressOf(child_43)) >> 2)) break;
            orCreate = exe::VehicleClass_GetOrCreate(child_43[s32(addressOf(length10))], 1, 0);
            at<float>(&string, 8) = exe::Ai_TargetWeight(string3.length, child_1432, orCreate, 0);
            x = at<float>(&string, 8);
            exe::sprintf(&local.field_28, kText__8_3f, lowWord(x), highWord(x));
            aiDebug.field_0 = 0;
            aiDebug.sizedStoragePool_4.address = 0;
            exe::NativeString_Resize(&aiDebug, s32(std::strlen(as<char>(&local.field_28))), 1);
            sizedStoragePool_45 = aiDebug.sizedStoragePool_4.get();
            value_04 = aiDebug.field_0;
            if (sizedStoragePool_45) std::memcpy(sizedStoragePool_45, &local.field_28, u32(value_04 + 1));
            if (value_04 != 0) {
                length8 = pointer<Ai>(string.length);
                exe::NativeString_Resize(&string, advance(length8, value_04), 1);
                std::memcpy(string.characters.get() + s32(addressOf(length8)), sizedStoragePool_45, u32(value_04));
            }
            if (sizedStoragePool_45) {
                singleton5 = exe::SizedStoragePool_GetSingleton(0);
                exe::SizedStoragePool_ReturnBlock(singleton5, singleton5, sizedStoragePool_45, value_04 + 1, 1);
            }
            if (callVirtual<bool>(orCreate, 6, {28})) {
                at<float>(&string, 8) = exe::Ai_TargetWeight(string3.length, at<s32>(&string4, 8), orCreate, 1);
                x2 = at<float>(&string, 8);
                exe::sprintf(&local.field_28, kText__8_3f, lowWord(x2), highWord(x2));
                aiDebug3.field_0 = 0;
                aiDebug3.sizedStoragePool_4.address = 0;
                exe::NativeString_Resize(&aiDebug3, s32(std::strlen(as<char>(&local.field_28))), 1);
                sizedStoragePool_44 = aiDebug3.sizedStoragePool_4.get();
                value_03 = aiDebug3.field_0;
                if (sizedStoragePool_44) std::memcpy(sizedStoragePool_44, &local.field_28, u32(value_03 + 1));
                if (value_03 != 0) {
                    length9 = pointer<Ai>(string.length);
                    exe::NativeString_Resize(&string, advance(length9, value_03), 1);
                    std::memcpy(string.characters.get() + s32(addressOf(length9)), sizedStoragePool_44, u32(value_03));
                }
                if (sizedStoragePool_44) {
                    singleton6 = exe::SizedStoragePool_GetSingleton(0);
                    exe::SizedStoragePool_ReturnBlock(singleton6, singleton6, sizedStoragePool_44, value_03 + 1, 1);
                }
            }
            ++string5.length;
            child_1432 = pointer<VehicleClass>(at<s32>(&string4, 8));
            length10 = pointer<Ai>(string5.length);
        }
        aiDebug2.field_0 = 0;
        aiDebug2.sizedStoragePool_4.address = 0;
        exe::NativeString_Resize(&aiDebug2, 1, 1);
        auto* sizedStoragePool_46 = aiDebug2.sizedStoragePool_4.get();
        const s32 value_05 = aiDebug2.field_0;
        if (sizedStoragePool_46) std::memcpy(sizedStoragePool_46, pointer<void>(game::exe::var::rdata::rdata_CE4390), u32(value_05 + 1));
        char* characters6{};
        if (value_05 == 0) {
            characters6 = string.characters.get();
        }
        else {
            Ai* length11 = pointer<Ai>(string.length);
            exe::NativeString_Resize(&string, advance(length11, value_05), 1);
            characters6 = string.characters.get();
            std::memcpy(characters6 + s32(addressOf(length11)), sizedStoragePool_46, u32(value_05));
        }
        if (sizedStoragePool_46) {
            auto* singleton7 = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton7, singleton7, sizedStoragePool_46, value_05 + 1, 1);
        }
        auto* p = characters6 ? characters6 : pointer<char>(game::exe::var::data::data_F8A728);
        Ai* length12 = pointer<Ai>(string.length);
        exe::function_BFB08B(p, length12, 1, at<s32>(&string2, 8));
        if (characters6) {
            auto* singleton8 = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton8, singleton8, characters6, advance(length12, 1), 1);
        }
        ++string4.length;
        length7 = pointer<Ai>(string4.length);
        fopen = pointer<VehicleClass>(at<s32>(&string2, 8));
    }
    exe::function_BF8081(fopen);
    string2.destroy();
    string6.destroy();
    auto* child_144 = local.field_14.get();
    if (child_144) exe::free(child_144);
    auto* child_45 = local.field_4.get();
    local.field_14.address = 0;
    local.field_18 = 0;
    local.field_1C = 0;
    if (child_45) exe::free(child_45);
}

// A0FC80
bool function_A0FC80(u32) {
    return false;
}

// A0FC90
void AiCommand_NotifyEntityCommand_NoOp(u32, u32) {

}

// A0FCE0
s32 AiCommand_NonControl_GetType() {
    return 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ai::function_A03B20), "lanec_ai", "function_A03B20", GAME_MEMBER(function_A03B20)},
    {EXE_ROW(fn::AI::fn_A03D60), "lanec_ai", "function_A03D60", GAME_MEMBER(function_A03D60)},
    {EXE_ROW(fn::AI::fn_A03DA0), "lanec_ai", "function_A03DA0", GAME_MEMBER(function_A03DA0)},
    {EXE_ROW(fn::AI::fn_A03FB0), "lanec_ai", "function_A03FB0", GAME_REGISTERS(function_A03FB0)},
    {EXE_ROW(fn::AI::fn_A04000), "lanec_ai", "function_A04000", GAME_REGISTERS(function_A04000)},
    {EXE_ROW(fn::other::BSP_AiDebug_DescribeClass), "lanec_ai", "AiDebug_DescribeClass", GAME_REGISTERS(AiDebug_DescribeClass)},
    {EXE_ROW(fn::AI::fn_A04A10), "lanec_ai", "function_A04A10", GAME_REGISTERS(function_A04A10)},
    {EXE_ROW(fn::AI::fn_A04B40), "lanec_ai", "function_A04B40", GAME_REGISTERS(function_A04B40)},
    {EXE_ROW(fn::ai::STL_Vector120_AllocateStorage_A05560), "lanec_ai", "STL_Vector120_AllocateStorage_A05560", GAME_MEMBER(STL_Vector120_AllocateStorage_A05560)},
    {EXE_ROW(fn::ai::STL_Vector120_AllocateStorage_A055B0), "lanec_ai", "STL_Vector120_AllocateStorage_A055B0", GAME_MEMBER(STL_Vector120_AllocateStorage_A055B0)},
    {s32(game::exe::fn::shared::fn_A05798), "lanec_ai", "sub_A05798", enter_A05798},
    {s32(game::exe::fn::shared::fn_A057A4), "lanec_ai", "sub_A057A4", enter_A057A4},
    {EXE_ROW(fn::AI::fn_A05C40), "lanec_ai", "function_A05C40", GAME_MEMBER(function_A05C40)},
    {EXE_ROW(fn::AI::fn_A05F10), "lanec_ai", "function_A05F10", GAME_MEMBER(function_A05F10)},
    {EXE_ROW(fn::AI::fn_A06680), "lanec_ai", "function_A06680", GAME_MEMBER(function_A06680)},
    {EXE_ROW(fn::AI::fn_A06740), "lanec_ai", "function_A06740", GAME_MEMBER(function_A06740)},
    {EXE_ROW(fn::other::BSP_AiDebug_ParseClassEquipmentList), "lanec_ai", "AiDebug_ParseClassEquipmentList", GAME_REGISTERS(AiDebug_ParseClassEquipmentList)},
    {EXE_ROW(fn::other::BSP_AiDebug_ParseClassList), "lanec_ai", "AiDebug_ParseClassList", GAME_REGISTERS(AiDebug_ParseClassList)},
    {EXE_ROW(fn::AI::fn_A07AB0), "lanec_ai", "function_A07AB0", GAME_MEMBER(function_A07AB0)},
    {EXE_ROW(fn::AI::fn_A07B60), "lanec_ai", "function_A07B60", GAME_MEMBER(function_A07B60)},
    {EXE_ROW(fn::ai::AiGroup_MinSpeed), "lanec_ai", "AiGroup_MinSpeed", GAME_MEMBER(AiGroup_MinSpeed)},
    {EXE_ROW(fn::ai::AiDebug_WriteVsTable), "lanec_ai", "AiDebug_WriteVsTable", GAME_MEMBER(AiDebug_WriteVsTable)},
    {EXE_ROW(fn::ai::function_A0FC80), "lanec_ai", "function_A0FC80", GAME_STDCALL(function_A0FC80)},
    {EXE_ROW(fn::ai::AiCommand_NotifyEntityCommand_NoOp), "lanec_ai", "AiCommand_NotifyEntityCommand_NoOp", GAME_STDCALL(AiCommand_NotifyEntityCommand_NoOp)},
    {EXE_ROW(fn::ai::AiCommand_NonControl_GetType), "lanec_ai", "AiCommand_NonControl_GetType", GAME_STDCALL(AiCommand_NonControl_GetType)},
};
extern "C" const x32::Fn k3a_00A06840 = GAME_REGISTERS(AiDebug_ParseClassEquipmentList); extern "C" void k3_00A06840(x32::Cpu& c) { k3a_00A06840(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A072D0 = GAME_REGISTERS(AiDebug_ParseClassList); extern "C" void k3_00A072D0(x32::Cpu& c) { k3a_00A072D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A03D60 = GAME_MEMBER(function_A03D60); extern "C" void k3_00A03D60(x32::Cpu& c) { k3a_00A03D60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A03DA0 = GAME_MEMBER(function_A03DA0); extern "C" void k3_00A03DA0(x32::Cpu& c) { k3a_00A03DA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A03FB0 = GAME_REGISTERS(function_A03FB0); extern "C" void k3_00A03FB0(x32::Cpu& c) { k3a_00A03FB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A04000 = GAME_REGISTERS(function_A04000); extern "C" void k3_00A04000(x32::Cpu& c) { k3a_00A04000(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A04A10 = GAME_REGISTERS(function_A04A10); extern "C" void k3_00A04A10(x32::Cpu& c) { k3a_00A04A10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A04B40 = GAME_REGISTERS(function_A04B40); extern "C" void k3_00A04B40(x32::Cpu& c) { k3a_00A04B40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A05C40 = GAME_MEMBER(function_A05C40); extern "C" void k3_00A05C40(x32::Cpu& c) { k3a_00A05C40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A05F10 = GAME_MEMBER(function_A05F10); extern "C" void k3_00A05F10(x32::Cpu& c) { k3a_00A05F10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A06680 = GAME_MEMBER(function_A06680); extern "C" void k3_00A06680(x32::Cpu& c) { k3a_00A06680(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A06740 = GAME_MEMBER(function_A06740); extern "C" void k3_00A06740(x32::Cpu& c) { k3a_00A06740(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A07AB0 = GAME_MEMBER(function_A07AB0); extern "C" void k3_00A07AB0(x32::Cpu& c) { k3a_00A07AB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A07B60 = GAME_MEMBER(function_A07B60); extern "C" void k3_00A07B60(x32::Cpu& c) { k3a_00A07B60(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
