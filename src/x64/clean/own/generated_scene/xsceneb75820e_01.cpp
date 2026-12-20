// xsceneb75820e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xsceneb75820e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xsceneb75820e {
namespace {
// B75820
// to be polished: plain form, because: its answer is in xmm0
void enter_B75820(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14);
    word14 = esi;
    esi = memory<u32>(eax);
    if (esi > 5) goto atB759E7;
    switch (esi) {
    case 0: goto atB75836;
    case 1: case 2: goto atB75954;
    case 3: goto atB758EF;
    case 4: goto atB759E7;
    case 5: goto atB7598E;
    default: x32::trap(c, game::exe::fn::models::BSP_AnimTrack_OutgoingTangent + 0xF); return;
    }
atB75836:
    { const u32 result = u32(ecx); zero = result == 0; }
    fpu.push(memory<float>(eax + 0x10));
    part<float>(wordC, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0xC));
    fpu.push(1.0);
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[0], fpu[2]); fpu.drop();
    fpu.push(memory<float>(eax + 0x14));
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(part<float>(wordC, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.sub(fpu[2], fpu[0]);
    fpu[0] = fpu.mul(fpu[0], fpu[3]);
    fpu.push(part<float>(word10, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.sub(fpu[4], fpu[0]);
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(wordC, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(memory<float>(edx + 4));
    fpu.push(part<float>(word10, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word10, 0) = float(fpu.pop());
    if (zero) goto atB758D1;
    fpu.push(memory<float>(edx + 8));
    esi = word14;
    part<float>(word4, 0) = float(fpu.pop());
    std::swap(fpu[0], fpu[2]);
    fpu[0] = fpu.add(fpu[0], fpu[3]);
    fpu[4] = fpu.mul(fpu[4], fpu[0]); fpu.drop();
    fpu[2] = fpu.add(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    part<float>(word8, 0) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 4));
    fpu[1] = fpu.sub(fpu[1], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], part<float>(word8, 0));
    fpu.push(part<float>(word10, 0));
    fpu[0] = fpu.mul(fpu[0], part<float>(wordC, 0));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu.push(part<float>(word4, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.sub(fpu[0], memory<float>(eax + 8));
    fpu.push(memory<float>(ecx + 8));
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.div(fpu[0], fpu[1]); fpu.drop();
    part<float>(word4, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], part<float>(word4, 0));
    part<float>(word10, 0) = float(fpu.pop());
    { const u32 bits = word10; x0 = {}; x0.u[0] = bits; }
    c.esp = entry + 4; return;
atB758D1:
    fpu[3] = fpu[0]; fpu.drop();
    esi = word14;
    fpu[3] = fpu[0]; fpu.drop();
     fpu.drop();
    fpu[1] = fpu[0]; fpu.drop();
     fpu.drop();
    fpu.push(part<float>(word10, 0));
    fpu[0] = fpu.mul(fpu[0], part<float>(wordC, 0));
    part<float>(word10, 0) = float(fpu.pop());
    { const u32 bits = word10; x0 = {}; x0.u[0] = bits; }
    c.esp = entry + 4; return;
atB758EF:
    { const u32 result = u32(ecx); zero = result == 0; }
    fpu.push(memory<float>(eax + 4));
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(memory<float>(edx + 4));
    fpu.push(part<float>(word10, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(word10, 0) = float(fpu.pop());
    if (zero) goto atB75941;
    fpu.push(memory<float>(edx + 8));
    esi = word14;
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(part<float>(word4, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.sub(fpu[0], memory<float>(eax + 8));
    fpu.push(memory<float>(ecx + 8));
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.div(fpu[0], fpu[1]); fpu.drop();
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 4));
    fpu[1] = fpu.sub(fpu[1], fpu[0]); fpu.drop();
    fpu.push(part<float>(word10, 0));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], part<float>(word4, 0));
    part<float>(word10, 0) = float(fpu.pop());
    { const u32 bits = word10; x0 = {}; x0.u[0] = bits; }
    c.esp = entry + 4; return;
atB75941:
    { const u32 bits = word10; x0 = {}; x0.u[0] = bits; }
     fpu.drop();
    word10 = x0.u[0];
    esi = word14;
    c.esp = entry + 4; return;
atB75954:
    { const u32 result = u32(ecx); zero = result == 0; }
    { const u32 bits = memory<u32>(eax + 0x1C); x0 = {}; x0.u[0] = bits; }
    word10 = x0.u[0];
    if (zero) goto atB759F0;
    fpu.push(memory<float>(edx + 8));
    esi = word14;
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(part<float>(word4, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.sub(fpu[0], memory<float>(eax + 8));
    fpu.push(memory<float>(ecx + 8));
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    fpu[1] = fpu.div(fpu[0], fpu[1]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], part<float>(word10, 0));
    part<float>(word10, 0) = float(fpu.pop());
    { const u32 bits = word10; x0 = {}; x0.u[0] = bits; }
    c.esp = entry + 4; return;
atB7598E:
    fpu.push(memory<float>(edx + 8));
    fpu[0] = fpu.sub(fpu[0], memory<float>(eax + 8));
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax + 0x24));
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x20));
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(part<float>(word4, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = std::fabs(fpu[0]);
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A310));
    fpu.push(part<float>(word4, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto atB759CF;
    fpu[0] = fpu.div(part<float>(word10, 0), fpu[0]);
    esi = word14;
    part<float>(word10, 0) = float(fpu.pop());
    { const u32 bits = word10; x0 = {}; x0.u[0] = bits; }
    c.esp = entry + 4; return;
atB759CF:
     fpu.drop();
    esi = word14;
    fpu.push(part<float>(word10, 0));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF81F0));
    part<float>(word10, 0) = float(fpu.pop());
    { const u32 bits = word10; x0 = {}; x0.u[0] = bits; }
    c.esp = entry + 4; return;
atB759E7:
    x0 = {};
    word10 = x0.u[0];
atB759F0:
    { const u32 bits = word10; x0 = {}; x0.u[0] = bits; }
    esi = word14;
    c.esp = entry + 4; return;
}

// B75A20
// to be polished: plain form, because: its answer is in xmm0
void enter_B75A20(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14);
    word14 = esi;
    esi = memory<u32>(eax);
    if (esi > 5) goto atB75BDF;
    switch (esi) {
    case 0: goto atB75A97;
    case 1: case 2: goto atB75B4C;
    case 3: goto atB75A36;
    case 4: goto atB75BDF;
    case 5: goto atB75B86;
    default: x32::trap(c, game::exe::fn::models::BSP_AnimTrack_IncomingTangent + 0xF); return;
    }
atB75A36:
    { const u32 result = u32(ecx); zero = result == 0; }
    fpu.push(memory<float>(eax + 4));
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(part<float>(word10, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.sub(fpu[0], memory<float>(edx + 4));
    part<float>(word10, 0) = float(fpu.pop());
    if (zero) goto atB75A84;
    fpu.push(memory<float>(edx + 8));
    esi = word14;
    part<float>(wordC, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    fpu.push(part<float>(wordC, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.sub(memory<float>(ecx + 8), fpu[0]);
    fpu[1] = fpu.div(fpu[1], fpu[0]); fpu.drop();
    part<float>(wordC, 0) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 4));
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    fpu.push(part<float>(word10, 0));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], part<float>(wordC, 0));
    part<float>(word10, 0) = float(fpu.pop());
    { const u32 bits = word10; x0 = {}; x0.u[0] = bits; }
    c.esp = entry + 4; return;
atB75A84:
    { const u32 bits = word10; x0 = {}; x0.u[0] = bits; }
     fpu.drop();
    word10 = x0.u[0];
    esi = word14;
    c.esp = entry + 4; return;
atB75A97:
    { const u32 result = u32(ecx); zero = result == 0; }
    fpu.push(memory<float>(eax + 0x10));
    part<float>(wordC, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0xC));
    fpu.push(1.0);
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[0], fpu[2]); fpu.drop();
    fpu.push(memory<float>(eax + 0x14));
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(part<float>(wordC, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.sub(fpu[2], fpu[0]);
    fpu[0] = fpu.mul(fpu[0], fpu[3]);
    fpu.push(part<float>(word10, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.add(fpu[0], fpu[4]);
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    part<float>(wordC, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(part<float>(word10, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.sub(fpu[0], memory<float>(edx + 4));
    part<float>(word10, 0) = float(fpu.pop());
    if (zero) goto atB75B2E;
    fpu.push(memory<float>(edx + 8));
    esi = word14;
    part<float>(word4, 0) = float(fpu.pop());
    std::swap(fpu[0], fpu[2]);
    fpu[0] = fpu.add(fpu[0], fpu[3]);
    fpu[4] = fpu.mul(fpu[4], fpu[0]); fpu.drop();
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[2]);
    fpu[1] = fpu.mul(fpu[1], fpu[0]); fpu.drop();
    part<float>(word8, 0) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 4));
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], part<float>(word8, 0));
    fpu.push(part<float>(wordC, 0));
    fpu[0] = fpu.mul(fpu[0], part<float>(word10, 0));
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    fpu.push(memory<float>(eax + 8));
    fpu.push(part<float>(word4, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.sub(memory<float>(ecx + 8), fpu[0]);
    fpu[1] = fpu.div(fpu[1], fpu[0]); fpu.drop();
    part<float>(word4, 0) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], part<float>(word4, 0));
    part<float>(word10, 0) = float(fpu.pop());
    { const u32 bits = word10; x0 = {}; x0.u[0] = bits; }
    c.esp = entry + 4; return;
atB75B2E:
    fpu[3] = fpu[0]; fpu.drop();
    esi = word14;
    fpu[3] = fpu[0]; fpu.drop();
     fpu.drop();
    fpu[1] = fpu[0]; fpu.drop();
     fpu.drop();
    fpu.push(part<float>(wordC, 0));
    fpu[0] = fpu.mul(fpu[0], part<float>(word10, 0));
    part<float>(word10, 0) = float(fpu.pop());
    { const u32 bits = word10; x0 = {}; x0.u[0] = bits; }
    c.esp = entry + 4; return;
atB75B4C:
    { const u32 result = u32(ecx); zero = result == 0; }
    { const u32 bits = memory<u32>(eax + 0x18); x0 = {}; x0.u[0] = bits; }
    word10 = x0.u[0];
    if (zero) goto atB75BE8;
    fpu.push(memory<float>(edx + 8));
    esi = word14;
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    fpu.push(part<float>(word4, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    fpu[0] = fpu.sub(memory<float>(ecx + 8), fpu[0]);
    fpu[1] = fpu.div(fpu[1], fpu[0]); fpu.drop();
    fpu[0] = fpu.mul(fpu[0], part<float>(word10, 0));
    part<float>(word10, 0) = float(fpu.pop());
    { const u32 bits = word10; x0 = {}; x0.u[0] = bits; }
    c.esp = entry + 4; return;
atB75B86:
    fpu.push(memory<float>(eax + 8));
    fpu[0] = fpu.sub(fpu[0], memory<float>(edx + 8));
    fpu[0] = fpu.mul(fpu[0], memory<float>(eax + 0x1C));
    part<float>(word10, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 0x18));
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(part<float>(word4, 0));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = std::fabs(fpu[0]);
    part<float>(word4, 0) = float(fpu.pop());
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A310));
    fpu.push(part<float>(word4, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto atB75BC7;
    fpu[0] = fpu.div(part<float>(word10, 0), fpu[0]);
    esi = word14;
    part<float>(word10, 0) = float(fpu.pop());
    { const u32 bits = word10; x0 = {}; x0.u[0] = bits; }
    c.esp = entry + 4; return;
atB75BC7:
     fpu.drop();
    esi = word14;
    fpu.push(part<float>(word10, 0));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_CF81F0));
    part<float>(word10, 0) = float(fpu.pop());
    { const u32 bits = word10; x0 = {}; x0.u[0] = bits; }
    c.esp = entry + 4; return;
atB75BDF:
    x0 = {};
    word10 = x0.u[0];
atB75BE8:
    { const u32 bits = word10; x0 = {}; x0.u[0] = bits; }
    esi = word14;
    c.esp = entry + 4; return;
}

