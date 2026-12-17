// xweapons4887a0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xweapons4887a0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xweapons4887a0 {
namespace {
// 4887A0
Object_63* function_4887A0(Object_62* self, Object_63* object, s32 arg2, Object_64* object2) {
    auto* child_0 = object2->field_0.get();
    if (object2 != self->field_4.get()) {
        (*object2->field_4.get()).address = addressOf(child_0);
        object2->field_0->field_4.address = object2->field_4.address;
        exe::free(object2);
        --self->field_8;
    }
    object->field_4.address = addressOf(child_0);
    object->field_0 = arg2;
    return object;
}

// 4C4CC0
Object_53* function_4C4CC0(Object_52* self, Object_53* object, s32 arg2, Object_54* object2) {
    auto* child_0 = object2->field_0.get();
    if (object2 != self->field_4.get()) {
        (*object2->field_4.get()).address = addressOf(child_0);
        object2->field_0->field_4.address = object2->field_4.address;
        exe::free(object2);
        --self->field_8;
    }
    object->field_4.address = addressOf(child_0);
    object->field_0 = arg2;
    return object;
}

// 4C90D0
// to polish: 4 places without a name
LegacySboString* STL_String_AppendSubstr(LegacySboString* self, Object_24* source, u32 pos, u32 count) {
    if (source->field_14 < pos) exe::function_BF56D4(source);
    const u32 value = source->field_14 - pos;
    const u32 value2 = value < count ? value : count;
    const s32 value_14 = self->field_14;
    if (u32(-1 - value_14) <= value2 || u32(value_14 + s32(value2)) < u32(value_14)) exe::function_BF5695(source);
    if (value2 != 0u) {
        const s32 value3 = self->field_14 + s32(value2);
        if (u32(value3) > u32(-2)) exe::function_BF5695(source);
        const u32 value_18 = self->field_18;
        if (value_18 >= u32(value3)) {
            if (value3 == 0) {
                self->field_14 = value3;
                if (value_18 < 16u) {
                    self->field_4.items_0[0] = 0;
                    return self;
                }
                *pointer<u8>(at<s32>(&self->field_4, 0)) = 0;
                return self;
            }
        }
        else {
            exe::LegacySboString_GrowAllocation(self, value3, self->field_14);
        }
        if (value3 != 0) {
            auto* object = source->field_18 < 16u ? &source->field_4 : pointer<Object_25>(at<s32>(&source->field_4, 0));
            const u32 value_182 = self->field_18;
            auto* object2 = value_182 < 16u ? &self->field_4 : pointer<Object_23>(at<s32>(&self->field_4, 0));
            const s32 value_142 = self->field_14;
            exe::function_BF672C(&object2->items_0[value_142], s32(value_182) - value_142, &object->items_0[s32(pos)], value2);
            self->field_14 = value3;
            if (self->field_18 < 16u) {
                self->field_4.items_0[value3] = 0;
            }
            else {
                pointer<u8>(at<s32>(&self->field_4, 0))[value3] = 0;
            }
        }
    }
    return self;
}

// 4D0860
LegacySboString* std__operator(LegacySboString* legacySboString, s32 arg2, s32 arg3) {
    LegacySboString legacySboString2{};
    legacySboString2.field_18 = 15u;
    legacySboString2.field_14 = 0;
    legacySboString2.field_4.items_0[0] = 0;
    exe::LegacySboString_AssignSubstring(&legacySboString2, arg2, 0, -1);
    const s32 appendSubstr = exe::STL_String_AppendSubstr(&legacySboString2, arg3, 0, -1);
    legacySboString->field_18 = 15u;
    legacySboString->field_14 = 0;
    legacySboString->field_4.items_0[0] = 0;
    exe::LegacySboString_AssignSubstring(legacySboString, appendSubstr, 0, -1);
    if (legacySboString2.field_18 >= 16u) exe::free(at<s32>(&legacySboString2.field_4, 0));
    return legacySboString;
}

// 617030
void* STL_Map_Subscript(Object_56* self, u32* to) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_29 == 0) {
        const u32 to2 = *to;
        do {
            if (child_42->field_C >= to2) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_29 == 0);
    }
    u32 local[2]{};
    struct { PowerupSlotRecord part; u8 rest[17]; } powerupSlotRecord_{};
    PowerupSlotRecord& powerupSlotRecord = powerupSlotRecord_.part;
    Object_58 local2{};
    if (child_4 == self->field_4.get() || *to < child_4->field_C) {
        auto* reset = exe::PowerupSlotRecord_Reset(&powerupSlotRecord);
        const s32 value_0 = reset->field_0;
        local2.field_0 = *to;
        local2.field_8 = reset->field_4;
        const s32 value_C = reset->field_C;
        local2.field_4 = value_0;
        const s32 value_8 = reset->field_8;
        local2.field_10 = value_C;
        local2.field_C = value_8;
        const s32 value_14 = reset->field_14;
        local2.field_14 = reset->field_10;
        local2.field_18 = value_14;
        auto* result = exe::function_616280(self, local, self, child_4, &local2);
        self = result->field_0.get();
        child_4 = result->field_4.get();
    }
    return &child_4->field_10;
}

// 644240
void HudShipScreen45_ClearTimedEntry(HudShipScreen45* self, s32 extra) {
    auto* guiWidget_3C = self->guiWidget_3C.get();
    if (guiWidget_3C) {
        exe::GuiWidget_DeleteTimedEntry(guiWidget_3C, extra, 0);
        callVirtual(self->guiWidget_3C.get(), 19 /* SetAlpha */, {0});
    }
}

