// xscene4969d0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscene4969d0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"
#include "own/script/dead_unit.h"

namespace game::xscene4969d0e {
namespace {
// 4969D0
Object_2* ListGroup_ReleaseMember(PathRuntime* self, Object_4* object) {
    if (object) {
        self->field_18 = g_F876A4;
        callVirtual(object, 69, {0});
    }
    while (self->field_80 != 0) {
        auto* child_4 = self->field_78.field_4.get();
        auto* child_0 = child_4->field_0.get();
        ::game::checked::checkIterator(child_0 != child_4);
        if (child_0->field_8 >= self->field_88) break;
        auto* child_42 = self->field_78.field_4.get();
        auto* child_02 = child_42->field_0.get();
        ::game::checked::checkIterator(child_02 != child_42);
        if (child_02 != self->field_78.field_4.get()) {
            child_02->field_4->field_0.address = child_02->field_0.address;
            child_02->field_0->field_4.address = child_02->field_4.address;
            exe::free(child_02);
            --self->field_80;
        }
    }
    auto* child_03 = self->field_78.field_4->field_0.get();
    auto* child_10 = &self->field_6C;
    auto* length_error_std = &self->field_78;
    Object_5 local{};
    local.field_0 = self->field_88;
    auto* child_04 = child_10->field_4->field_0.get();
    local.field_4.address = addressOf(child_10);
    local.field_8.address = addressOf(child_10);
    auto* child_43 = child_10;
    for (;;) {
        local.field_1C.address = child_43->field_4.address;
        ::game::checked::checkIteratorOwner(addressOf(child_10), addressOf(child_43));
        if (child_04 == local.field_1C.get()) return child_43;
        local.field_24.address = length_error_std->field_4.address;
        ::game::checked::checkIterator(addressOf(length_error_std) == addressOf(length_error_std));
        if (child_03 != local.field_24.get() &&
            (::game::checked::checkIterator(child_03 != length_error_std->field_4.get()), child_03->field_8 == local.field_0)) {
            ::game::checked::checkIterator(child_03 != length_error_std->field_4.get());
            child_03 = child_03->field_0.get();
            ++local.field_0;
            child_43 = local.field_4.get();
        }
        else if ((::game::checked::checkIteratorNode(addressOf(child_10), addressOf(child_04)), child_04->field_8.get() == object)) {
            auto* child_44 = child_03->field_4.get();
            local.field_2C.address = addressOf(child_03);
            auto* result = exe::function_4857F0(child_03, child_44, &local);
            exe::function_48FC80(length_error_std, 1);
            child_03->field_4.address = addressOf(result);
            (*result->field_4.get()).address = addressOf(result);
            ::game::checked::checkIterator(child_03->field_4.address != length_error_std->field_4.address);
            auto* child_45 = length_error_std->field_4.get();
            ::game::checked::checkIterator(addressOf(length_error_std) == addressOf(length_error_std));
            if (child_03 != child_45) {
                ::game::checked::checkIterator(child_03 != length_error_std->field_4.get());
                child_03 = child_03->field_0.get();
            }
            auto* child_8 = local.field_8.get();
            local.field_10.address = addressOf(child_8);
            local.field_14.address = addressOf(child_04);
            ::game::checked::checkIterator(child_04 != child_8->field_4.get());
            auto* child_05 = child_04->field_0.get();
            if (child_04 != local.field_4->field_4.get()) {
                (*child_04->field_4.get()).address = addressOf(child_05);
                child_04->field_0->field_4.address = child_04->field_4.address;
                exe::free(child_04);
                auto* child_46 = local.field_4.get();
                --child_46->field_8;
            }
            child_10 = local.field_10.get();
            ++local.field_0;
            child_43 = local.field_4.get();
            local.field_8.address = addressOf(child_10);
            child_04 = child_05;
        }
        else {
            ::game::checked::checkIterator(child_04 != child_10->field_4.get());
            child_04 = child_04->field_0.get();
            ++local.field_0;
            child_43 = local.field_4.get();
        }
    }
}

// 498D60
TempAddedAnim* TempAddedAnim_Construct(TempAddedAnim* self, Object_12* object, AnimClass* animClass, Object_14* object2) {
    exe::ListChildNode_Construct(self, object);
    at<s32>(self, 0) = kTable_SceneProxy;
    self->field_20.address = addressOf(exe::AnimClass_GetOrCreate(animClass));
    exe::Matrix_Copy4x4X87(&self->field_28, object2);
    self->field_24 = 0;
    const float x_28 = self->field_20->field_28;
    const float x = object2->field_34 - x_28;
    const float x2 = object2->field_38 - x_28;
    self->field_68 = object2->field_30 - x_28;
    self->field_6C = x;
    self->field_70 = x2;
    const float x3 = x_28 + object2->field_34;
    const float x4 = x_28 + object2->field_38;
    self->field_68 = x_28 + object2->field_30;
    self->field_6C = x3;
    self->field_70 = x4;
    return self;
}

// 499200
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3), kept below: still called in this file
void enter_499200(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    eax = arg1;
    word4 = 0;
    word8 = eax;
    enter(c, entry - 8, game::exe::fn::other::fn_4958C0, game::exe::fn::scene::Library_PointerVectorResizeZeroFill + 0xC);
    c.esp = entry + 8; return;
}


// 499320
void* function_499320(Object_17* self, u32* recordKey) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_15 == 0) {
        const u32 recordKey2 = *recordKey;
        do {
            if (child_42->field_C >= recordKey2) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_15 == 0);
    }
    struct { Object_18 part; u8 rest[4]; } local_{};
    Object_18& local = local_.part;
    if (child_4 == self->field_4.get() || *recordKey < child_4->field_C) {
        local.field_0 = *recordKey;
        local.field_4 = 0;
        auto* insertHint = exe::STL_Tree_InsertHint(self, &local.field_8, self, child_4, &local);
        self = insertHint->field_0.get();
        child_4 = insertHint->field_4.get();
    }
    ::game::checked::checkIteratorNode(addressOf(self), addressOf(child_4));
    return &child_4->field_10;
}