// B781F0
void Optimized3dNodeAnimator_InitializeTypeInfo(Optimized3dNodeAnimator* self) {
    if (g_10900C7 != 0) return;
    g_10900C7 = 1;
    self->field_C = kText_cOptimized3dNodeAnimator;
    if (g_10900C5 == 0) {
        g_10900C5 = 1;
        g_10900E8 = kText_c3dNodeAnimator;
        exe::TypeInfo_InitializeRoot(game::exe::var::scene::rootTypeId);
        g_10900E4.address = g_109DB84.address;
        auto* counterSingleton = exe::TypeId_GetCounterSingleton(0);
        const s32 value_4 = counterSingleton->field_4;
        counterSingleton->field_4 = value_4 + 1;
        g_10900E0 = value_4;
    }
    self->field_4 = g_10900E0;
    auto* typeId = g_10900E4.get();
    self->typeId_8.address = addressOf(typeId);
    auto* counterSingleton2 = exe::TypeId_GetCounterSingleton(typeId);
    const s32 value_42 = counterSingleton2->field_4;
    counterSingleton2->field_4 = value_42 + 1;
    self->field_0 = value_42;
}

// B78A90
void PostprocessNodeTracks_Reserve(PostprocessNodeTracks* self, s32 arg1) {
    if (arg1 < 1) arg1 = 1;
    if (self->field_8 >= arg1) return;
    const s32 new_ = exe::operator_new(arg1 * 16);
    for (s32 i = 0; i < self->field_4; ++i) {
        const s32 value = i * 16;
        Object_5* object = pointer<Object_5>(value + new_);
        if (object) {
            Object_7* object2 = pointer<Object_7>(self->field_0 + value);
            object->field_0 = object2->field_0;
            auto* postprocessItemPointers = &object->field_4;
            postprocessItemPointers->field_0 = 0;
            postprocessItemPointers->field_4 = 0;
            postprocessItemPointers->field_8 = 0;
            exe::PostprocessItemPointers_Copy(postprocessItemPointers, self, &object2->field_4);
        }
    }
    const s32 value2 = 0;
    s32* p{};
    s32 j{};
    for (s32 k = 0; k < self->field_4; ++k) {
        Object_8* object3 = pointer<Object_8>(k * 16 + self->field_0 + 4);
        const s32 value_8 = object3->field_8;
        if (value_8 < 0 && value_8 < 1) {
            Object_9* new_2 = pointer<Object_9>(exe::operator_new(4));
            auto* object4 = new_2;
            for (j = 0; j < object3->field_4; ++j) {
                if (object4) at<s32>(object4, j * 4) = at<s32>(object3->field_0, j * 4);
            }
            exe::free(object3->field_0);
            object3->field_0.address = addressOf(new_2);
            object3->field_8 = 1;
        }
        const s32 value_4 = object3->field_4;
        if (value_4 < 0) {
            s32 value3 = value_4 * 4;
            do {
                p = as<s32>(&object3->field_0->items_0[value3]);
                if (p) *p = 0;
                value3 += 4;
            } while (value3 < 0);
        }
        while (object3->field_4 > 0) --object3->field_4;
        object3->field_4 = 0;
        exe::free(object3->field_0);
    }
    exe::free(self->field_0);
    self->field_0 = new_;
    self->field_8 = arg1;
}

