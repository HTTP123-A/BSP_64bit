// xmenu50ce70e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu50ce70e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu50ce70e {
namespace {
// 50D900
// to polish: block left with break
void TacticalLibraryScreen_ClearList(TacticalLibraryScreen* self, void* to, Object_4* object) {
    const s32 value_8 = object->field_8;
    checked::checkIteratorRange(at<u32>(object, 4), value_8);
    const s32 value_4 = object->field_4;
    checked::checkIteratorRange(value_4, at<u32>(object, 8));
    u32 local[2]{};
    exe::function_505DE0(object, local, object, value_4, object, value_8);
    Object_13* at2{};
    Object_14* at3{};
    Object_15* at4{};
    for (u32 i = 0u; i < exe::function_4F92E0(to); ++i) {
        do {
            at4 = exe::STL_LibraryEntryVector_At(to, object, self, i);
            if (at4->field_40 != self->field_3C0) {
                at2 = as<Object_13>(exe::STL_LibraryEntryVector_At(to, object, self, i));
                if (at2->field_40 <= 89) break;
            }
            at3 = as<Object_14>(exe::STL_LibraryEntryVector_At(to, object, self, i));
            if (at3->field_44 != 0) exe::function_50AD00(object, exe::STL_LibraryEntryVector_At(to, object, self, i));
        } while (false);
    }
    s32 view = self->view;
    switch (view) {
    case 4: {
        auto* guiMovie_51C = self->guiMovie_51C.get();
        if (guiMovie_51C) view = exe::GuiMovie_Stop(guiMovie_51C, view);
        auto* guiMovie_520 = self->guiMovie_520.get();
        if (guiMovie_520) view = exe::GuiMovie_Stop(guiMovie_520, view);
        auto* guiMovie_524 = self->guiMovie_524.get();
        if (guiMovie_524) exe::GuiMovie_Stop(guiMovie_524, view);
        self->field_558 = -1;
        self->field_55C = -1;
        return;
    }
    case 5: {
        exe::TacticalLibraryScreen_ShowSelectedGroup(self);
        return;
    }
    case 6: {
        exe::TacticalLibraryScreen_RebuildEntryList(self);
        return;
    }
    default: {
        return;
    }
    }
}

// 50DA40
void TMPL_Rec2CVector_InsertN(Object_17* self, u32, s32 arg2, u32 arg3, s32 arg4) {
    struct { Object_18 part; u8 rest[4]; } local_{};
    Object_18& local = local_.part;
    local.field_30.address = addressOf(self);
    exe::TMPL_Rec2C_CopyConstruct(&local, arg4);
    const s32 value_4 = self->field_4;
    u32 value{};
    if (value_4 == 0) {
        value = 0u;
    }
    else {
        const u32 value2 = (self->field_C - value_4) / 44;
        value = value2;
    }
    if (arg3 != 0u) {
        s32 value3{};
        if (value_4 == 0) {
            value3 = 0;
        }
        else {
            const s32 value4 = (self->field_8 - value_4) / 44;
            value3 = value4;
        }
        if (u32(s32(maxItems(44)) - value3) < arg3) exe::function_504FF0();
        s32 value5{};
        if (value_4 == 0) {
            value5 = 0;
        }
        else {
            const s32 value6 = (self->field_8 - value_4) / 44;
            value5 = value6;
        }
        if (value >= u32(value5 + s32(arg3))) {
            const s32 value_8 = self->field_8;
            const u32 value7 = (value_8 - arg2) / 44;
            if (value7 >= arg3) {
                const s32 value8 = arg3 * 44;
                const s32 value9 = value_8 - value8;
                self->field_8 = exe::function_50D810(self, value9, value_8, value_8);
                exe::function_50A1B0(arg2, value9, value_8);
                exe::function_5096B0(arg2, value8 + arg2, &local);
            }
            else {
                const s32 value10 = arg3 * 44;
                exe::function_50D810(self, arg2, value_8, value10 + arg2);
                const s32 value_82 = self->field_8;
                const s32 value11 = (value_82 - arg2) / 44;
                exe::function_50ADF0(self, value_82, s32(arg3) - value11, &local);
                self->field_8 += value10;
                exe::function_5096B0(arg2, self->field_8 - value10, &local);
            }
        }
        else {
            const s32 value12 = value >> 1;
            auto* bad_alloc_std = u32(s32(maxItems(44)) - value12) >= value ? pointer<Bad_alloc_std>(s32(value) + value12) : nullptr;
            s32 value13{};
            if (value_4 == 0) {
                value13 = 0;
            }
            else {
                const s32 value14 = (self->field_8 - value_4) / 44;
                value13 = value14;
            }
            if (addressOf(bad_alloc_std) < u32(value13 + s32(arg3))) {
                bad_alloc_std = pointer<Bad_alloc_std>(exe::function_4F9340(self) + s32(arg3));
            }
            const s32 result = exe::function_4F9C10(bad_alloc_std);
            const s32 value_42 = self->field_4;
            local.field_2C = 0;
            local.field_34 = result;
            const s32 result2 = exe::function_50ADF0(self, exe::function_507020(value_42, arg2, result, self, arg3, at<s32>(&local, 44)), arg3, &local);
            const u32 value15 = arg3 & 0xFFFFFF00u;
            exe::function_507020(arg2, self->field_8, result2, self, value15, value15);
            const s32 value_43 = self->field_4;
            s32 value16{};
            if (value_43 == 0) {
                value16 = 0;
            }
            else {
                const s32 value17 = (self->field_8 - value_43) / 44;
                value16 = value17;
            }
            const s32 value18 = s32(arg3) + value16;
            if (value_43 != 0) {
                exe::TMPL_Rec2C_DestroyRange(value_43, self->field_8, self, value15);
                exe::free(self->field_4);
            }
            const s32 value_34 = local.field_34;
            self->field_C = s32(addressOf(bad_alloc_std)) * 44 + value_34;
            self->field_8 = value18 * 44 + value_34;
            self->field_4 = value_34;
        }
    }
    const s32 value_1C = local.field_1C;
    if (value_1C != 0) exe::free(value_1C);
    auto* sizedStoragePool_14 = local.sizedStoragePool_14.get();
    local.field_1C = 0;
    local.field_20 = 0;
    local.field_24 = 0;
    if (sizedStoragePool_14) {
        SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(local.field_10 + 1);
        auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool_14);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, sizedStoragePool_14, sizedStoragePool, 1);
    }
}