// 49C6E0
// to be polished: plain form, because: a value that is never set
void enter_49C6E0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word74 = memory<u32>(entry - 0x74);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_TrafficRecordOwner_Destruct;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word18 = ebx;
    word1C = ebp;
    word20 = esi;
    word24 = edi;
    word10 = ecx;
    memory<u32>(ecx) = game::exe::var::rdata::rdata_CE6850;
    edi = 0;
    word4 = 1;
    esi = ecx + 0x20;
    ebp = 0;
at49C715:
    eax = memory<u32>(esi + 4);
    if (eax == 0) goto at49C7C0;
    ecx = memory<u32>(esi + 8);
    ecx -= eax;
    eax = 0x6BCA1AF3u;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 5);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (edi >= eax) goto at49C7C0;
    eax = memory<u32>(esi + 4);
    if (eax == 0) goto at49C75F;
    ecx = memory<u32>(esi + 8);
    ecx -= eax;
    eax = 0x6BCA1AF3u;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 5);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (edi < eax) goto at49C764;
at49C75F:
    enter(c, entry - 0x24, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_TrafficRecordOwner_Destruct + 0x84);  // LIBCRT_unmatched_00bf6713
at49C764:
    eax = memory<u32>(esi + 4);
    ebx = memory<u32>(eax + ebp);
    if (ebx == 0) goto at49C785;
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx + 0x114);
    word28 = 0;
    ecx = ebx;
    enter(c, entry - 0x28, eax, game::exe::fn::other::BSP_TrafficRecordOwner_Destruct + 0x9C);
    word28 = 2;
    ecx = ebx;
    enter(c, entry - 0x28, game::exe::fn::entity::remove, game::exe::fn::other::BSP_TrafficRecordOwner_Destruct + 0xA5);  // MissionEntity_Kill
at49C785:
    eax = memory<u32>(esi + 4);
    if (eax == 0) goto at49C7A6;
    ecx = memory<u32>(esi + 8);
    ecx -= eax;
    eax = 0x6BCA1AF3u;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 5);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (edi < eax) goto at49C7AB;
at49C7A6:
    enter(c, entry - 0x24, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_TrafficRecordOwner_Destruct + 0xCB);  // LIBCRT_unmatched_00bf6713
