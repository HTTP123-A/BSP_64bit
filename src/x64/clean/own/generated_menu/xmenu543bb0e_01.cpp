// xmenu543bb0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu543bb0e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu543bb0e {
namespace {
// 543BB0
void function_543BB0() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_vector_T_too_long, 18);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    return;
}

// 543C20
// to polish: 4 places without a name
void TMPL_ByteSboPair_DestroyRange(Object_3* self, Object_3* object, u32, u32) {
    auto* object2 = as<Object_5>(advance(self, 28));
    for (; self != object; self = advance(self, 36)) {
        if (object2->field_0 >= 16u) exe::free(at<s32>(object2, -20));
        object2->field_0 = 15u;
        at<s32>(object2, -4) = 0;
        at<u8>(object2, -20) = 0;
        object2 = advance(object2, 36);
    }
}

// 543CA0
Object_3* TMPL_ByteSboPair_Copy(Object_3* object, Object_3* object2, Object_3* object3) {
    for (; object != object2; object = advance(object, 36)) {
        object3->field_0 = object->field_0;
        exe::LegacySboString_AssignSubstring(&object3->field_4, &object->field_4, 0, -1);
        object3->field_20 = object->field_20;
        object3 = advance(object3, 36);
    }
    return object3;
}

// 543E00
void DebugTextList_DestroyRows(DebugTextList* self) {
    if (self->selected) {
        for (s32 i = 0; i < self->shownRows; ++i) {
            auto* object = self->selected.get()[i].get();
            if (object) callVirtual(object, 1, {1});
        }
        exe::free_BF6989(self->selected);
        self->selected.address = 0;
    }
    exe::NativeStringVector_Resize(&self->lines, 0);
}

// 543E50
s32 NativeStringVector_CopyContents(s32 value, Object_9* object) {
    exe::NativeStringVector_Resize(value, 0);
    exe::NativeStringVector_Reserve(value, object->field_4);
    for (s32 i = 0; i < object->field_4; ++i) exe::NativeStringVector_Append(value, object->field_0 + i * 8);
    return value;
}

// 543E90
u32 TMPL_IntBoolPairVector_InsertN_543E90(Object_10* self, u32, u32 arg2, u32 arg3, Object_11* object) {
    const s32 value_4 = object->field_4;
    const u32 value_42 = self->field_4;
    Object_12 local{};
    local.field_0 = object->field_0;
    local.field_4 = u8(value_4);
    const u32 value = value_42 != 0u ? u32(self->field_C - s32(value_42) >> 3) : 0u;
    if (arg3 == 0u) return value_42;
    const s32 value2 = value_42 != 0u ? s32(self->field_8 - value_42) >> 3 : 0;
    if (u32(s32(maxItems(8)) - value2) < arg3) exe::function_543AD0();
    const s32 value3 = value_42 != 0u ? s32(self->field_8 - value_42) >> 3 : 0;
    if (value >= u32(value3 + s32(arg3))) {
        const u32 value_8 = self->field_8;
        if (u32(s32(value_8 - arg2) >> 3) >= arg3) {
            const s32 value4 = arg3 * 8;
            const u32 value5 = s32(value_8) - value4;
            self->field_8 = exe::function_5438E0(self, value5, value_8, value_8);
            exe::TMPL_Pod8_CopyBackward(arg2, value5, value_8);
            const u32 fill = exe::TMPL_Pod8_Fill(arg2, value4 + s32(arg2), &local);
            return fill;
        }
        const s32 value6 = arg3 * 8;
        exe::function_5438E0(self, arg2, value_8, value6 + s32(arg2));
        const u32 value_82 = self->field_8;
        exe::function_5432F0(self, value_82, s32(arg3) - (s32(value_82 - arg2) >> 3), &local);
        self->field_8 = s32(self->field_8) + value6;
        return exe::TMPL_Pod8_Fill(arg2, s32(self->field_8) - value6, &local);
    }
    const s32 value7 = value >> 1;
    auto* bad_alloc_std = u32(s32(maxItems(8)) - value7) >= value ? pointer<Bad_alloc_std>(s32(value) + value7) : nullptr;
    const s32 value8 = value_42 != 0u ? s32(self->field_8 - value_42) >> 3 : 0;
    if (addressOf(bad_alloc_std) < u32(value8 + s32(arg3))) {
        const s32 value9 = value_42 != 0u ? s32(self->field_8 - value_42) >> 3 : 0;
        bad_alloc_std = pointer<Bad_alloc_std>(value9 + s32(arg3));
    }
    const u32 result = exe::function_5416D0(bad_alloc_std);
    const u32 value_43 = self->field_4;
    local.field_8 = 0;
    const u32 result2 = exe::function_5432F0(self, exe::TMPL_IntBoolPair_UninitCopy(value_43, arg2, result, self, arg3, at<s32>(&local, 8)), arg3, &local);
    exe::TMPL_IntBoolPair_UninitCopy(arg2, self->field_8, result2, self, arg3, arg2 & 0xFFFFFF00u);
    const u32 value_44 = self->field_4;
    const s32 value10 = value_44 != 0u ? s32(self->field_8 - value_44) >> 3 : 0;
    const s32 value11 = s32(arg3) + value10;
    if (value_44 != 0u) exe::free(value_44);
    self->field_C = s32(result) + s32(addressOf(bad_alloc_std)) * 8;
    self->field_8 = s32(result) + value11 * 8;
    self->field_4 = result;
    return result;
}

