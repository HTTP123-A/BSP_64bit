// xmenu53ba60_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu53ba60_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmenu53ba60 {
namespace {
// 53BA60
bool FrameStatsScreen_IsSelfManaged() {
    return true;
}

// 53BA90
void FrameStatsScreen_Exit() {

}

// 53D220
s32 FrameStatsScreen_CollectChildren(FrameStatsScreen* self, s32 arg1) {
    return exe::function_4D6790(arg1, &self->minFps18);
}

// 53D280
void HudFreeCameraScreen_Exit() {

}

// 540380
s32 HudFreeCameraScreen_CollectChildren(HudFreeCameraScreen* self, s32 arg1) {
    return exe::function_4D6790(arg1, &self->field_1C);
}

// 540C80
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_540C80(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::camera::BSP_HudFreeCameraScreen_Destruct, game::exe::fn::shared::fn_540C80 + 0x8);  // HudFreeCameraScreen_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at540C98;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_540C80 + 0x15);  // _free
at540C98:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 542620
// to polish: 12 places without a name
void DebugTextList_DeleteRows(DebugTextList* self) {
    void* p = nullptr;
    s32 value = 0;
    for (;;) {
        auto* child_14 = self->field_14.get();
        if (!child_14) break;
        const u32 value2 = (self->field_18 - s32(addressOf(child_14))) / 36;
        if (addressOf(p) >= value2) break;
        checked::checkIndex<36>(advance(self, 0x10), addressOf(p));
        auto* child_143 = self->field_14.get();
        auto* object = as<Object_5>(advance(child_143, value + 4));
        auto* object2 = u32(at<s32>(child_143, value + 28)) < 16u ? &object->field_4 : object->field_4.field_0.get();
        checked::checkIndex<36>(advance(self, 0x10), addressOf(p));
        exe::GuiText_SetLocalisedCString(at<s32>(self->field_14, value + 32), object2, object2, 1);
        checked::checkIndex<36>(advance(self, 0x10), addressOf(p));
        auto* child_146 = self->field_14.get();
        if (at<u8>(child_146, value) == 0) {
            checked::checkIndex<36>(advance(self, 0x10), addressOf(p));
            callVirtual(pointer<void>(at<s32>(self->field_14, value + 32)), 20, {&self->field_48});
            p = advance(p, 1);
            value += 36;
        }
        else if (self->firstShown != 0 && self->selected.get() == p) {
            checked::checkIndex<36>(advance(self, 0x10), addressOf(p));
            callVirtual(pointer<void>(at<s32>(self->field_14, value + 32)), 20, {&self->field_38});
            p = advance(p, 1);
            value += 36;
        }
        else {
            checked::checkIndex<36>(advance(self, 0x10), addressOf(p));
            callVirtual(pointer<void>(at<s32>(self->field_14, value + 32)), 20, {&self->field_28});
            p = advance(p, 1);
            value += 36;
        }
    }
    callVirtual(self->field_8.get(), 13, {1});
}

// 5427E0
// to polish: 2 places without a name
void DebugTextList_NextEnabled(DebugTextList* self) {
    auto* child_14 = self->field_14.get();
    if (child_14) {
        const s32 value = (self->field_18 - s32(addressOf(child_14))) / 36;
        if (value != 0) {
            void* selected = self->selected.get();
            for (;;) {
                auto* child_142 = self->field_14.get();
                u32 value2{};
                if (!child_142) {
                    value2 = 0u;
                }
                else {
                    const u32 value3 = (self->field_18 - s32(addressOf(child_142))) / 36;
                    value2 = value3;
                }
                selected = pointer<void>(addressOf(advance(selected, 1)) % value2);
                checked::checkIndex<36>(advance(self, 0x10), addressOf(selected));
                if (at<u8>(self->field_14, s32(addressOf(selected) * 36)) != 0 || selected == self->selected.get()) {
                    self->selected.address = addressOf(selected);
                    exe::DebugTextList_DeleteRows(self);
                    return;
                }
            }
        }
    }
}

// 542890
// to polish: 4 places without a name
void DebugTextList_PreviousEnabled(DebugTextList* self) {
    auto* child_14 = self->field_14.get();
    if (child_14) {
        const s32 value = (self->field_18 - s32(addressOf(child_14))) / 36;
        if (value != 0) {
            void* selected = self->selected.get();
            for (;;) {
                void* p = advance(selected, -1);
                if (s32(addressOf(advance(selected, -1))) >= 0) {
                    selected = p;
                }
                else {
                    auto* child_142 = self->field_14.get();
                    if (child_142) {
                        Object_4* object = pointer<Object_4>((self->field_18 - s32(addressOf(child_142))) / 36);
                        child_142 = object;
                    }
                    selected = as<void>(advance(child_142, -1));
                }
                checked::checkIndex<36>(advance(self, 0x10), addressOf(selected));
                if (at<u8>(self->field_14, s32(addressOf(selected) * 36)) != 0 || selected == self->selected.get()) {
                    self->selected.address = addressOf(selected);
                    exe::DebugTextList_DeleteRows(self);
                    return;
                }
            }
        }
    }
}

// 543CF0
// to polish: 3 places without a name
Object_8* TMPL_ByteSboPair_CopyBackward(Object_7* object, Object_7* object2, Object_8* object3) {
    if (object != object2) {
        for (;;) {
            auto* object4 = advance(object2, -36);
            --object3;
            object3->field_0 = at<u8>(object2, -36);
            exe::LegacySboString_AssignSubstring(&object3->field_4, advance(object4, 4), 0, -1);
            object3->field_20 = object4->field_20;
            if (object4 == object) break;
            object2 = object4;
        }
    }
    return object3;
}

// 543D40
Object_10* TMPL_ByteSboPair_UninitCopy(Object_10* self, Object_10* object, Object_10* object2, u32, u32, u32) {
    for (;;) {
        if (self == object) return object2;
        if (object2) {
            object2->field_0 = self->field_0;
            auto* legacySboString = &object2->field_4;
            legacySboString->field_18 = 15u;
            legacySboString->field_14 = 0;
            legacySboString->field_4 = 0;
            exe::LegacySboString_AssignSubstring(legacySboString, &self->field_4, 0, -1);
            object2->field_20 = self->field_20;
        }
        object2 = advance(object2, 36);
        self = advance(self, 36);
    }
}

// 5443B0
void TMPL_ByteSboPair_Fill(Object_10* object, Object_10* object2, Object_11* object3) {
    auto* legacySboString = &object3->field_4;
    for (; object != object2; object = advance(object, 36)) {
        object->field_0 = object3->field_0;
        exe::LegacySboString_AssignSubstring(&object->field_4, legacySboString, 0, -1);
        object->field_20 = object3->field_20;
    }
}

// 5443F0
void TMPL_ByteSboPair_UninitFillN(Object_10* self, u32 extra, Object_11* object, u32, u32, u32) {
    for (;;) {
        if (extra == 0u) return;
        if (self) {
            self->field_0 = object->field_0;
            auto* legacySboString = &self->field_4;
            legacySboString->field_18 = 15u;
            legacySboString->field_14 = 0;
            legacySboString->field_4 = 0;
            exe::LegacySboString_AssignSubstring(legacySboString, &object->field_4, 0, -1);
            self->field_20 = object->field_20;
        }
        --extra;
        self = advance(self, 36);
    }
}

// 5444B0
s32 function_5444B0(Object_7* object, Object_7* object2, Object_8* object3) {
    exe::TMPL_ByteSboPair_CopyBackward(object, object2, object3);
    const s32 value = s32(addressOf(object2) - addressOf(object)) / 36;
    return s32(addressOf(object3)) - value * 36;
}

// 5446F0
Object_10* function_5446F0(Object_10* object, Object_10* object2, Object_10* object3) {
    exe::TMPL_ByteSboPair_Copy(object, object2, object3);
    const s32 value = s32(addressOf(object2) - addressOf(object)) / 36;
    return advance(object3, value * 36);
}

// 544820
Object_10* function_544820(Object_12* self, Object_10* object, Object_12* object2, Object_10* object3, Object_12* object4, Object_10* object5) {
    checked::checkIteratorOwner(addressOf(object2), addressOf(object4));
    if (object3 != object5) {
        auto* result = exe::function_5446F0(object5, self->field_8, object3);
        exe::TMPL_ByteSboPair_DestroyRange(result, self->field_8, self, object);
        self->field_8.address = addressOf(result);
    }
    at<s32>(object, 0) = addressOf(object2);
    object->field_4.field_0.address = addressOf(object3);
    return object;
}

// 544880
Object_10* function_544880(Object_12* self, Object_10* object, u32 arg2, Object_11* object2) {
    exe::TMPL_ByteSboPair_UninitFillN(object, arg2, object2, self, object2, addressOf(self) & 0xFFFFFF00u);
    return advance(object, s32(arg2) * 36);
}

// 544B60
// to polish: 8 places without a name
void TMPL_ByteSboPairVector_InsertN(Object_12* self, u32, Object_10* object, u32 arg3, Object_13* object2) {
    Object_11 local{};
    local.field_0 = object2->field_0;
    local.field_28.address = addressOf(self);
    local.field_4.field_18 = 15u;
    local.field_4.field_14 = 0;
    local.field_4.field_4 = 0;
    exe::LegacySboString_AssignSubstring(&local.field_4, &object2->field_4, 0, -1);
    local.field_20 = object2->field_20;
    auto* child_4 = self->field_4.get();
    u32 value{};
    if (!child_4) {
        value = 0u;
    }
    else {
        const u32 value2 = s32(self->field_C.address - addressOf(child_4)) / 36;
        value = value2;
    }
    if (arg3 != 0u) {
        s32 value3{};
        if (!child_4) {
            value3 = 0;
        }
        else {
            const s32 value4 = s32(self->field_8.address - addressOf(child_4)) / 36;
            value3 = value4;
        }
        if (u32(s32(maxItems(36)) - value3) < arg3) exe::function_543BB0();
        s32 value5{};
        if (!child_4) {
            value5 = 0;
        }
        else {
            const s32 value6 = s32(self->field_8.address - addressOf(child_4)) / 36;
            value5 = value6;
        }
        if (value >= u32(value5 + s32(arg3))) {
            auto* child_8 = self->field_8.get();
            const u32 value7 = s32(addressOf(child_8) - addressOf(object)) / 36;
            if (value7 >= arg3) {
                const s32 value8 = arg3 * 36;
                Object_10* object3 = pointer<Object_10>(s32(addressOf(child_8)) - value8);
                self->field_8.address = addressOf(exe::function_544A40(self, object3, child_8, child_8));
                exe::function_5448C0(object, object3, child_8);
                exe::TMPL_ByteSboPair_Fill(object, advance(object, value8), &local);
            }
            else {
                const s32 value9 = arg3 * 36;
                exe::function_544A40(self, object, child_8, advance(object, value9));
                auto* child_82 = self->field_8.get();
                const s32 value10 = s32(addressOf(child_82) - addressOf(object)) / 36;
                exe::function_544880(self, child_82, s32(arg3) - value10, &local);
                self->field_8.address = addressOf(advance(self->field_8.get(), value9));
                exe::TMPL_ByteSboPair_Fill(object, s32(self->field_8.address) - value9, &local);
            }
        }
        else {
            const s32 value11 = value >> 1;
            auto* bad_alloc_std = u32(s32(maxItems(36)) - value11) >= value ? pointer<Bad_alloc_std>(s32(value) + value11) : nullptr;
            s32 value12{};
            if (!child_4) {
                value12 = 0;
            }
            else {
                const s32 value13 = s32(self->field_8.address - addressOf(child_4)) / 36;
                value12 = value13;
            }
            if (addressOf(bad_alloc_std) < u32(value12 + s32(arg3))) {
                bad_alloc_std = pointer<Bad_alloc_std>(exe::function_541370(self) + s32(arg3));
            }
            auto* result = exe::function_541790(bad_alloc_std);
            auto* child_42 = self->field_4.get();
            local.field_24 = 0;
            auto* result2 = exe::function_544880(self, exe::TMPL_ByteSboPair_UninitCopy(child_42, object, result, self, result, at<s32>(&local, 36)), arg3, &local);
            auto* child_83 = self->field_8.get();
            local.field_24 = 0;
            exe::TMPL_ByteSboPair_UninitCopy(object, child_83, result2, self, result2, at<s32>(&local, 36));
            auto* child_43 = self->field_4.get();
            s32 value14{};
            if (!child_43) {
                value14 = 0;
            }
            else {
                const s32 value15 = s32(self->field_8.address - addressOf(child_43)) / 36;
                value14 = value15;
            }
            const s32 value16 = s32(arg3) + value14;
            if (child_43) {
                exe::TMPL_ByteSboPair_DestroyRange(child_43, self->field_8, self, result2);
                exe::free(self->field_4);
            }
            self->field_C.address = addressOf(advance(result, s32(addressOf(bad_alloc_std)) * 36));
            self->field_8.address = addressOf(advance(result, value16 * 36));
            self->field_4.address = addressOf(result);
        }
    }
    if (local.field_4.field_18 >= 16u) exe::free(at<s32>(&local.field_4, 4));
}

// 544E60
// to polish: 2 places without a name
void TMPL_ByteSboPairVector_Resize(Object_12* self, u32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, u32 arg9, s32 arg10) {
    Object_13& local2 = argumentObject<Object_13>(2);
    auto* child_4 = self->field_4.get();
    u32 value{};
    if (!child_4) {
        value = 0u;
    }
    else {
        const u32 value2 = s32(self->field_8.address - addressOf(child_4)) / 36;
        value = value2;
    }
    if (value >= arg1) {
        if (child_4) {
            auto* child_8 = self->field_8.get();
            const u32 value3 = s32(addressOf(child_8) - addressOf(child_4)) / 36;
            if (arg1 < value3) {
                checked::checkIteratorRange(addressOf(child_4), addressOf(child_8));
                auto* child_42 = self->field_4.get();
                checked::checkIteratorRange(addressOf(child_42), self->field_8.address);
                auto* object = advance(child_42, s32(arg1 * 36));
                checked::checkIteratorPoint(self, addressOf(object));
                Object_10 local{};
                local.field_4.field_0.address = addressOf(child_42);
                exe::function_544820(self, &local, self, object, self, child_8);
            }
        }
    }
    else {
        s32 value4{};
        if (!child_4) {
            value4 = 0;
        }
        else {
            const s32 value5 = s32(self->field_8.address - addressOf(child_4)) / 36;
            value4 = value5;
        }
        auto* child_82 = self->field_8.get();
        checked::checkIteratorRange(addressOf(child_4), addressOf(child_82));
        exe::TMPL_ByteSboPairVector_InsertN(self, self, child_82, s32(arg1) - value4, &local2);
    }
    if (local2.field_4.field_18 >= 16u) exe::free(at<s32>(&local2.field_4, 4));
}

// 546200
void HudWeaponGroupEntryA_OnReleased(HudWeaponGroupArray* self, Object_16* object) {
    auto* result = callVirtual<Observer*>(object, 1);
    if (result == self->observer_14.get()) {
        self->observer_14.address = 0;
        exe::Observer_UnregisterPair(result, self);
    }
}

// 546280
void HudWeaponGroupEntryB_OnReleased(HudScreen2E* self, Object_19* object) {
    auto* result = callVirtual<Observer*>(object, 1);
    if (result == self->observer_14.get()) {
        self->observer_14.address = 0;
        exe::Observer_UnregisterPair(result, self);
    }
}

// 546A20
// to be polished: plain form, because: leaves another value in ebx
void enter_546A20(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    push(c, ebp);
    ebp = esp;
    esp &= 0xFFFFFFF8u;
    push(c, 0xFFFFFFFFu);
    push(c, game::exe::fn::eh::BSP_HudWeaponGroupScreen_Layout);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x7Cu;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    esi = ecx;
    ebx = 0;
    { const u32 left = memory<u32>(esi + 0x58), right = ebx, result = u32(left - right); zero = result == 0; }
    push(c, edi);
    memory<u32>(esp + 0x14) = esi;
    memory<u32>(esi + 0xD0) = ebx;
    if (zero) goto at546EDC;
    ebp = 0;
    goto at546A60;
at546A60:
    memory<u32>(esp + 0x28) = ebx;
    memory<u32>(esp + 0x2C) = ebx;
    { const u32 left = ebp, right = 4, result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esp + 0x94) = ebx;
    if (!carry && !zero) goto at546AA5;
    switch (ebp) {
    case 0: goto at546A7B;
    case 1: goto at546A82;
    case 2: goto at546A90;
    case 3: goto at546A97;
    case 4: goto at546A89;
    case 5: goto at546C53;
    case 6: goto at546C83;
    case 7: goto at546CB5;
    case 8: goto at546CDE;
    case 9: goto at546CEF;
    default: x32::trap(c, game::exe::fn::weapons::BSP_HudWeaponGroupScreen_Layout + 0x54); return;
    }
at546A7B:
    push(c, game::exe::var::text::ship_AA_Group);  // "ship_AA_Group"
    goto at546A9C;
at546A82:
    push(c, game::exe::var::text::ship_art_Group);  // "ship_art_Group"
    goto at546A9C;
at546A89:
    push(c, game::exe::var::text::ship_rocket_Group);  // "ship_rocket_Group"
    goto at546A9C;
at546A90:
    push(c, game::exe::var::text::ship_torpedo_Group);  // "ship_torpedo_Group"
    goto at546A9C;
at546A97:
    push(c, game::exe::var::text::ship_DC_Group);  // "ship_DC_Group"
at546A9C:
    ecx = esp + 0x2C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_AssignCString, game::exe::fn::weapons::BSP_HudWeaponGroupScreen_Layout + 0x85);  // NativeString_AssignCString
at546AA5:
    ecx = memory<u32>(esi + 0x58);
    push(c, 1);
    eax = esp + 0x2C;
    push(c, eax);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::weapons::BSP_HudWeaponGroupScreen_Layout + 0x94);  // GuiWidget_FindChildByName
    { const u32 left = ebp, right = 1, result = u32(left - right); zero = result == 0; }
    edi = eax;
    memory<u32>(esp + 0x18) = edi;
    if (!zero) goto at546C20;
    push(c, ebp);
    push(c, 0x11u);
    ecx = esp + 0x38;
    memory<u32>(esp + 0x38) = ebx;
    memory<u32>(esp + 0x3C) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::weapons::BSP_HudWeaponGroupScreen_Layout + 0xB7);  // NativeString_Resize
    eax = memory<u32>(esp + 0x34);
    if (eax == ebx) goto at546AF4;
    ecx = memory<u32>(esp + 0x30);
    ecx += ebp;
    push(c, ecx);
    push(c, game::exe::var::text::cross_botton_Icon);  // "cross_botton_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::weapons::BSP_HudWeaponGroupScreen_Layout + 0xD1);  // _memcpy
    esp += 0xCu;