at49C7AB:
    ecx = memory<u32>(esi + 4);
    memory<u32>(ecx + ebp) = 0;
    edi += 1;
    ebp += 0x4Cu;
    goto at49C715;
at49C7C0:
    ebx = memory<u32>(esi + 8);
    if (memory<u32>(esi + 4) <= ebx) goto at49C7CD;
    enter(c, entry - 0x24, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_TrafficRecordOwner_Destruct + 0xED);  // LIBCRT_unmatched_00bf6713
at49C7CD:
    edi = memory<u32>(esi + 4);
    { const u32 left = edi, right = memory<u32>(esi + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    word14 = edi;
    if (carry || zero) goto at49C7DE;
    enter(c, entry - 0x24, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_TrafficRecordOwner_Destruct + 0xFE);  // LIBCRT_unmatched_00bf6713
at49C7DE:
    if (esi == esi) goto at49C7E7;
    enter(c, entry - 0x24, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_TrafficRecordOwner_Destruct + 0x107);  // LIBCRT_unmatched_00bf6713
at49C7E7:
    if (edi == ebx) goto at49C8A7;
    ebp = memory<u32>(esi + 8);
    ecx = ebp;
    ecx -= ebx;
    eax = 0x6BCA1AF3u;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 5);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    edi = eax;
    eax = word14;
    edi = edi * 0x4Cu;
    edi += eax;
    if (ebx == ebp) goto at49C8A4;
    ecx = ebx + 0x18;
    eax += 0x10u;
    ebx -= word14;
at49C824:
    edx = memory<u32>(ecx - 0x18);
    memory<u32>(eax - 0x10) = edx;
    edx = memory<u32>(ecx - 0x14);
    memory<u32>(eax - 0xC) = edx;
    fpu.push(memory<float>(ecx - 0x10));
    memory<float>(eax - 8) = float(fpu.pop());
    ecx += 0x4Cu;
    fpu.push(memory<float>(ecx - 0x58));
    eax += 0x4Cu;
    memory<float>(eax - 0x50) = float(fpu.pop());
    fpu.push(memory<float>(ebx + eax - 0x4C));
    memory<float>(eax - 0x4C) = float(fpu.pop());
    fpu.push(memory<float>(ecx - 0x50));
    memory<float>(eax - 0x48) = float(fpu.pop());
    fpu.push(memory<float>(ecx - 0x4C));
    memory<float>(eax - 0x44) = float(fpu.pop());
    fpu.push(memory<float>(ecx - 0x48));
    memory<float>(eax - 0x40) = float(fpu.pop());
    fpu.push(memory<float>(ecx - 0x44));
    memory<float>(eax - 0x3C) = float(fpu.pop());
    fpu.push(memory<float>(ecx - 0x40));
    memory<float>(eax - 0x38) = float(fpu.pop());
    fpu.push(memory<float>(ecx - 0x3C));
    memory<float>(eax - 0x34) = float(fpu.pop());
    fpu.push(memory<float>(ecx - 0x38));
    memory<float>(eax - 0x30) = float(fpu.pop());
    fpu.push(memory<float>(ecx - 0x34));
    memory<float>(eax - 0x2C) = float(fpu.pop());
    fpu.push(memory<float>(ecx - 0x30));
    memory<float>(eax - 0x28) = float(fpu.pop());
    fpu.push(memory<float>(ecx - 0x2C));
    memory<float>(eax - 0x24) = float(fpu.pop());
    fpu.push(memory<float>(ecx - 0x28));
    memory<float>(eax - 0x20) = float(fpu.pop());
    fpu.push(memory<float>(ecx - 0x24));
    memory<float>(eax - 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(ecx - 0x20));
    memory<float>(eax - 0x18) = float(fpu.pop());
    setLow(edx, memory<u8>(ecx - 0x1C));
    memory<u8>(eax - 0x14) = u8(u8(edx));
    edx = ecx - 0x18;
    if (edx != ebp) goto at49C824;
at49C8A4:
    memory<u32>(esi + 8) = edi;
at49C8A7:
    word14 = (entry - 0x70);
    edi = 0;
    word74 = edi;
    ecx = esi;
    enter(c, entry - 0x74, game::exe::fn::mission::fn_495E20, game::exe::fn::other::BSP_TrafficRecordOwner_Destruct + 0x1D8);
    eax = memory<u32>(esi + 4);
    if (eax == edi) goto at49C8C8;
    word28 = eax;
    enter(c, entry - 0x28, game::exe::fn::ship::deleteSlot, game::exe::fn::other::BSP_TrafficRecordOwner_Destruct + 0x1E5);  // _free
at49C8C8:
    ecx = word10;
    memory<u32>(esi + 4) = edi;
    memory<u32>(esi + 8) = edi;
    memory<u32>(esi + 0xC) = edi;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x24, game::exe::fn::other::BSP_ListNode_Destruct, game::exe::fn::other::BSP_TrafficRecordOwner_Destruct + 0x202);  // ListNode_Destruct
    ecx = wordC;
    edi = word24;
    esi = word20;
    ebp = word1C;
    memory<u32>(x32::g_fs) = ecx;
    ebx = word18;
    c.esp = entry + 4; return;
}