// 6926F0
void AwardTracker_UpdateWeaponHints(AwardTracker* self) {
    auto* game2 = g_E188A8.get();
    const s32 value = pointer<u8>(at<s32>(game2, game2->localPlayer * 4 + 6348))[25];
    if (u8(value) == 0 && exe::Game_GetEffectiveGameMode(game2) != 9 && !exe::AwardHint_IsActive(g_E198C4->awardHint_A4)) {
        Object_28 local{};
        auto* copyActiveHintName = exe::AwardTracker_CopyActiveHintName(self, &local);
        const s32 value_4 = local.field_4;
        const bool yes = *copyActiveHintName != 0;
        if (value_4 != 0) {
            SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(local.field_0 + 1);
            auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, value_4, sizedStoragePool, 1);
        }
        if (!yes) {
            auto* plane = g_E188D8.get();
            if (plane && (!callVirtual<bool>(plane, 23, {24}) || g_E198C4->field_68->field_8 != yes) && (!callVirtual<bool>(g_E188D8.get(), 23, {6}) || g_E198C4->field_78->field_8 != 0)) {
                String string{};
                exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
                s32 value2{};
                if (!callVirtual<bool>(g_E188D8.get(), 23, {6}) && !callVirtual<bool>(g_E188D8.get(), 23, {27})) {
                    if (!callVirtual<bool>(g_E188D8.get(), 23, {24}) && !callVirtual<bool>(g_E188D8.get(), 23, {15})) {
                        exe::AwardTracker_TriggerHint(self, &string, 0);
                        exe::NativeString_DestroyStorage(&string);
                        return;
                    }
                    Plane* plane2{};
                    if (!callVirtual<bool>(g_E188D8.get(), 23, {24})) {
                        plane2 = g_E188D8.get();
                    }
                    else {
                        plane2 = g_E188D8->carrier.get();
                    }
                    const s32 ordnanceIconKind = exe::Plane_OrdnanceIconKind(plane2);
                    if (ordnanceIconKind == 9) {
                        value2 = kText_BOMB;
                    }
                    else if (ordnanceIconKind == 10) {
                        value2 = kText_TORPEDO_PLANE;
                    }
                    else if (ordnanceIconKind == 18) {
                        value2 = kText_ROCKET;
                    }
                    else if (ordnanceIconKind == 11) {
                        value2 = kText_DC_PLANE;
                    }
                    else if (ordnanceIconKind != 12 && ordnanceIconKind != 15) {
                        if (plane2->hasMachineGun == 0) {
                            exe::AwardTracker_TriggerHint(self, &string, 0);
                            exe::NativeString_DestroyStorage(&string);
                            return;
                        }
                        value2 = kText_MACHINEGUN;
                    }
                    else {
                        value2 = kText_PARATROOPER;
                    }
                }
                else {
                    const s32 value3 = g_E198C4->field_50->field_44 - 1;
                    switch (value3) {
                    case 0: case 1: {
                        value2 = kText_AAFLAK;
                        break;
                    }
                    case 2: {
                        value2 = kText_ARTILLERY;
                        break;
                    }
                    case 3: {
                        value2 = kText_TORPEDO_SHIP;
                        break;
                    }
                    case 4: {
                        value2 = kText_DC_SHIP;
                        break;
                    }
                    default: {
                        exe::AwardTracker_TriggerHint(self, &string, 0);
                        exe::NativeString_DestroyStorage(&string);
                        return;
                    }
                    }
                }
                exe::NativeString_AssignCString(&string, value2);
                exe::AwardTracker_TriggerHint(self, &string, 0);
                exe::NativeString_DestroyStorage(&string);
            }
        }
    }
}

// 720850
// to be polished: plain form, because: argument nobody takes at 72089F
void enter_720850(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool zero = false, less = false;
    eax = memory<u32>(x32::g_fs);
    push(c, 0xFFFFFFFFu);
    push(c, game::exe::fn::eh::clearQueued);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    push(c, ebx);
    ebx = memory<u32>(esp + 0x14);
    push(c, ebp);
    push(c, esi);
    esi = ecx;
    eax = ebx + 3;
    ecx = eax * 8;
    ecx -= eax;
    ecx = memory<u32>(esi + ecx * 4);
    push(c, edi);
    edi = 0;
    if (ecx == edi) goto at72088F;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 4);
    enter(c, esp, eax, game::exe::fn::director::clearQueued + 0x3B);
    ebp = eax;
    goto at720894;
at72088F:
    ebp = game::exe::var::text::EmptyCommand;  // "EmptyCommand"
at720894:
    ecx = memory<u32>(esi + 0x34);
    edx = memory<u32>(game::exe::var::stepNumber);
    eax = memory<u32>(ecx);
    push(c, edx);
    edx = memory<u32>(eax + 0x10);
    enter(c, esp, edx, game::exe::fn::director::clearQueued + 0x55);
    push(c, eax);
    eax = memory<u32>(esi + 0x30);
    push(c, eax);
    push(c, ebx);
    push(c, ebp);
    push(c, game::exe::var::text::InternalClearPrimaryCommand_s_d_mode_d_s);  // "---InternalClearPrimaryCommand: %s (%d), mode:%d, (%s, %d)"
    enter(c, esp, game::exe::fn::planes::complain, game::exe::fn::director::clearQueued + 0x66);
    esp += 0x18u;
    { const u32 left = memory<u32>(esi + 0x30), right = edi, result = u32(left - right); zero = result == 0; }
    eax = 2;
    if (!zero) goto at7208E0;
    if (memory<u32>(esi + 0x188) == edi) goto at7208D0;
    memory<u32>(esi + 0x30) = eax;
    goto at7208E0;
at7208D0:
    if (memory<u32>(esi + 0x54) == edi) goto at720C81;
    memory<u32>(esi + 0x30) = 1;
at7208E0:
    if (ebx != edi) goto at720B6D;
    if (memory<u32>(esi + 0x30) != eax) goto at7208F4;
    ecx = esi;
    enter(c, esp, game::exe::fn::weapons::BSP_WeaponDirector_ClearOverrideCommand, game::exe::fn::director::clearQueued + 0xA4);  // WeaponDirector_ClearOverrideCommand
at7208F4:
    ebx = esi + 0x54;
    memory<u32>(esi + 0x30) = 1;
    ebp = 0;
    eax = ebx;
at720902:
    if (memory<u32>(eax) == edi) goto at720911;
    ebp += 1;
    eax += 0x1Cu;
    if (s32(ebp) < 10) goto at720902;
at720911:
    edi = esi + 0x58;
    ecx = edi;
    enter(c, esp, game::exe::fn::crew::orderedTarget, game::exe::fn::director::clearQueued + 0xCB);  // CommandTarget_ResolveObject
    ecx = eax;
    edx = 0;
    { const u32 left = ecx, right = edx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x20) = ecx;
    if (zero) goto at720935;
    edx = esi + 0x1C;
    enter(c, esp, game::exe::fn::entity::watchEnds, game::exe::fn::director::clearQueued + 0xDF);  // Observer_UnregisterPair
    ecx = memory<u32>(esp + 0x20);
    edx = 0;
at720935:
    { const u32 left = ebp, right = 1, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    eax = memory<u32>(ebx);
    memory<u32>(esi + 0x16C) = eax;
    eax = memory<u8>(ebx + 4);
    memory<u8>(esi + 0x170) = u8(u8(eax));
    eax = memory<u8>(ebx + 5);
    memory<u8>(esi + 0x171) = u8(u8(eax));
    setWord(eax, memory<u16>(ebx + 6));
    memory<u16>(esi + 0x172) = u16(u16(eax));
    eax = memory<u32>(ebx + 8);
    memory<u32>(esi + 0x174) = eax;
    fpu.push(memory<float>(ebx + 0xC));
    memory<float>(esi + 0x178) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 0x10));
    memory<float>(esi + 0x17C) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 0x14));
    memory<float>(esi + 0x180) = float(fpu.pop());
    fpu.push(memory<float>(ebx + 0x18));
    memory<float>(esi + 0x184) = float(fpu.pop());
    if (!less && !zero) goto at7209E4;
    if (ecx == edx) goto at7209DA;
    if (memory<u8>(ecx + 0xC8) != 0) goto at7209A6;
    enter(c, esp, game::exe::fn::entity::refreshWorld, game::exe::fn::director::clearQueued + 0x150);  // EntityPose_RefreshWorld
    ecx = memory<u32>(esp + 0x20);
    edx = 0;