at546AF4:
    push(c, 1);
    edx = esp + 0x34;
    push(c, edx);
    ecx = edi;
    memory<u8>(esp + 0x9C) = u8(1);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::weapons::BSP_HudWeaponGroupScreen_Layout + 0xEA);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0xC4) = eax;
    eax = memory<u32>(esp + 0x34);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x94) = u8(u8(ebx));
    if (zero) goto at546B36;
    ecx = memory<u32>(esp + 0x30);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::weapons::BSP_HudWeaponGroupScreen_Layout + 0x10F);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::weapons::BSP_HudWeaponGroupScreen_Layout + 0x116);  // SizedStoragePool_ReturnBlock
at546B36:
    push(c, 1);
    push(c, 0xFu);
    ecx = esp + 0x40;
    memory<u32>(esp + 0x40) = ebx;
    memory<u32>(esp + 0x44) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::weapons::BSP_HudWeaponGroupScreen_Layout + 0x12B);  // NativeString_Resize
    eax = memory<u32>(esp + 0x3C);
    if (eax == ebx) goto at546B69;
    ecx = memory<u32>(esp + 0x38);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::cross_left_Icon);  // "cross_left_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::weapons::BSP_HudWeaponGroupScreen_Layout + 0x146);  // _memcpy
    esp += 0xCu;