// 5440E0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3), kept below: still called in this file
void enter_5440E0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    u32 &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24);
    u32 &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34);
    u32 &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40), &word44 = memory<u32>(entry - 0x44);
    word4 = ebp;
    ebp = (entry - 4);
    word8 = 0xFFFFFFFFu;
    wordC = game::exe::fn::eh::TMPL_IntBoolPairVector_InsertN_5440E0;
    eax = memory<u32>(x32::g_fs);
    word10 = eax;
    memory<u32>(x32::g_fs) = (entry - 0x10);
    eax = arg4;
    setLow(edx, memory<u8>(eax + 4));
    word24 = ebx;
    word28 = esi;
    esi = ecx;
    ecx = memory<u32>(eax);
    eax = memory<u32>(esi + 4);
    { const u32 result = u32(eax); zero = result == 0; }
    word2C = edi;
    word14 = (entry - 0x2C);
    word20 = ecx;
    part<u8>(word1C, 0) = u8(u8(edx));
    if (!zero) goto at54411C;
    edi = 0;
    goto at544124;
at54411C:
    edi = memory<u32>(esi + 0xC);
    edi -= eax;
    edi = u32(s32(edi) >> 3);
at544124:
    edx = arg3;
    if (edx == 0) goto at54430E;
    if (eax != 0) goto at544137;
    ecx = 0;
    goto at54413F;
at544137:
    ecx = memory<u32>(esi + 8);
    ecx -= eax;
    ecx = u32(s32(ecx) >> 3);
at54413F:
    ebx = 0x1FFFFFFFu;
    ebx -= ecx;
    if (ebx >= edx) goto at54414F;
    enter(c, entry - 0x2C, game::exe::fn::menu::fn_543B40, game::exe::fn::menu::TMPL_IntBoolPairVector_InsertN_5440E0 + 0x6F);
at54414F:
    if (eax != 0) goto at544157;
    ecx = 0;
    goto at54415F;
at544157:
    ecx = memory<u32>(esi + 8);
    ecx -= eax;
    ecx = u32(s32(ecx) >> 3);
at54415F:
    ecx += edx;
    if (edi >= ecx) goto at54425C;
    ecx = edi;
    ecx = ecx >> 1;
    ebx = 0x1FFFFFFFu;
    ebx -= ecx;
    if (ebx >= edi) goto at54417C;
    edi = 0;
    goto at54417E;
at54417C:
    edi += ecx;
at54417E:
    if (eax != 0) goto at544186;
    ecx = 0;
    goto at54418E;