at7209A6:
    x0 = {};
    memory<u16>(edi) = u16(u16(edx));
    memory<u8>(edi + 1) = u8(1);
    fpu.push(memory<float>(ecx + 0xFC));
    memory<float>(edi + 8) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0x100));
    memory<float>(edi + 0xC) = float(fpu.pop());
    fpu.push(memory<float>(ecx + 0x104));
    memory<float>(edi + 0x10) = float(fpu.pop());
    memory<u32>(edi + 4) = edx;
    memory<u8>(edi) = u8(0);
    memory<u16>(edi + 2) = u16(u16(edx));
    memory<u32>(edi + 0x14) = x0.u[0];
at7209DA:
    memory<u32>(ebx) = edx;
    memory<u32>(esi + 0x30) = edx;
    goto at720A89;
at7209E4:
    eax = esi + 0x64;
    ecx = ebp - 1;
    ebx = ebx;
at7209F0:
    edi = memory<u32>(eax + 0xC);
    memory<u32>(eax - 0x10) = edi;
    ebx = memory<u8>(eax + 0x10);
    memory<u8>(eax - 0xC) = u8(u8(ebx));
    ebx = memory<u8>(eax + 0x11);
    memory<u8>(eax - 0xB) = u8(u8(ebx));
    setWord(edi, memory<u16>(eax + 0x12));
    memory<u16>(eax - 0xA) = u16(u16(edi));
    edi = memory<u32>(eax + 0x14);
    memory<u32>(eax - 8) = edi;
    eax += 0x1Cu;
    { const u32 left = ecx, right = 1, result = u32(left - right); ecx = result; zero = result == 0; }
    fpu.push(memory<float>(eax - 4));
    memory<float>(eax - 0x20) = float(fpu.pop());
    fpu.push(memory<float>(eax));
    memory<float>(eax - 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    memory<float>(eax - 0x18) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    memory<float>(eax - 0x14) = float(fpu.pop());
    if (!zero) goto at7209F0;
    eax = ebp + 2;
    ecx = eax * 8;
    ecx -= eax;
    memory<u32>(esi + ecx * 4) = edx;
    { const u32 bits = memory<u32>(game::exe::var::nowhere); x0 = {}; x0.u[0] = bits; }
    eax = ebp * 8;
    eax -= ebp;
    eax = esi + eax * 4 + 0x3C;
    memory<u32>(eax + 8) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::data::data_F87578); x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 0xC) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::data::data_F8757C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(eax + 0x10) = x0.u[0];
    x0 = {};
    memory<u16>(eax) = u16(u16(edx));
    memory<u32>(eax + 4) = edx;
    memory<u8>(eax) = u8(0);
    memory<u16>(eax + 2) = u16(u16(edx));
    memory<u32>(eax + 0x14) = x0.u[0];
at720A89:
    if (s32(ebp) <= s32(edx)) goto at720B4D;
    ecx = memory<u32>(esi + 0x1A4);
    if (ecx == edx) goto at720AAD;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::director::clearQueued + 0x253);
    memory<u32>(esi + 0x1A4) = 0;
at720AAD:
    ecx = memory<u32>(esi + 0x1A8);
    edx = memory<u32>(esi + 0x1AC);
    eax = memory<u32>(esi + 0x1B0);
    memory<u32>(esi + 0x1A4) = ecx;
    ecx = memory<u32>(esi + 0x1B4);
    memory<u32>(esi + 0x1A8) = edx;
    edx = memory<u32>(esi + 0x1B8);
    memory<u32>(esi + 0x1AC) = eax;
    eax = memory<u32>(esi + 0x1BC);
    memory<u32>(esi + 0x1B0) = ecx;
    ecx = memory<u32>(esi + 0x1C0);
    memory<u32>(esi + 0x1B4) = edx;
    edx = memory<u32>(esi + 0x1C4);
    memory<u32>(esi + 0x1B8) = eax;
    eax = memory<u32>(esi + 0x1C8);
    push(c, 0x50u);
    memory<u32>(esi + 0x1BC) = ecx;
    memory<u32>(esi + 0x1C0) = edx;
    memory<u32>(esi + 0x1C4) = eax;
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::director::clearQueued + 0x2D0);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0x20) = eax;
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x18) = 0;
    if (zero) goto at720B3D;
    push(c, esi);
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_DirectorPathObject_Construct, game::exe::fn::director::clearQueued + 0x2EB);  // DirectorPathObject_Construct
    goto at720B3F;
at720B3D:
    eax = 0;
at720B3F:
    memory<u32>(esp + 0x18) = 0xFFFFFFFFu;
    memory<u32>(esi + 0x1C8) = eax;
at720B4D:
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x6C);
    push(c, 1);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::director::clearQueued + 0x308);
    ecx = memory<u32>(esp + 0x10);
    memory<u32>(x32::g_fs) = ecx;
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp += 0xCu;
    c.esp = esp + 8; return;
at720B6D:
    ecx = memory<u32>(esi + ebx * 4 + 0x1A4);
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    ebp = esi + ebx * 4 + 0x1A4;
    if (zero) goto at720B8A;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::director::clearQueued + 0x337);
    memory<u32>(ebp) = edi;
at720B8A:
    if (s32(ebx) >= 9) goto at720C55;
    ecx = ebp;
    edx = ebx * 8;
    edx -= ebx;
    ebp = 9;
    eax = esi + edx * 4 + 0x64;
    ebp -= ebx;
    esp = esp;
at720BB0:
    edx = memory<u32>(eax + 0xC);
    memory<u32>(eax - 0x10) = edx;
    edx = memory<u8>(eax + 0x10);
    memory<u8>(eax - 0xC) = u8(u8(edx));
    edx = memory<u8>(eax + 0x11);
    memory<u8>(eax - 0xB) = u8(u8(edx));
    setWord(edx, memory<u16>(eax + 0x12));
    memory<u16>(eax - 0xA) = u16(u16(edx));
    edx = memory<u32>(eax + 0x14);
    memory<u32>(eax - 8) = edx;
    eax += 0x1Cu;
    fpu.push(memory<float>(eax - 4));
    ecx += 4;
    { const u32 left = ebp, right = 1, result = u32(left - right); ebp = result; zero = result == 0; }
    memory<float>(eax - 0x20) = float(fpu.pop());
    fpu.push(memory<float>(eax));
    memory<float>(eax - 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(eax + 4));
    memory<float>(eax - 0x18) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    memory<float>(eax - 0x14) = float(fpu.pop());
    edx = memory<u32>(ecx);
    memory<u32>(ecx - 4) = edx;
    if (!zero) goto at720BB0;
    memory<u32>(esi + 0x150) = edi;
    { const u32 bits = memory<u32>(game::exe::var::nowhere); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x15C) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::data::data_F87578); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x160) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::data::data_F8757C); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esi + 0x164) = x0.u[0];
    x0 = {};
    memory<u16>(esi + 0x154) = u16(u16(edi));
    memory<u32>(esi + 0x158) = edi;
    memory<u8>(esi + 0x154) = u8(0);
    memory<u16>(esi + 0x156) = u16(u16(edi));
    memory<u32>(esi + 0x168) = x0.u[0];