at546B69:
    push(c, 1);
    edx = esp + 0x3C;
    push(c, edx);
    ecx = edi;
    memory<u8>(esp + 0x9C) = u8(2);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::weapons::BSP_HudWeaponGroupScreen_Layout + 0x15F);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0xC8) = eax;
    eax = memory<u32>(esp + 0x3C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x94) = u8(u8(ebx));
    if (zero) goto at546BAB;
    ecx = memory<u32>(esp + 0x38);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::weapons::BSP_HudWeaponGroupScreen_Layout + 0x184);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::weapons::BSP_HudWeaponGroupScreen_Layout + 0x18B);  // SizedStoragePool_ReturnBlock
at546BAB:
    push(c, 1);
    push(c, 0x10u);
    ecx = esp + 0x48;
    memory<u32>(esp + 0x48) = ebx;
    memory<u32>(esp + 0x4C) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::weapons::BSP_HudWeaponGroupScreen_Layout + 0x1A0);  // NativeString_Resize
    eax = memory<u32>(esp + 0x44);
    if (eax == ebx) goto at546BDE;
    ecx = memory<u32>(esp + 0x40);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::cross_right_Icon);  // "cross_right_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::weapons::BSP_HudWeaponGroupScreen_Layout + 0x1BB);  // _memcpy
    esp += 0xCu;