// 50DF40
Object_20* function_50DF40(Object_17* self, Object_20* object, s32 arg2, s32 arg3, s32 arg4) {
    const s32 value_4 = self->field_4;
    s32 value{};
    s32 value2{};
    s32 value_42{};
    if (value_4 != 0) {
        const s32 value_8 = self->field_8;
        const s32 value3 = (value_8 - value_4) / 44;
        if (value3 != 0) {
            checked::checkIteratorRange(value_4, value_8);
            checked::checkIteratorOwner(arg2, addressOf(self));
            const s32 value4 = (arg3 - value_4) / 44;
            value = value4;
            exe::TMPL_Rec2CVector_InsertN(self, arg2, arg3, 1, arg4);
            value_42 = self->field_4;
            checked::checkIteratorRange(value_42, at<u32>(self, 8));
            value2 = value * 44 + value_42;
            checked::checkIteratorPoint(self, value2);
            object->field_0.address = addressOf(self);
            object->field_4 = value2;
            return object;
        }
    }
    value = 0;
    exe::TMPL_Rec2CVector_InsertN(self, arg2, arg3, 1, arg4);
    value_42 = self->field_4;
    checked::checkIteratorRange(value_42, at<u32>(self, 8));
    value2 = value * 44 + value_42;
    checked::checkIteratorPoint(self, value2);
    object->field_0.address = addressOf(self);
    object->field_4 = value2;
    return object;
}

// 50FC30
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_50FC30(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &wordC8 = memory<u32>(entry - 0xC8), &wordCC = memory<u32>(entry - 0xCC), &wordD0 = memory<u32>(entry - 0xD0), &wordD4 = memory<u32>(entry - 0xD4);
    u32 &wordD8 = memory<u32>(entry - 0xD8), &wordDC = memory<u32>(entry - 0xDC), &wordE0 = memory<u32>(entry - 0xE0);
    eax = memory<u32>(x32::g_fs);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::findAward;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    wordC8 = ebp;
    ebp = arg1;
    wordCC = esi;
    wordD0 = edi;
    wordD4 = ebp;
    esi = ecx;
    enter(c, entry - 0xD4, game::exe::fn::other::fn_4FBAD0, game::exe::fn::mission::findAward + 0x2D);
    { const u32 result = u32(esi); zero = result == 0; }
    edi = eax;
    if (!zero) goto at50FC68;
    enter(c, entry - 0xD0, game::exe::fn::crt::invalidParameter, game::exe::fn::mission::findAward + 0x38);  // LIBCRT_unmatched_00bf6713
at50FC68:
    if (edi == memory<u32>(esi + 4)) goto at50FC7D;
    eax = edi + 0xC;
    wordD4 = eax;
    wordD8 = ebp;
    ecx = esi;
    enter(c, entry - 0xD8, game::exe::fn::other::BSP_NativeString_LessCaseInsensitive, game::exe::fn::mission::findAward + 0x49);  // NativeString_LessCaseInsensitive
    if (u8(eax) == 0) goto at50FCDD;
at50FC7D:
    ecx = entry - 0xBC;
    enter(c, entry - 0xD0, game::exe::fn::other::BSP_AwardRecord_Construct, game::exe::fn::mission::findAward + 0x56);  // AwardRecord_Construct
    wordD4 = eax;
    wordD8 = ebp;
    ecx = entry - 0x68;
    word4 = 0;
    enter(c, entry - 0xD8, game::exe::fn::other::BSP_AwardTable_ConstructStringRecordPair, game::exe::fn::mission::findAward + 0x6C);  // AwardTable_ConstructStringRecordPair
    wordD4 = eax;
    wordD8 = edi;
    wordDC = esi;
    ecx = entry - 0xC4;
    wordE0 = ecx;
    ecx = esi;
    part<u8>(word4, 0) = u8(1);
    enter(c, entry - 0xE0, game::exe::fn::other::fn_50E1C0, game::exe::fn::mission::findAward + 0x83);
    esi = memory<u32>(eax);
    edi = memory<u32>(eax + 4);
    ecx = entry - 0x68;
    part<u8>(word4, 0) = u8(0);
    enter(c, entry - 0xD0, game::exe::fn::other::BSP_AwardRecord_Destroy, game::exe::fn::mission::findAward + 0x99);  // AwardRecord_Destroy
    ecx = entry - 0xBC;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0xD0, game::exe::fn::other::BSP_AwardRecord_DestroyActualStorage, game::exe::fn::mission::findAward + 0xAD);  // AwardRecord_DestroyActualStorage
at50FCDD:
    if (esi != 0) goto at50FCE6;
    enter(c, entry - 0xD0, game::exe::fn::crt::invalidParameter, game::exe::fn::mission::findAward + 0xB6);  // LIBCRT_unmatched_00bf6713
at50FCE6:
    if (edi != memory<u32>(esi + 4)) goto at50FCF0;
    enter(c, entry - 0xD0, game::exe::fn::crt::invalidParameter, game::exe::fn::mission::findAward + 0xC0);  // LIBCRT_unmatched_00bf6713
at50FCF0:
    ecx = wordC;
    eax = edi + 0x14;
    edi = wordD0;
    esi = wordCC;
    ebp = wordC8;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 8; return;
}

// 50FD10
bool TacticalLibrary_IsMapUnlocked(TacticalLibrary* self, s32 arg1, s32 arg2) {
    exe::TacticalLibraryScreen_OpenEntryAsUnlocks(self, arg1, arg2, 1);
    auto* child_470 = self->field_470.get();
    if (child_470) {
        const s32 value = (self->field_474 - s32(addressOf(child_470))) / 44;
        if (value != 0) {
            checked::checkIndex<44>(advance(self, 0x46C), 0);
            auto* child_4703 = self->field_470.get();
            const s32 value_4 = child_4703->field_18.field_4;
            auto* object = &child_4703->field_18;
            if (value_4 != 0 && u32(object->field_8 - value_4 >> 2) > 1u) return true;
        }
    }
    return false;
}

// 511B40
void TacticalLibraryScreen_ToggleView(TacticalLibraryScreen* self) {
    const s32 viewMode = self->viewMode;
    if (viewMode == 0) {
        self->viewMode = 1;
        callVirtual(self->guiWidget_508.get(), 13 /* SetVisible */, {0});
        callVirtual(self->guiWidget_50C.get(), 13 /* SetVisible */, {0});
        callVirtual(self->guiWidget_510.get(), 13 /* SetVisible */, {0});
        callVirtual(self->field_518.get(), 13, {0});
        return;
    }
    if (viewMode != 1) return;
    self->viewMode = 0;
    callVirtual(self->guiWidget_508.get(), 13 /* SetVisible */, {1});
    callVirtual(self->guiWidget_50C.get(), 13 /* SetVisible */, {1});
    callVirtual(self->guiWidget_510.get(), 13 /* SetVisible */, {1});
    callVirtual(self->field_518.get(), 13, {1});
    exe::TacticalLibraryScreen_RefreshEntryDetail(self);
}