at720C55:
    push(c, 0x50u);
    enter(c, esp, game::exe::fn::crt::newMemory, game::exe::fn::director::clearQueued + 0x40C);  // operator_new_00bf681b
    esp += 4;
    memory<u32>(esp + 0x20) = eax;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x18) = 1;
    if (zero) goto at720C79;
    push(c, esi);
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_DirectorPathObject_Construct, game::exe::fn::director::clearQueued + 0x427);  // DirectorPathObject_Construct
    goto at720C7B;
at720C79:
    eax = 0;
at720C7B:
    memory<u32>(esi + 0x1C8) = eax;
at720C81:
    ecx = memory<u32>(esp + 0x10);
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    ebx = pop(c);
    esp += 0xCu;
    c.esp = esp + 8; return;
}

// 720CA0
void WeaponDirector_ClearAllCommandSlots(WeaponDirector* self) {
    auto* object = &self->field_150;
    s32 value = 9;
    for (;;) {
        if (object->field_0 != 0) exe::WeaponDirector_InternalClearPrimaryCommand(self, value);
        --value;
        object += -7;
        if (value < 0) return;
    }
}

// 720FA0
// to polish: 4 places without a name
s32 GameUnitMessage_ResolveEntityAtField20(GameUnitMessage* self) {
    const s32 value = at<u16>(&self->field_20, 0);
    if (value >= g_F89A10) return at<s32>(g_F89AA8, (value - g_F89A60) * 16 + 12);
    return at<s32>(g_F89A54, (value - g_F89A0C) * 16 + 12);
}

// 721A40
// to polish: 5 places without a name
void WeaponDirector_ApplyGameUnitMessage(WeaponDirector* self, GameUnitMessage* gameUnitMessage) {
    WeaponDirector* table = pointer<WeaponDirector>(self->table);
    if (!table) return;
    auto* child_34 = table->field_34.get();
    if (!child_34) return;
    auto* result = callVirtual<Object_12*>(child_34, 79);
    if (!result || result->field_5E != 0) return;
    if (callVirtual<bool>(gameUnitMessage, 3, {90})) {
        callVirtual(pointer<void>(self->table), 14, {gameUnitMessage});
        return;
    }
    struct { CommandTarget part; u8 rest[20]; } commandTarget_{};
    CommandTarget& commandTarget = commandTarget_.part;
    if (callVirtual<bool>(gameUnitMessage, 3, {91})) {
        WeaponDirector* weaponDirector = pointer<WeaponDirector>(at<s32>(pointer<u8>(self->table), 0));
        const s32 fromEntity = exe::CommandTarget_FromEntity(&commandTarget, exe::GameUnitMessage_ResolveEntityAtField20(gameUnitMessage), 0);
        call(u32(weaponDirector->field_60), self->table, {game::exe::var::ai::followPath, fromEntity});
        exe::WeaponDirector_SetPathFollowMode(self->table, &gameUnitMessage->field_24);
        return;
    }
    if (callVirtual<bool>(gameUnitMessage, 3, {92})) {
        if (g_E188A8->sessionMode == 2) {
            auto* targetDescriptor = exe::GameUnitMessage_ReadTargetDescriptor(gameUnitMessage, &commandTarget);
            if (targetDescriptor->isUnit != 0 && exe::CommandTarget_ResolveObject(exe::GameUnitMessage_ReadTargetDescriptor(gameUnitMessage, &commandTarget)) == 0) {
                return;
            }
        }
        if (gameUnitMessage->field_20.field_0 == 0) {
            auto* targetDescriptor2 = exe::GameUnitMessage_ReadTargetDescriptor(gameUnitMessage, &commandTarget);
            const s32 commandFromOrdinal = exe::GameUnitMessage_CommandFromOrdinal(gameUnitMessage);
            exe::WeaponDirector_SetOverrideCommand(self->table, commandFromOrdinal, targetDescriptor2);
            return;
        }
        WeaponDirector* weaponDirector2 = pointer<WeaponDirector>(at<s32>(pointer<u8>(self->table), 0));
        auto* targetDescriptor3 = exe::GameUnitMessage_ReadTargetDescriptor(gameUnitMessage, &commandTarget);
        const s32 commandFromOrdinal2 = exe::GameUnitMessage_CommandFromOrdinal(gameUnitMessage);
        call(u32(weaponDirector2->field_60), self->table, {commandFromOrdinal2, targetDescriptor3});
        return;
    }
    if (callVirtual<bool>(gameUnitMessage, 3, {93})) {
        WeaponDirector* table2 = pointer<WeaponDirector>(self->table);
        if (gameUnitMessage->field_20.field_0 == 0) {
            exe::WeaponDirector_ClearOverrideCommand(table2);
            return;
        }
        const s32 value_24 = gameUnitMessage->field_24;
        if (value_24 >= 0) {
            exe::WeaponDirector_InternalClearPrimaryCommand(table2, value_24);
            return;
        }
        exe::WeaponDirector_ClearAllCommandSlots(table2);
        return;
    }
    if (callVirtual<bool>(gameUnitMessage, 3, {94})) {
        const s32 value_3 = gameUnitMessage->field_20.field_3;
        const s32 resolveTargetEntity = exe::SessionMessage_ResolveTargetEntity(gameUnitMessage);
        exe::WeaponDirector_StoreFireTarget(self->table, resolveTargetEntity, value_3);
        return;
    }
    if (callVirtual<bool>(gameUnitMessage, 3, {96})) {
        exe::function_71C0B0(self->table, at<s32>(&gameUnitMessage->field_20, 0));
        return;
    }
    if (callVirtual<bool>(gameUnitMessage, 3, {95})) {
        WeaponDirector* table3 = pointer<WeaponDirector>(self->table);
        if (gameUnitMessage->field_2C == 0) {
            exe::WeaponDirector_ClearUserPathPoints(table3);
            return;
        }
        exe::WeaponDirector_ApplyAddUserPathPoint(table3, &gameUnitMessage->field_20);
    }
}

// 778820
EntityWeaponDirectorRef* EntityWeaponDirectorRef_Construct(EntityWeaponDirectorRef* self, Object_15* object) {
    self->field_0 = callVirtual<s32>(object, 69);
    return self;
}

// 77CC50
void GameParticipant_BindObservedEndpoint(GameParticipant* self, Observer* observer) {
    auto* object = &self->field_38;
    auto* observer_14 = object->observer_14.get();
    if (observer_14 != observer) {
        if (observer_14) exe::Observer_UnregisterPair(observer_14, object);
        object->observer_14.address = addressOf(observer);
        if (observer) exe::Observer_RegisterPair(observer, object);
    }
}