at546BDE:
    push(c, 1);
    edx = esp + 0x44;
    push(c, edx);
    ecx = edi;
    memory<u8>(esp + 0x9C) = u8(3);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::weapons::BSP_HudWeaponGroupScreen_Layout + 0x1D4);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0xCC) = eax;
    eax = memory<u32>(esp + 0x44);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x94) = u8(u8(ebx));
    if (zero) goto at546C20;
    ecx = memory<u32>(esp + 0x40);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::weapons::BSP_HudWeaponGroupScreen_Layout + 0x1F9);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::weapons::BSP_HudWeaponGroupScreen_Layout + 0x200);  // SizedStoragePool_ReturnBlock
at546C20:
    edi = 0;
    goto at546C28;
at546C24:
    esi = memory<u32>(esp + 0x14);
at546C28:
    eax = ebp + ebp * 4 + 0x17;
    eax += edi;
    esi = esi + eax * 4;
    memory<u32>(esi) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    memory<u32>(esp + 0x24) = ebx;
    { const u32 left = edi, right = 4, result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u8>(esp + 0x94) = u8(4);
    if (!carry && !zero) goto at546D46;
    switch (edi) {
    case 0: goto at546C53;
    case 1: goto at546C83;
    case 2: goto at546CB5;
    case 3: goto at546CDE;
    case 4: goto at546CEF;
    default: x32::trap(c, game::exe::fn::weapons::BSP_HudWeaponGroupScreen_Layout + 0x22C); return;
    }
at546C53:
    push(c, ebx);
    push(c, 0xBu);
    ecx = esp + 0x28;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::weapons::BSP_HudWeaponGroupScreen_Layout + 0x23F);  // NativeString_Resize
    eax = memory<u32>(esp + 0x24);
    if (eax == ebx) goto at546D0C;
    ecx = memory<u32>(esp + 0x20);
    push(c, ecx);
    push(c, game::exe::var::text::cross_Icon);  // "cross__Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::weapons::BSP_HudWeaponGroupScreen_Layout + 0x25B);  // _memcpy
    esp += 0xCu;
    goto at546D0C;