// 515050
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_515050(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    const Fpu fpu{c};
    bool carry = false, zero = false, negative = false, parity = false;
    push(c, ebp);
    ebp = esp;
    esp &= 0xFFFFFFF8u;
    eax = memory<u32>(x32::g_fs);
    push(c, 0xFFFFFFFFu);
    push(c, game::exe::fn::eh::BSP_TacticalLibraryScreen_UpdateTutorialMovie);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x80u;
    push(c, ebx);
    push(c, esi);
    esi = ecx;
    eax = memory<u32>(esi + 0x448);
    push(c, edi);
    edi = 0;
    if (eax == edi) goto at515B22;
    ecx = memory<u32>(esi + 0x44C);
    ecx -= eax;
    eax = 0x4BDA12F7u;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 5);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (eax == 0) goto at515B22;
    fpu.push(memory<s32>(esi + 0x434));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esi + 0x438));
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu.push(memory<float>(esp + 0xC));
    { const double copy = fpu[0]; fpu.push(copy); }
    std::swap(fpu[0], fpu[2]);
    { const double left = fpu[0], right = fpu[2]; carry = !(left >= right); zero = sameOrUnordered(left, right); negative = false; parity = left != left || right != right; } fpu.drop();
    fpu[1] = fpu[0]; fpu.drop();
    setHigh(eax, 2u | u32(carry) | u32(parity) << 2 | u32(zero) << 6 | u32(negative) << 7);
    if (!even((high(eax) & 0x44u))) goto at515B1E;
    { const double copy = fpu[1]; fpu.push(copy); }
    fpu[0] = fpu.sub(fpu[0], fpu[1]);
    memory<float>(esp + 0xC) = float(fpu.pop());
    fpu.push(0.0);
    fpu.push(memory<float>(esp + 0xC));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); zero = sameOrUnordered(left, right); } fpu.drop();
     fpu.drop();
    if (carry || zero) goto at5150F1;
    { const u32 bits = memory<u32>(esp + 0xC); x0 = {}; x0.u[0] = bits; }
    goto at5150FF;
at5150F1:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A208); x0 = {}; x0.u[0] = bits; }
    x0.f[0] -= memory<float>(esp + 0xC);
at5150FF:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE779C); x1 = {}; x1.u[0] = bits; }
    if (x1.f[0] > x0.f[0]) goto at515B1E;
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    fpu.push(memory<float>(ebp + 8));
    fpu[2] = fpu.mul(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    fpu[0] = fpu.add(fpu[0], fpu[0]);
    fpu[1] = fpu.add(fpu[1], fpu[0]); fpu.drop();
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    ecx = truncated(memory<float>(esp + 0x10));
    memory<u32>(esp + 0x10) = ecx;
    memory<float>(esi + 0x438) = float(fpu[0]);
    fpu[0] = fpu.sub(fpu[0], memory<s32>(esp + 0x10));
    ecx = esi;
    memory<float>(esp + 0xC) = float(fpu.pop());
    enter(c, esp, game::exe::fn::other::BSP_TacticalLibraryScreen_RefreshEntryDetail, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0xF6);  // TacticalLibraryScreen_RefreshEntryDetail
    fpu.push(memory<float>(esi + 0x43C));
    push(c, ecx);
    memory<float>(esp + 0x14) = float(fpu.pop());
    ecx = memory<u32>(esi + 0x508);
    fpu.push(memory<float>(esi + 0x440));
    fpu.push(memory<float>(esp + 0x14));
    { const double copy = fpu[0]; fpu.push(copy); }
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x10));
    fpu[2] = fpu.sub(fpu[2], fpu[0]); fpu.drop();
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu[0] = fpu.sub(memory<float>(esp + 0x14), fpu[0]);
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_SetLocalX, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x133);  // GuiWidget_SetLocalX
    fpu.push(memory<float>(esp + 0x10));
    push(c, ecx);
    ecx = memory<u32>(esi + 0x50C);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_SetLocalX, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x146);  // GuiWidget_SetLocalX
    fpu.push(memory<float>(esp + 0x10));
    fpu[0] = fpu.add(fpu[0], memory<float>(esi + 0x43C));
    push(c, ecx);
    ecx = memory<u32>(esi + 0x510);
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_SetLocalX, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x167);  // GuiWidget_SetLocalX
    { const u32 bits = memory<u32>(esp + 0xC); x1 = {}; x1.u[0] = bits; }
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3800); x0 = {}; x0.u[0] = bits; }
    if (!(x1.f[0] > x0.f[0])) goto at515234;
    ecx = memory<u32>(esi + 0x508);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x48);
    eax = esp + 0x18;
    push(c, eax);
    memory<u32>(esp + 0x1C) = x0.u[0];
    memory<u32>(esp + 0x20) = x0.u[0];
    enter(c, esp, edx, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x198);
    ecx = memory<u32>(esi + 0x50C);
    eax = memory<u32>(ecx);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3800); x0 = {}; x0.u[0] = bits; }
    eax = memory<u32>(eax + 0x48);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x1C) = x0.u[0];
    memory<u32>(esp + 0x20) = x0.u[0];
    enter(c, esp, eax, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x1BE);
    ecx = memory<u32>(esi + 0x510);
    edx = memory<u32>(ecx);
    { const u32 bits = memory<u32>(esp + 0xC); x0 = {}; x0.u[0] = bits; }
    edx = memory<u32>(edx + 0x48);
    eax = esp + 0x18;
    push(c, eax);
    memory<u32>(esp + 0x1C) = x0.u[0];
    memory<u32>(esp + 0x20) = x0.u[0];
    enter(c, esp, edx, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x1E2);
    goto at5152B1;
at515234:
    { const double left = x0.f[0], right = x1.f[0]; carry = !(left >= right); zero = sameOrUnordered(left, right); }
    x0 = {};
    if (carry || zero) goto at515268;
    if (!(x1.f[0] > x0.f[0])) goto at515268;
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3800));
    push(c, ecx);
    ecx = memory<u32>(esi + 0x508);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_SetUniformScale, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x206);  // GuiWidget_SetUniformScale
    fpu.push(memory<float>(esp + 0xC));
    fpu.push(1.0);
    fpu[1] = fpu.sub(fpu[0], fpu[1]); fpu.drop();
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    goto at51528D;
at515268:
    if (!(x1.f[0] > memory<float>(game::exe::var::rdata::rdata_CE69D0))) goto at515276;
    if (x0.f[0] > x1.f[0]) goto at5152B1;
