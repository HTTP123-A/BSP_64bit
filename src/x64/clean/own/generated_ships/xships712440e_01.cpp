// xships712440e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xships712440e_calls.h"
#include "../auto/plain_support.h"
#include "own/ships/loose_parts.h"

namespace game::xships712440e {
namespace {
// 712440
// to be polished: plain form, because: plain form asked for
void enter_712440(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1], &x2 = c.x[2];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40);
    u32 &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50);
    u32 &word54 = memory<u32>(entry - 0x54), &word58 = memory<u32>(entry - 0x58), &word5C = memory<u32>(entry - 0x5C), &word60 = memory<u32>(entry - 0x60);
    u32 &word64 = memory<u32>(entry - 0x64), &word68 = memory<u32>(entry - 0x68), &word6C = memory<u32>(entry - 0x6C), &word70 = memory<u32>(entry - 0x70);
    u32 &word74 = memory<u32>(entry - 0x74), &word78 = memory<u32>(entry - 0x78), &word7C = memory<u32>(entry - 0x7C), &word80 = memory<u32>(entry - 0x80);
    u32 &word84 = memory<u32>(entry - 0x84), &word88 = memory<u32>(entry - 0x88), &word8C = memory<u32>(entry - 0x8C), &word90 = memory<u32>(entry - 0x90);
    u32 &word94 = memory<u32>(entry - 0x94), &word98 = memory<u32>(entry - 0x98);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A248); x0 = {}; x0.u[0] = bits; }
    word80 = ebx;
    word84 = ebp;
    word88 = esi;
    word8C = edi;
    esi = ecx;
    edi = memory<u32>(esi + 0x160);
    word4C = x0.u[0];
    word48 = x0.u[0];
    word44 = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A244); x0 = {}; x0.u[0] = bits; }
    edi += 0x3Cu;
    word58 = x0.u[0];
    word54 = x0.u[0];
    word50 = x0.u[0];
    ebx = memory<u32>(edi + 4);
    { const u32 left = ebx, right = memory<u32>(edi + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    part<u8>(word7C, 3) = u8(0);
    if (carry || zero) goto at712498;
    enter(c, entry - 0x8C, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_UnitPartCollisionNode_BuildShapes + 0x58);  // LIBCRT_unmatched_00bf6713
at712498:
    word60 = edi;
    word5C = ebx;
at7124A0:
    edi = memory<u32>(esi + 0x160);
    ebp = memory<u32>(edi + 0x44);
    edi += 0x3Cu;
    if (memory<u32>(edi + 4) <= ebp) goto at7124B6;
    enter(c, entry - 0x8C, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_UnitPartCollisionNode_BuildShapes + 0x76);  // LIBCRT_unmatched_00bf6713
at7124B6:
    eax = word60;
    if (eax == 0) goto at7124C2;
    if (eax == edi) goto at7124C7;
at7124C2:
    enter(c, entry - 0x8C, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_UnitPartCollisionNode_BuildShapes + 0x87);  // LIBCRT_unmatched_00bf6713
at7124C7:
    if (ebx == ebp) goto at712887;
    { const u32 left = word60, right = 0, result = u32(left - right); zero = result == 0; }
    part<u8>(word7C, 3) = u8(1);
    if (!zero) goto at7124E0;
    enter(c, entry - 0x8C, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_UnitPartCollisionNode_BuildShapes + 0xA0);  // LIBCRT_unmatched_00bf6713
at7124E0:
    eax = word60;
    if (ebx < memory<u32>(eax + 8)) goto at7124EE;
    enter(c, entry - 0x8C, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_UnitPartCollisionNode_BuildShapes + 0xAE);  // LIBCRT_unmatched_00bf6713
at7124EE:
    edx = word60;
    { const u32 left = ebx, right = memory<u32>(edx + 8), result = u32(left - right); carry = left < right; }
    ecx = memory<u32>(ebx + 4);
    word70 = ecx;
    if (carry) goto at712503;
    enter(c, entry - 0x8C, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_UnitPartCollisionNode_BuildShapes + 0xC3);  // LIBCRT_unmatched_00bf6713
at712503:
    eax = memory<u32>(ebx);
    word6C = eax;
    eax = memory<u32>(esi + 0x16C);
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(word7C, 2) = u8(1);
    if (zero) goto at712642;
    ecx = memory<u32>(esi + 0x170);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 4)); ecx = result; zero = result == 0; }
    if (zero) goto at712642;
    ebp = 1;
    edi = 0x10u;
    word78 = ebp;
    word74 = edi;