at544186:
    ecx = memory<u32>(esi + 8);
    ecx -= eax;
    ecx = u32(s32(ecx) >> 3);
at54418E:
    ecx += edx;
    if (edi >= ecx) goto at5441A7;
    if (eax != 0) goto at54419C;
    ecx = 0;
    goto at5441A4;
at54419C:
    ecx = memory<u32>(esi + 8);
    ecx -= eax;
    ecx = u32(s32(ecx) >> 3);
at5441A4:
    edi = ecx + edx;
at5441A7:
    edx = 0;
    ecx = edi;
    enter(c, entry - 0x2C, game::exe::fn::other::fn_541730, game::exe::fn::menu::TMPL_IntBoolPairVector_InsertN_5440E0 + 0xD0);
    ebx = arg2;
    ecx = memory<u32>(esi + 4);
    part<u8>(word18, 0) = u8(0);
    edx = word18;
    word30 = edx;
    edx = arg3;
    word34 = edx;
    word38 = esi;
    word3C = eax;
    edx = ebx;
    arg4 = eax;
    word8 = 0;
    enter(c, entry - 0x3C, game::exe::fn::app::TMPL_IntBoolPair_UninitCopy_00542230, game::exe::fn::menu::TMPL_IntBoolPairVector_InsertN_5440E0 + 0xF5);  // TMPL_IntBoolPair_UninitCopy_00542230
    edx = arg3;
    ecx = entry - 0x20;
    word30 = ecx;
    word34 = edx;
    word38 = eax;
    ecx = esi;
    enter(c, entry - 0x38, game::exe::fn::other::fn_543330, game::exe::fn::menu::TMPL_IntBoolPairVector_InsertN_5440E0 + 0x105);
    edx = memory<u32>(esi + 8);
    part<u8>(arg2, 0) = u8(0);
    ecx = arg2;
    word30 = ecx;
    ecx = arg3;
    word34 = ecx;
    word38 = esi;
    word3C = eax;
    ecx = ebx;
    enter(c, entry - 0x3C, game::exe::fn::app::TMPL_IntBoolPair_UninitCopy_00542230, game::exe::fn::menu::TMPL_IntBoolPairVector_InsertN_5440E0 + 0x11D);  // TMPL_IntBoolPair_UninitCopy_00542230
    ecx = memory<u32>(esi + 4);
    if (ecx != 0) goto at544208;
    eax = 0;
    goto at544210;
at544208:
    eax = memory<u32>(esi + 8);
    eax -= ecx;
    eax = u32(s32(eax) >> 3);
at544210:
    ebx = arg3;
    ebx += eax;
    if (ecx == 0) goto at544222;
    word30 = ecx;
    enter(c, entry - 0x30, game::exe::fn::ship::deleteSlot, game::exe::fn::menu::TMPL_IntBoolPairVector_InsertN_5440E0 + 0x13F);  // _free
at544222:
    eax = arg4;
    edx = eax + edi * 8;
    ecx = eax + ebx * 8;
    memory<u32>(esi + 0xC) = edx;
    memory<u32>(esi + 8) = ecx;
    memory<u32>(esi + 4) = eax;
    ecx = word10;
    memory<u32>(x32::g_fs) = ecx;
    edi = word2C;
    esi = word28;
    ebx = word24;
    ebp = word4;
    c.esp = entry + 0x14; return;