// 78A430
// to polish: 189 places without a name, long
void NetworkPacketStatistics_FrameUpdate(NetworkPacketStatistics* self) {
    if (self->field_762900 != 0) {
        const u32 value_76296C = self->field_76296C;
        self->field_76296C = value_76296C + 1;
        struct { String part; u8 rest[36]; } string_{};
        String& string = string_.part;
        if (value_76296C % 5u == 0u) {
            auto* object = &self->field_18;
            auto* object2 = &self->field_74F034;
            s32 value = 1001;
            s32 value2{};
            u32 value3{};
            for (;;) {
                object2->field_4 = 9999;
                object2->field_6 = 0;
                object2->field_0 = 0;
                at<s32>(object2, -4) = 0;
                at<s32>(object2, -8) = 0;
                object2->field_14 = 9999;
                object2->field_16 = 0;
                object2->field_10 = 0;
                object2->field_C = 0;
                object2->field_8 = 0;
                auto* object3 = object;
                s32 value4 = 1;
                do {
                    if (object3->field_0 != 0u) {
                        at<s32>(object2, -4) += s32(object3->field_0);
                        at<s32>(object2, -8) = at<s32>(object2, -8) + at<s32>(object3, -4);
                        value3 = s16(object2->field_6);
                        if (value3 < object3->field_0) {
                            value2 = (value3 & 0xFFFF0000u) | part<u16>(object3->field_0, 0);
                            object2->field_6 = u16(value2);
                            object2->field_0 = value4;
                            if (self->field_7648BC < u32(s16(value2))) {
                                self->field_7648E4 = value4;
                                self->field_7648BC = s16(object2->field_6);
                            }
                        }
                    }
                    if (object3->field_EF4 != 0u) {
                        object2->field_C += s32(object3->field_EF4);
                        object2->field_8 += object3->field_EF0;
                        if (u32(s16(object2->field_16)) < object3->field_EF4) {
                            object2->field_16 = part<u16>(object3->field_EF4, 0);
                            object2->field_10 = value4;
                        }
                    }
                    ++value4;
                    object3 = advance(object3, 16);
                } while (value4 < 234);
                object2 = advance(object2, 80);
                object = advance(object, 7656);
                const s32 value5 = value - 1;
                if (value == 1) break;
                value = value5;
            }
            auto* object4 = &self->field_76299C;
            auto* object5 = &self->field_74F34C;
            s32 value6 = 100;
            for (;;) {
                double value7 = double(object5->field_4);
                if (object5->field_4 < 0) value7 += 4294967296.0;
                const s32 value_0 = object5->field_0;
                string.length = bitsOf(float(value7 + 0.0));
                double value8 = double(object5->field_0);
                if (value_0 < 0) value8 += 4294967296.0;
                const s32 value_14 = object5->field_14;
                string.characters.address = bitsOf(float(value8 + 0.0));
                double value9 = double(object5->field_14);
                if (value_14 < 0) value9 += 4294967296.0;
                const s32 value_10 = object5->field_10;
                at<float>(&string, 8) = float(value9 + 0.0);
                double value10 = double(object5->field_10);
                if (value_10 < 0) value10 += 4294967296.0;
                at<float>(&string, 12) = float(value10 + 0.0);
                string.length = bitsOf(float(value7 + floatOf(string.length)));
                string.characters.address = bitsOf(float(value8 + floatOf(string.characters.address)));
                at<float>(&string, 8) = float(value9 + at<float>(&string, 8));
                at<float>(&string, 12) = float(value10 + at<float>(&string, 12));
                string.length = bitsOf(float(value7 + floatOf(string.length)));
                string.characters.address = bitsOf(float(value8 + floatOf(string.characters.address)));
                at<float>(&string, 8) = float(value9 + at<float>(&string, 8));
                at<float>(&string, 12) = float(value10 + at<float>(&string, 12));
                string.length = bitsOf(float(value7 + floatOf(string.length)));
                string.characters.address = bitsOf(float(value8 + floatOf(string.characters.address)));
                at<float>(&string, 8) = float(value9 + at<float>(&string, 8));
                at<float>(&string, 12) = float(value10 + at<float>(&string, 12));
                string.length = bitsOf(float(value7 + floatOf(string.length)));
                string.characters.address = bitsOf(float(value8 + floatOf(string.characters.address)));
                at<float>(&string, 8) = float(value9 + at<float>(&string, 8));
                at<float>(&string, 12) = float(value10 + at<float>(&string, 12));
                string.length = bitsOf(float(value7 + floatOf(string.length)));
                string.characters.address = bitsOf(float(value8 + floatOf(string.characters.address)));
                at<float>(&string, 8) = float(value9 + at<float>(&string, 8));
                at<float>(&string, 12) = float(value10 + at<float>(&string, 12));
                string.length = bitsOf(float(value7 + floatOf(string.length)));
                string.characters.address = bitsOf(float(value8 + floatOf(string.characters.address)));
                at<float>(&string, 8) = float(value9 + at<float>(&string, 8));
                at<float>(&string, 12) = float(value10 + at<float>(&string, 12));
                string.length = bitsOf(float(value7 + floatOf(string.length)));
                string.characters.address = bitsOf(float(value8 + floatOf(string.characters.address)));
                at<float>(&string, 8) = float(value9 + at<float>(&string, 8));
                at<float>(&string, 12) = float(value10 + at<float>(&string, 12));
                string.length = bitsOf(float(value7 + floatOf(string.length)));
                string.characters.address = bitsOf(float(value8 + floatOf(string.characters.address)));
                at<float>(&string, 8) = float(value9 + at<float>(&string, 8));
                at<float>(&string, 12) = float(value10 + at<float>(&string, 12));
                string.length = bitsOf(float(value7 + floatOf(string.length)));
                string.characters.address = bitsOf(float(value8 + floatOf(string.characters.address)));
                at<float>(&string, 8) = float(value9 + at<float>(&string, 8));
                at<float>(&string, 12) = float(value10 + at<float>(&string, 12));
                const double value11 = !(floatOf(string.characters.address) > 0.0) ? 0.0 : floatOf(string.length) * 0.125;
                const double value12 = at<float>(&string, 12);
                object4->field_28 = float(value11);
                object4->field_0 = float(value11);
                const double value13 = !(value12 > 0.0) ? 0.0 : at<float>(&string, 8) * 0.125;
                object5 = advance(object5, 800);
                object4 = advance(object4, 80);
                const s32 value14 = value6 - 1;
                at<float>(object4, -36) = float(value13);
                at<float>(object4, -76) = float(value13);
                if (value6 == 1) break;
                value6 = value14;
            }
        }
        if (self->field_7649A8 != 0) exe::NetworkPacketStatistics_WriteCsvRow(self);
        if (self->field_764934 == 0) {
            s32 value15 = 0;
            s32 value16 = 10;
            DebugDraw debugDraw{};
            do {
                debugDraw.field_0 = float(0.6000000238418579);
                debugDraw.field_4 = float(0.6000000238418579);
                debugDraw.field_8 = float(0.6000000238418579);
                const double value17 = double(value15) * 1024.0 / self->field_762970;
                debugDraw.field_C = float(1.0);
                const double value18 = float(0.4 - value17);
                exe::DebugDraw_ScreenLineRgbaFloats(&debugDraw, -0.5f, value18, 0.5f, value18);
                const s32 value_762958 = self->field_762958;
                const s32 value19 = s32(highProductUnsigned(0xCCCCCCCDu, u32(self->field_76295C - value_762958)) >> 2) * value15 + value_762958;
                auto* fromUnsigned = exe::NativeString_FromUnsigned(&string, value19);
                s32 value_4 = fromUnsigned->field_4;
                if (value_4 == 0) value_4 = game::exe::var::data::data_F871B8;
                exe::DiagnosticPrintf(g_E188A8, float(double(value16)), s32(floatBits(729.6f)), value_4);
                string.destroy();
                ++value15;
                value16 += 256;
            } while (value16 < 2570);
            string.length = bitsOf(float(0.0));
            string.characters.address = bitsOf(float(0.0));
            auto* object6 = &self->field_762980;
            auto* object7 = as<Object_45>(advance(&self->field_74F034, 76));
            s32 value20 = 1;
            DebugDraw debugDraw2{};
            DebugDraw debugDraw3{};
            DebugDraw debugDraw4{};
            DebugDraw debugDraw5{};
            DebugDraw debugDraw6{};
            DebugDraw debugDraw7{};
            DebugDraw debugDraw8{};
            DebugDraw debugDraw9{};
            DebugDraw debugDraw10{};
            DebugDraw debugDraw11{};
            do {
                at<s32>(&string, 24) = s16(object7->field_A);
                const s32 value_02 = object7->field_0;
                at<float>(&string, 16) = self->field_762970;
                const double value21 = at<float>(&string, 16);
                at<float>(&string, 24) = float(double(at<s32>(&string, 24)) / value21);
                double value22 = double(object7->field_0);
                if (value_02 < 0) value22 += 4294967296.0;
                at<s32>(&string, 28) = s16(object7->field_1A);
                const s32 value_102 = object7->field_10;
                at<float>(&string, 40) = float(value22 / value21);
                at<float>(&string, 28) = float(double(at<s32>(&string, 28)) / value21);
                double value23 = double(object7->field_10);
                if (value_102 < 0) value23 += 4294967296.0;
                at<float>(&string, 32) = float(value23 / value21);
                const double value24 = at<float>(&string, 40);
                if (value24 > value21 * 0.3) {
                    do {
                        self->field_762970 = float(self->field_762970 + 1024.0);
                    } while (value24 > self->field_762970 * 0.3);
                }
                const double value25 = at<float>(&string, 32);
                while (value25 > self->field_762970 * 0.3) self->field_762970 = float(self->field_762970 + 1024.0);
                double value26{};
                double value27{};
                double value28{};
                DebugDraw* debugDraw12{};
                if (value24 > value25) {
                    debugDraw2.field_0 = float(0.0);
                    debugDraw2.field_8 = float(0.0);
                    at<float>(&string, 20) = float(0.20000000298023224 - at<float>(&string, 24));
                    const double value_764938 = self->field_764938;
                    const double value29 = 0.0010000000474974513 * double(value20);
                    debugDraw2.field_4 = float(0.5);
                    debugDraw2.field_C = float(value_764938);
                    at<double>(&debugDraw, 0) = value29;
                    at<float>(&string, 16) = float(value29 - 0.5);
                    const double value30 = at<float>(&string, 16);
                    exe::DebugDraw_ScreenLineRgbaFloats(&debugDraw2, value30, s32(floatBits(0.2f)), value30, at<s32>(&string, 20));
                    debugDraw4.field_0 = float(0.0);
                    debugDraw4.field_8 = float(0.0);
                    const double value_7649382 = self->field_764938;
                    debugDraw4.field_4 = float(0.4000000059604645);
                    debugDraw4.field_C = float(value_7649382);
                    value27 = float(0.20000000298023224 - at<float>(&string, 40) - at<float>(&string, 24));
                    value28 = at<float>(&string, 16);
                    value26 = at<float>(&string, 20);
                    debugDraw12 = &debugDraw4;
                }
                else {
                    debugDraw8.field_4 = float(0.0);
                    debugDraw8.field_8 = float(0.0);
                    at<float>(&string, 16) = float(0.4000000059604645 - at<float>(&string, 28));
                    const double value_7649383 = self->field_764938;
                    const double value31 = 0.0010000000474974513 * double(value20);
                    debugDraw8.field_0 = float(0.4000000059604645);
                    debugDraw8.field_C = float(value_7649383);
                    at<double>(&debugDraw, 0) = value31;
                    at<float>(&string, 20) = float(value31 - 0.49799999594688416);
                    const double value32 = at<float>(&string, 20);
                    exe::DebugDraw_ScreenLineRgbaFloats(&debugDraw8, value32, s32(floatBits(0.4f)), value32, at<s32>(&string, 16));
                    debugDraw6.field_0 = float(0.5);
                    debugDraw6.field_4 = float(0.0);
                    debugDraw6.field_8 = float(0.0);
                    debugDraw6.field_C = self->field_764938;
                    value27 = float(0.4000000059604645 - at<float>(&string, 32) - at<float>(&string, 28));
                    value28 = at<float>(&string, 20);
                    value26 = at<float>(&string, 16);
                    debugDraw12 = &debugDraw6;
                }
                exe::DebugDraw_ScreenLineRgbaFloats(debugDraw12, value28, value26, value28, value27);
                DebugDraw* debugDraw13{};
                double value33{};
                double value34{};
                double value35{};
                if (at<float>(&string, 40) > at<float>(&string, 32)) {
                    debugDraw10.field_0 = float(0.4000000059604645);
                    at<float>(&string, 16) = float(0.4000000059604645 - at<float>(&string, 28));
                    debugDraw10.field_4 = float(0.0);
                    debugDraw10.field_8 = float(0.0);
                    debugDraw10.field_C = self->field_764938;
                    at<float>(&string, 20) = float(at<double>(&debugDraw, 0) - 0.49799999594688416);
                    const double value36 = at<float>(&string, 20);
                    exe::DebugDraw_ScreenLineRgbaFloats(&debugDraw10, value36, s32(floatBits(0.4f)), value36, at<s32>(&string, 16));
                    debugDraw3.field_0 = float(0.5);
                    debugDraw3.field_4 = float(0.0);
                    debugDraw3.field_8 = float(0.0);
                    debugDraw3.field_C = self->field_764938;
                    value34 = float(0.4000000059604645 - at<float>(&string, 32) - at<float>(&string, 28));
                    value35 = at<float>(&string, 20);
                    value33 = at<float>(&string, 16);
                    debugDraw13 = &debugDraw3;
                }
                else {
                    debugDraw5.field_0 = float(0.0);
                    at<float>(&string, 20) = float(0.20000000298023224 - at<float>(&string, 24));
                    debugDraw5.field_8 = float(0.0);
                    const double value_7649384 = self->field_764938;
                    debugDraw5.field_4 = float(0.5);
                    debugDraw5.field_C = float(value_7649384);
                    at<float>(&string, 16) = float(at<double>(&debugDraw, 0) - 0.5);
                    const double value37 = at<float>(&string, 16);
                    exe::DebugDraw_ScreenLineRgbaFloats(&debugDraw5, value37, s32(floatBits(0.2f)), value37, at<s32>(&string, 20));
                    debugDraw7.field_0 = float(0.0);
                    debugDraw7.field_8 = float(0.0);
                    const double value_7649385 = self->field_764938;
                    debugDraw7.field_4 = float(0.4000000059604645);
                    debugDraw7.field_C = float(value_7649385);
                    value34 = float(0.20000000298023224 - at<float>(&string, 40) - at<float>(&string, 24));
                    value35 = at<float>(&string, 16);
                    value33 = at<float>(&string, 20);
                    debugDraw13 = &debugDraw7;
                }
                exe::DebugDraw_ScreenLineRgbaFloats(debugDraw13, value35, value33, value35, value34);
                const s32 value38 = value20 / 5;
                if (value20 == value38 * 5) {
                    const double value39 = at<float>(object6, -4);
                    debugDraw.field_14 = float(value39);
                    if (value39 > 0.0) {
                        at<float>(&string, 16) = self->field_762970;
                        const double value40 = at<float>(&string, 16);
                        debugDraw9.field_0 = float(0.0);
                        debugDraw9.field_8 = float(0.0);
                        const double value_7649386 = self->field_764938;
                        debugDraw9.field_4 = float(0.8999999761581421);
                        debugDraw9.field_C = float(value_7649386);
                        const double value41 = float(0.20000000298023224 - floatOf(string.length) / value40);
                        const double value42 = float(double(value20 - 5) * 0.0010000000474974513 - 0.5);
                        exe::DebugDraw_ScreenLineRgbaFloats(&debugDraw9, value42, value41, float(at<double>(&debugDraw, 0) - 0.5), float(0.20000000298023224 - debugDraw.field_14 / value40));
                        string.length = bitsOf(at<float>(object6, -4));
                    }
                    const double value_03 = object6->field_0;
                    at<float>(&string, 36) = float(value_03);
                    if (value_03 > 0.0) {
                        at<float>(&string, 16) = self->field_762970;
                        const double value43 = at<float>(&string, 16);
                        debugDraw11.field_4 = float(0.0);
                        debugDraw11.field_8 = float(0.0);
                        const double value_7649387 = self->field_764938;
                        debugDraw11.field_0 = float(0.8999999761581421);
                        debugDraw11.field_C = float(value_7649387);
                        const double value44 = float(0.4000000059604645 - floatOf(string.characters.address) / value43);
                        const double value45 = float(double(value20 - 5) * 0.0010000000474974513 - 0.5);
                        exe::DebugDraw_ScreenLineRgbaFloats(&debugDraw11, value45, value44, float(at<double>(&debugDraw, 0) - 0.5), float(0.4000000059604645 - at<float>(&string, 36) / value43));
                        string.characters.address = bitsOf(object6->field_0);
                    }
                }
                ++value20;
                object7 = advance(object7, 80);
                object6 = advance(object6, 8);
            } while (value20 < 1001);
        }
    }
}