// B78D70
void PostprocessNodeTracks_Resize(PostprocessNodeTracks* self, s32 arg1) {
    if (arg1 > self->field_8) exe::PostprocessNodeTracks_Reserve(self, arg1);
    const s32 value_4 = self->field_4;
    if (value_4 < arg1) {
        s32 value = value_4 * 16;
        s32 value2 = arg1 - value_4;
        for (;;) {
            Object_10* object = pointer<Object_10>(self->field_0 + value);
            if (object) {
                object->field_4 = 0;
                object->field_8 = 0;
                object->field_C = 0;
            }
            value += 16;
            const s32 value3 = value2 - 1;
            if (value2 == 1) break;
            value2 = value3;
        }
    }
    s32 i{};
    s32* p{};
    while (arg1 < self->field_4) {
        --self->field_4;
        Object_11* object2 = pointer<Object_11>(self->field_4 * 16 + self->field_0 + 4);
        const s32 value_8 = object2->field_8;
        if (value_8 < 0 && value_8 < 1) {
            Object_12* new_ = pointer<Object_12>(exe::operator_new(4));
            auto* object3 = new_;
            for (i = 0; i < object2->field_4; ++i) {
                if (object3) at<s32>(object3, i * 4) = at<s32>(object2->field_0, i * 4);
            }
            exe::free(object2->field_0);
            object2->field_0.address = addressOf(new_);
            object2->field_8 = 1;
        }
        const s32 value_42 = object2->field_4;
        if (value_42 < 0) {
            s32 value4 = value_42 * 4;
            do {
                p = as<s32>(&object2->field_0->items_0[value4]);
                if (p) *p = 0;
                value4 += 4;
            } while (value4 < 0);
        }
        while (object2->field_4 > 0) --object2->field_4;
        object2->field_4 = 0;
        exe::free(object2->field_0);
    }
    self->field_4 = arg1;
}