// 49CF80
// to polish: long
void TrafficRecord_ApplyProperties(TrafficRecord* self, s32 extra, s32 arg1) {
    float local{};
    local = floatOf(arg1);
    const s32 local2 = bitsOf(local);
    s32 value_C{};
    if (!exe::ScenePropertyBag_Contains(local2, extra, kText_startPt)) {
        value_C = 0;
    }
    else {
        auto* find = exe::ScenePropertyBag_Find(local2, kText_startPt);
        value_C = find->field_C;
    }
    self->timer108 = value_C;
    s32 value_C2{};
    if (!exe::ScenePropertyBag_Contains(local2, extra, kText_endPt)) {
        value_C2 = 0;
    }
    else {
        auto* find2 = exe::ScenePropertyBag_Find(local2, kText_endPt);
        value_C2 = find2->field_C;
    }
    self->dir10c = value_C2;
    s32 value{};
    if (!exe::ScenePropertyBag_Contains(local2, extra, kText_cyclic)) {
        value = 0;
    }
    else {
        auto* find3 = exe::ScenePropertyBag_Find(local2, kText_cyclic);
        value = part<u8>(find3->field_C, 0);
    }
    self->field_C = u8(value);
    s32 value_C3{};
    if (!exe::ScenePropertyBag_Contains(local2, extra, kText_rowCount)) {
        value_C3 = 0;
    }
    else {
        auto* find4 = exe::ScenePropertyBag_Find(local2, kText_rowCount);
        value_C3 = find4->field_C;
    }
    self->field_10 = value_C3;
    s32 value_C4{};
    if (!exe::ScenePropertyBag_Contains(local2, extra, kText_columns)) {
        value_C4 = 1;
    }
    else {
        auto* find5 = exe::ScenePropertyBag_Find(local2, kText_columns);
        value_C4 = find5->field_C;
    }
    self->heading118 = value_C4;
    float x{};
    if (!exe::ScenePropertyBag_Contains(local2, 1, kText_rowGap)) {
        x = 4e+01f;
    }
    else {
        auto* find6 = exe::ScenePropertyBag_Find(local2, kText_rowGap);
        x = find6->field_4 != 1 ? float(find6->field_C) : floatOf(find6->field_C);
    }
    self->distance11c = x;
    float x2{};
    if (!exe::ScenePropertyBag_Contains(local2, 1, kText_columnGap)) {
        x2 = 1e+01f;
    }
    else {
        auto* find7 = exe::ScenePropertyBag_Find(local2, kText_columnGap);
        x2 = find7->field_4 != 1 ? float(find7->field_C) : floatOf(find7->field_C);
    }
    self->weight120 = x2;
    float x3{};
    if (!exe::ScenePropertyBag_Contains(local2, 1, kText_HP)) {
        x3 = 0.0f;
    }
    else {
        auto* find8 = exe::ScenePropertyBag_Find(local2, kText_HP);
        x3 = find8->field_4 != 1 ? float(find8->field_C) : floatOf(find8->field_C);
    }
    self->field_20 = x3;
    float x4{};
    if (!exe::ScenePropertyBag_Contains(local2, 1, kText_speed)) {
        x4 = 5.0f;
    }
    else {
        auto* find9 = exe::ScenePropertyBag_Find(local2, kText_speed);
        x4 = find9->field_4 != 1 ? float(find9->field_C) : floatOf(find9->field_C);
    }
    self->field_24 = x4;
    float x5{};
    if (!exe::ScenePropertyBag_Contains(local2, 1, kText_randomFactor)) {
        x5 = 0.0f;
    }
    else {
        auto* find10 = exe::ScenePropertyBag_Find(local2, kText_randomFactor);
        x5 = find10->field_4 != 1 ? float(find10->field_C) : floatOf(find10->field_C);
    }
    self->field_28 = x5;
    float x6{};
    if (!exe::ScenePropertyBag_Contains(local2, 1, kText_rowDev)) {
        x6 = 0.0f;
    }
    else {
        auto* find11 = exe::ScenePropertyBag_Find(local2, kText_rowDev);
        x6 = find11->field_4 != 1 ? float(find11->field_C) : floatOf(find11->field_C);
    }
    self->field_2C = x6;
    float x7{};
    if (!exe::ScenePropertyBag_Contains(local2, 1, kText_columnDev)) {
        x7 = 0.0f;
    }
    else {
        auto* find12 = exe::ScenePropertyBag_Find(local2, kText_columnDev);
        x7 = find12->field_4 != 1 ? float(find12->field_C) : floatOf(find12->field_C);
    }
    self->field_30 = x7;
    auto* find13 = exe::ScenePropertyBag_Find(local2, kText_templates);
    const s32 value2 = find13 && find13->field_4 == 6 ? find13->field_C : 0;
    auto* allocate2 = as<ScenePropertyBag>(allocate(12u));
    if (!allocate2) {
        allocate2 = nullptr;
    }
    else {
        allocate2->field_4.address = 0;
        if (value2 != 0) {                                                // memreview: no "templates" { }: the exe went through a list at address 4
            allocate2->field_0 = value2 + 4;
            exe::ScenePropertyBag_IteratorBegin(allocate2);
        }
    }
    auto* object = &self->field_34;
    String string{};
    enum class Kind { none, vehicle, soldier } all = Kind::none;           // memreview: PathRuntime_Construct (4A4B70) asks only the first name what the whole list holds
    while (allocate2->field_4) {
        const s32 iteratorKeyCString = exe::ScenePropertyBag_IteratorKeyCString(allocate2);
        const bool vehicle = exe::EnumSymbol_Contains(exe::EnumTable_ReadWord(g_E1867C, object, kText_LandVehicleclasses), object, iteratorKeyCString);
        const bool soldier = !vehicle && exe::EnumSymbol_Contains(exe::EnumTable_ReadWord(g_E1867C, object, kText_SoldierTypes), object, iteratorKeyCString);
        const Kind kind = vehicle ? Kind::vehicle : soldier ? Kind::soldier : Kind::none;
        if (kind == Kind::none || (all != Kind::none && kind != all)) {
            x32::glog("traffic: \"%s\" is left out of its templates, %s", as<char>(pointer<void>(iteratorKeyCString)), kind == Kind::none ? "it is no land vehicle and no soldier" : "they cannot mix soldiers and vehicles");
            exe::ScenePropertyBag_IteratorNext(allocate2);
            continue;
        }
        const s32 vehicleNumber = vehicle ? exe::EnumSymbol_ReadWord(exe::EnumTable_ReadWord(g_E1867C, object, kText_LandVehicleclasses), object, iteratorKeyCString) : 0;
        if (vehicle && ::script::gone(pointer<void>(exe::VehicleClass_GetOrCreate(vehicleNumber, 1, object)), "traffic", "the Type of a class in its templates is none")) {
            exe::ScenePropertyBag_IteratorNext(allocate2);
            continue;
        }
        all = kind;
        if (!vehicle) {
            const s32 iteratorKeyCString2 = exe::ScenePropertyBag_IteratorKeyCString(allocate2);
            local = floatOf(exe::EnumSymbol_ReadWord(exe::EnumTable_ReadWord(g_E1867C, object, kText_SoldierTypes), object, iteratorKeyCString2));
            const s32 iteratorKeyCString3 = exe::ScenePropertyBag_IteratorKeyCString(allocate2);
            string.construct(pointer<char>(iteratorKeyCString3));
            exe::SoldierClass_GetOrLoad(&string);
            string.destroy();
        }
        else {
            local = floatOf(vehicleNumber);
        }
        auto* child_8 = allocate2->field_4->field_8.get();
        const float x8 = child_8->field_4 != 0 ? child_8->field_C : float(s32(bitsOf(child_8->field_C)));
        *exe::function_499030(object, &local) = x8;
        exe::ScenePropertyBag_IteratorNext(allocate2);
    }
    exe::free(allocate2);
    auto* find14 = exe::ScenePropertyBag_Find(local2, kText_anims);
    const s32 value3 = find14 && find14->field_4 == 6 ? find14->field_C : 0;
    auto* allocate3 = as<ScenePropertyBag>(allocate(12u));
    if (!allocate3) {
        allocate3 = nullptr;
    }
    else {
        allocate3->field_4.address = 0;
        if (value3 != 0) {                                                // memreview: the same for "anims" { }
            allocate3->field_0 = value3 + 4;
            exe::ScenePropertyBag_IteratorBegin(allocate3);
        }
    }
    auto* weatherFloatMap = &self->field_40;
    while (allocate3->field_4) {
        const s32 iteratorKeyCString5 = exe::ScenePropertyBag_IteratorKeyCString(allocate3);
        string.length = 0;
        string.characters.address = 0;
        exe::NativeString_Resize(&string, s32(std::strlen(as<char>(pointer<void>(iteratorKeyCString5)))), 1);
        auto* characters = string.characters.get();
        TempAddedAnim* length2 = pointer<TempAddedAnim>(string.length);
        if (characters) std::memcpy(characters, pointer<void>(iteratorKeyCString5), addressOf(&length2->field_1));
        auto* child_82 = allocate3->field_4->field_8.get();
        const float x9 = child_82->field_4 != 0 ? child_82->field_C : float(s32(bitsOf(child_82->field_C)));
        local = x9;
        auto* orInsert = exe::WeatherFloatMap_LookupOrInsert(weatherFloatMap, &string);
        *orInsert = local;
        if (characters) {
            auto* singleton = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, &length2->field_1, 1);
        }
        exe::ScenePropertyBag_IteratorNext(allocate3);
    }
    exe::free(allocate3);
}