// A4C296
void function_A4C296(s32 arg1, s32 arg2) {
    call(imported(kImport_getChannelsPlaying_System_FMOD_QAG_AW4FMOD_RESULT_PAH_Z), 0, {arg1, arg2});
}

// A4D3F2
s32 function_A4D3F2(s32 slot, s32 context, s32 value) {
    return call<s32>(imported(kImport_xlive_5277), 0, {slot, context, value});
}

// A4D434
s32 function_A4D434(s32 arg1, s32 arg2) {
    return call<s32>(imported(kImport_xlive_82), 0, {arg1, arg2});
}

// A7D680
// to polish: 6 places without a name
void SoundEntryArray_EraseSwapLast(SoundEntryArray* self, Ref<Ref<Object_20>>* to) {
    auto* to2 = (*to).get();
    const s32 global_CE2220 = g_CE2220;
    const s32 value_4 = self->field_4;
    auto* child_0 = self->field_0.get();
    if (addressOf(to2) != addressOf(advance(child_0, value_4 * 4 + -4))) {
        Object_20* object = pointer<Object_20>(at<s32>(child_0, value_4 * 4 + -4));
        auto* to22 = (*to2).get();
        if (to22 != object) {
            (*to2).address = addressOf(object);
            hold(object);
            if (to22 && call<s32>(u32(global_CE2220), 0, {&to22->field_4}) == 0) callVirtual(to22, 0);
        }
    }
    const s32 value_42 = self->field_4;
    auto* child_02 = self->field_0.get();
    Object_20* object2 = pointer<Object_20>(at<s32>(child_02, value_42 * 4 + -4));
    auto* p = as<s32>(advance(child_02, value_42 * 4 + -4));
    if (object2) {
        if (call<s32>(u32(global_CE2220), 0, {&object2->field_4}) == 0) callVirtual(object2, 0);
        *p = 0;
    }
    --self->field_4;
}