// B79740
void AnimationRegistry_RegisterName(AnimationRegistry* self, String* string) {
    auto* object = &self->field_8;
    struct { String part; u8 rest[4]; } string2_{};
    String& string2 = string2_.part;
    exe::STL_AnimationNameTree_Find(object, &string2, string);
    struct { String part; u8 rest[4]; } string3_{};
    String& string3 = string3_.part;
    string3.characters.address = object->field_4.address;
    ::game::checked::checkIteratorOwner(string2.length, addressOf(object));
    if (string2.characters.get() == string3.characters.get()) {
        const s32 value_8 = self->field_8.field_8;
        string3.length = 0;
        string3.characters.address = 0;
        char* characters{};
        s32 length2{};
        if (&string3 == string) {
            length2 = 0;
            characters = nullptr;
        }
        else {
            exe::NativeString_Resize(&string3, string->length, 1);
            length2 = string3.length;
            characters = string3.characters.get();
            if (string->length != 0) std::memcpy(characters, string->characters.get(), u32(length2));
        }
        at<s32>(&string3, 8) = value_8;
        string2.length = 0;
        string2.characters.address = 0;
        exe::NativeString_Resize(&string2, length2, 1);
        auto* characters2 = string2.characters.get();
        if (length2 != 0) std::memcpy(characters2, characters, u32(string2.length));
        at<s32>(&string2, 8) = value_8;
        u32 local[3]{};
        exe::STL_AnimationNameTree_InsertUniquePair(object, local, &string2);
        if (characters2) {
            const s32 value = string2.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters2, value, 1);
        }
        if (characters) {
            auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters, length2 + 1, 1);
        }
    }
    else {
        ::game::checked::checkIteratorNode(string2.length, string2.characters.address);
        (void)at<volatile u32>(string2.characters.address, 0x14);
    }
}

