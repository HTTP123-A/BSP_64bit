// xphysicsc37b50e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xphysicsc37b50e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xphysicsc37b50e {
namespace {
// C37B50
// to polish: 8 places without a name
void Dyn_LCPSolver_WriteBackVelocities(Object_1* object) {
    if (object->field_EAA0 > 1) {
        auto* object2 = &object->field_C;
        s32 value = 48;
        s32 value2 = 1;
        for (;;) {
            auto* child_EA6C = object->field_EA6C.get();
            auto* child_0 = object2->field_0.get();
            auto* child_4 = child_0->field_4.get();
            auto* p = as<Vec3>(advance(child_EA6C, value));
            ++value2;
            object2 = advance(object2, 4);
            child_4->field_0 = at<float>(child_EA6C, value) + child_4->field_0;
            child_4->field_4 = p->y + child_4->field_4;
            child_4->field_8 = p->z + child_4->field_8;
            auto* p2 = as<Vec3>(advance(object->field_EA6C.get(), value + 12));
            auto* child_42 = child_0->field_4.get();
            auto* p3 = &child_42->field_C;
            p3->x = child_42->field_C.x + p2->x;
            p3->y = p2->y + p3->y;
            p3->z = p2->z + p3->z;
            child_0->field_58 = -1;
            auto* child_EA6C2 = object->field_EA6C.get();
            Object_6* object3 = pointer<Object_6>(at<s32>(object2, -4));
            auto* child_43 = object3->field_4.get();
            auto* p4 = as<Vec3>(&child_43->field_20);
            auto* p5 = as<Vec3>(advance(child_EA6C2, value + 24));
            p4->x = child_43->field_20 + at<float>(child_EA6C2, value + 24);
            p4->y = p5->y + p4->y;
            p4->z = p5->z + p4->z;
            auto* child_EA6C3 = object->field_EA6C.get();
            auto* p6 = as<Vec3>(&child_EA6C3->items_24[value]);
            auto* child_44 = object3->field_4.get();
            auto* p7 = &child_44->field_2C;
            const s32 value3 = value + 48;
            p7->x = at<float>(child_EA6C3, value + 36) + child_44->field_2C.x;
            p7->y = p6->y + p7->y;
            p7->z = p6->z + p7->z;
            if (value2 >= object->field_EAA0) break;
            value = value3;
        }
    }
}

// C385B0
Object_9* DYN_ConvexMeshShape_SupportPointF64Interface(ConvexMeshShape_Dyn* self, Object_9* object, Object_10* object2, Object_11* object3) {
    Vec3 place{};
    place.x = float(object2->field_0);
    place.y = float(object2->field_8);
    place.z = float(object2->field_10);
    const s32 value_210 = self->field_210;
    const double value_4 = object3->field_4;
    const double value_0 = object3->field_0;
    const double value_8 = object3->field_8;
    const double x = place.x;
    const double y = place.y;
    const double z = place.z;
    place.x = float(value_8 * z + value_4 * y + value_0 * x);
    const double value = object3->field_10 * y + object3->field_C * x + object3->field_14 * z;
    place.y = float(value);
    const double value2 = z * object3->field_20 + x * object3->field_18 + y * object3->field_1C;
    place.z = float(value2);
    Vec3 place2{};
    exe::DYN_ConvexHull_FindSupportVertex(value_210, &place2, &place);
    const double x2 = place2.x;
    const double y2 = place2.y;
    const double z2 = place2.z;
    const double value_24 = object3->field_24;
    const double value3 = object3->field_18 * z2 + value_0 * x2 + y2 * object3->field_C + value_24;
    place.x = float(value3);
    const double value_28 = object3->field_28;
    const double value4 = object3->field_10 * y2 + value_4 * x2 + object3->field_1C * z2 + value_28;
    place.y = float(value4);
    const double value_2C = object3->field_2C;
    const double value5 = z2 * object3->field_20 + x2 * value_8 + y2 * object3->field_14 + value_2C;
    place.z = float(value5);
    const double y3 = place.y;
    const double z3 = place.z;
    object->field_0 = place.x;
    object->field_8 = y3;
    object->field_10 = z3;
    return object;
}

// C3FFE0
void DYN_SAPBroadPhaseManager2_CreatePair(Object_13* object, u32 arg1, u32 arg2) {
    auto* pair = exe::DYN_SAPProxy_FindPair(arg2, arg1);
    if (pair) return;
    if (object->field_AC.get() == pair) {
        auto* malloc = exe::malloc(16000);
        auto* object2 = as<Object_15>(&malloc->field_C);
        s32 value = 999;
        s32 value2{};
        for (;;) {
            object2->field_0.address = addressOf(&object2->field_4);
            object2 = advance(object2, 16);
            value2 = value - 1;
            if (value == 1) break;
            value = value2;
        }
        malloc->field_3E7C = value2;
        const u32 value_A8 = object->field_A8;
        object->field_AC.address = addressOf(malloc);
        if (object->field_A4 == value_A8) {
            const u32 value3 = value_A8 * 2 + 2;
            object->field_A8 = value3;
            auto* new_ = exe::operator_new(value3 * 4);
            auto* p = new_;
            for (u32 i = 0u; i < object->field_A4; ++i) {
                if (p) p[i] = object->field_A0.get()[i];
            }
            auto* child_A0 = object->field_A0.get();
            if (child_A0) exe::free(child_A0);
            object->field_A0.address = addressOf(new_);
        }
        auto* p2 = as<Ref<Object_14>>(object->field_A0.get() + s32(object->field_A4));
        if (p2) (*p2).address = addressOf(malloc);
        ++object->field_A4;
    }
    auto* child_AC = object->field_AC.get();
    auto* child_C = child_AC->field_C.get();
    ++object->field_C0.field_10;
    object->field_AC.address = addressOf(child_C);
    child_AC->field_C.address = addressOf(&object->field_C0);
    child_AC->field_8.address = object->field_C0.field_8.address;
    object->field_C0.field_8->field_C.address = addressOf(child_AC);
    object->field_C0.field_8.address = addressOf(child_AC);
    if (arg1 >= arg2) {
        child_AC->field_4 = arg1;
        child_AC->field_0 = arg2;
        exe::DYN_SAPProxy_AppendPair(arg1, child_AC);
        exe::DYN_SAPProxy_AppendPair(arg2, child_AC);
        return;
    }
    child_AC->field_0 = arg1;
    child_AC->field_4 = arg2;
    exe::DYN_SAPProxy_AppendPair(arg1, child_AC);
    exe::DYN_SAPProxy_AppendPair(arg2, child_AC);
}

// C40140
// to be polished: plain form, because: instruction rdtsc
void enter_C40140(Cpu& c) {   // laneC6 17.12: regenerated by plain.py with the alloca fix (esp is c.esp: _alloca_probe_16 C0F700 moves it at run time)
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false, less = false;
    push(c, ebp);
    ebp = esp;
    eax = 0x104Cu;
    esp -= eax;
    push(c, ebx);
    push(c, esi);
    esi = ecx;
    push(c, edi);
    memory<u32>(ebp - 0x28) = esi;
    { const u64 time = x32::rdtsc(); eax = u32(time); edx = u32(time >> 32); }
    eax = memory<u32>(esi + 0x240);
    ebx = 0;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(ebp - 0x48) = edx;
    memory<u32>(ebp - 0xC) = eax;
    if (zero) goto atC407F0;
    edi = eax;
    edi = edi << 4;
    edi += 8;
    if (edi > 0x400u) goto atC40192;
    eax = edi;
    enter(c, esp, game::exe::fn::other::fn_C0F700, game::exe::fn::other::DYN_SAPBroadPhaseManager2_BatchPending_00C40140 + 0x44);
    eax = esp;
    if (eax == ebx) goto atC401A8;
    memory<u32>(eax) = 0xCCCCu;
    goto atC401A5;
atC40192:
    push(c, edi);
    enter(c, esp, game::exe::fn::shared::malloc, game::exe::fn::other::DYN_SAPBroadPhaseManager2_BatchPending_00C40140 + 0x58);  // _malloc
    esp += 4;
    if (eax == ebx) goto atC401A8;
    memory<u32>(eax) = 0xDDDDu;
atC401A5:
    eax += 8;
atC401A8:
    { const u32 left = edi, right = 0x400u, result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(ebp - 8) = eax;
    if (!carry && !zero) goto atC401C8;
    eax = edi;
    enter(c, esp, game::exe::fn::other::fn_C0F700, game::exe::fn::other::DYN_SAPBroadPhaseManager2_BatchPending_00C40140 + 0x7A);
    eax = esp;
    if (eax == ebx) goto atC401DE;
    memory<u32>(eax) = 0xCCCCu;
    goto atC401DB;
atC401C8:
    push(c, edi);
    enter(c, esp, game::exe::fn::shared::malloc, game::exe::fn::other::DYN_SAPBroadPhaseManager2_BatchPending_00C40140 + 0x8E);  // _malloc
    esp += 4;
    if (eax == ebx) goto atC401DE;
    memory<u32>(eax) = 0xDDDDu;
atC401DB:
    eax += 8;
atC401DE:
    memory<u32>(ebp - 4) = eax;
    eax = memory<u32>(esi + 0x1E4);
    ecx = esi + 0x1E8;
    if (eax == ecx) goto atC401FB;
atC401F1:
    memory<u32>(eax + 0x40) = ebx;
    eax = memory<u32>(eax + 0x4C);
    if (eax != ecx) goto atC401F1;
atC401FB:
    eax = memory<u32>(esi + 0x130);
    ecx = esi + 0x134;
    if (eax == ecx) goto atC4021A;
    goto atC40210;
atC40210:
    memory<u32>(eax + 0x40) = ebx;
    eax = memory<u32>(eax + 0x4C);
    if (eax != ecx) goto atC40210;
atC4021A:
    eax = esi + 0x24;
    memory<u32>(ebp - 0x1C) = 0x20u;
    memory<u32>(ebp - 0x18) = eax;
    goto atC40233;
atC40230:
    esi = memory<u32>(ebp - 0x28);
atC40233:
    edi = memory<u32>(ebp - 0xC);
    ecx = 0;
    if (s32(edi) <= 0) goto atC4029C;
    eax = memory<u32>(ebp - 8);
    eax += 8;
atC40242:
    edx = memory<u32>(esi + 0x23C);
    edx = memory<u32>(edx + ecx * 4);
    memory<u8>(edx + 0x38) = u8(1);
    edx = memory<u32>(esi + 0x23C);
    edx = memory<u32>(edx + ecx * 4);
    ebx = eax - 8;
    edx += 4;
    if (ebx == 0) goto atC40271;
    ebx = memory<u32>(esi + 0x23C);
    ebx = memory<u32>(ebx + ecx * 4);
    ebx |= 1;
    memory<u32>(eax - 4) = ebx;
atC40271:
    if (eax == 0) goto atC40281;
    ebx = memory<u32>(esi + 0x23C);
    ebx = memory<u32>(ebx + ecx * 4);
    memory<u32>(eax + 4) = ebx;
atC40281:
    ebx = memory<u32>(ebp - 0x1C);
    fpu.push(memory<float>(ebx + edx - 0x20));
    ecx += 1;
    memory<float>(eax - 8) = float(fpu.pop());
    eax += 0x10u;
    { const u32 left = ecx, right = edi, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    fpu.push(memory<float>(ebx + edx - 0x14));
    memory<float>(eax - 0x10) = float(fpu.pop());
    if (less) goto atC40242;
atC4029C:
    push(c, 0x1000u);
    eax = ebp - 0x104C;
    push(c, 0);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memset, game::exe::fn::other::DYN_SAPBroadPhaseManager2_BatchPending_00C40140 + 0x16F);  // _memset
    esi = edi + edi;
    esp += 0xCu;
    ecx = 0;
    if (s32(esi) <= 0) goto atC4034D;
atC402C0:
    edx = memory<u32>(ebp - 8);
    { const u32 bits = memory<u32>(edx + ecx * 8); x0 = {}; x0.u[0] = bits; }
    memory<u32>(ebp - 0x2C) = x0.u[0];
    edx = memory<u32>(ebp - 0x2C);
    eax = edx;
    eax = eax >> 31;
    eax = ~eax;
    eax += 1;
    eax |= 0x80000000u;
    eax ^= edx;
    edx = eax;
    edx &= 0xFFu;
    edx = edx << 4;
    memory<u32>(ebp + edx - 0x104C) += 1;
    edx = ebp + edx - 0x104C;
    edx = high(eax);
    edx = edx << 4;
    memory<u32>(ebp + edx - 0x1048) += 1;
    edx = ebp + edx - 0x1048;
    edx = eax;
    edx = edx >> 16;
    edx &= 0xFFu;
    eax = eax >> 24;
    edx = edx << 4;
    memory<u32>(ebp + edx - 0x1044) += 1;
    eax = eax << 4;
    memory<u32>(ebp + eax - 0x1040) += 1;
    edx = ebp + edx - 0x1044;
    eax = ebp + eax - 0x1040;
    ecx += 1;
    if (s32(ecx) < s32(esi)) goto atC402C0;
atC4034D:
    ecx = 0;
    edx = 0;
    esi = 0;
    edi = 0;
    eax = ebp - 0x1048;
    memory<u32>(ebp - 0x10) = 0x100u;
atC40362:
    ebx = memory<u32>(eax - 4);
    memory<u32>(eax - 4) = ecx;
    ecx += ebx;
    ebx = memory<u32>(eax);
    memory<u32>(eax) = edx;
    edx += ebx;
    ebx = memory<u32>(eax + 4);
    memory<u32>(eax + 4) = esi;
    esi += ebx;
    ebx = memory<u32>(eax + 8);
    memory<u32>(eax + 8) = edi;
    edi += ebx;
    eax += 0x10u;
    { const u32 left = memory<u32>(ebp - 0x10), right = 1, result = u32(left - right); memory<u32>(ebp - 0x10) = result; zero = result == 0; }
    memory<u32>(ebp - 0x14) = ebx;
    if (!zero) goto atC40362;
    esi = memory<u32>(ebp - 0xC);
    edi = memory<u32>(ebp - 4);
    esi += esi;
    if (s32(esi) <= 0) goto atC404DA;
    ecx = memory<u32>(ebp - 8);
atC4039F:
    { const u32 bits = memory<u32>(ecx); x0 = {}; x0.u[0] = bits; }
    memory<u32>(ebp - 0x30) = x0.u[0];
    edx = memory<u32>(ebp - 0x30);
    eax = edx;
    eax = eax >> 31;
    eax = ~eax;
    eax += 1;
    eax ^= edx;
    eax &= 0xFFu;
    eax = eax << 4;
    edx = ebp + eax - 0x104C;
    eax = memory<u32>(edx);
    ebx = eax + 1;
    memory<u32>(edx) = ebx;
    edx = memory<u32>(ecx);
    memory<u32>(edi + eax * 8) = edx;
    edx = memory<u32>(ecx + 4);
    ecx += 8;
    { const u32 left = esi, right = 1, result = u32(left - right); esi = result; zero = result == 0; }
    memory<u32>(edi + eax * 8 + 4) = edx;
    if (!zero) goto atC4039F;
    esi = memory<u32>(ebp - 0xC);
    eax = edi;
    esi += esi;
    goto atC403F0;
atC403F0:
    { const u32 bits = memory<u32>(eax); x0 = {}; x0.u[0] = bits; }
    memory<u32>(ebp - 0x34) = x0.u[0];
    ecx = memory<u32>(ebp - 0x34);
    edx = ecx;
    edx = edx >> 31;
    edx = ~edx;
    edx += 1;
    edx ^= ecx;
    ecx = high(edx);
    ecx = ecx << 4;
    edx = ebp + ecx - 0x1048;
    ecx = memory<u32>(edx);
    ebx = ecx + 1;
    memory<u32>(edx) = ebx;
    ebx = memory<u32>(eax);
    edx = memory<u32>(ebp - 8);
    memory<u32>(edx + ecx * 8) = ebx;
    ebx = memory<u32>(eax + 4);
    eax += 8;
    { const u32 left = esi, right = 1, result = u32(left - right); esi = result; zero = result == 0; }
    memory<u32>(edx + ecx * 8 + 4) = ebx;
    if (!zero) goto atC403F0;
    esi = memory<u32>(ebp - 0xC);
    ecx = edx;
    esi += esi;
    ebx = ebx;
atC40440:
    { const u32 bits = memory<u32>(ecx); x0 = {}; x0.u[0] = bits; }
    memory<u32>(ebp - 0x3C) = x0.u[0];
    edx = memory<u32>(ebp - 0x3C);
    eax = edx;
    eax = eax >> 31;
    eax = ~eax;
    eax += 1;
    eax ^= edx;
    eax = eax >> 16;
    eax &= 0xFFu;
    eax = eax << 4;
    edx = ebp + eax - 0x1044;
    eax = memory<u32>(edx);
    ebx = eax + 1;
    memory<u32>(edx) = ebx;
    edx = memory<u32>(ecx);
    memory<u32>(edi + eax * 8) = edx;
    edx = memory<u32>(ecx + 4);
    ecx += 8;
    { const u32 left = esi, right = 1, result = u32(left - right); esi = result; zero = result == 0; }
    memory<u32>(edi + eax * 8 + 4) = edx;
    if (!zero) goto atC40440;
    esi = memory<u32>(ebp - 0xC);
    ecx = edi;
    esi += esi;
    esp = esp;
atC40490:
    { const u32 bits = memory<u32>(ecx); x0 = {}; x0.u[0] = bits; }
    memory<u32>(ebp - 0x38) = x0.u[0];
    edx = memory<u32>(ebp - 0x38);
    eax = edx;
    eax = eax >> 31;
    eax = ~eax;
    eax += 1;
    eax |= 0x80FFFFFFu;
    eax ^= edx;
    eax = eax >> 24;
    eax = eax << 4;
    edx = ebp + eax - 0x1040;
    eax = memory<u32>(edx);
    ebx = eax + 1;
    memory<u32>(edx) = ebx;
    ebx = memory<u32>(ecx);
    edx = memory<u32>(ebp - 8);
    memory<u32>(edx + eax * 8) = ebx;
    ebx = memory<u32>(ecx + 4);
    ecx += 8;
    { const u32 left = esi, right = 1, result = u32(left - right); esi = result; zero = result == 0; }
    memory<u32>(edx + eax * 8 + 4) = ebx;
    if (!zero) goto atC40490;
    goto atC404DD;
atC404DA:
    edx = memory<u32>(ebp - 8);
atC404DD:
    eax = memory<u32>(ebp - 0xC);
    esi = memory<u32>(ebp - 0x18);
    eax += eax;
    { const u32 result = u32(eax); zero = result == 0; less = s32(result) < 0; }
    memory<u32>(ebp - 0x14) = esi;
    if (less || zero) goto atC4065F;
    ecx = edx + eax * 8 - 8;
    memory<u32>(ebp - 0x10) = ecx;
    memory<u32>(ebp - 0x18) = eax;
    ebx = ebx;
atC40500:
    if (memory<u32>(esi - 0x14) != 0) goto atC4059D;
    push(c, 0x3E80u);
    enter(c, esp, game::exe::fn::shared::malloc, game::exe::fn::other::DYN_SAPBroadPhaseManager2_BatchPending_00C40140 + 0x3D4);  // _malloc
    ebx = eax;
    esp += 4;
    eax = ebx + 0xC;
    ecx = 0x3E7u;
atC40521:
    edx = eax + 4;
    memory<u32>(eax) = edx;
    eax += 0x10u;
    ecx -= 1;
    if (ecx != 0) goto atC40521;
    memory<u32>(ebx + 0x3E7C) = ecx;
    eax = memory<u32>(esi - 0x18);
    { const u32 left = memory<u32>(esi - 0x1C), right = eax, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi - 0x14) = ebx;
    if (!zero) goto atC4058A;
    eax = eax + eax + 2;
    memory<u32>(esi - 0x18) = eax;
    eax += eax;
    eax += eax;
    push(c, eax);
    enter(c, esp, game::exe::fn::memory::takeBytes, game::exe::fn::other::DYN_SAPBroadPhaseManager2_BatchPending_00C40140 + 0x410);  // operator_new
    edi = eax;
    eax = 0;
    esp += 4;
    if (memory<u32>(esi - 0x1C) <= eax) goto atC40577;
    ecx = edi;
    edi = edi;
atC40560:
    if (ecx == 0) goto atC4056C;
    edx = memory<u32>(esi - 0x20);
    edx = memory<u32>(edx + eax * 4);
    memory<u32>(ecx) = edx;
atC4056C:
    eax += 1;
    ecx += 4;
    if (eax < memory<u32>(esi - 0x1C)) goto atC40560;
atC40577:
    eax = memory<u32>(esi - 0x20);
    if (eax == 0) goto atC40587;
    push(c, eax);
    enter(c, esp, game::exe::fn::crt::free, game::exe::fn::other::DYN_SAPBroadPhaseManager2_BatchPending_00C40140 + 0x444);  // _free_00bf6989
    esp += 4;
atC40587:
    memory<u32>(esi - 0x20) = edi;
atC4058A:
    eax = memory<u32>(esi - 0x1C);
    ecx = memory<u32>(esi - 0x20);
    eax = ecx + eax * 4;
    if (eax == 0) goto atC40599;
    memory<u32>(eax) = ebx;
atC40599:
    memory<u32>(esi - 0x1C) += 1;
atC4059D:
    ecx = memory<u32>(esi - 0x14);
    edx = memory<u32>(ecx + 0xC);
    memory<u32>(esi + 0x10) += 1;
    memory<u32>(esi - 0x14) = edx;
    eax = esi;
    memory<u32>(ecx + 0xC) = eax;
    edx = memory<u32>(esi + 8);
    memory<u32>(ecx + 8) = edx;
    eax = memory<u32>(esi + 8);
    memory<u32>(eax + 0xC) = ecx;
    eax = memory<u32>(ebp - 0x10);
    memory<u32>(esi + 8) = ecx;
    edx = memory<u32>(eax);
    memory<u32>(ecx) = edx;
    eax = memory<u32>(eax + 4);
    { const u8 result = u8(u8(eax) & 1); zero = result == 0; }
    edx = memory<u32>(ebp - 0x1C);
    memory<u32>(ecx + 4) = eax;
    if (zero) goto atC405DA;
    eax &= 0xFFFFFFFEu;
    memory<u32>(eax + edx) = ecx;
    goto atC405E1;
atC405DA:
    eax &= 0xFFFFFFFEu;
    memory<u32>(eax + edx + 0xC) = ecx;
atC405E1:
    if (memory<u32>(ebp - 0x14) == esi) goto atC405EB;
    eax = ebp - 0x14;
    goto atC405F1;
atC405EB:
    memory<u32>(ebp - 0x20) = ecx;
    eax = ebp - 0x20;
atC405F1:
    edx = memory<u32>(eax);
    edi = memory<u32>(edx + 8);
    ebx = esi - 0x10;
    if (edi == ebx) goto atC4061B;
    { const u32 bits = memory<u32>(ecx); x0 = {}; x0.u[0] = bits; }
    memory<u32>(ebp - 0x24) = x0.u[0];
    fpu.push(memory<float>(ebp - 0x24));
atC40609:
    fpu.push(memory<float>(edi));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
    if (carry || zero) goto atC40619;
    edi = memory<u32>(edi + 8);
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    edx = memory<u32>(edx + 8);
    if (!zero) goto atC40609;
atC40619:
     fpu.drop();
atC4061B:
    if (edx == ecx) goto atC40648;
    if (memory<u32>(edx + 8) == ecx) goto atC40648;
    eax = memory<u32>(ecx + 8);
    edi = memory<u32>(ecx + 0xC);
    memory<u32>(eax + 0xC) = edi;
    eax = memory<u32>(ecx + 0xC);
    edi = memory<u32>(ecx + 8);
    memory<u32>(eax + 8) = edi;
    memory<u32>(ecx + 0xC) = edx;
    eax = memory<u32>(edx + 8);
    memory<u32>(ecx + 8) = eax;
    eax = memory<u32>(edx + 8);
    memory<u32>(eax + 0xC) = ecx;
    memory<u32>(edx + 8) = ecx;
atC40648:
    memory<u32>(ebp - 0x10) -= 8;
    { const u32 left = memory<u32>(ebp - 0x18), right = 1, result = u32(left - right); memory<u32>(ebp - 0x18) = result; zero = result == 0; }
    memory<u32>(ebp - 0x14) = ecx;
    if (!zero) goto atC40500;
    edi = memory<u32>(ebp - 4);
    edx = memory<u32>(ebp - 8);
atC4065F:
    eax = memory<u32>(ebp - 0x1C);
    eax += 4;
    esi += 0x34u;
    { const u32 left = eax, right = 0x2Cu, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(ebp - 0x18) = esi;
    memory<u32>(ebp - 0x1C) = eax;
    if (less) goto atC40230;
    if (edx == 0) goto atC40690;
    { const u32 left = memory<u32>(edx - 8), right = 0xDDDDu, result = u32(left - right); zero = result == 0; }
    eax = edx - 8;
    if (!zero) goto atC40690;
    push(c, eax);
    enter(c, esp, game::exe::fn::shared::free, game::exe::fn::other::DYN_SAPBroadPhaseManager2_BatchPending_00C40140 + 0x54D);  // _free_00bf9dc8
    esp += 4;
atC40690:
    if (edi == 0) goto atC406A9;
    { const u32 left = memory<u32>(edi - 8), right = 0xDDDDu, result = u32(left - right); zero = result == 0; }
    eax = edi - 8;
    if (!zero) goto atC406A9;
    push(c, eax);
    enter(c, esp, game::exe::fn::shared::free, game::exe::fn::other::DYN_SAPBroadPhaseManager2_BatchPending_00C40140 + 0x566);  // _free_00bf9dc8
    esp += 4;
atC406A9:
    edi = memory<u32>(ebp - 0x28);
    edx = 0;
    memory<u32>(edi + 0x240) = edx;
    if (memory<u32>(edi + 0xD0) == edx) goto atC40705;
    eax = memory<u32>(edi + 0xBC);
    ecx = edi + 0xC0;
    if (memory<u32>(eax + 0xC) == ecx) goto atC406D8;
    ecx = ecx;
atC406D0:
    eax = memory<u32>(eax + 0xC);
    if (memory<u32>(eax + 0xC) != ecx) goto atC406D0;
atC406D8:
    esi = memory<u32>(edi + 0xAC);
    memory<u32>(eax + 0xC) = esi;
    eax = memory<u32>(edi + 0xBC);
    memory<u32>(edi + 0xBC) = ecx;
    ecx = edi + 0xB0;
    memory<u32>(edi + 0xAC) = eax;
    memory<u32>(edi + 0xC8) = ecx;
    memory<u32>(edi + 0xD0) = edx;
atC40705:
    eax = memory<u32>(edi + 0x20);
    ecx = edi + 0x24;
    { const u32 left = eax, right = ecx, result = u32(left - right); zero = result == 0; }
    memory<u32>(ebp - 4) = eax;
    if (zero) goto atC407F0;
    goto atC40720;
atC40720:
    eax = memory<u32>(eax + 4);
    if ((u8(eax) & 1) == 0) goto atC407DC;
    edx = memory<u32>(ebp - 4);
    ebx = memory<u32>(edx + 0xC);
    eax &= 0xFFFFFFFEu;
    eax += 4;
    esi = eax;
    eax = edi + 0x24;
    if (ebx == eax) goto atC407DC;
atC40744:
    ecx = memory<u32>(ebx + 4);
    if ((u8(ecx) & 1) == 0) goto atC407C8;
    ecx &= 0xFFFFFFFEu;
    fpu.push(memory<float>(ecx + 4));
    memory<float>(ebp - 0x24) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0xC));
    memory<float>(ebp - 0x20) = float(fpu.pop());
    fpu.push(memory<float>(ebp - 0x20));
    fpu.push(memory<float>(ebp - 0x24));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    if (!carry && !zero) goto atC407D8;
    eax = memory<u32>(ebp - 4);
    edx = memory<u32>(eax + 4);
    edx &= 0xFFFFFFFEu;
    if (memory<u8>(edx + 0x1C) == 0) goto atC4077A;
    if (memory<u8>(ecx + 0x1C) != 0) goto atC407C4;
atC4077A:
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto atC407C8;
    fpu.push(memory<float>(esi + 0x10));
    fpu.push(memory<float>(ecx + 8));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto atC407C8;
    fpu.push(memory<float>(esi + 0x14));
    fpu.push(memory<float>(ecx + 0xC));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto atC407C8;
    fpu.push(memory<float>(ecx + 0x10));
    fpu.push(memory<float>(esi));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto atC407C8;
    fpu.push(memory<float>(ecx + 0x14));
    fpu.push(memory<float>(esi + 4));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto atC407C8;
    fpu.push(memory<float>(ecx + 0x18));
    fpu.push(memory<float>(esi + 8));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (!carry && !zero) goto atC407C8;
    push(c, ecx);
    push(c, edx);
    enter(c, esp, game::exe::fn::other::DYN_SAPBroadPhaseManager2_CreatePair_00C3FFE0, game::exe::fn::other::DYN_SAPBroadPhaseManager2_BatchPending_00C40140 + 0x682);  // DYN_SAPBroadPhaseManager2_CreatePair_00C3FFE0
    goto atC407C8;
atC407C4:
     fpu.drop();
     fpu.drop();
atC407C8:
    ebx = memory<u32>(ebx + 0xC);
    eax = edi + 0x24;
    if (ebx != eax) goto atC40744;
    goto atC407DC;
atC407D8:
     fpu.drop();
     fpu.drop();
atC407DC:
    ecx = memory<u32>(ebp - 4);
    eax = memory<u32>(ecx + 0xC);
    ecx = edi + 0x24;
    { const u32 left = eax, right = ecx, result = u32(left - right); zero = result == 0; }
    memory<u32>(ebp - 4) = eax;
    if (!zero) goto atC40720;
atC407F0:
    esp = ebp - 0x1058;
    edi = pop(c);
    esi = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
}

// C40D80
void DYN_SAPProxy_RemovePairReferenceAt(Object_16* object, s32 arg1) {
    auto* child_3C = object->field_3C.get();
    child_3C->items_0[arg1] = at<s32>(child_3C, s32(object->field_40) * 4 + -4);
    const u32 value = object->field_40 - 1;
    if (value > object->field_40) {
        if (value > object->field_44) {
            object->field_44 = value;
            auto* new_ = as<Object_17>(exe::operator_new(value * 4));
            auto* object2 = new_;
            for (u32 i = 0u; i < object->field_40; ++i) {
                if (object2) object2->items_0[i] = object->field_3C->items_0[i];
            }
            auto* child_3C2 = object->field_3C.get();
            if (child_3C2) exe::free(child_3C2);
            object->field_3C.address = addressOf(new_);
        }
        for (u32 j = object->field_40; j < value; ++j) {
            auto* p = &object->field_3C->items_0[j];
            if (p) *p = 0;
        }
    }
    object->field_40 = value;
}

// C421B0
void DYN_Engine_DestroyStorage(Object_18* object) {
    auto* child_C = object->field_C.get();
    if (child_C) {
        exe::DYN_ProfileNode_DeleteTree(*child_C);
        exe::free_BF65AC(child_C);
    }
    const s32 value_10 = object->field_10;
    if (value_10 != 0) {
        exe::DYN_TaskManager_Destroy(value_10);
        exe::free_BF65AC(value_10);
    }
    const s32 value_0 = object->field_0;
    if (value_0 != 0) exe::free(value_0);
}

// C42230
// to polish: 34 places without a name
void Dyn_LCPSolver_SolveFrictionRows(Dyn* self) {
    s32 value_EAA8 = self->field_EAA8;
    const s32 value = value_EAA8 * 48;
    auto* object = as<Object_22>(advance(self->field_EA7C.get(), value));
    auto* object2 = as<Object_24>(advance(self->field_EA80.get(), value));
    if (value_EAA8 < value_EAA8 + self->field_EAA4) {
        auto* object3 = as<Object_25>(advance(object2, 20));
        auto* object4 = as<Object_26>(advance(object, 20));
        do {
            auto* child_EA84 = self->field_EA84.get();
            auto* child_EA6C = self->field_EA6C.get();
            const s32 value2 = s16(at<u16>(child_EA84, value_EAA8 * 4 + 2)) * 48;
            const s32 value3 = s16(at<u16>(child_EA84, value_EAA8 * 4)) * 48;
            const float x = at<float>(object4, -12) * at<float>(child_EA6C, value3 + 8);
            const float x2 = at<float>(object4, -16) * at<float>(child_EA6C, value3 + 4) + at<float>(child_EA6C, value3) * object->field_0 + x;
            const float x3 = at<float>(child_EA6C, value3 + 20) * object4->field_0;
            const float x4 = at<float>(object4, -4) * at<float>(child_EA6C, value3 + 16) + at<float>(object4, -8) * at<float>(child_EA6C, value3 + 12) + x3;
            const float x5 = object4->field_C * at<float>(child_EA6C, value2 + 8);
            const float x6 = object4->field_8 * at<float>(child_EA6C, value2 + 4) + object4->field_4 * at<float>(child_EA6C, value2) + x5;
            const float x7 = self->field_EA88.get()[value_EAA8] - x2 - x4 - x6;
            const float x8 = object4->field_18 * at<float>(child_EA6C, value2 + 20);
            const float x9 = object4->field_14 * at<float>(child_EA6C, value2 + 16) + object4->field_10 * at<float>(child_EA6C, value2 + 12) + x8;
            const float x_0 = self->field_EA8C->items_0[value_EAA8];
            const float x10 = (x7 - x9) * self->field_EA98.get()[value_EAA8] + x_0;
            const s32 value4 = (value_EAA8 - self->field_EAA8) * 4;
            auto* child_EA8C = self->field_EA8C.get();
            float x11 = at<float>(self->field_EA9C, value4) * at<float>(child_EA8C, value4);
            const float x12 = -x11;
            if (x12 > x10) {
                x11 = x12;
            }
            else if (!(x10 > x11)) x11 = x10;
            const float x13 = x11 - child_EA8C->items_0[value_EAA8];
            child_EA8C->items_0[value_EAA8] = x11;
            auto* object5 = as<Object_29>(advance(self->field_EA6C.get(), value3));
            const float x14 = at<float>(object3, -16) * x13;
            const float x15 = at<float>(object3, -12) * x13;
            object5->field_0 = object5->field_0 + object2->field_0 * x13;
            object5->field_4 = x14 + object5->field_4;
            object5->field_8 += x15;
            auto* p = as<Vec3>(advance(self->field_EA6C.get(), value3 + 12));
            const float x16 = at<float>(object3, -4) * x13;
            const float x17 = x13 * object3->field_0;
            p->x = p->x + at<float>(object3, -8) * x13;
            p->y += x16;
            p->z += x17;
            auto* object6 = as<Object_29>(advance(self->field_EA6C.get(), value2));
            const float x18 = object3->field_8 * x13;
            const float x19 = object3->field_C * x13;
            object6->field_0 = object6->field_0 + object3->field_4 * x13;
            object6->field_4 += x18;
            object6->field_8 += x19;
            auto* p2 = as<Vec3>(advance(self->field_EA6C.get(), value2 + 12));
            const float x20 = object3->field_14 * x13;
            const float x21 = x13 * object3->field_18;
            object = advance(object, 48);
            object2 = advance(object2, 48);
            object4 = advance(object4, 48);
            p2->x = p2->x + object3->field_10 * x13;
            object3 = advance(object3, 48);
            ++value_EAA8;
            p2->y += x20;
            p2->z = x21 + p2->z;
        } while (value_EAA8 < self->field_EAA8 + self->field_EAA4);
    }
}

// C42530
// to polish: 43 places without a name
void Dyn_LCPSolver_SolveNormalRows(Dyn* self) {
    auto* child_EA7C = self->field_EA7C.get();
    auto* child_EA80 = self->field_EA80.get();
    auto* object = as<Object_32>(advance(child_EA80, 20));
    auto* object2 = as<Object_33>(advance(child_EA7C, 20));
    s32 value = 0;
    while (value < self->field_EAA4) {
        auto* child_EA84 = self->field_EA84.get();
        const float x_0 = child_EA7C->field_0;
        const float x = at<float>(object2, -12);
        const float x2 = at<float>(object2, -4);
        const float x3 = at<float>(object2, -8);
        const float x_02 = object2->field_0;
        const float x_8 = object2->field_8;
        const float x_4 = object2->field_4;
        auto* child_EA6C = self->field_EA6C.get();
        const float x_C = object2->field_C;
        const float x_14 = object2->field_14;
        const float x_10 = object2->field_10;
        const s32 value2 = s16(at<u16>(child_EA84, value * 4)) * 48;
        const float x4 = at<float>(object2, -16);
        const s32 value3 = s16(at<u16>(child_EA84, value * 4 + 2)) * 48;
        const float x_18 = object2->field_18;
        const float x5 = at<float>(child_EA6C, value2 + 4) * x4 + at<float>(child_EA6C, value2) * x_0 + at<float>(child_EA6C, value2 + 8) * x;
        const float x6 = at<float>(child_EA6C, value2 + 20) * x_02;
        const float x7 = at<float>(child_EA6C, value2 + 16) * x2 + x3 * at<float>(child_EA6C, value2 + 12) + x6;
        const float x8 = at<float>(child_EA6C, value3 + 4) * x_8 + x_4 * at<float>(child_EA6C, value3) + at<float>(child_EA6C, value3 + 8) * x_C;
        const float x9 = self->field_EA88.get()[value] - x5 - x7 - x8;
        const float x10 = at<float>(child_EA6C, value3 + 20) * x_18;
        const float x11 = at<float>(child_EA6C, value3 + 16) * x_14 + at<float>(child_EA6C, value3 + 12) * x_10 + x10;
        auto* child_EA8C = self->field_EA8C.get();
        const float x_03 = child_EA8C->items_0[value];
        float x12 = (x9 - x11) * self->field_EA98.get()[value] + x_03;
        if (0.0f > x12) x12 = 0.0f;
        const float x13 = x12 - child_EA8C->items_0[value];
        child_EA8C->items_0[value] = x12;
        auto* object3 = as<Object_29>(advance(self->field_EA6C.get(), value2));
        const float x_04 = child_EA80->field_0;
        const float x14 = at<float>(object, -16);
        const float x15 = at<float>(object, -12);
        object3->field_0 = x_04 * x13 + object3->field_0;
        object3->field_4 += x14 * x13;
        object3->field_8 = x15 * x13 + object3->field_8;
        auto* p = as<Vec3>(advance(self->field_EA6C.get(), value2 + 12));
        const float x16 = at<float>(object, -8);
        const float x17 = at<float>(object, -4);
        const float x_05 = object->field_0;
        p->x += x16 * x13;
        p->y = x17 * x13 + p->y;
        p->z = x_05 * x13 + p->z;
        const float x_42 = object->field_4;
        const float x_82 = object->field_8;
        const float x_C2 = object->field_C;
        auto* child_EA6C2 = self->field_EA6C.get();
        auto* object4 = as<Object_29>(advance(child_EA6C2, value3));
        object4->field_0 = at<float>(child_EA6C2, value3) + x_42 * x13;
        object4->field_4 = x_82 * x13 + object4->field_4;
        object4->field_8 += x_C2 * x13;
        auto* p2 = as<Vec3>(advance(self->field_EA6C.get(), value3 + 12));
        const float x_102 = object->field_10;
        const float x_142 = object->field_14;
        const float x_182 = object->field_18;
        p2->x = x_102 * x13 + p2->x;
        p2->y += x_142 * x13;
        p2->z += x13 * x_182;
        auto* object5 = as<Object_29>(advance(self->field_EA6C.get(), value2));
        auto* object6 = as<Object_29>(advance(self->field_EA6C.get(), value3));
        const float x18 = x4 * object5->field_1C + object5->field_18 * x_0 + object5->field_20 * x;
        const float x19 = object5->field_28 * x2 + object5->field_24 * x3 + object5->field_2C * x_02;
        const float x20 = object6->field_1C * x_8 + object6->field_18 * x_4 + object6->field_20 * x_C;
        const float x21 = self->field_EA90.get()[value] - x18 - x19 - x20;
        const float x22 = object6->field_28 * x_14 + x_10 * object6->field_24 + object6->field_2C * x_18;
        auto* child_EA94 = self->field_EA94.get();
        const float child_EA942 = child_EA94[value];
        float x23 = (x21 - x22) * self->field_EA98.get()[value] + child_EA942;
        if (0.0f > x23) x23 = 0.0f;
        const float x24 = x23 - child_EA94[value];
        child_EA94[value] = x23;
        auto* p3 = as<Vec3>(advance(self->field_EA6C.get(), value2 + 24));
        p3->x += x_04 * x24;
        p3->y = x14 * x24 + p3->y;
        p3->z += x15 * x24;
        auto* p4 = as<Vec3>(&self->field_EA6C->items_24[value2]);
        p4->x = x16 * x24 + p4->x;
        p4->y += x17 * x24;
        p4->z = x_05 * x24 + p4->z;
        auto* p5 = as<Vec3>(advance(self->field_EA6C.get(), value3 + 24));
        p5->x += x_42 * x24;
        p5->y = x_82 * x24 + p5->y;
        p5->z = x_C2 * x24 + p5->z;
        auto* p6 = as<Vec3>(&self->field_EA6C->items_24[value3]);
        p6->x += x_102 * x24;
        child_EA7C = advance(child_EA7C, 48);
        object2 = advance(object2, 48);
        child_EA80 = advance(child_EA80, 48);
        ++value;
        p6->y += x_142 * x24;
        object = advance(object, 48);
        p6->z += x24 * x_182;
    }
}

// C42BA0
void Dyn_LCPSolver_ApplyWarmStart(Object_34* batch) {
    auto* child_EA8C = batch->field_EA8C.get();
    s32 value = 0;
    s32 value2 = 0;
    while (value < batch->field_EAA4) {
        auto* child_EA84 = batch->field_EA84.get();
        Vec3* p = pointer<Vec3>(batch->field_EA80 + value2);
        const s32 value3 = s16(at<u16>(child_EA84, value * 4)) * 48;
        const float x_0 = child_EA8C->field_0;
        const s32 value4 = s16(at<u16>(child_EA84, value * 4 + 2)) * 48;
        const float x = p->y * x_0;
        Vec3* p2 = pointer<Vec3>(batch->field_EA6C + value3);
        const float x2 = x_0 * p->z;
        p2->x = p2->x + p->x * x_0;
        p2->y += x;
        p2->z += x2;
        Vec3* p3 = pointer<Vec3>(batch->field_EA80 + value2 + 12);
        const float x_02 = child_EA8C->field_0;
        const float x3 = p3->y * x_02;
        Vec3* p4 = pointer<Vec3>(value3 + batch->field_EA6C + 12);
        const float x4 = x_02 * p3->z;
        p4->x = p4->x + x_02 * p3->x;
        p4->y += x3;
        p4->z += x4;
        Vec3* p5 = pointer<Vec3>(batch->field_EA80 + value2 + 24);
        const float x_03 = child_EA8C->field_0;
        const float x5 = p5->y * x_03;
        Vec3* p6 = pointer<Vec3>(batch->field_EA6C + value4);
        const float x6 = x_03 * p5->z;
        p6->x = p5->x * x_03 + p6->x;
        p6->y = x5 + p6->y;
        p6->z += x6;
        Vec3* p7 = pointer<Vec3>(batch->field_EA80 + value2 + 36);
        const float x_04 = child_EA8C->field_0;
        const float x7 = p7->y * x_04;
        Vec3* p8 = pointer<Vec3>(value4 + batch->field_EA6C + 12);
        const float x8 = x_04 * p7->z;
        p8->x = p8->x + p7->x * x_04;
        p8->y = x7 + p8->y;
        p8->z += x8;
        Vec3* p9 = pointer<Vec3>(batch->field_EA80 + value2);
        const float x_05 = batch->field_EA94->items_0[value];
        const float x9 = p9->y * x_05;
        Vec3* p10 = pointer<Vec3>(value3 + batch->field_EA6C + 24);
        const float x10 = x_05 * p9->z;
        p10->x = p10->x + p9->x * x_05;
        p10->y += x9;
        p10->z = x10 + p10->z;
        Vec3* p11 = pointer<Vec3>(batch->field_EA80 + value2 + 12);
        const float x_06 = batch->field_EA94->items_0[value];
        const float x11 = p11->y * x_06;
        Vec3* p12 = pointer<Vec3>(value3 + batch->field_EA6C + 36);
        const float x12 = x_06 * p11->z;
        p12->x = p12->x + p11->x * x_06;
        p12->y = x11 + p12->y;
        child_EA8C = advance(child_EA8C, 4);
        ++value;
        p12->z += x12;
        Vec3* p13 = pointer<Vec3>(batch->field_EA80 + value2 + 24);
        const float x13 = at<float>(batch->field_EA94, value * 4 + -4);
        const float x14 = p13->y * x13;
        Vec3* p14 = pointer<Vec3>(value4 + batch->field_EA6C + 24);
        const float x15 = x13 * p13->z;
        p14->x = p14->x + x13 * p13->x;
        p14->y += x14;
        p14->z = x15 + p14->z;
        Vec3* p15 = pointer<Vec3>(batch->field_EA80 + value2 + 36);
        const float x16 = at<float>(batch->field_EA94, value * 4 + -4);
        value2 += 48;
        const float x17 = p15->y * x16;
        Vec3* p16 = pointer<Vec3>(value4 + batch->field_EA6C + 36);
        const float x18 = x16 * p15->z;
        p16->x = p16->x + x16 * p15->x;
        p16->y += x17;
        p16->z = x18 + p16->z;
    }
}

// C44000
Object_38* Dyn_ProfileNode_Construct(s32 extra, Object_38* object, s32 arg2) {
    object->field_4 = 0;
    object->field_8 = 0;
    object->field_C = 0;
    auto* characterString = &object->field_10;
    characterString->field_18 = 15;
    characterString->field_14 = 0;
    characterString->field_4 = 0;
    exe::CharacterString_AssignCounted(characterString, extra, s32(std::strlen(as<char>(pointer<void>(extra)))));
    object->field_2C = arg2;
    object->field_38 = 0;
    object->field_3C = 0;
    object->field_40 = 0;
    object->field_30 = 0;
    object->field_34 = 0;
    return object;
}

// C48BE0
void DYN_GeneralConvex_ProjectContact(Object_40* object) {
    object->field_78->field_0 = 1;
    object->field_70 = 0.019999999552965164;
    const double value_88 = object->field_88;
    const double value_80 = object->field_80;
    const double value_90 = object->field_90;
    auto* object2 = &object->field_78->field_4;
    const double value = 1.0 / std::sqrt(value_88 * value_88 + value_80 * value_80 + value_90 * value_90);
    object->field_80 = value * object->field_80;
    object->field_88 = value * object->field_88;
    object->field_90 = value * object->field_90;
    const double value2 = (object->field_1C0 - object->field_1D8) * object->field_80;
    const double value3 = (object->field_1D0 - object->field_1E8) * object->field_90;
    const double value4 = value2 + (object->field_1C8 - object->field_1E0) * object->field_88 + value3;
    object->field_1C0 = object->field_80 * value4 + object->field_1D8;
    object->field_1C8 = object->field_88 * value4 + object->field_1E0;
    object->field_1D0 = value4 * object->field_90 + object->field_1E8;
    Object_44* object3 = pointer<Object_44>(object->field_0->field_4 + 8);
    const double value_1D8 = object->field_1D8;
    const double value_1E0 = object->field_1E0;
    const double value_1E8 = object->field_1E8;
    const double value5 = float(object->field_1C8 - object3->field_28);
    const double value6 = float(object->field_1C0 - object3->field_24);
    const double value7 = float(object->field_1D0 - object3->field_2C);
    const double value8 = object3->field_8 * value7 + object3->field_0 * value6 + object3->field_4 * value5;
    object2->field_0 = float(value8);
    const double value9 = object3->field_10 * value5 + object3->field_C * value6 + object3->field_14 * value7;
    object2->field_4 = float(value9);
    const double value10 = value6 * object3->field_18 + value5 * object3->field_1C + value7 * object3->field_20;
    object2->field_8 = float(value10);
    auto* child_4 = object->field_4->field_4.get();
    auto* object4 = as<Object_47>(advance(child_4, 8));
    const double value11 = float(value_1E0 - object4->field_28);
    const double value12 = float(value_1D8 - child_4->field_2C);
    const double value13 = float(value_1E8 - object4->field_2C);
    const double value14 = object4->field_8 * value13 + object4->field_0 * value12 + object4->field_4 * value11;
    object2->field_C = float(value14);
    const double value15 = object4->field_10 * value11 + object4->field_C * value12 + object4->field_14 * value13;
    object2->field_10 = float(value15);
    const double value16 = value12 * object4->field_18 + value11 * object4->field_1C + value13 * object4->field_20;
    object2->field_14 = float(value16);
    object2->field_18 = float(object->field_80);
    object2->field_1C = float(object->field_88);
    object2->field_20 = float(object->field_90);
}

// ---- functions whose arguments come in registers
void enter_C37B50(Cpu& c) { enterPrivate(c, 0, [&] { return Dyn_LCPSolver_WriteBackVelocities(incoming<Object_1*>(c.edx)); }); }
void enter_C3FFE0(Cpu& c) { enterPrivate(c, 2, [&] { return DYN_SAPBroadPhaseManager2_CreatePair(incoming<Object_13*>(c.edi), incomingArgument<u32>(c, 0), incomingArgument<u32>(c, 1)); }); }
void enter_C40D80(Cpu& c) { enterPrivate(c, 1, [&] { return DYN_SAPProxy_RemovePairReferenceAt(incoming<Object_16*>(c.esi), incomingArgument<s32>(c, 0)); }); }
void enter_C42BA0(Cpu& c) { enterPrivate(c, 0, [&] { return Dyn_LCPSolver_ApplyWarmStart(incoming<Object_34*>(c.eax)); }); }
void enter_C44000(Cpu& c) { enterPrivate(c, 2, [&] { return Dyn_ProfileNode_Construct(incoming<s32>(c.edx), incomingArgument<Object_38*>(c, 0), incomingArgument<s32>(c, 1)); }); }
void enter_C48BE0(Cpu& c) { enterPrivate(c, 0, [&] { return DYN_GeneralConvex_ProjectContact(incoming<Object_40*>(c.esi)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::other::Dyn_LCPSolver_WriteBackVelocities), "auto_physics", "Dyn_LCPSolver_WriteBackVelocities", enter_C37B50},
    {EXE_ROW(fn::dyn::convexMeshShapeSupportPointF64Interface), "auto_physics", "DYN_ConvexMeshShape_SupportPointF64Interface", GAME_MEMBER(DYN_ConvexMeshShape_SupportPointF64Interface)},
    {s32(game::exe::fn::other::DYN_SAPBroadPhaseManager2_CreatePair_00C3FFE0), "auto_physics", "DYN_SAPBroadPhaseManager2_CreatePair", enter_C3FFE0},
    {s32(game::exe::fn::other::DYN_SAPBroadPhaseManager2_BatchPending_00C40140), "auto_physics", "DYN_SAPBroadPhaseManager2_BatchPending", enter_C40140},
    {s32(game::exe::fn::other::DYN_SAPProxy_RemovePairReferenceAt_00C40D80), "auto_physics", "DYN_SAPProxy_RemovePairReferenceAt", enter_C40D80},
    {EXE_ROW(fn::physics::DYN_Engine_DestroyStorage), "auto_physics", "DYN_Engine_DestroyStorage", GAME_STDCALL(DYN_Engine_DestroyStorage)},
    {EXE_ROW(fn::physics::Dyn_LCPSolver_SolveFrictionRows), "auto_physics", "Dyn_LCPSolver_SolveFrictionRows", GAME_MEMBER(Dyn_LCPSolver_SolveFrictionRows)},
    {EXE_ROW(fn::physics::Dyn_LCPSolver_SolveNormalRows), "auto_physics", "Dyn_LCPSolver_SolveNormalRows", GAME_MEMBER(Dyn_LCPSolver_SolveNormalRows)},
    {s32(game::exe::fn::other::Dyn_LCPSolver_ApplyWarmStart), "auto_physics", "Dyn_LCPSolver_ApplyWarmStart", enter_C42BA0},
    {s32(game::exe::fn::other::Dyn_ProfileNode_Construct), "auto_physics", "Dyn_ProfileNode_Construct", enter_C44000},
    {s32(game::exe::fn::other::DYN_GeneralConvex_ProjectContact_00C48BE0), "auto_physics", "DYN_GeneralConvex_ProjectContact", enter_C48BE0},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00C44000 = &::game::xphysicsc37b50e::enter_C44000; extern "C" void k3_00C44000(x32::Cpu& c) { k3a_00C44000(c); }   // K3 direct target (batch 6: adapter of this module)