at546C83:
    if (ebp == 3) goto at546D46;
    push(c, ebx);
    push(c, 0xCu);
    ecx = esp + 0x28;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::weapons::BSP_HudWeaponGroupScreen_Layout + 0x278);  // NativeString_Resize
    eax = memory<u32>(esp + 0x24);
    if (eax == ebx) goto at546D0C;
    edx = memory<u32>(esp + 0x20);
    push(c, edx);
    push(c, game::exe::var::text::cross_F_Icon);  // "cross_F_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::weapons::BSP_HudWeaponGroupScreen_Layout + 0x290);  // _memcpy
    esp += 0xCu;
    goto at546D0C;
at546CB5:
    push(c, ebx);
    push(c, 0xCu);
    ecx = esp + 0x28;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::weapons::BSP_HudWeaponGroupScreen_Layout + 0x2A1);  // NativeString_Resize
    eax = memory<u32>(esp + 0x24);
    if (eax == ebx) goto at546D0C;
    ecx = memory<u32>(esp + 0x20);
    push(c, ecx);
    push(c, game::exe::var::text::cross_H_Icon);  // "cross_H_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::weapons::BSP_HudWeaponGroupScreen_Layout + 0x2B9);  // _memcpy
    esp += 0xCu;
    goto at546D0C;
at546CDE:
    if (ebp == 3) goto at546D46;
    if (ebp == 2) goto at546D46;
    push(c, game::exe::var::text::cross_HF_Icon);  // "cross_HF_Icon"
    goto at546D03;
at546CEF:
    if (ebp == 1) goto at546D46;
    if (ebp == 3) goto at546D46;
    if (ebp == 2) goto at546D46;
    push(c, game::exe::var::text::cross_L_Icon);  // "cross_L_Icon"
at546D03:
    ecx = esp + 0x24;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_AssignCString, game::exe::fn::weapons::BSP_HudWeaponGroupScreen_Layout + 0x2EC);  // NativeString_AssignCString
at546D0C:
    ecx = memory<u32>(esp + 0x18);
    push(c, 1);
    edx = esp + 0x24;
    push(c, edx);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::weapons::BSP_HudWeaponGroupScreen_Layout + 0x2FC);  // GuiWidget_FindChildByName
    memory<u32>(esi) = eax;
    eax = memory<u32>(esp + 0x24);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x94) = u8(u8(ebx));
    if (zero) goto at546D4D;
    ecx = memory<u32>(esp + 0x20);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::weapons::BSP_HudWeaponGroupScreen_Layout + 0x31D);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::weapons::BSP_HudWeaponGroupScreen_Layout + 0x324);  // SizedStoragePool_ReturnBlock
    goto at546D4D;