at712540:
    ecx = memory<u32>(esi + 0x16C);
    if (ecx == 0) goto at712642;
    eax = memory<u32>(esi + 0x170);
    eax -= ecx;
    eax = u32(s32(eax) >> 4);
    if (ebp >= eax) goto at712642;
    if (ecx == 0) goto at712574;
    eax = memory<u32>(esi + 0x170);
    eax -= ecx;
    eax = u32(s32(eax) >> 4);
    if (ebp < eax) goto at712579;
at712574:
    enter(c, entry - 0x8C, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_UnitPartCollisionNode_BuildShapes + 0x139);  // LIBCRT_unmatched_00bf6713
at712579:
    eax = memory<u32>(esi + 0x16C);
    ecx = memory<u32>(eax + edi + 8);
    eax += edi;
    { const u32 left = memory<u32>(eax + 4), right = ecx, result = u32(left - right); carry = left < right; zero = result == 0; }
    word68 = eax;
    word64 = ecx;
    if (carry || zero) goto at712597;
    enter(c, entry - 0x8C, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_UnitPartCollisionNode_BuildShapes + 0x157);  // LIBCRT_unmatched_00bf6713
at712597:
    ecx = memory<u32>(esi + 0x16C);
    if (ecx == 0) goto at7125B0;
    eax = memory<u32>(esi + 0x170);
    eax -= ecx;
    eax = u32(s32(eax) >> 4);
    if (ebp < eax) goto at7125B5;
at7125B0:
    enter(c, entry - 0x8C, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_UnitPartCollisionNode_BuildShapes + 0x175);  // LIBCRT_unmatched_00bf6713
at7125B5:
    eax = memory<u32>(esi + 0x16C);
    ebx = memory<u32>(eax + edi + 8);
    eax += edi;
    if (memory<u32>(eax + 4) <= ebx) goto at7125CB;
    enter(c, entry - 0x8C, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_UnitPartCollisionNode_BuildShapes + 0x18B);  // LIBCRT_unmatched_00bf6713
at7125CB:
    ecx = memory<u32>(esi + 0x16C);
    if (ecx == 0) goto at7125E4;
    eax = memory<u32>(esi + 0x170);
    eax -= ecx;
    eax = u32(s32(eax) >> 4);
    if (ebp < eax) goto at7125E9;
at7125E4:
    enter(c, entry - 0x8C, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_UnitPartCollisionNode_BuildShapes + 0x1A9);  // LIBCRT_unmatched_00bf6713
at7125E9:
    ebp = memory<u32>(esi + 0x16C);
    ebp += edi;
    edi = memory<u32>(ebp + 4);
    if (edi <= memory<u32>(ebp + 8)) goto at7125FE;
    enter(c, entry - 0x8C, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_UnitPartCollisionNode_BuildShapes + 0x1BE);  // LIBCRT_unmatched_00bf6713
at7125FE:
    if (edi == ebx) goto at712611;
at712602:
    edx = word70;
    if (memory<u32>(edi) == edx) goto at712611;
    edi += 4;
    if (edi != ebx) goto at712602;
at712611:
    if (ebp == word68) goto at71261C;
    enter(c, entry - 0x8C, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_UnitPartCollisionNode_BuildShapes + 0x1DC);  // LIBCRT_unmatched_00bf6713
at71261C:
    { const u32 left = edi, right = word64, result = u32(left - right); zero = result == 0; }
    ebx = word5C;
    if (!zero) goto at71263D;
    word78 += 1;
    word74 += 0x10u;
    ebp = word78;
    edi = word74;
    goto at712540;
at71263D:
    part<u8>(word7C, 2) = u8(0);
at712642:
    eax = word60;
    if (ebx < memory<u32>(eax + 8)) goto at712650;
    enter(c, entry - 0x8C, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_UnitPartCollisionNode_BuildShapes + 0x210);  // LIBCRT_unmatched_00bf6713