// A8AC00
void function_A8AC00() {

}

// B0CCB0
void RenderFrameCounters_PublishAndClear(RenderFrameCounters* self) {
    std::memcpy(&self->field_A0, self, 160u);
    exe::RenderFrameCounters_ClearBank(self);
}

// B4CB90
s32 PostEffectPass_GetRaw08(PostEffectPass* self) {
    return self->field_8;
}

// B4CBB0
s32 function_B4CBB0(Object_1* self) {
    return self->field_C;
}

// B669A0
void LuaStateOwner_Close(LuaStateOwner* self) {
    const s32 state = self->state;
    if (state != 0 && self->ownsState != 0) exe::lua_close(state);
    self->state = 0;
}

// B999F0
Vec3* Plane_IntersectSegment(Plane* self, Vec3* to, Vec3* to2, Vec3* to3) {
    const float vtable = self->vtable;
    const float x_4 = self->field_4;
    const float unit2 = self->unit;
    const float x = to2->x;
    const float y = to2->y;
    const float z = to2->z;
    const float distance = self->distance;
    const float x2 = to3->x;
    const float y2 = to3->y;
    const float z2 = to3->z;
    const float x3 = x * vtable + y * x_4 + z * unit2 - distance;
    const float x4 = x3 / (x3 - (y2 * x_4 + x2 * vtable + z2 * unit2 - distance));
    to->x = x + (x2 - x) * x4;
    to->y = y + (y2 - y) * x4;
    to->z = z + x4 * (z2 - z);
    return to;
}