at546D46:
    memory<u8>(esp + 0x94) = u8(u8(ebx));
at546D4D:
    edi += 1;
    if (s32(edi) < 5) goto at546C24;
    ecx = memory<u32>(esp + 0x14);
    eax = ebp + ebp * 4;
    { const u32 left = memory<u32>(ecx + eax * 4 + 0x60), right = ebx, result = u32(left - right); zero = result == 0; }
    edi = ecx + eax * 4 + 0x60;
    if (zero) goto at546EA2;
    push(c, 1);
    push(c, 0xDu);
    ecx = esp + 0x50;
    memory<u32>(esp + 0x50) = ebx;
    memory<u32>(esp + 0x54) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::weapons::BSP_HudWeaponGroupScreen_Layout + 0x364);  // NativeString_Resize
    eax = memory<u32>(esp + 0x4C);
    if (eax == ebx) goto at546DA2;
    edx = memory<u32>(esp + 0x48);
    edx += 1;
    push(c, edx);
    push(c, game::exe::var::text::cross_F2_Icon);  // "cross_F2_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::weapons::BSP_HudWeaponGroupScreen_Layout + 0x37F);  // _memcpy
    esp += 0xCu;
at546DA2:
    ecx = memory<u32>(edi);
    push(c, 1);
    eax = esp + 0x4C;
    push(c, eax);
    memory<u8>(esp + 0x9C) = u8(5);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::weapons::BSP_HudWeaponGroupScreen_Layout + 0x398);  // GuiWidget_FindChildByName
    esi = eax;
    eax = memory<u32>(esp + 0x4C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x94) = u8(u8(ebx));
    if (zero) goto at546DE0;
    ecx = memory<u32>(esp + 0x48);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::weapons::BSP_HudWeaponGroupScreen_Layout + 0x3B9);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::weapons::BSP_HudWeaponGroupScreen_Layout + 0x3C0);  // SizedStoragePool_ReturnBlock
at546DE0:
    ecx = memory<u32>(edi);
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::weapons::BSP_HudWeaponGroupScreen_Layout + 0x3C7);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax));
    memory<float>(esp + 0x50) = float(fpu.pop());
    x0 = {};
    fpu.push(memory<float>(eax + 4));
    ecx = esp + 0x58;
    memory<float>(esp + 0x54) = float(fpu.pop());
    push(c, ecx);
    fpu.push(memory<float>(esp + 0x54));
    ecx = esi;
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A280));
    memory<u32>(esp + 0x64) = x0.u[0];
    fpu[1] = fpu.mul(fpu[1], fpu[0]);
    std::swap(fpu[0], fpu[1]);
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x58));
    memory<float>(esp + 0x20) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    memory<float>(esp + 0x5C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x20));
    memory<float>(esp + 0x60) = float(fpu.pop());
    enter(c, esp, game::exe::fn::widget::setLocalPlace, game::exe::fn::weapons::BSP_HudWeaponGroupScreen_Layout + 0x413);  // GuiWidget_SetLocalPositionAndBounds
    edx = esp + 0x7C;
    push(c, edx);
    ecx = esi;
    enter(c, esp, game::exe::fn::widget::place, game::exe::fn::weapons::BSP_HudWeaponGroupScreen_Layout + 0x41F);  // GuiWidget_GetResolvedPosition
    if (ebp != 2) goto at546E6E;
    { const u32 bits = memory<u32>(esp + 0x7C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x64) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CEDE2C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x68) = x0.u[0];
    x0 = {};
    eax = esp + 0x64;
    memory<u32>(esp + 0x6C) = x0.u[0];
    push(c, eax);
    goto at546E9B;
at546E6E:
    if (ebp != 1) goto at546EA2;
    { const u32 bits = memory<u32>(esp + 0x7C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x70) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3800); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x74) = x0.u[0];
    x0 = {};
    ecx = esp + 0x70;
    memory<u32>(esp + 0x78) = x0.u[0];
    push(c, ecx);
at546E9B:
    ecx = esi;
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::weapons::BSP_HudWeaponGroupScreen_Layout + 0x482);  // GuiWidget_SetResolvedPosition
at546EA2:
    ecx = memory<u32>(esp + 0x2C);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x94) = 0xFFFFFFFFu;
    if (zero) goto at546ECC;
    eax = memory<u32>(esp + 0x28);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::weapons::BSP_HudWeaponGroupScreen_Layout + 0x4A5);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::weapons::BSP_HudWeaponGroupScreen_Layout + 0x4AC);  // SizedStoragePool_ReturnBlock
at546ECC:
    esi = memory<u32>(esp + 0x14);
    ebp += 1;
    if (s32(ebp) < 5) goto at546A60;
at546EDC:
    push(c, 1);
    push(c, 0x15u);
    ecx = esp + 0x50;
    memory<u32>(esp + 0x50) = ebx;
    memory<u32>(esp + 0x54) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::weapons::BSP_HudWeaponGroupScreen_Layout + 0x4D1);  // NativeString_Resize
    eax = memory<u32>(esp + 0x4C);
    if (eax == ebx) goto at546F0F;
    edx = memory<u32>(esp + 0x48);
    edx += 1;
    push(c, edx);
    push(c, game::exe::var::text::CrosshairDisable_Icon);  // "CrosshairDisable_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::weapons::BSP_HudWeaponGroupScreen_Layout + 0x4EC);  // _memcpy
    esp += 0xCu;