at515276:
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3800));
    push(c, ecx);
    ecx = memory<u32>(esi + 0x508);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_SetUniformScale, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x23B);  // GuiWidget_SetUniformScale
    fpu.push(1.0);
at51528D:
    push(c, ecx);
    ecx = memory<u32>(esi + 0x50C);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_SetUniformScale, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x24C);  // GuiWidget_SetUniformScale
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CE3800));
    push(c, ecx);
    ecx = memory<u32>(esi + 0x510);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_SetUniformScale, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x261);  // GuiWidget_SetUniformScale
at5152B1:
    ecx = memory<u32>(esi + 0xA8);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    enter(c, esp, edx, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x270);
    if (memory<u32>(esi + 0x508) == edi) goto at515587;
    if (memory<u32>(esi + 0x50C) == edi) goto at515587;
    if (memory<u32>(esi + 0x510) == edi) goto at515587;
    if (memory<u32>(esi + 0x94) != 8) goto at515587;
    push(c, game::exe::var::text::keret_Framebox);  // "keret_Framebox"
    ecx = esp + 0x2C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x2AF);  // NativeString_Assign
    ecx = memory<u32>(esi + 0x508);
    push(c, 1);
    eax = esp + 0x2C;
    push(c, eax);
    memory<u32>(esp + 0x9C) = edi;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x2C8);  // GuiWidget_FindChildByName
    ecx = esp + 0x28;
    edi = eax;
    memory<u32>(esp + 0x94) = 0xFFFFFFFFu;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x2DE);  // NativeString_DestroyStorage
    push(c, game::exe::var::text::keret_Framebox);  // "keret_Framebox"
    ecx = esp + 0x34;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x2EC);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x34;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x50C);
    memory<u32>(esp + 0x9C) = 1;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x309);  // GuiWidget_FindChildByName
    ecx = esp + 0x30;
    ebx = eax;
    memory<u32>(esp + 0x94) = 0xFFFFFFFFu;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x31F);  // NativeString_DestroyStorage
    push(c, game::exe::var::text::keret_Framebox);  // "keret_Framebox"
    ecx = esp + 0x3C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x32D);  // NativeString_Assign
    ecx = memory<u32>(esi + 0x510);
    push(c, 1);
    edx = esp + 0x3C;
    push(c, edx);
    memory<u32>(esp + 0x9C) = 2;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x34A);  // GuiWidget_FindChildByName
    ecx = esp + 0x38;
    memory<u32>(esp + 0x18) = eax;
    memory<u32>(esp + 0x94) = 0xFFFFFFFFu;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x362);  // NativeString_DestroyStorage
    push(c, game::exe::var::text::icon_big_BG_Icon);  // "icon_big_BG_Icon"
    ecx = esp + 0x44;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x370);  // NativeString_Assign
    ecx = memory<u32>(esi + 0x508);
    push(c, 0);
    eax = esp + 0x44;
    push(c, eax);
    memory<u32>(esp + 0x9C) = 3;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x38D);  // GuiWidget_FindChildByName
    ecx = esp + 0x40;
    memory<u32>(esp + 0x14) = eax;
    memory<u32>(esp + 0x94) = 0xFFFFFFFFu;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x3A5);  // NativeString_DestroyStorage
    push(c, game::exe::var::text::icon_big_BG_Icon);  // "icon_big_BG_Icon"
    ecx = esp + 0x4C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x3B3);  // NativeString_Assign
    push(c, 0);
    ecx = esp + 0x4C;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x50C);
    memory<u32>(esp + 0x9C) = 4;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x3D0);  // GuiWidget_FindChildByName
    ecx = esp + 0x48;
    memory<u32>(esp + 0x10) = eax;
    memory<u32>(esp + 0x94) = 0xFFFFFFFFu;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x3E8);  // NativeString_DestroyStorage
    push(c, game::exe::var::text::icon_big_BG_Icon);  // "icon_big_BG_Icon"
    ecx = esp + 0x54;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x3F6);  // NativeString_Assign
    ecx = memory<u32>(esi + 0x510);
    push(c, 0);
    edx = esp + 0x54;
    push(c, edx);
    memory<u32>(esp + 0x9C) = 5;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x413);  // GuiWidget_FindChildByName
    memory<u32>(esp + 0xC) = eax;
    ecx = esp + 0x50;
    memory<u32>(esp + 0x94) = 0xFFFFFFFFu;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x42B);  // NativeString_DestroyStorage
    ecx = memory<u32>(esp + 0x14);
    eax = esp + 0x64;
    push(c, eax);
    enter(c, esp, game::exe::fn::widget::place, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x439);  // GuiWidget_GetResolvedPosition
    ecx = esp + 0x70;
    push(c, ecx);
    ecx = memory<u32>(esp + 0x14);
    enter(c, esp, game::exe::fn::widget::place, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x447);  // GuiWidget_GetResolvedPosition
    ecx = memory<u32>(esp + 0xC);
    edx = esp + 0x7C;
    push(c, edx);
    enter(c, esp, game::exe::fn::widget::place, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x455);  // GuiWidget_GetResolvedPosition
    fpu.push(memory<float>(esp + 0x64));
    fpu.push(0.0);
    eax = esp + 0x50;
    fpu[1] = fpu.add(fpu[1], fpu[0]);
    push(c, eax);
    std::swap(fpu[0], fpu[1]);
    ecx = edi;
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x6C));
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x70));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A2B0));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    memory<float>(esp + 0x54) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    memory<float>(esp + 0x58) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    memory<float>(esp + 0x5C) = float(fpu.pop());
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x49D);  // GuiWidget_SetResolvedPosition
    fpu.push(memory<float>(esp + 0x70));
    ecx = esp + 0x50;
    fpu.push(0.0);
    push(c, ecx);
    fpu[1] = fpu.add(fpu[1], fpu[0]);
    ecx = ebx;
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x78));
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x7C));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A2B0));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    memory<float>(esp + 0x54) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    memory<float>(esp + 0x58) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    memory<float>(esp + 0x5C) = float(fpu.pop());
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x4E5);  // GuiWidget_SetResolvedPosition
    fpu.push(memory<float>(esp + 0x7C));
    ecx = memory<u32>(esp + 0x18);
    fpu.push(0.0);
    edx = esp + 0x50;
    fpu[1] = fpu.add(fpu[1], fpu[0]);
    push(c, edx);
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x84));
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x88));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A2B0));
    memory<float>(esp + 0x10) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    memory<float>(esp + 0x54) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    memory<float>(esp + 0x58) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x10));
    memory<float>(esp + 0x5C) = float(fpu.pop());
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x535);  // GuiWidget_SetResolvedPosition
    edi = 0;