at712650:
    ecx = entry - 0x34;
    word90 = ecx;
    ecx = memory<u32>(ebx);
    edx = entry - 0x40;
    word94 = edx;
    enter(c, entry - 0x94, game::exe::fn::other::BSP_PartShape_CopyLocalBounds, game::exe::fn::other::BSP_UnitPartCollisionNode_BuildShapes + 0x221);  // PartShape_CopyLocalBounds
    { const u8 left = part<u8>(word7C, 2), right = 0, result = u8(left - right); zero = result == 0; }
    { const u32 bits = memory<u32>(game::exe::var::nowhere); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(game::exe::var::data::data_F87578); x1 = {}; x1.u[0] = bits; }
    { const u32 bits = memory<u32>(game::exe::var::data::data_F8757C); x2 = {}; x2.u[0] = bits; }
    wordC = esi;
    word28 = game::exe::var::rdata::rdata_CFD768;
    word18 = x0.u[0];
    word24 = x0.u[0];
    word14 = x1.u[0];
    word20 = x1.u[0];
    word10 = x2.u[0];
    word1C = x2.u[0];
    if (zero) goto at71275A;
    eax = word70;
    ebx = memory<u32>(esi + 0x18C);
    ecx = word6C;
    edi = esi + 0x188;
    edx = entry - 0x28;
    word8 = eax;
    eax = memory<u32>(ebx + 4);
    word90 = edx;
    word94 = eax;
    word4 = ecx;
    word98 = ebx;
    ecx = edi;
    enter(c, entry - 0x98, game::exe::fn::other::BSP_CollisionShapeList_BuyNode, game::exe::fn::other::BSP_UnitPartCollisionNode_BuildShapes + 0x2AA);  // CollisionShapeList_BuyNode
    word90 = 1;
    ecx = edi;
    ebp = eax;
    enter(c, entry - 0x90, game::exe::fn::other::STL_xlen_throw_00711ed0, game::exe::fn::other::BSP_UnitPartCollisionNode_BuildShapes + 0x2B5);  // STL_xlen_throw_00711ed0
    memory<u32>(ebx + 4) = ebp;
    ecx = memory<u32>(ebp + 4);
    memory<u32>(ecx) = ebp;
    eax = memory<u32>(edi + 4);
    ebx = memory<u32>(eax + 4);
    if (ebx != eax) goto at71270C;
    enter(c, entry - 0x8C, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_UnitPartCollisionNode_BuildShapes + 0x2CC);  // LIBCRT_unmatched_00bf6713
at71270C:
    if (ebx != memory<u32>(edi + 4)) goto at712716;
    enter(c, entry - 0x8C, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_UnitPartCollisionNode_BuildShapes + 0x2D6);  // LIBCRT_unmatched_00bf6713
at712716:
    edx = entry - 0x34;
    word90 = edx;
    eax = entry - 0x40;
    word94 = eax;
    ecx = ebx + 8;
    enter(c, entry - 0x94, game::exe::fn::planes::setBounds, game::exe::fn::other::BSP_UnitPartCollisionNode_BuildShapes + 0x2E8);  // CollisionShape_SetBounds
    eax = memory<u32>(edi + 4);
    ebx = memory<u32>(eax + 4);
    if (ebx != eax) goto at712737;
    enter(c, entry - 0x8C, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_UnitPartCollisionNode_BuildShapes + 0x2F7);  // LIBCRT_unmatched_00bf6713
at712737:
    if (ebx != memory<u32>(edi + 4)) goto at712741;
    enter(c, entry - 0x8C, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_UnitPartCollisionNode_BuildShapes + 0x301);  // LIBCRT_unmatched_00bf6713
at712741:
    ecx = memory<u32>(esi + 0xF8);
    ebx += 8;
    if (ecx >= ::ships::kMostParts) { ::ships::tooManyParts(); goto at7127CB; }   // memreview
    memory<u32>(esi + ecx * 4 + 0xD0) = ebx;
    memory<u32>(esi + 0xF8) += 1;
    goto at7127CB;