at546F0F:
    ecx = memory<u32>(esi + 0xDC);
    push(c, 1);
    eax = esp + 0x4C;
    push(c, eax);
    memory<u32>(esp + 0x9C) = 6;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::weapons::BSP_HudWeaponGroupScreen_Layout + 0x50C);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0xC0) = eax;
    eax = memory<u32>(esp + 0x4C);
    edi |= 0xFFFFFFFFu;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x94) = edi;
    if (zero) goto at546F5B;
    ecx = memory<u32>(esp + 0x48);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::weapons::BSP_HudWeaponGroupScreen_Layout + 0x534);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::weapons::BSP_HudWeaponGroupScreen_Layout + 0x53B);  // SizedStoragePool_ReturnBlock
at546F5B:
    push(c, 1);
    push(c, 0xDu);
    ecx = esp + 0x50;
    memory<u32>(esp + 0x50) = ebx;
    memory<u32>(esp + 0x54) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::weapons::BSP_HudWeaponGroupScreen_Layout + 0x550);  // NativeString_Resize
    eax = memory<u32>(esp + 0x4C);
    if (eax == ebx) goto at546F8E;
    ecx = memory<u32>(esp + 0x48);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::GunState_Icon);  // "GunState_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::weapons::BSP_HudWeaponGroupScreen_Layout + 0x56B);  // _memcpy
    esp += 0xCu;
at546F8E:
    ecx = memory<u32>(esi + 0xDC);
    push(c, 1);
    edx = esp + 0x4C;
    push(c, edx);
    memory<u32>(esp + 0x9C) = 7;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::weapons::BSP_HudWeaponGroupScreen_Layout + 0x58B);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0xFC) = eax;
    eax = memory<u32>(esp + 0x4C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x94) = edi;
    if (zero) goto at546FD7;
    ecx = memory<u32>(esp + 0x48);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::weapons::BSP_HudWeaponGroupScreen_Layout + 0x5B0);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::weapons::BSP_HudWeaponGroupScreen_Layout + 0x5B7);  // SizedStoragePool_ReturnBlock
at546FD7:
    ecx = memory<u32>(esi + 0xFC);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, ebx);
    enter(c, esp, edx, game::exe::fn::weapons::BSP_HudWeaponGroupScreen_Layout + 0x5C5);
    push(c, 1);
    push(c, 0xEu);
    ecx = esp + 0x48;
    memory<u32>(esp + 0x48) = ebx;
    memory<u32>(esp + 0x4C) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::weapons::BSP_HudWeaponGroupScreen_Layout + 0x5DA);  // NativeString_Resize
    eax = memory<u32>(esp + 0x44);
    if (eax == ebx) goto at547018;
    ecx = memory<u32>(esp + 0x40);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::circle_Section);  // "circle_Section"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::weapons::BSP_HudWeaponGroupScreen_Layout + 0x5F5);  // _memcpy
    esp += 0xCu;
at547018:
    ecx = memory<u32>(esi + 0xDC);
    push(c, 1);
    edx = esp + 0x44;
    push(c, edx);
    memory<u32>(esp + 0x9C) = 8;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::weapons::BSP_HudWeaponGroupScreen_Layout + 0x615);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0xD8) = eax;
    eax = memory<u32>(esp + 0x44);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x94) = edi;
    if (zero) goto at547061;
    ecx = memory<u32>(esp + 0x40);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::weapons::BSP_HudWeaponGroupScreen_Layout + 0x63A);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::weapons::BSP_HudWeaponGroupScreen_Layout + 0x641);  // SizedStoragePool_ReturnBlock
at547061:
    ecx = memory<u32>(esp + 0x8C);
    edi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
}

// 547A00
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_547A00(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::hud::BSP_HudScreen2E_Destruct, game::exe::fn::shared::fn_547A00 + 0x8);  // HudScreen2E_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at547A18;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_547A00 + 0x15);  // _free
at547A18:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 549570
void MainMenuCommandOwner_ExitNoOp() {

}