at54425C:
    ebx = memory<u32>(esi + 8);
    edi = arg2;
    eax = ebx;
    eax -= edi;
    eax = u32(s32(eax) >> 3);
    if (eax >= edx) goto at5442D2;
    eax = edx * 8;
    arg4 = eax;
    eax += edi;
    word30 = eax;
    word34 = ebx;
    word38 = edi;
    ecx = esi;
    enter(c, entry - 0x38, game::exe::fn::other::fn_543910, game::exe::fn::menu::TMPL_IntBoolPairVector_InsertN_5440E0 + 0x1A3);
    eax = memory<u32>(esi + 8);
    edx = eax;
    ecx = entry - 0x20;
    word30 = ecx;
    ecx = arg3;
    edx -= edi;
    edx = u32(s32(edx) >> 3);
    ecx -= edx;
    word34 = ecx;
    word38 = eax;
    ecx = esi;
    word8 = 2;
    enter(c, entry - 0x38, game::exe::fn::other::fn_543330, game::exe::fn::menu::TMPL_IntBoolPairVector_InsertN_5440E0 + 0x1C6);
    eax = arg4;
    memory<u32>(esi + 8) += eax;
    esi = memory<u32>(esi + 8);
    ecx = entry - 0x20;
    word30 = ecx;
    esi -= eax;
    word34 = esi;
    word38 = edi;
    enter(c, entry - 0x38, game::exe::fn::other::TMPL_Pod8_Fill_00542be0, game::exe::fn::menu::TMPL_IntBoolPairVector_InsertN_5440E0 + 0x1DC);  // TMPL_Pod8_Fill_00542be0
    ecx = word10;
    memory<u32>(x32::g_fs) = ecx;
    edi = word2C;
    esi = word28;
    ebx = word24;
    ebp = word4;
    c.esp = entry + 0x14; return;
at5442D2:
    ecx = edx * 8;
    word30 = ebx;
    eax = ebx;
    eax -= ecx;
    word34 = ebx;
    arg4 = ecx;
    word38 = eax;
    ecx = esi;
    arg3 = eax;
    enter(c, entry - 0x38, game::exe::fn::other::fn_543910, game::exe::fn::menu::TMPL_IntBoolPairVector_InsertN_5440E0 + 0x20D);
    edx = arg3;
    word30 = ebx;
    word34 = edx;
    word38 = edi;
    memory<u32>(esi + 8) = eax;
    enter(c, entry - 0x38, game::exe::fn::other::TMPL_Pod8_CopyBackward_005430a0, game::exe::fn::menu::TMPL_IntBoolPairVector_InsertN_5440E0 + 0x21B);  // TMPL_Pod8_CopyBackward_005430a0
    ecx = arg4;
    eax = entry - 0x20;
    word3C = eax;
    ecx += edi;
    word40 = ecx;
    word44 = edi;
    enter(c, entry - 0x44, game::exe::fn::other::TMPL_Pod8_Fill_00542be0, game::exe::fn::menu::TMPL_IntBoolPairVector_InsertN_5440E0 + 0x22B);  // TMPL_Pod8_Fill_00542be0
at54430E:
    ecx = word10;
    edi = word2C;
    esi = word28;
    memory<u32>(x32::g_fs) = ecx;
    ebx = word24;
    ebp = word4;
    c.esp = entry + 0x14; return;
}


// 544A70
// to polish: 3 places without a name
void DebugTextList_Clear(DebugTextList* self) {
    auto* object = &self->lineCount;
    u32 value = 0u;
    s32 value2 = 0;
    for (;;) {
        auto* child_4 = object->field_4.get();
        if (!child_4) break;
        const u32 value3 = s32(object->field_8.address - addressOf(child_4)) / 36;
        if (value >= value3) break;
        checked::checkIndex<36>(object, value);
        Object_17* object2 = pointer<Object_17>(at<s32>(object->field_4, value2 + 32));
        if (object2) callVirtual(object2, 1, {1});
        ++value;
        value2 += 36;
    }
    auto* child_8 = object->field_8.get();
    checked::checkIteratorRange(at<u32>(object, 4), addressOf(child_8));
    auto* child_43 = object->field_4.get();
    checked::checkIteratorRange(addressOf(child_43), at<u32>(object, 8));
    if (child_43 == child_8) return;
    auto* child_82 = object->field_8.get();
    exe::TMPL_ByteSboPair_Copy(child_8, child_82, child_43);
    const s32 value4 = s32(addressOf(child_82) - addressOf(child_8)) / 36;
    auto* object3 = advance(child_43, value4 * 36);
    exe::TMPL_ByteSboPair_DestroyRange(object3, object->field_8, object, 0);
    object->field_8.address = addressOf(object3);
}