// B79A80
// to polish: 3 places without a name
AnimationRegistry* AnimationRegistry_Construct(AnimationRegistry* self) {
    self->field_0 = kTable_LogicalTextureBase;
    self->field_4 = 1;
    auto* object = &self->field_8;
    self->field_0 = kTable_AnimationRegistry;
    auto* allocateHead = exe::STL_AnimationNameTree_AllocateHead();
    object->field_4.address = addressOf(allocateHead);
    allocateHead[25] = 1;
    auto* child_4 = object->field_4.get();
    at<s32>(child_4, 4) = addressOf(child_4);
    auto* child_42 = object->field_4.get();
    at<s32>(child_42, 0) = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    at<s32>(child_43, 8) = addressOf(child_43);
    object->field_8 = 0;
    self->field_14.field_0 = 0;
    self->field_18 = 0;
    self->field_1C = 0;
    return self;
}

// B79B00
void AnimationRegistry_Destroy(AnimationRegistry* self) {
    self->field_0 = kTable_AnimationRegistry;
    auto* floatArray = &self->field_14;
    exe::FloatArray_Resize(floatArray, 0);
    exe::free(floatArray->field_0);
    auto* child_4 = self->field_8.field_4.get();
    auto* object = &self->field_8;
    u32 local[2]{};
    exe::function_B798C0(object, local, object, at<s32>(child_4, 0), object, child_4);
    exe::free_BF65AC(object->field_4);
    object->field_4.address = 0;
    object->field_8 = 0;
    exe::RefCounted_DestroyBase(self);
}

// B7D820
void ResourceDumpEntries_Resize(ResourceDumpEntries* self, s32 n) {
    if (n > self->field_8) exe::ResourceDumpEntries_Reserve(self, n);
    const s32 value_4 = self->field_4;
    if (value_4 < n) {
        s32 value = value_4 * 12;
        s32 value2 = n - value_4;
        for (;;) {
            Object_19* object = pointer<Object_19>(self->field_0 + value);
            if (object) {
                object->field_0 = 0;
                object->field_4 = 0;
                object->field_8 = 0;
            }
            value += 12;
            const s32 value3 = value2 - 1;
            if (value2 == 1) break;
            value2 = value3;
        }
    }
    while (n < self->field_4) --self->field_4;
    self->field_4 = n;
}

// B7F290
ResourceCachePair* ResourceCachePair_ConstructFromOwnedName(ResourceCachePair* self, s32 extra, s32 arg1, char* to) {
    ResourceCachePair& resourceCachePair = argumentObject<ResourceCachePair>(1);
    auto* child_4 = resourceCachePair.field_4.get();
    const s32 value_0 = resourceCachePair.field_0;
    self->field_0 = 0;
    self->field_4.address = 0;
    if (self != &resourceCachePair) {
        exe::NativeString_Resize(self, value_0, 1);
        if (value_0 != 0) std::memcpy(self->field_4.get(), child_4, u32(self->field_0));
    }
    self->field_8 = extra;
    if (child_4) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, child_4, value_0 + 1, 1);
    }
    return self;
}