// 549580
void MainMenuCommandOwner_UpdateNoOp(u32) {

}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::FrameStatsScreen_IsSelfManaged), "lanec_menu", "FrameStatsScreen_IsSelfManaged", GAME_STDCALL(FrameStatsScreen_IsSelfManaged)},
    {EXE_ROW(fn::menu::FrameStatsScreen_Exit), "lanec_menu", "FrameStatsScreen_Exit", GAME_STDCALL(FrameStatsScreen_Exit)},
    {EXE_ROW(fn::menu::FrameStatsScreen_CollectChildren), "lanec_menu", "FrameStatsScreen_CollectChildren", GAME_MEMBER(FrameStatsScreen_CollectChildren)},
    {EXE_ROW(fn::menu::HudFreeCameraScreen_Exit), "lanec_menu", "HudFreeCameraScreen_Exit", GAME_STDCALL(HudFreeCameraScreen_Exit)},
    {EXE_ROW(fn::menu::HudFreeCameraScreen_CollectChildren), "lanec_menu", "HudFreeCameraScreen_CollectChildren", GAME_MEMBER(HudFreeCameraScreen_CollectChildren)},
    {s32(game::exe::fn::shared::fn_540C80), "lanec_menu", "sub_540C80", enter_540C80},
    {EXE_ROW(fn::hud::BSP_DebugTextList_DeleteRows), "lanec_menu", "DebugTextList_DeleteRows", GAME_MEMBER(DebugTextList_DeleteRows)},
    {EXE_ROW(fn::menu::DebugTextList_NextEnabled), "lanec_menu", "DebugTextList_NextEnabled", GAME_MEMBER(DebugTextList_NextEnabled)},
    {EXE_ROW(fn::menu::DebugTextList_PreviousEnabled), "lanec_menu", "DebugTextList_PreviousEnabled", GAME_MEMBER(DebugTextList_PreviousEnabled)},
    {EXE_ROW(fn::other::TMPL_ByteSboPair_CopyBackward_00543cf0), "lanec_menu", "TMPL_ByteSboPair_CopyBackward", GAME_CDECL(TMPL_ByteSboPair_CopyBackward)},
    {EXE_ROW(fn::app::TMPL_ByteSboPair_UninitCopy_00543d40), "lanec_menu", "TMPL_ByteSboPair_UninitCopy", GAME_REGISTERS(TMPL_ByteSboPair_UninitCopy)},
    {EXE_ROW(fn::other::TMPL_ByteSboPair_Fill_005443b0), "lanec_menu", "TMPL_ByteSboPair_Fill", GAME_CDECL(TMPL_ByteSboPair_Fill)},
    {EXE_ROW(fn::app::TMPL_ByteSboPair_UninitFillN_005443f0), "lanec_menu", "TMPL_ByteSboPair_UninitFillN", GAME_REGISTERS(TMPL_ByteSboPair_UninitFillN)},
    {EXE_ROW(fn::menu::function_5444B0), "lanec_menu", "function_5444B0", GAME_CDECL(function_5444B0)},
    {EXE_ROW(fn::menu::fn_5446F0), "lanec_menu", "function_5446F0", GAME_CDECL(function_5446F0)},
    {EXE_ROW(fn::menu::fn_544820), "lanec_menu", "function_544820", GAME_MEMBER(function_544820)},
    {EXE_ROW(fn::menu::fn_544880), "lanec_menu", "function_544880", GAME_MEMBER(function_544880)},
    {EXE_ROW(fn::other::TMPL_ByteSboPairVector_InsertN_00544b60), "lanec_menu", "TMPL_ByteSboPairVector_InsertN", GAME_MEMBER(TMPL_ByteSboPairVector_InsertN)},
    {EXE_ROW(fn::menu::TMPL_ByteSboPairVector_Resize), "lanec_menu", "TMPL_ByteSboPairVector_Resize", GAME_MEMBER(TMPL_ByteSboPairVector_Resize)},
    {EXE_ROW(fn::menu::HudWeaponGroupEntryA_OnReleased), "lanec_menu", "HudWeaponGroupEntryA_OnReleased", GAME_MEMBER(HudWeaponGroupEntryA_OnReleased)},
    {EXE_ROW(fn::menu::HudWeaponGroupEntryB_OnReleased), "lanec_menu", "HudWeaponGroupEntryB_OnReleased", GAME_MEMBER(HudWeaponGroupEntryB_OnReleased)},
    {s32(game::exe::fn::weapons::BSP_HudWeaponGroupScreen_Layout), "lanec_menu", "HudWeaponGroupScreen_Layout", enter_546A20},
    {s32(game::exe::fn::shared::fn_547A00), "lanec_menu", "sub_547A00", enter_547A00},
    {EXE_ROW(fn::menu::MainMenuCommandOwner_ExitNoOp), "lanec_menu", "MainMenuCommandOwner_ExitNoOp", GAME_STDCALL(MainMenuCommandOwner_ExitNoOp)},
    {EXE_ROW(fn::menu::MainMenuCommandOwner_UpdateNoOp), "lanec_menu", "MainMenuCommandOwner_UpdateNoOp", GAME_STDCALL(MainMenuCommandOwner_UpdateNoOp)},
};
extern "C" const x32::Fn k3a_00542620 = GAME_MEMBER(DebugTextList_DeleteRows); extern "C" void k3_00542620(x32::Cpu& c) { k3a_00542620(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00543CF0 = GAME_CDECL(TMPL_ByteSboPair_CopyBackward); extern "C" void k3_00543CF0(x32::Cpu& c) { k3a_00543CF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00543D40 = GAME_REGISTERS(TMPL_ByteSboPair_UninitCopy); extern "C" void k3_00543D40(x32::Cpu& c) { k3a_00543D40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005443F0 = GAME_REGISTERS(TMPL_ByteSboPair_UninitFillN); extern "C" void k3_005443F0(x32::Cpu& c) { k3a_005443F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005446F0 = GAME_CDECL(function_5446F0); extern "C" void k3_005446F0(x32::Cpu& c) { k3a_005446F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00544820 = GAME_MEMBER(function_544820); extern "C" void k3_00544820(x32::Cpu& c) { k3a_00544820(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00544880 = GAME_MEMBER(function_544880); extern "C" void k3_00544880(x32::Cpu& c) { k3a_00544880(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00544B60 = GAME_MEMBER(TMPL_ByteSboPairVector_InsertN); extern "C" void k3_00544B60(x32::Cpu& c) { k3a_00544B60(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