at515587:
    eax = memory<u32>(esi + 0x94);
    if (eax != edi) goto at515693;
    eax = truncated(memory<float>(esi + 0x438));
    eax -= 1;
    if (s32(eax) <= -1) goto at5155C8;
    ecx = esi + 0x434;
    enter(c, esp, game::exe::fn::other::BSP_TacticalLibraryView_PreviousEntry, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x560);  // TacticalLibraryView_PreviousEntry
    ecx = memory<u32>(esi + 0x540);
    edx = memory<u32>(ecx);
    { const u8 left = memory<u8>(eax + 0x45), right = 0, result = u8(left - right); zero = result == 0; }
    eax = memory<u32>(edx + 0x34);
    if (zero) goto at5155C5;
    push(c, 1);
    goto at5155C6;
at5155C5:
    push(c, edi);
at5155C6:
    enter(c, esp, eax, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x578);
at5155C8:
    ebx = esi + 0x434;
    ecx = ebx;
    enter(c, esp, game::exe::fn::menu::fn_4FA960, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x585);
    ecx = memory<u32>(esi + 0x544);
    edx = memory<u32>(ecx);
    { const u8 left = memory<u8>(eax + 0x45), right = 0, result = u8(left - right); zero = result == 0; }
    eax = memory<u32>(edx + 0x34);
    if (zero) goto at5155EA;
    push(c, 1);
    goto at5155EB;
at5155EA:
    push(c, edi);
at5155EB:
    enter(c, esp, eax, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x59D);
    ecx = esi + 0x444;
    enter(c, esp, game::exe::fn::other::fn_4F92E0, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x5A8);
    fpu.push(memory<float>(esi + 0x438));
    memory<u16>(esp + 0xC) = c.cw;
    ecx = eax;
    eax = memory<u16>(esp + 0xC);
    eax |= 0xC00u;
    memory<u32>(esp + 0x18) = eax;
    c.cw = memory<u16>(esp + 0x18);
    memory<u64>(esp + 0x50) = fpu.whole64(fpu.pop());
    edx = memory<u32>(esp + 0x50);
    edx += 1;
    { const u32 left = edx, right = ecx, result = u32(left - right); carry = left < right; zero = result == 0; }
    c.cw = memory<u16>(esp + 0xC);
    if (!carry && !zero) goto at515648;
    ecx = ebx;
    enter(c, esp, game::exe::fn::other::BSP_TacticalLibraryView_NextEntry, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x5E0);  // TacticalLibraryView_NextEntry
    ecx = memory<u32>(esi + 0x548);
    { const u8 left = memory<u8>(eax + 0x45), right = 0, result = u8(left - right); zero = result == 0; }
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    if (zero) goto at515645;
    push(c, 1);
    goto at515646;
at515645:
    push(c, edi);
at515646:
    enter(c, esp, edx, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x5F8);
at515648:
    ecx = ebx;
    enter(c, esp, game::exe::fn::menu::fn_4FA960, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x5FF);
    if (memory<u32>(eax + 0x40) != 5) goto at515B22;
    ecx = ebx;
    enter(c, esp, game::exe::fn::menu::fn_4FA9C0, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x610);
    if (memory<u8>(eax + 0x45) == 0) goto at515B22;
    ecx = memory<u32>(esi + 0xA8);
    push(c, 1);
    push(c, game::exe::var::text::FE_achievement_secret_desc);  // "FE.achievement_secret_desc"
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x62C);  // GuiText_SetLocalisedCString
    ecx = memory<u32>(esp + 0x8C);
    memory<u32>(x32::g_fs) = ecx;
    edi = pop(c);
    esi = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 8; return;
at515693:
    if (eax != 4) goto at515A32;
    memory<u32>(esp + 0x20) = edi;
    memory<u32>(esp + 0x24) = edi;
    ecx = memory<u32>(esi + 0x434);
    eax = truncated(memory<float>(esi + 0x438));
    { const u32 left = eax, right = ecx, result = u32(left - right); zero = result == 0; }
    ebx = 6;
    memory<u32>(esp + 0x94) = ebx;
    if (!zero) goto at515821;
    push(c, game::exe::var::text::movies_Tutorials);  // "movies/Tutorials/"
    ecx = esp + 0x24;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_AssignCString, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x684);  // NativeString_AssignCString
    fpu.push(memory<float>(esi + 0x438));
    memory<u16>(esp + 0xC) = c.cw;
    ecx = esi + 0x444;
    eax = memory<u16>(esp + 0xC);
    eax |= 0xC00u;
    memory<u32>(esp + 0x18) = eax;
    c.cw = memory<u16>(esp + 0x18);
    memory<u64>(esp + 0x50) = fpu.whole64(fpu.pop());
    eax = memory<u32>(esp + 0x50);
    push(c, eax);
    c.cw = memory<u16>(esp + 0x10);
    enter(c, esp, game::exe::fn::menu::fn_4F9300, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x6B8);
    eax += 0x30u;
    push(c, eax);
    ecx = esp + 0x24;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Append, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x6C5);  // NativeString_Append
    push(c, game::exe::var::text::bik);  // ".bik"
    ecx = esp + 0x54;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x6D3);  // NativeString_Assign
    ecx = esp + 0x50;
    push(c, ecx);
    ecx = esp + 0x24;
    memory<u8>(esp + 0x98) = u8(7);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Append, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x6E9);  // NativeString_Append
    ecx = esp + 0x50;
    memory<u8>(esp + 0x94) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x6F9);  // NativeString_DestroyStorage
    edx = truncated(memory<float>(esi + 0x438));
    if (memory<u32>(esi + 0x558) != edx) goto at51576C;
    ecx = memory<u32>(esi + 0x520);
    enter(c, esp, game::exe::fn::menu::moviePlays, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x714);  // GuiMovie_IsPlaying
    if (u8(eax) != 0) goto at515A07;