// 5464E0
void HudScreen2E_ClearTimedEntries(HudScreen2E* self, s32 extra) {
    for (s32 i = 0; i < self->field_E8; ++i) {
        auto* child_E4 = self->field_E4.get();
        auto* p = as<Ref<Object_22>>(child_E4 + i);
        if (child_E4[i] != 0) {
            auto* p2 = (*p).get();
            if (p2) callVirtual(p2, 1, {1});
        }
        auto* child_F0 = self->field_F0.get();
        auto* p3 = as<Ref<GuiWidget>>(child_F0 + i);
        if (child_F0[i]) {
            exe::GuiWidget_DeleteTimedEntry(*p3, extra, 2);
            auto* object = self->field_F0.get()[i].get();
            if (object) callVirtual(object, 1, {1});
        }
    }
    exe::TMPL_PtrArray_Resize(&self->field_E4, 0);
    exe::TMPL_PtrArray_Resize_546030(&self->field_F0, 0);
}

// 547390
void HudScreen2E_Destruct(HudScreen2E* self) {
    auto* callbackOwner = &self->field_8;
    self->field_0 = kText_psT;
    callbackOwner->field_0 = kTable_HudScreen2E;
    auto* orCreate = exe::GuiManager_GetOrCreate(self);
    exe::GuiManager_RemoveAndDestroyPage(orCreate, self->field_DC);
    auto* orCreate2 = exe::GuiManager_GetOrCreate(0);
    exe::GuiManager_RemoveAndDestroyPage(orCreate2, self->field_58);
    auto* p = &self->field_F0;
    exe::TMPL_PtrArray_Resize_546030(p, 0);
    exe::free_BF6989(*p);
    auto* p2 = &self->field_E4;
    exe::TMPL_PtrArray_Resize(p2, 0);
    exe::free_BF6989(*p2);
    exe::HudWeaponGroupEntryA_Destruct(&self->field_2C);
    auto* hudWeaponGroupArray = &self->field_20;
    exe::HudWeaponGroupArray_Resize(hudWeaponGroupArray, 0);
    exe::free_BF6989(hudWeaponGroupArray->hudWeaponGroupEntryB_0);
    exe::CallbackOwner_Destroy(callbackOwner);
    exe::FrontEndScreen_Destruct(self);
}

// 5494C0
s32 HudScreen2E_Enter(HudScreen2E* self) {
    HudWeaponGroupEntryB hudWeaponGroupEntryB{};
    HudWeaponGroupEntryB* hudWeaponGroupEntryB_0{};
    u32 value{};
    if (self->field_24 == 0) {
        hudWeaponGroupEntryB.field_4 = 0;
        hudWeaponGroupEntryB.field_8 = 0;
        hudWeaponGroupEntryB.field_C = 0;
        hudWeaponGroupEntryB.field_14 = 0;
        hudWeaponGroupEntryB.field_10 = 1;
        hudWeaponGroupEntryB.field_0 = kTable_HudWeaponGroupArray;
        hudWeaponGroupEntryB_0 = &hudWeaponGroupEntryB;
        value = 1u;
    }
    else {
        hudWeaponGroupEntryB_0 = self->field_20.hudWeaponGroupEntryB_0.get();
        value = 0u;
    }
    exe::HudWeaponGroupScreen_BindUnit(self, hudWeaponGroupEntryB_0->field_14, self->field_40);
    if (value & 1) exe::HudWeaponGroupEntryB_Destruct(&hudWeaponGroupEntryB);
    const s32 result = callVirtual<s32>(self->field_58.get(), 13, {1});
    self->field_D4 = 1;
    return result;
}