// ---- functions whose arguments come in registers
void enter_644240(Cpu& c) { enterPrivate(c, 0, [&] { return HudShipScreen45_ClearTimedEntry(incoming<HudShipScreen45*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::fn_4887A0), "lanec_weapons", "function_4887A0", GAME_MEMBER(function_4887A0)},
    {EXE_ROW(fn::network::fn_4C4CC0), "lanec_weapons", "function_4C4CC0", GAME_MEMBER(function_4C4CC0)},
    {EXE_ROW(fn::other::STL_String_AppendSubstr_004c90d0), "lanec_weapons", "STL_String_AppendSubstr", GAME_MEMBER(STL_String_AppendSubstr)},
    {EXE_ROW(fn::shared::std_operator), "lanec_weapons", "std__operator", GAME_CDECL(std__operator)},
    {EXE_ROW(fn::mission::slotOfClass), "lanec_weapons", "STL_Map_Subscript", GAME_MEMBER(STL_Map_Subscript)},
    {s32(game::exe::fn::ships::BSP_HudShipScreen45_ClearTimedEntry), "lanec_weapons", "HudShipScreen45_ClearTimedEntry", enter_644240},
    {EXE_ROW(fn::weapons::AwardTracker_UpdateWeaponHints), "lanec_weapons", "AwardTracker_UpdateWeaponHints", GAME_MEMBER(AwardTracker_UpdateWeaponHints)},
    {s32(game::exe::fn::director::clearQueued), "lanec_weapons", "WeaponDirector_InternalClearPrimaryCommand", enter_720850},
    {EXE_ROW(fn::weapons::BSP_WeaponDirector_ClearAllCommandSlots), "lanec_weapons", "WeaponDirector_ClearAllCommandSlots", GAME_MEMBER(WeaponDirector_ClearAllCommandSlots)},
    {EXE_ROW(fn::other::BSP_GameUnitMessage_ResolveEntityAtField20), "lanec_weapons", "GameUnitMessage_ResolveEntityAtField20", GAME_MEMBER(GameUnitMessage_ResolveEntityAtField20)},
    {EXE_ROW(fn::weapons::BSP_WeaponDirector_ApplyGameUnitMessage), "lanec_weapons", "WeaponDirector_ApplyGameUnitMessage", GAME_MEMBER(WeaponDirector_ApplyGameUnitMessage)},
    {EXE_ROW(fn::weapons::BSP_EntityWeaponDirectorRef_Construct), "lanec_weapons", "EntityWeaponDirectorRef_Construct", GAME_MEMBER(EntityWeaponDirectorRef_Construct)},
    {EXE_ROW(fn::other::BSP_GameParticipant_BindObservedEndpoint), "lanec_weapons", "GameParticipant_BindObservedEndpoint", GAME_MEMBER(GameParticipant_BindObservedEndpoint)},
    {EXE_ROW(fn::network::BSP_NetworkPacketStatistics_FrameUpdate), "lanec_weapons", "NetworkPacketStatistics_FrameUpdate", GAME_MEMBER(NetworkPacketStatistics_FrameUpdate)},
    {EXE_ROW(fn::sound::fn_A4C296), "lanec_weapons", "function_A4C296", GAME_STDCALL(function_A4C296)},
    {EXE_ROW(fn::network::fn_A4D3F2), "lanec_weapons", "function_A4D3F2", GAME_STDCALL(function_A4D3F2)},
    {EXE_ROW(fn::network::fn_A4D434), "lanec_weapons", "function_A4D434", GAME_STDCALL(function_A4D434)},
    {EXE_ROW(fn::sound::BSP_SoundEntryArray_EraseSwapLast), "lanec_weapons", "SoundEntryArray_EraseSwapLast", GAME_MEMBER(SoundEntryArray_EraseSwapLast)},
    {EXE_ROW(fn::render::fn_A8AC00), "lanec_weapons", "function_A8AC00", GAME_STDCALL(function_A8AC00)},
    {EXE_ROW(fn::render::publishCounters), "lanec_weapons", "RenderFrameCounters_PublishAndClear", GAME_MEMBER(RenderFrameCounters_PublishAndClear)},
    {EXE_ROW(fn::other::BSP_PostEffectPass_GetRaw08), "lanec_weapons", "PostEffectPass_GetRaw08", GAME_MEMBER(PostEffectPass_GetRaw08)},
    {EXE_ROW(fn::render::fn_B4CBB0), "lanec_weapons", "function_B4CBB0", GAME_MEMBER(function_B4CBB0)},
    {EXE_ROW(fn::mission::endScripts), "lanec_weapons", "LuaStateOwner_Close", GAME_MEMBER(LuaStateOwner_Close)},
    {EXE_ROW(fn::planes::BSP_Plane_IntersectSegment), "lanec_weapons", "Plane_IntersectSegment", GAME_MEMBER(Plane_IntersectSegment)},
};
extern "C" const x32::Fn k3a_0078A430 = GAME_MEMBER(NetworkPacketStatistics_FrameUpdate); extern "C" void k3_0078A430(x32::Cpu& c) { k3a_0078A430(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B4CB90 = GAME_MEMBER(PostEffectPass_GetRaw08); extern "C" void k3_00B4CB90(x32::Cpu& c) { k3a_00B4CB90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004887A0 = GAME_MEMBER(function_4887A0); extern "C" void k3_004887A0(x32::Cpu& c) { k3a_004887A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004C4CC0 = GAME_MEMBER(function_4C4CC0); extern "C" void k3_004C4CC0(x32::Cpu& c) { k3a_004C4CC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004C90D0 = GAME_MEMBER(STL_String_AppendSubstr); extern "C" void k3_004C90D0(x32::Cpu& c) { k3a_004C90D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004D0860 = GAME_CDECL(std__operator); extern "C" void k3_004D0860(x32::Cpu& c) { k3a_004D0860(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00617030 = GAME_MEMBER(STL_Map_Subscript); extern "C" void k3_00617030(x32::Cpu& c) { k3a_00617030(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00720FA0 = GAME_MEMBER(GameUnitMessage_ResolveEntityAtField20); extern "C" void k3_00720FA0(x32::Cpu& c) { k3a_00720FA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0077CC50 = GAME_MEMBER(GameParticipant_BindObservedEndpoint); extern "C" void k3_0077CC50(x32::Cpu& c) { k3a_0077CC50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A7D680 = GAME_MEMBER(SoundEntryArray_EraseSwapLast); extern "C" void k3_00A7D680(x32::Cpu& c) { k3a_00A7D680(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A8AC00 = GAME_STDCALL(function_A8AC00); extern "C" void k3_00A8AC00(x32::Cpu& c) { k3a_00A8AC00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B4CBB0 = GAME_MEMBER(function_B4CBB0); extern "C" void k3_00B4CBB0(x32::Cpu& c) { k3a_00B4CBB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B669A0 = GAME_MEMBER(LuaStateOwner_Close); extern "C" void k3_00B669A0(x32::Cpu& c) { k3a_00B669A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