// 49D540
void TrafficCellTree_Destruct(TrafficCellTree* self) {
    self->field_0 = kTable_TrafficCellTree;
    exe::QuadTree_CollectNodes(self, &self->field_80, &self->field_58);
    const s32 value_4 = self->field_48.field_4;
    auto* object = &self->field_48;
    if (value_4 != 0) {
        exe::function_4914A0(value_4, object->field_8, object, self);
        exe::free(object->field_4);
    }
    object->field_4 = 0;
    object->field_8 = 0;
    object->field_C = 0;
    const s32 value_34 = self->field_34;
    if (value_34 != 0) exe::free(value_34);
    self->field_34 = 0;
    self->field_38 = 0;
    self->field_3C = 0;
    const s32 value_24 = self->field_24;
    if (value_24 != 0) exe::free(value_24);
    self->field_24 = 0;
    self->field_28 = 0;
    self->field_2C = 0;
    exe::ListNode_Destruct(self);
}

// 49DC00
void TrafficManager_TempAddAnim(TrafficManager* self, float x1, float x2, float x3, s32 arg4, s32 arg5) {
    LuaObject& luaObject4 = argumentObject<LuaObject>(1);
    String string2{};
    LuaObject luaObject3{};
    exe::LuaObject_Destruct(&luaObject3, exe::NativeString_Assign(&string2, exe::LuaObject_GetString(exe::LuaObject_GetByName(&luaObject4, &luaObject3, kText_AnimClassName))));
    LuaObject luaObject{};
    LuaObject luaObject2{};
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_ReadVector3(&luaObject, exe::LuaObject_GetByName(&luaObject4, &luaObject2, kText_Position)));
    auto* allocate2 = as<TempAddedAnim>(allocate(128u));
    String string{};
    string.length = addressOf(allocate2);
    Object_14 local{};
    TempAddedAnim* construct{};
    if (!allocate2) {
        construct = nullptr;
    }
    else {
        local.field_4 = 0.0f;
        local.field_8 = 0.0f;
        local.field_C = 0.0f;
        local.field_10 = 0.0f;
        local.field_18 = 0.0f;
        local.field_1C = 0.0f;
        local.field_20 = 0.0f;
        local.field_24 = 0.0f;
        local.field_2C = 0.0f;
        auto* child_8 = self->field_8.get();
        local.field_30 = luaObject.words;
        local.field_34 = luaObject.kind;
        local.field_0 = 1.0f;
        local.field_14 = 1.0f;
        local.field_28 = 1.0f;
        local.field_38 = luaObject.index;
        local.field_3C = 1.0f;
        construct = exe::TempAddedAnim_Construct(allocate2, child_8, &string2, &local);
    }
    const bool isNil = exe::LuaObject_IsNil(exe::LuaObject_GetByName(&luaObject4, &luaObject2, kText_tempID));
    auto* destruct = exe::LuaObject_Destruct(&luaObject2, isNil);
    if (!isNil) {
        exe::NativeString_Assign(&string, exe::LuaObject_GetString(exe::LuaObject_GetByName(&luaObject4, &luaObject2, kText_tempID)));
        (*exe::function_49CB60(&self->field_34, &string)).address = addressOf(construct);
        auto* characters = string.characters.get();
        if (characters) {
            SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(string.length + 1);
            auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
            characters = exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, sizedStoragePool, 1);
        }
        destruct = exe::LuaObject_Destruct(&luaObject2, characters);
    }
    string2.destroy();
    exe::LuaObject_Destruct(&luaObject4, destruct);
}