at51576C:
    ecx = memory<u32>(esi + 0x520);
    enter(c, esp, game::exe::fn::menu::stopMovie, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x727);  // GuiMovie_Stop
    ecx = memory<u32>(esi + 0x520);
    push(c, 1);
    eax = esp + 0x24;
    push(c, eax);
    enter(c, esp, game::exe::fn::hud::BSP_GuiMovie_SetSource, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x739);  // GuiMovie_SetSource
    ecx = memory<u32>(esi + 0x520);
    enter(c, esp, game::exe::fn::guiMovie::start, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x744);  // GuiMovie_Start
    ecx = memory<u32>(esi + 0x520);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x753);
    ecx = memory<u32>(esi + 0x52C);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x761);
    ecx = truncated(memory<float>(esi + 0x438));
    memory<u32>(esi + 0x558) = ecx;
    ecx = memory<u32>(esi + 0x520);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x7C);
    push(c, game::exe::fn::other::BSP_TacticalLibraryScreen_StopTutorialMovieCallb);
    enter(c, esp, eax, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x781);
    ecx = memory<u32>(esi + 0x51C);
    enter(c, esp, game::exe::fn::hud::BSP_GuiMovie_ForwardPlayerSlot10_Provisional, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x78C);  // GuiMovie_ForwardPlayerSlot10_Provisional
    ecx = memory<u32>(esi + 0x51C);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x79A);
    ecx = memory<u32>(esi + 0x528);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x7A9);
    ecx = memory<u32>(esi + 0x524);
    enter(c, esp, game::exe::fn::hud::BSP_GuiMovie_ForwardPlayerSlot10_Provisional, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x7B4);  // GuiMovie_ForwardPlayerSlot10_Provisional
    ecx = memory<u32>(esi + 0x524);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x7C2);
    ecx = memory<u32>(esi + 0x530);
    edx = memory<u32>(ecx);
    push(c, 1);
    goto at515A02;
at515821:
    eax += 1;
    if (eax != ecx) goto at51598D;
    push(c, game::exe::var::text::movies_Tutorials);  // "movies/Tutorials/"
    ecx = esp + 0x24;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_AssignCString, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x7EA);  // NativeString_AssignCString
    fpu.push(memory<float>(esi + 0x438));
    memory<u16>(esp + 0xC) = c.cw;
    eax = memory<u16>(esp + 0xC);
    eax |= 0xC00u;
    memory<u32>(esp + 0x18) = eax;
    c.cw = memory<u16>(esp + 0x18);
    memory<u64>(esp + 0x50) = fpu.whole64(fpu.pop());
    ecx = memory<u32>(esp + 0x50);
    ecx += 1;
    push(c, ecx);
    ecx = esi + 0x444;
    c.cw = memory<u16>(esp + 0x10);
    enter(c, esp, game::exe::fn::menu::fn_4F9300, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x821);
    eax += 0x30u;
    push(c, eax);
    ecx = esp + 0x24;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Append, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x82E);  // NativeString_Append
    push(c, game::exe::var::text::bik);  // ".bik"
    ecx = esp + 0x54;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x83C);  // NativeString_Assign
    edx = esp + 0x50;
    push(c, edx);
    ecx = esp + 0x24;
    memory<u8>(esp + 0x98) = u8(8);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Append, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x852);  // NativeString_Append
    ecx = esp + 0x50;
    memory<u8>(esp + 0x94) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x862);  // NativeString_DestroyStorage
    eax = truncated(memory<float>(esi + 0x438));
    eax += 1;
    if (memory<u32>(esi + 0x55C) != eax) goto at5158D8;
    ecx = memory<u32>(esi + 0x524);
    enter(c, esp, game::exe::fn::menu::moviePlays, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x880);  // GuiMovie_IsPlaying
    if (u8(eax) != 0) goto at515A07;
at5158D8:
    ecx = memory<u32>(esi + 0x524);
    enter(c, esp, game::exe::fn::menu::stopMovie, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x893);  // GuiMovie_Stop
    push(c, 1);
    ecx = esp + 0x24;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x524);
    enter(c, esp, game::exe::fn::hud::BSP_GuiMovie_SetSource, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x8A5);  // GuiMovie_SetSource
    ecx = memory<u32>(esi + 0x524);
    enter(c, esp, game::exe::fn::guiMovie::start, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x8B0);  // GuiMovie_Start
    ecx = memory<u32>(esi + 0x524);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x8BF);
    ecx = memory<u32>(esi + 0x530);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x8CD);
    ecx = truncated(memory<float>(esi + 0x438));
    ecx += 1;
    memory<u32>(esi + 0x55C) = ecx;
    ecx = memory<u32>(esi + 0x524);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x7C);
    push(c, game::exe::fn::other::BSP_TacticalLibraryScreen_StopTutorialMovieCallb);
    enter(c, esp, eax, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x8F0);
    ecx = memory<u32>(esi + 0x51C);
    enter(c, esp, game::exe::fn::hud::BSP_GuiMovie_ForwardPlayerSlot10_Provisional, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x8FB);  // GuiMovie_ForwardPlayerSlot10_Provisional
    ecx = memory<u32>(esi + 0x51C);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x909);
    ecx = memory<u32>(esi + 0x528);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x918);
    ecx = memory<u32>(esi + 0x520);
    enter(c, esp, game::exe::fn::hud::BSP_GuiMovie_ForwardPlayerSlot10_Provisional, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x923);  // GuiMovie_ForwardPlayerSlot10_Provisional
    ecx = memory<u32>(esi + 0x520);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x931);
    ecx = memory<u32>(esi + 0x52C);
    edx = memory<u32>(ecx);
    push(c, 1);
    goto at515A02;
at51598D:
    ecx = memory<u32>(esi + 0x51C);
    enter(c, esp, game::exe::fn::hud::BSP_GuiMovie_ForwardPlayerSlot10_Provisional, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x948);  // GuiMovie_ForwardPlayerSlot10_Provisional
    ecx = memory<u32>(esi + 0x528);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x957);
    ecx = memory<u32>(esi + 0x51C);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x965);
    ecx = memory<u32>(esi + 0x520);
    enter(c, esp, game::exe::fn::hud::BSP_GuiMovie_ForwardPlayerSlot10_Provisional, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x970);  // GuiMovie_ForwardPlayerSlot10_Provisional
    ecx = memory<u32>(esi + 0x52C);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x97F);
    ecx = memory<u32>(esi + 0x520);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x98D);
    ecx = memory<u32>(esi + 0x524);
    enter(c, esp, game::exe::fn::hud::BSP_GuiMovie_ForwardPlayerSlot10_Provisional, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x998);  // GuiMovie_ForwardPlayerSlot10_Provisional
    ecx = memory<u32>(esi + 0x530);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x9A7);
    esi = memory<u32>(esi + 0x524);
    edx = memory<u32>(esi);
    push(c, edi);
    ecx = esi;