at71275A:
    edx = word70;
    ebp = memory<u32>(esi + 0x198);
    eax = word6C;
    edi = esi + 0x194;
    ecx = entry - 0x28;
    word90 = ecx;
    word8 = edx;
    edx = memory<u32>(ebp + 4);
    word94 = edx;
    word98 = ebp;
    ecx = edi;
    word4 = eax;
    enter(c, entry - 0x98, game::exe::fn::other::BSP_CollisionShapeList_BuyNode, game::exe::fn::other::BSP_UnitPartCollisionNode_BuildShapes + 0x34D);  // CollisionShapeList_BuyNode
    word90 = 1;
    ecx = edi;
    ebx = eax;
    enter(c, entry - 0x90, game::exe::fn::other::STL_xlen_throw_00711ed0, game::exe::fn::other::BSP_UnitPartCollisionNode_BuildShapes + 0x358);  // STL_xlen_throw_00711ed0
    memory<u32>(ebp + 4) = ebx;
    eax = memory<u32>(ebx + 4);
    memory<u32>(eax) = ebx;
    eax = memory<u32>(edi + 4);
    ebx = memory<u32>(eax + 4);
    if (ebx != eax) goto at7127AF;
    enter(c, entry - 0x8C, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_UnitPartCollisionNode_BuildShapes + 0x36F);  // LIBCRT_unmatched_00bf6713
at7127AF:
    if (ebx != memory<u32>(edi + 4)) goto at7127B9;
    enter(c, entry - 0x8C, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_UnitPartCollisionNode_BuildShapes + 0x379);  // LIBCRT_unmatched_00bf6713
at7127B9:
    ecx = entry - 0x34;
    word90 = ecx;
    edx = entry - 0x40;
    word94 = edx;
    ecx = ebx + 8;
    enter(c, entry - 0x94, game::exe::fn::planes::setBounds, game::exe::fn::other::BSP_UnitPartCollisionNode_BuildShapes + 0x38B);  // CollisionShape_SetBounds