// B7F340
ResourceParserEntry* ResourceParserEntry_Construct(ResourceParserEntry* self, s32 extra, s32 arg1, char* to) {
    ResourceParserEntry& resourceParserEntry = argumentObject<ResourceParserEntry>(1);
    auto* child_4 = resourceParserEntry.field_4.get();
    const s32 value_0 = resourceParserEntry.field_0;
    self->field_0 = 0;
    self->field_4.address = 0;
    if (self != &resourceParserEntry) {
        exe::NativeString_Resize(self, value_0, 1);
        if (value_0 != 0) std::memcpy(self->field_4.get(), child_4, u32(self->field_0));
    }
    self->field_8 = extra;
    if (child_4) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, child_4, value_0 + 1, 1);
    }
    return self;
}

// B7F6A0
ResourceNameTree* ResourceNameTree_AllocateNode(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    auto* allocate2 = as<ResourceNameTree>(allocate(28u));
    if (allocate2) exe::ResourceNameTree_ConstructNode(allocate2, arg1, arg2, arg3, arg4, arg5);
    return allocate2;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::models::BSP_AnimTrack_OutgoingTangent), "auto_scene", "AnimTrack_OutgoingTangent", enter_B75820},
    {s32(game::exe::fn::models::BSP_AnimTrack_IncomingTangent), "auto_scene", "AnimTrack_IncomingTangent", enter_B75A20},
    {EXE_ROW(fn::render::BSP_Optimized3dNodeAnimator_InitializeTypeInfo), "auto_scene", "Optimized3dNodeAnimator_InitializeTypeInfo", GAME_MEMBER(Optimized3dNodeAnimator_InitializeTypeInfo)},
    {EXE_ROW(fn::other::BSP_PostprocessNodeTracks_Reserve), "auto_scene", "PostprocessNodeTracks_Reserve", GAME_MEMBER(PostprocessNodeTracks_Reserve)},
    {EXE_ROW(fn::postprocessNodeTracks::resize), "auto_scene", "PostprocessNodeTracks_Resize", GAME_MEMBER(PostprocessNodeTracks_Resize)},
    {EXE_ROW(fn::scene::registerName), "auto_scene", "AnimationRegistry_RegisterName", GAME_MEMBER(AnimationRegistry_RegisterName)},
    {EXE_ROW(fn::models::BSP_AnimationRegistry_Construct), "auto_scene", "AnimationRegistry_Construct", GAME_MEMBER(AnimationRegistry_Construct)},
    {EXE_ROW(fn::scene::AnimationRegistry_Destroy), "auto_scene", "AnimationRegistry_Destroy", GAME_MEMBER(AnimationRegistry_Destroy)},
    {EXE_ROW(fn::resourceDumpEntries::resize), "auto_scene", "ResourceDumpEntries_Resize", GAME_MEMBER(ResourceDumpEntries_Resize)},
    {EXE_ROW(fn::scene::ResourceCachePair_ConstructFromOwnedName), "auto_scene", "ResourceCachePair_ConstructFromOwnedName", GAME_REGISTERS(ResourceCachePair_ConstructFromOwnedName)},
    {EXE_ROW(fn::scene::ResourceParserEntry_Construct), "auto_scene", "ResourceParserEntry_Construct", GAME_REGISTERS(ResourceParserEntry_Construct)},
    {EXE_ROW(fn::scene::ResourceNameTree_AllocateNode), "auto_scene", "ResourceNameTree_AllocateNode", GAME_STDCALL(ResourceNameTree_AllocateNode)},
};
extern "C" const x32::Fn k3a_00B781F0 = GAME_MEMBER(Optimized3dNodeAnimator_InitializeTypeInfo); extern "C" void k3_00B781F0(x32::Cpu& c) { k3a_00B781F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B78A90 = GAME_MEMBER(PostprocessNodeTracks_Reserve); extern "C" void k3_00B78A90(x32::Cpu& c) { k3a_00B78A90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B78D70 = GAME_MEMBER(PostprocessNodeTracks_Resize); extern "C" void k3_00B78D70(x32::Cpu& c) { k3a_00B78D70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B79A80 = GAME_MEMBER(AnimationRegistry_Construct); extern "C" void k3_00B79A80(x32::Cpu& c) { k3a_00B79A80(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