at515A02:
    eax = memory<u32>(edx + 0x34);
    enter(c, esp, eax, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x9B7);
at515A07:
    ecx = esp + 0x20;
    memory<u32>(esp + 0x94) = 0xFFFFFFFFu;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0x9CB);  // NativeString_DestroyStorage
    ecx = memory<u32>(esp + 0x8C);
    memory<u32>(x32::g_fs) = ecx;
    edi = pop(c);
    esi = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 8; return;
at515A32:
    if (eax != 3) goto at515B22;
    ecx = truncated(memory<float>(esi + 0x438));
    ecx -= 1;
    if (s32(ecx) <= -1) goto at515A6E;
    ecx = esi + 0x434;
    enter(c, esp, game::exe::fn::other::BSP_TacticalLibraryView_PreviousEntry, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0xA06);  // TacticalLibraryView_PreviousEntry
    ecx = memory<u32>(esi + 0x54C);
    edx = memory<u32>(ecx);
    { const u8 left = memory<u8>(eax + 0x45), right = 0, result = u8(left - right); zero = result == 0; }
    eax = memory<u32>(edx + 0x34);
    if (zero) goto at515A6B;
    push(c, 1);
    goto at515A6C;
at515A6B:
    push(c, edi);
at515A6C:
    enter(c, esp, eax, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0xA1E);
at515A6E:
    ebx = esi + 0x434;
    ecx = ebx;
    enter(c, esp, game::exe::fn::menu::fn_4FA960, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0xA2B);
    ecx = memory<u32>(esi + 0x550);
    edx = memory<u32>(ecx);
    { const u8 left = memory<u8>(eax + 0x45), right = 0, result = u8(left - right); zero = result == 0; }
    eax = memory<u32>(edx + 0x34);
    if (zero) goto at515A90;
    push(c, 1);
    goto at515A91;
at515A90:
    push(c, edi);
at515A91:
    enter(c, esp, eax, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0xA43);
    ecx = esi + 0x444;
    enter(c, esp, game::exe::fn::other::fn_4F92E0, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0xA4E);
    fpu.push(memory<float>(esi + 0x438));
    memory<u16>(esp + 0xC) = c.cw;
    ecx = eax;
    eax = memory<u16>(esp + 0xC);
    eax |= 0xC00u;
    memory<u32>(esp + 0x18) = eax;
    c.cw = memory<u16>(esp + 0x18);
    memory<u64>(esp + 0x50) = fpu.whole64(fpu.pop());
    edx = memory<u32>(esp + 0x50);
    edx += 1;
    { const u32 left = edx, right = ecx, result = u32(left - right); carry = left < right; zero = result == 0; }
    c.cw = memory<u16>(esp + 0xC);
    if (!carry && !zero) goto at515B22;
    ecx = ebx;
    enter(c, esp, game::exe::fn::other::BSP_TacticalLibraryView_NextEntry, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0xA86);  // TacticalLibraryView_NextEntry
    esi = memory<u32>(esi + 0x554);
    { const u8 left = memory<u8>(eax + 0x45), right = 0, result = u8(left - right); zero = result == 0; }
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x34);
    ecx = esi;
    if (zero) goto at515B04;
    push(c, 1);
    enter(c, esp, edx, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0xA9D);
    ecx = memory<u32>(esp + 0x8C);
    memory<u32>(x32::g_fs) = ecx;
    edi = pop(c);
    esi = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 8; return;
at515B04:
    push(c, edi);
    enter(c, esp, edx, game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie + 0xAB7);
    ecx = memory<u32>(esp + 0x8C);
    memory<u32>(x32::g_fs) = ecx;
    edi = pop(c);
    esi = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 8; return;
at515B1E:
     fpu.drop();
     fpu.drop();
at515B22:
    ecx = memory<u32>(esp + 0x8C);
    edi = pop(c);
    esi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 8; return;
}

// 515050 typed name kept for callers in this unit
void TacticalLibraryScreen_UpdateTutorialMovie(TacticalLibraryScreen* self, float x1) { callVia<u32>(enter_515050, ::game::exe::fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie, self, {x1}); }   // lane F 17.12: forwards to the plain form at 515050 (direct), one path; typed text in tools/_retired/laneF_gen

// 515B40
// to polish: 2 places without a name
void TacticalLibraryScreen_OnListboxSelectionChanged(TacticalLibraryScreen* self, Object_45* object, s32 arg2) {
    if (object && self->field_30 != 7) {
        if (arg2 == self->field_54) {
            auto* result = callVirtual<Object_46*>(object, 10);
            s32 value_4 = result->field_4;
            if (value_4 == 0) value_4 = game::exe::var::data::emptyText;
            if (exe::function_BF8417(value_4) == 99999) return;
            auto* result2 = callVirtual<Object_47*>(object, 10);
            s32 value_42 = result2->field_4;
            if (value_42 == 0) value_42 = game::exe::var::data::emptyText;
            exe::TacticalLibraryScreen_SelectOrderOfBattleSide(advance(self, -100), exe::function_BF8417(value_42));
        }
        if (self->field_4A4 == 0) return;
        exe::TacticalLibraryScreen_RefreshEntryDetail(advance(self, -100));
    }
}

// 515BC0
// to polish: 12 places without a name
void TacticalLibraryScreen_Leave(TacticalLibraryScreen* self, s32 extra) {
    if (g_E188A8->sessionMode != 0 && g_E198AC) {
        auto* menuManager = g_E198B4.get();
        if (menuManager && !exe::MenuManager_HasScreen(menuManager, 11, 0)) return;
    }
    if (self->viewMode == 1) {
        exe::TacticalLibraryScreen_ToggleView(self);
        if (self->view == 5) exe::TacticalLibraryScreen_ShowOrderOfBattlePage(self, extra);
        if (self->view == 6) exe::TacticalLibraryScreen_ShowUnlocksPage(self, extra);
        if (self->view == 2) {
            struct { String part; u8 rest[32]; } string_{};
            String& string = string_.part;
            exe::NativeString_Assign(advance(&string, 32), kText_globals_back);
            exe::NativeString_Assign(advance(&string, 24), kText_globals_scroll_menu);
            exe::NativeString_Assign(advance(&string, 16), kText_globals_navigate);
            exe::NativeString_Assign(advance(&string, 8), kText_globals_3dview);
            exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
            auto* mainMenuCommandBar = g_E1930C.get();
            exe::MainMenuCommandBar_Rebuild(mainMenuCommandBar, 0, &string, 0, -89, advance(&string, 8), 1, -77, advance(&string, 16), 1, -78, advance(&string, 24), 1, -93, advance(&string, 32), 2);
            string.destroy();
            advance(&string, 8)->destroy();
            advance(&string, 16)->destroy();
            advance(&string, 24)->destroy();
            advance(&string, 32)->destroy();
        }
    }
    if (g_E188A8->sessionMode != 0) {
        exe::MultiMenu_PopRequestInterface(g_E198B4);
        return;
    }
    g_E08874 = (self->field_9C != 0) + 11;
    exe::FrontEndManager_PushInterfaceRequest(g_E198AC, 1, 0);
}