at7127CB:
    fpu.push(part<float>(word40, 0));
    fpu.push(part<float>(word4C, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at7127E5;
    { const u32 bits = word40; x0 = {}; x0.u[0] = bits; }
    word4C = x0.u[0];
at7127E5:
    fpu.push(part<float>(word3C, 0));
    fpu.push(part<float>(word48, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at7127FF;
    { const u32 bits = word3C; x0 = {}; x0.u[0] = bits; }
    word48 = x0.u[0];
at7127FF:
    fpu.push(part<float>(word38, 0));
    fpu.push(part<float>(word44, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at712819;
    { const u32 bits = word38; x0 = {}; x0.u[0] = bits; }
    word44 = x0.u[0];
at712819:
    fpu.push(part<float>(word58, 0));
    fpu.push(part<float>(word34, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at712833;
    { const u32 bits = word34; x0 = {}; x0.u[0] = bits; }
    word58 = x0.u[0];
at712833:
    fpu.push(part<float>(word54, 0));
    fpu.push(part<float>(word30, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at71284D;
    { const u32 bits = word30; x0 = {}; x0.u[0] = bits; }
    word54 = x0.u[0];
at71284D:
    fpu.push(part<float>(word50, 0));
    fpu.push(part<float>(word2C, 0));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at712867;
    { const u32 bits = word2C; x0 = {}; x0.u[0] = bits; }
    word50 = x0.u[0];
at712867:
    eax = word60;
    ecx = word5C;
    if (ecx < memory<u32>(eax + 8)) goto at712879;
    enter(c, entry - 0x8C, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_UnitPartCollisionNode_BuildShapes + 0x439);  // LIBCRT_unmatched_00bf6713
at712879:
    word5C += 8;
    ebx = word5C;
    goto at7124A0;
at712887:
    if (part<u8>(word7C, 3) != 0) goto at712898;
    edi = word8C;
    esi = word88;
    ebp = word84;
    setLow(eax, 0);
    ebx = word80;
    c.esp = entry + 4; return;
at712898:
    edx = entry - 0x58;
    word90 = edx;
    eax = entry - 0x4C;
    word94 = eax;
    ecx = esi;
    enter(c, entry - 0x94, game::exe::fn::physics::setLocalBox, game::exe::fn::other::BSP_UnitPartCollisionNode_BuildShapes + 0x469);  // SpatialNode_SetLocalBounds
    edi = word8C;
    esi = word88;
    ebp = word84;
    setLow(eax, 1);
    ebx = word80;
    c.esp = entry + 4; return;
}

// 712C80
void UnitPartInstance_Destroy(UnitPartInstance* self) {
    self->field_0 = kText_eN;
    if (self->field_164 != 0 && self->field_184 != 0) {
        exe::SpatialIndex_DetachNode(exe::SpatialIndex_GetSingleton(self), self);
        self->field_184 = 0;
    }
    auto* child_160 = self->field_160.get();
    self->field_F8 = 0;
    if (child_160 && child_160->field_C != 0 && g_E188DC == child_160->field_C) exe::ControlledListener_Publish(0);
    auto* child_1602 = self->field_160.get();
    if (child_1602) {
        letGo(child_1602);
        self->field_160.address = 0;
    }
    self->field_160.address = 0;
    for (s32 i = 0; i < self->field_1A4; ++i) {
        auto* unitPartEntry = self->field_1A0.field_0.get()[i].get();
        if (unitPartEntry) {
            exe::UnitPartEntry_Destroy(unitPartEntry, 0);
            exe::free(unitPartEntry);
        }
    }
    auto* unitPartEntryPointers = &self->field_1A0;
    exe::UnitPartEntryPointers_ResizeCleared(unitPartEntryPointers, 0);
    exe::UnitPartEntryPointers_ResizeCleared(unitPartEntryPointers, 0);
    exe::free_BF6989(unitPartEntryPointers->field_0);
    auto* child_198 = self->field_198.get();
    auto* child_0 = child_198->field_0.get();
    child_198->field_0.address = addressOf(child_198);
    auto* child_1982 = self->field_198.get();
    child_1982->field_4.address = addressOf(child_1982);
    self->field_19C = 0;
    if (child_0 != self->field_198.get()) {
        for (;;) {
            auto* child_02 = child_0->field_0.get();
            exe::free(child_0);
            if (child_02 == self->field_198.get()) break;
            child_0 = child_02;
        }
    }
    exe::free(self->field_198);
    self->field_198.address = 0;
    auto* child_18C = self->field_18C.get();
    auto* child_03 = child_18C->field_0.get();
    child_18C->field_0.address = addressOf(child_18C);
    auto* child_18C2 = self->field_18C.get();
    child_18C2->field_4.address = addressOf(child_18C2);
    self->field_190 = 0;
    if (child_03 != self->field_18C.get()) {
        for (;;) {
            auto* child_04 = child_03->field_0.get();
            exe::free(child_03);
            if (child_04 == self->field_18C.get()) break;
            child_03 = child_04;
        }
    }
    exe::free(self->field_18C);
    self->field_18C.address = 0;
    auto* child_17C = self->field_17C.get();
    auto* child_05 = child_17C->field_0.get();
    child_17C->field_0.address = addressOf(child_17C);
    auto* child_17C2 = self->field_17C.get();
    child_17C2->field_4.address = addressOf(child_17C2);
    self->field_180 = 0;
    if (child_05 != self->field_17C.get()) {
        for (;;) {
            auto* child_06 = child_05->field_0.get();
            exe::free(child_05);
            if (child_06 == self->field_17C.get()) break;
            child_05 = child_06;
        }
    }
    exe::free(self->field_17C);
    self->field_17C.address = 0;
    const s32 value_4 = self->field_168.field_4;
    if (value_4 != 0) {
        const s32 value_8 = self->field_168.field_8;
        for (Object_10* object = pointer<Object_10>(value_4 + 4); addressOf(advance(object, -4)) != u32(value_8); object = advance(object, 16)) {
            const s32 value_0 = object->field_0;
            if (value_0 != 0) exe::free(value_0);
            object->field_0 = 0;
            object->field_4 = 0;
            object->field_8 = 0;
        }
        exe::free(self->field_168.field_4);
    }
    self->field_168.field_4 = 0;
    self->field_168.field_8 = 0;
    self->field_174 = 0;
    auto* child_1603 = self->field_160.get();
    if (child_1603) {
        letGo(child_1603);
        self->field_160.address = 0;
    }
    self->field_0 = kText_eN_;
    const s32 value_FC = self->field_FC;
    if (value_FC != 0) exe::free_BF6989(value_FC);
}

// 713380
void UnitPartInstance_BuildDamageGroups(UnitPartInstance* self) {
    auto* child_160 = self->field_160.get();
    auto* child_80 = child_160->field_80.get();
    Object_11 local{};
    Object_12 local2{};
    checked::checkIteratorRange(addressOf(child_80), at<u32>(advance(child_160, 0x7C), 8));
    for (;;) {
        auto* child_1602 = self->field_160.get();
        auto* child_84 = child_1602->field_84.get();
        checked::checkIteratorRange(at<u32>(advance(child_1602, 0x7C), 4), addressOf(child_84));
        checked::checkIterator(addressOf(advance(child_160, 0x7C)) == addressOf(advance(child_1602, 0x7C)));
        if (child_80 == child_84) return;
        checked::checkIterator(addressOf(child_80) < at<u32>(advance(child_160, 0x7C), 8));
        exe::PartNamedRecord_CopyLegacyName(child_80->partNamedRecord_0, &local2);
        auto* constructSubstring = exe::STL_LegacySboString_ConstructSubstring(&local2, &local, 0, 6);
        const u32 value_14 = constructSubstring->field_14;
        const u32 value = value_14 < 6u ? value_14 : 6u;
        auto* object = constructSubstring->field_18 < 16u ? &constructSubstring->field_4 : constructSubstring->field_4.field_0.get();
        bool yes{};
        if (exe::STL_UnsignedByteSequence_Compare(object, kText_damage, value) == 0) {
            const s32 value2 = value_14 >= 6u ? value_14 != 6u : -1;
            yes = value2 == 0;
        }
        else {
            yes = false;
        }
        const s32 value3 = yes;
        if (local.field_18 >= 16u) exe::free(local.field_4);
        if (u8(value3) != 0) {
            auto* constructSubstring2 = as<Object_16>(exe::STL_LegacySboString_ConstructSubstring(&local2, &local, 6, -1));
            auto* object2 = constructSubstring2->field_18 < 16u ? &constructSubstring2->field_4 : constructSubstring2->field_4.field_0.get();
            const u32 value4 = exe::function_BF8417(object2) - 1;
            if (local.field_18 >= 16u) exe::free(local.field_4);
            const s32 value_4 = self->field_168.field_4;
            auto* object3 = &self->field_168;
            local.field_18 = 15u;
            local.field_14 = 0;
            part<u8>(local.field_4, 0) = 0;
            if (value_4 == 0 || u32(object3->field_8 - value_4 >> 4) <= value4) {
                exe::STL_PartGroupRows_Resize(object3, value4 + 1, 0, 0, 0, 0);
            }
            checked::checkIndexShift<4>(object3, value4);
            const s32 value5 = s32(value4 * 16) + object3->field_4;
            checked::checkIterator(addressOf(child_80) < at<u32>(advance(child_160, 0x7C), 8));
            exe::STL_CheckedDwordVector_Append(value5, &child_80->field_4);
        }
        if (local2.field_18 >= 16u) exe::free(local2.field_4);
        checked::checkIterator(addressOf(child_80) < at<u32>(advance(child_160, 0x7C), 8));
        child_80 = advance(child_80, 8);
    }
}

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_UnitPartCollisionNode_BuildShapes), "auto_ships", "UnitPartCollisionNode_BuildShapes", enter_712440},
    {EXE_ROW(fn::ships::UnitPartInstance_Destroy), "auto_ships", "UnitPartInstance_Destroy", GAME_MEMBER(UnitPartInstance_Destroy)},
    {EXE_ROW(fn::ships::UnitPartInstance_BuildDamageGroups), "auto_ships", "UnitPartInstance_BuildDamageGroups", GAME_MEMBER(UnitPartInstance_BuildDamageGroups)},
};
const bool installed = install(rows);
}  // namespace
}