// 49DE90
void TrafficManager_RemoveTempAdded(TrafficManager* self, String* string) {
    auto* result = exe::function_49CB60(&self->field_34, string);
    auto* result2 = (*result).get();
    if (result2) {
        callVirtual(result2, 0, {1});
        (*result).address = 0;
    }
}

// 49F0E0
void TrafficManager_Destruct(TrafficManager* self) {
    self->field_0 = kTable_TrafficManager;
    exe::CriticalSection_DestroyOwned(&self->field_4);
    auto* child_8 = self->field_8.get();
    if (child_8) {
        callVirtual(child_8, 0, {1});
        self->field_8.address = 0;
    }
    auto* child_4 = self->field_4C.field_4.get();
    auto* object = &self->field_4C;
    u32 local[2]{};
    exe::function_49A230(object, local, object, *child_4, object, child_4);
    exe::free(object->field_4);
    object->field_4.address = 0;
    object->field_8 = 0;
    auto* child_42 = self->field_40.field_4.get();
    auto* object2 = &self->field_40;
    exe::function_49A230(object2, local, object2, *child_42, object2, child_42);
    exe::free(object2->field_4);
    object2->field_4.address = 0;
    object2->field_8 = 0;
    auto* child_43 = self->field_34.field_4.get();
    auto* object3 = &self->field_34;
    exe::function_499B90(object3, local, object3, *child_43, object3, child_43);
    exe::free(object3->field_4);
    object3->field_4.address = 0;
    object3->field_8 = 0;
    auto* child_44 = self->field_28.field_4.get();
    auto* object4 = &self->field_28;
    exe::function_4906D0(object4, local, object4, *child_44, object4, child_44);
    exe::free(object4->field_4);
    object4->field_4.address = 0;
    object4->field_8 = 0;
    auto* child_45 = self->field_1C.field_4.get();
    auto* object5 = &self->field_1C;
    exe::function_496390(object5, local, object5, *child_45, object5, child_45);
    exe::free(object5->field_4);
    object5->field_4.address = 0;
    object5->field_8 = 0;
    auto* child_46 = self->field_10.field_4.get();
    auto* object6 = &self->field_10;
    exe::function_493D50(object6, local, object6, *child_46, object6, child_46);
    exe::free(object6->field_4);
    object6->field_4.address = 0;
    object6->field_8 = 0;
}