// 516010
void TacticalLibraryScreen_StepCarousel(TacticalLibraryScreen* self, s32 arg1) {
    const s32 view = self->view;
    if (view == 7 || (view == 4 && self->field_8C > 0.0f)) return;
    self->field_8C = 0.5f;
    auto* tacticalLibraryView = &self->field_434;
    if (u8(arg1) == 0) {
        exe::TacticalLibraryCarousel_StepForward(tacticalLibraryView);
        exe::TacticalLibraryScreen_RefreshEntryDetail(self);
        const s32 view2 = self->view;
        if (view2 == 5) {
            exe::TacticalLibraryScreen_ShowCurrentEntryDetail(self);
        }
        else if (view2 == 6) exe::TacticalLibraryScreen_ShowCurrentEntry(self);
        exe::TacticalLibraryScreen_UpdateTutorialMovie(self, s32(floatBits(0.001f)));
        const float x = self->view != 4 ? 0.0f : 0.013888889f;
        auto* guiScroller = &self->scroller;
        exe::GuiScroller_AttachContent(guiScroller, 0);
        const float normalizedTextHeight = exe::TextContext_GetNormalizedTextHeight(self->guiText_A8);
        auto* size = exe::GuiWidget_GetSize(self->guiWidget_5AC);
        exe::GuiScroller_SetScrollRange(guiScroller, normalizedTextHeight + x - size->field_4);
        return;
    }
    exe::TacticalLibraryCarousel_StepBack(tacticalLibraryView);
    exe::TacticalLibraryScreen_RefreshEntryDetail(self);
    const s32 view3 = self->view;
    if (view3 == 5) {
        exe::TacticalLibraryScreen_ShowCurrentEntryDetail(self);
    }
    else if (view3 == 6) exe::TacticalLibraryScreen_ShowCurrentEntry(self);
    exe::TacticalLibraryScreen_UpdateTutorialMovie(self, s32(floatBits(0.001f)));
    const float x2 = self->view != 4 ? 0.0f : 0.013888889f;
    auto* guiScroller2 = &self->scroller;
    exe::GuiScroller_AttachContent(guiScroller2, 0);
    const float normalizedTextHeight2 = exe::TextContext_GetNormalizedTextHeight(self->guiText_A8);
    auto* size2 = exe::GuiWidget_GetSize(self->guiWidget_5AC);
    exe::GuiScroller_SetScrollRange(guiScroller2, normalizedTextHeight2 + x2 - size2->field_4);
}

// ---- functions whose arguments come in registers
void enter_515BC0(Cpu& c) { enterPrivate(c, 0, [&] { return TacticalLibraryScreen_Leave(incoming<TacticalLibraryScreen*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_TacticalLibraryScreen_ClearList), "auto_menu", "TacticalLibraryScreen_ClearList", GAME_MEMBER(TacticalLibraryScreen_ClearList)},
    {EXE_ROW(fn::other::TMPL_Rec2CVector_InsertN_0050da40), "auto_menu", "TMPL_Rec2CVector_InsertN", GAME_MEMBER(TMPL_Rec2CVector_InsertN)},
    {EXE_ROW(fn::menu::function_50DF40), "auto_menu", "function_50DF40", GAME_MEMBER(function_50DF40)},
    {EXE_ROW(fn::mission::findAward), "auto_menu", "AwardTable_FindRecord", enter_50FC30},
    {EXE_ROW(fn::other::BSP_TacticalLibrary_IsMapUnlocked), "auto_menu", "TacticalLibrary_IsMapUnlocked", GAME_MEMBER(TacticalLibrary_IsMapUnlocked)},
    {EXE_ROW(fn::other::BSP_TacticalLibraryScreen_ToggleView), "auto_menu", "TacticalLibraryScreen_ToggleView", GAME_MEMBER(TacticalLibraryScreen_ToggleView)},
    {EXE_ROW(fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie), "auto_menu", "TacticalLibraryScreen_UpdateTutorialMovie", enter_515050},
    {EXE_ROW(fn::menu::TacticalLibraryScreen_OnListboxSelectionChanged), "auto_menu", "TacticalLibraryScreen_OnListboxSelectionChanged", GAME_MEMBER(TacticalLibraryScreen_OnListboxSelectionChanged)},
    {s32(game::exe::fn::other::BSP_TacticalLibraryScreen_Leave), "auto_menu", "TacticalLibraryScreen_Leave", enter_515BC0},
    {EXE_ROW(fn::other::BSP_TacticalLibraryScreen_StepCarousel), "auto_menu", "TacticalLibraryScreen_StepCarousel", GAME_MEMBER(TacticalLibraryScreen_StepCarousel)},
};
extern "C" const x32::Fn k3a_00515050 = enter_515050; extern "C" void k3_00515050(x32::Cpu& c) { k3a_00515050(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0050D900 = GAME_MEMBER(TacticalLibraryScreen_ClearList); extern "C" void k3_0050D900(x32::Cpu& c) { k3a_0050D900(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0050DA40 = GAME_MEMBER(TMPL_Rec2CVector_InsertN); extern "C" void k3_0050DA40(x32::Cpu& c) { k3a_0050DA40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0050FC30 = enter_50FC30; extern "C" void k3_0050FC30(x32::Cpu& c) { k3a_0050FC30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0050FD10 = GAME_MEMBER(TacticalLibrary_IsMapUnlocked); extern "C" void k3_0050FD10(x32::Cpu& c) { k3a_0050FD10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00511B40 = GAME_MEMBER(TacticalLibraryScreen_ToggleView); extern "C" void k3_00511B40(x32::Cpu& c) { k3a_00511B40(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