// 549A80
// to polish: block left with break
Object_40* MainMenuCommandBarListener_Entry04(MainMenuCommandOwner* self, Object_29* child_0) {
    const s32 result = callVirtual<s32>(child_0, 23);
    if (result == 18) {
        auto* object = &self->field_2C;
        s32 value = result - 13;
        for (;;) {
            if (child_0 == object->field_50.get()) {
                callVirtual(child_0, 33, {1});
                child_0 = object->field_0.get();
            }
            object = advance(object, 4);
            const s32 value2 = value - 1;
            if (value == 1) break;
            value = value2;
        }
    }
    do {
        auto* object_30 = g_E198AC.get();
        if (object_30) {
            Object_31* object2{};
            if (object_30->field_58) {
                auto* child_58 = object_30->field_58.get();
                if (child_58->field_4 != 0) {
                    object2 = &child_58->field_40;
                    callVirtual(object2, 1, {child_0});
                    break;
                }
            }
            if (object_30->field_70) {
                auto* child_70 = object_30->field_70.get();
                if (child_70->field_4 != 0) {
                    object2 = &child_70->field_68;
                    callVirtual(object2, 1, {child_0});
                    break;
                }
            }
            if (object_30->field_6C) {
                auto* child_6C = object_30->field_6C.get();
                if (child_6C->field_4 != 0) {
                    object2 = &child_6C->field_C;
                    callVirtual(object2, 1, {child_0});
                    break;
                }
            }
            if (object_30->field_60) {
                auto* child_60 = object_30->field_60.get();
                if (child_60->field_4 != 0) {
                    object2 = &child_60->field_C;
                    callVirtual(object2, 1, {child_0});
                    break;
                }
            }
            if (object_30->field_68) {
                auto* child_68 = object_30->field_68.get();
                if (child_68->field_4 != 0) {
                    object2 = &child_68->field_8;
                    callVirtual(object2, 1, {child_0});
                }
            }
        }
    } while (false);
    do {
        auto* object_37 = g_E198B4.get();
        if (object_37) {
            Object_38* child_40{};
            if (object_37->field_40) {
                child_40 = object_37->field_40.get();
                if (child_40->field_4 != 0) {
                    call(u32(child_40->field_C->field_4), &child_40->field_C, {child_0});
                    break;
                }
            }
            if (object_37->field_44) {
                child_40 = object_37->field_44.get();
                if (child_40->field_4 != 0) {
                    call(u32(child_40->field_C->field_4), &child_40->field_C, {child_0});
                    break;
                }
            }
            if (object_37->field_48) {
                child_40 = object_37->field_48.get();
                if (child_40->field_4 != 0) {
                    call(u32(child_40->field_C->field_4), &child_40->field_C, {child_0});
                    break;
                }
            }
            if (object_37->field_4C) {
                child_40 = object_37->field_4C.get();
                if (child_40->field_4 != 0) call(u32(child_40->field_C->field_4), &child_40->field_C, {child_0});
            }
        }
    } while (false);
    Object_40* result2{};
    Object_41* child_402{};
    do {
        auto* object_42 = g_E198B8.get();
        if (object_42) {
            if (object_42->field_40) {
                child_402 = object_42->field_40.get();
                if (child_402->field_4 != 0) {
                    result2 = call<Object_40*>(u32(child_402->field_C->field_4), &child_402->field_C, {child_0});
                    return result2;
                }
            }
            Object_44* child_48{};
            if (object_42->field_48) {
                child_48 = object_42->field_48.get();
                if (child_48->field_4 != 0) {
                    call(u32(child_48->field_C->field_4), &child_48->field_C, {child_0});
                    break;
                }
            }
            if (object_42->field_44) {
                child_48 = object_42->field_44.get();
                if (child_48->field_4 != 0) call(u32(child_48->field_C->field_4), &child_48->field_C, {child_0});
            }
        }
    } while (false);
    auto* object_40 = g_E198C4.get();
    if (object_40) {
        if (object_40->field_E4) {
            child_402 = object_40->field_E4.get();
            if (child_402->field_4 != 0) {
                result2 = call<Object_40*>(u32(child_402->field_C->field_4), &child_402->field_C, {child_0});
                return result2;
            }
        }
        if (object_40->field_E0) {
            child_402 = object_40->field_E0.get();
            if (child_402->field_4 != 0) {
                result2 = call<Object_40*>(u32(child_402->field_C->field_4), &child_402->field_C, {child_0});
                return result2;
            }
        }
        if (object_40->field_D8) {
            child_402 = object_40->field_D8.get();
            if (child_402->field_4 != 0) {
                result2 = call<Object_40*>(u32(child_402->field_C->field_4), &child_402->field_C, {child_0});
                return result2;
            }
        }
    }
    return object_40;
}