// 49F260
void Traffic_RefreshCurrentLayersIfSet(Traffic* self) {
    auto* trafficManager_C = self->trafficManager_C.get();
    if (trafficManager_C) exe::TrafficManager_RebuildLayers(trafficManager_C);
}

// 49F910
void TrafficRecord_Destruct(TrafficRecord* self) {
    auto* child_4 = self->field_40.field_4.get();
    auto* weatherFloatMap = &self->field_40;
    u32 local[2]{};
    exe::STL_StringScalarTree_EraseRange_N1C(weatherFloatMap, local, weatherFloatMap, *child_4, weatherFloatMap, child_4);
    exe::free(weatherFloatMap->field_4);
    weatherFloatMap->field_4.address = 0;
    weatherFloatMap->field_8 = 0;
    auto* child_42 = self->field_34.field_4.get();
    auto* object = &self->field_34;
    exe::function_492A00(object, local, object, *child_42, object, child_42);
    exe::free(object->field_4);
    object->field_4.address = 0;
    object->field_8 = 0;
}

// ---- functions whose arguments come in registers
void enter_49CF80(Cpu& c) { enterPrivate(c, 1, [&] { return TrafficRecord_ApplyProperties(incoming<TrafficRecord*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<s32>(c, 0)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::ListGroup_ReleaseMember), "auto_scene", "ListGroup_ReleaseMember", GAME_MEMBER(ListGroup_ReleaseMember)},
    {EXE_ROW(fn::models::BSP_TempAddedAnim_Construct), "auto_scene", "TempAddedAnim_Construct", GAME_MEMBER(TempAddedAnim_Construct)},
    {EXE_ROW(fn::scene::Library_PointerVectorResizeZeroFill), "auto_scene", "Library_PointerVectorResizeZeroFill", enter_499200},
    {EXE_ROW(fn::scene::fn_499320), "auto_scene", "function_499320", GAME_MEMBER(function_499320)},
    {s32(game::exe::fn::other::BSP_TrafficRecordOwner_Destruct), "auto_scene", "TrafficRecordOwner_Destruct", enter_49C6E0},
    {s32(game::exe::fn::other::BSP_TrafficRecord_ApplyProperties), "auto_scene", "TrafficRecord_ApplyProperties", enter_49CF80},
    {EXE_ROW(fn::scene::TrafficCellTree_Destruct), "auto_scene", "TrafficCellTree_Destruct", GAME_MEMBER(TrafficCellTree_Destruct)},
    {EXE_ROW(fn::trafficManager::tempAddAnim), "auto_scene", "TrafficManager_TempAddAnim", GAME_MEMBER(TrafficManager_TempAddAnim)},
    {EXE_ROW(fn::trafficManager::removeTempAdded), "auto_scene", "TrafficManager_RemoveTempAdded", GAME_MEMBER(TrafficManager_RemoveTempAdded)},
    {EXE_ROW(fn::scene::TrafficManager_Destruct), "auto_scene", "TrafficManager_Destruct", GAME_MEMBER(TrafficManager_Destruct)},
    {EXE_ROW(fn::scene::Traffic_RefreshCurrentLayersIfSet), "auto_scene", "Traffic_RefreshCurrentLayersIfSet", GAME_MEMBER(Traffic_RefreshCurrentLayersIfSet)},
    {EXE_ROW(fn::other::BSP_TrafficRecord_Destruct), "auto_scene", "TrafficRecord_Destruct", GAME_MEMBER(TrafficRecord_Destruct)},
};
extern "C" const x32::Fn k3a_00498D60 = GAME_MEMBER(TempAddedAnim_Construct); extern "C" void k3_00498D60(x32::Cpu& c) { k3a_00498D60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00499320 = GAME_MEMBER(function_499320); extern "C" void k3_00499320(x32::Cpu& c) { k3a_00499320(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0049F910 = GAME_MEMBER(TrafficRecord_Destruct); extern "C" void k3_0049F910(x32::Cpu& c) { k3a_0049F910(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_0049CF80 = &::game::xscene4969d0e::enter_49CF80; extern "C" void k3_0049CF80(x32::Cpu& c) { k3a_0049CF80(c); }   // K3 direct target (batch 6: adapter of this module)