// ---- functions whose arguments come in registers
void enter_5464E0(Cpu& c) { enterPrivate(c, 0, [&] { return HudScreen2E_ClearTimedEntries(incoming<HudScreen2E*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::fn_543BB0), "auto_menu", "function_543BB0", GAME_STDCALL(function_543BB0)},
    {EXE_ROW(fn::other::TMPL_ByteSboPair_DestroyRange_00543c20), "auto_menu", "TMPL_ByteSboPair_DestroyRange", GAME_REGISTERS(TMPL_ByteSboPair_DestroyRange)},
    {EXE_ROW(fn::other::TMPL_ByteSboPair_Copy_00543ca0), "auto_menu", "TMPL_ByteSboPair_Copy", GAME_CDECL(TMPL_ByteSboPair_Copy)},
    {EXE_ROW(fn::hud::BSP_DebugTextList_DestroyRows), "auto_menu", "DebugTextList_DestroyRows", GAME_MEMBER(DebugTextList_DestroyRows)},
    {EXE_ROW(fn::other::BSP_NativeStringVector_CopyContents), "auto_menu", "NativeStringVector_CopyContents", GAME_MEMBER(NativeStringVector_CopyContents)},
    {EXE_ROW(fn::menu::TMPL_IntBoolPairVector_InsertN_543E90), "auto_menu", "TMPL_IntBoolPairVector_InsertN_543E90", GAME_MEMBER(TMPL_IntBoolPairVector_InsertN_543E90)},
    {EXE_ROW(fn::menu::TMPL_IntBoolPairVector_InsertN_5440E0), "auto_menu", "TMPL_IntBoolPairVector_InsertN_5440E0", enter_5440E0},
    {EXE_ROW(fn::hud::BSP_DebugTextList_Clear), "auto_menu", "DebugTextList_Clear", GAME_MEMBER(DebugTextList_Clear)},
    {s32(game::exe::fn::weaponGroups::leaveView), "auto_menu", "HudScreen2E_ClearTimedEntries", enter_5464E0},
    {EXE_ROW(fn::hud::BSP_HudScreen2E_Destruct), "auto_menu", "HudScreen2E_Destruct", GAME_MEMBER(HudScreen2E_Destruct)},
    {EXE_ROW(fn::menu::HudScreen2E_Enter), "auto_menu", "HudScreen2E_Enter", GAME_MEMBER(HudScreen2E_Enter)},
    {EXE_ROW(fn::menu::MainMenuCommandBarListener_Entry04), "auto_menu", "MainMenuCommandBarListener_Entry04", GAME_MEMBER(MainMenuCommandBarListener_Entry04)},
};
extern "C" const x32::Fn k3a_00543BB0 = GAME_STDCALL(function_543BB0); extern "C" void k3_00543BB0(x32::Cpu& c) { k3a_00543BB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00543C20 = GAME_REGISTERS(TMPL_ByteSboPair_DestroyRange); extern "C" void k3_00543C20(x32::Cpu& c) { k3a_00543C20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00543CA0 = GAME_CDECL(TMPL_ByteSboPair_Copy); extern "C" void k3_00543CA0(x32::Cpu& c) { k3a_00543CA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00543E50 = GAME_MEMBER(NativeStringVector_CopyContents); extern "C" void k3_00543E50(x32::Cpu& c) { k3a_00543E50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00544A70 = GAME_MEMBER(DebugTextList_Clear); extern "C" void k3_00544A70(x32::Cpu& c) { k3a_00544A70(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_005464E0 = &::game::xmenu543bb0e::enter_5464E0; extern "C" void k3_005464E0(x32::Cpu& c) { k3a_005464E0(c); }   // K3 direct target (batch 6: adapter of this module)
