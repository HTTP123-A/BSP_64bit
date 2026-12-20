// xmenu524dc0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu524dc0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmenu524dc0e {
namespace {
// 524DC0
Object_2* function_524DC0(Object_1* self, Object_2* object, Object_1* object2, Object_3* object3, Object_1* object4, Object_3* object5) {
    checked::checkIteratorOwner(addressOf(object2), addressOf(object4));
    if (object3 != object5) {
        auto* result = exe::function_5249F0(object5, self->field_8, object3);
        auto* child_8 = self->field_8.get();
        for (auto* object6 = result; object6 != child_8; object6 += 6) callVirtual(object6, 0, {0});
        self->field_8.address = addressOf(result);
    }
    object->field_0.address = addressOf(object2);
    object->field_4.address = addressOf(object3);
    return object;
}

// 524E90
void TMPL_PtrFloat_IntroSortLoop(s32 value, s32 extra, s32 arg1) {
    s32 value2 = extra - value >> 3;
    Object_4 local{};
    if (value2 <= 32) {
        if (value2 <= 1) return;
    }
    else {
        bool leave = false;
        do {
            if (arg1 <= 0) {
                leave = true;
                break;
            }
            exe::TMPL_PtrFloat_UnguardedPartition(&local, value, extra);
            const s32 value_4 = local.field_4;
            const s32 value3 = arg1 - (arg1 >> 31) >> 1;
            const s32 value_0 = local.field_0;
            arg1 = value3 + (value3 - (value3 >> 31) >> 1);
            if (s32((value_0 - value) & 0xFFFFFFF8u) >= s32((extra - value_4) & 0xFFFFFFF8u)) {
                exe::TMPL_PtrFloat_IntroSortLoop(value_4, extra, arg1);
                extra = local.field_0;
            }
            else {
                exe::TMPL_PtrFloat_IntroSortLoop(value, value_0, arg1);
                value = value_4;
            }
            value2 = extra - value >> 3;
        } while (value2 > 32);
        if (!leave) {
            if (value2 <= 1) return;
        }
        else {
            if (value2 > 32) {
                if (s32((extra - value) & 0xFFFFFFF8u) > 8) exe::TMPL_PtrFloatHeap_MakeHeap(value, extra, 0, 0);
                exe::TMPL_PtrFloatHeap_SortHeap(value, extra);
                return;
            }
            if (value2 <= 1) return;
        }
    }
    exe::TMPL_PtrFloat_InsertionSort(value, extra, 0);
}

// 524FF0
ObserverHandleDerived* function_524FF0(ObserverHandleDerived* self, ObserverHandleDerived* observerHandleDerived, u32 arg2, ObserverHandle* observerHandle) {
    exe::TMPL_ObserverHandle_UninitFillN(observerHandleDerived, arg2, observerHandle, self, observerHandle, addressOf(self) & 0xFFFFFF00u);
    return advance(observerHandleDerived, s32(arg2) * 24);
}

// 525030
void function_525030() {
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

// 525170
void function_525170(Object_9* self) {
    auto* object = as<Object_1>(advance(self, 4));
    self->field_0 = 0;
    auto* child_8 = object->field_8.get();
    checked::checkIteratorRange(at<u32>(object, 4), addressOf(child_8));
    auto* child_4 = object->field_4.get();
    checked::checkIteratorRange(addressOf(child_4), at<u32>(object, 8));
    Object_2 local{};
    exe::function_524DC0(object, &local, object, child_4, object, child_8);
    self->field_14 = -1;
}

// 5251C0
void HudUnitPickScreen_ResetSelection(HudUnitPickScreen* self) {
    auto* object = &self->field_C4;
    self->field_C0 = 0;
    auto* child_8 = object->field_8.get();
    checked::checkIteratorRange(at<u32>(object, 4), addressOf(child_8));
    auto* child_4 = object->field_4.get();
    checked::checkIteratorRange(addressOf(child_4), at<u32>(object, 8));
    Object_2 local{};
    exe::function_524DC0(object, &local, object, child_4, object, child_8);
    self->field_D4 = -1;
    const s32 refresh = self->refresh;
    const s32 value = refresh - 4;
    if (refresh != 4) {
        const s32 value2 = value - 1;
        if (value != 1 && value2 != 1) {
            self->refresh = 0;
            return;
        }
    }
    exe::InputManager_SetContextLevel(exe::InputManager_GetSingleton(0), 4, 1);
    exe::InputManager_SetContextLevel(exe::InputManager_GetSingleton(0), 14, 1);
    self->refresh = 0;
}

// 525720
// to polish: 7 places without a name
void TMPL_ObserverHandleVector_InsertN(ObserverHandleDerived* self, u32, ObserverHandleDerived* observerHandleDerived, u32 arg3, s32 arg4) {
    struct { ObserverHandle part; u8 rest[4]; } observerHandle_{};
    ObserverHandle& observerHandle = observerHandle_.part;
    observerHandle.observerHandleDerived_1C.address = addressOf(self);
    exe::ObserverHandle_Construct(&observerHandle, arg4);
    observerHandle.vtable = kTable_ObserverHandleDerived;
    auto* observerHandleDerived_4 = self->observerHandleDerived_4.get();
    u32 value{};
    if (!observerHandleDerived_4) {
        value = 0u;
    }
    else {
        const u32 value2 = s32(self->observerHandleDerived_C.address - addressOf(observerHandleDerived_4)) / 24;
        value = value2;
    }
    if (arg3 != 0u) {
        s32 value3{};
        if (!observerHandleDerived_4) {
            value3 = 0;
        }
        else {
            const s32 value4 = s32(self->observerHandleDerived_8.address - addressOf(observerHandleDerived_4)) / 24;
            value3 = value4;
        }
        if (u32(s32(maxItems(24)) - value3) < arg3) exe::function_525030();
        s32 value5{};
        if (!observerHandleDerived_4) {
            value5 = 0;
        }
        else {
            const s32 value6 = s32(self->observerHandleDerived_8.address - addressOf(observerHandleDerived_4)) / 24;
            value5 = value6;
        }
        if (value >= u32(value5 + s32(arg3))) {
            auto* observerHandleDerived_8 = self->observerHandleDerived_8.get();
            const u32 value7 = s32(addressOf(observerHandleDerived_8) - addressOf(observerHandleDerived)) / 24;
            if (value7 >= arg3) {
                const s32 value8 = arg3 * 24;
                ObserverHandleDerived* observerHandleDerived2 = pointer<ObserverHandleDerived>(s32(addressOf(observerHandleDerived_8)) - value8);
                self->observerHandleDerived_8.address = addressOf(exe::function_525640(self, observerHandleDerived2, observerHandleDerived_8, observerHandleDerived_8));
                exe::function_524E60(observerHandleDerived, observerHandleDerived2, observerHandleDerived_8);
                exe::TMPL_ObserverHandle_FillRange(observerHandleDerived, advance(observerHandleDerived, value8), &observerHandle);
            }
            else {
                const s32 value9 = arg3 * 24;
                exe::function_525640(self, observerHandleDerived, observerHandleDerived_8, advance(observerHandleDerived, value9));
                auto* observerHandleDerived_82 = self->observerHandleDerived_8.get();
                const s32 value10 = s32(addressOf(observerHandleDerived_82) - addressOf(observerHandleDerived)) / 24;
                exe::function_524FF0(self, observerHandleDerived_82, s32(arg3) - value10, &observerHandle);
                self->observerHandleDerived_8.address = addressOf(advance(self->observerHandleDerived_8.get(), value9));
                exe::TMPL_ObserverHandle_FillRange(observerHandleDerived, s32(self->observerHandleDerived_8.address) - value9, &observerHandle);
            }
        }
        else {
            const s32 value11 = value >> 1;
            auto* bad_alloc_std = u32(s32(maxItems(24)) - value11) >= value ? pointer<Bad_alloc_std>(s32(value) + value11) : nullptr;
            s32 value12{};
            if (!observerHandleDerived_4) {
                value12 = 0;
            }
            else {
                const s32 value13 = s32(self->observerHandleDerived_8.address - addressOf(observerHandleDerived_4)) / 24;
                value12 = value13;
            }
            if (addressOf(bad_alloc_std) < u32(value12 + s32(arg3))) {
                bad_alloc_std = pointer<Bad_alloc_std>(exe::function_521760(self) + s32(arg3));
            }
            auto* result = exe::function_521AA0(bad_alloc_std);
            auto* observerHandleDerived_42 = self->observerHandleDerived_4.get();
            observerHandle.field_18 = 0;
            auto* result2 = exe::function_524FF0(self, exe::TMPL_ObserverHandle_UninitCopy(observerHandleDerived_42, observerHandleDerived, result, self, result, at<s32>(&observerHandle, 24)), arg3, &observerHandle);
            auto* observerHandleDerived_83 = self->observerHandleDerived_8.get();
            observerHandle.field_18 = 0;
            exe::TMPL_ObserverHandle_UninitCopy(observerHandleDerived, observerHandleDerived_83, result2, self, result2, at<s32>(&observerHandle, 24));
            auto* observerHandleDerived_43 = self->observerHandleDerived_4.get();
            s32 value14{};
            if (!observerHandleDerived_43) {
                value14 = 0;
            }
            else {
                const s32 value15 = s32(self->observerHandleDerived_8.address - addressOf(observerHandleDerived_43)) / 24;
                value14 = value15;
            }
            const s32 value16 = s32(arg3) + value14;
            if (observerHandleDerived_43) {
                exe::TMPL_ObserverHandle_DestroyRange(observerHandleDerived_43, self->observerHandleDerived_8);
                exe::free(self->observerHandleDerived_4);
            }
            self->observerHandleDerived_C.address = addressOf(advance(result, s32(addressOf(bad_alloc_std)) * 24));
            self->observerHandleDerived_8.address = addressOf(advance(result, value16 * 24));
            self->observerHandleDerived_4.address = addressOf(result);
        }
    }
    exe::ObserverLink_DestroyBase(&observerHandle);
}

// 525A10
UnitPickSelection* UnitPickSelection_Construct(UnitPickSelection* self) {
    auto* object = &self->field_4;
    object->field_4.address = 0;
    object->field_8.address = 0;
    object->field_C = 0;
    self->field_0 = 0;
    auto* child_8 = object->field_8.get();
    checked::checkIteratorRange(at<u32>(object, 4), addressOf(child_8));
    auto* child_4 = object->field_4.get();
    checked::checkIteratorRange(addressOf(child_4), at<u32>(object, 8));
    Object_2 local{};
    exe::function_524DC0(object, &local, object, child_4, object, child_8);
    self->field_14 = -1;
    return self;
}

// 526180
// to be polished: plain form, because: argument nobody takes at 526276
void enter_526180(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool carry = false, zero = false, less = false;
    push(c, ebp);
    ebp = esp;
    esp &= 0xFFFFFFF8u;
    push(c, 0xFFFFFFFFu);
    push(c, game::exe::fn::eh::BSP_HudUnitPickScreen_RefreshCycleList);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x4Cu;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    esi = ecx + 0xC4;
    push(c, edi);
    edi = memory<u32>(esi + 4);
    eax = 0;
    { const u32 left = edi, right = memory<u32>(esi + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esp + 0x14) = ecx;
    memory<u32>(esp + 0x1C) = eax;
    memory<u32>(esp + 0x18) = eax;
    if (carry || zero) goto at5261C3;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudUnitPickScreen_RefreshCycleList + 0x43);  // LIBCRT_unmatched_00bf6713
at5261C3:
    ebx = esi;
at5261C5:
    ebp = memory<u32>(esi + 8);
    if (memory<u32>(esi + 4) <= ebp) goto at5261D2;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudUnitPickScreen_RefreshCycleList + 0x52);  // LIBCRT_unmatched_00bf6713
at5261D2:
    if (ebx == 0) goto at5261DA;
    if (ebx == esi) goto at5261DF;
at5261DA:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudUnitPickScreen_RefreshCycleList + 0x5F);  // LIBCRT_unmatched_00bf6713
at5261DF:
    if (edi == ebp) goto at526362;
    if (ebx != 0) goto at5261F0;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudUnitPickScreen_RefreshCycleList + 0x70);  // LIBCRT_unmatched_00bf6713
at5261F0:
    if (edi < memory<u32>(ebx + 8)) goto at5261FA;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudUnitPickScreen_RefreshCycleList + 0x7A);  // LIBCRT_unmatched_00bf6713
at5261FA:
    if (memory<u32>(edi + 0x14) == 0) goto at526232;
    if (edi < memory<u32>(ebx + 8)) goto at52620A;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudUnitPickScreen_RefreshCycleList + 0x8A);  // LIBCRT_unmatched_00bf6713
at52620A:
    eax = memory<u32>(game::exe::var::playerObject);
    edx = memory<u32>(edi + 0x14);
    ecx = memory<u32>(eax + 0x54);
    enter(c, esp, game::exe::fn::other::BSP_Recon_FilterUndetectedUnit, game::exe::fn::hud::BSP_HudUnitPickScreen_RefreshCycleList + 0x9A);  // Recon_FilterUndetectedUnit
    if (eax == 0) goto at526232;
    if (edi < memory<u32>(ebx + 8)) goto at526228;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudUnitPickScreen_RefreshCycleList + 0xA8);  // LIBCRT_unmatched_00bf6713
at526228:
    edi += 0x18u;
    memory<u32>(esp + 0x18) += 1;
    goto at5261C5;
at526232:
    if (edi < memory<u32>(ebx + 8)) goto at52623C;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudUnitPickScreen_RefreshCycleList + 0xBC);  // LIBCRT_unmatched_00bf6713
at52623C:
    if (memory<u32>(edi + 0x14) == 0) goto at526294;
    if (edi < memory<u32>(ebx + 8)) goto at52624C;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudUnitPickScreen_RefreshCycleList + 0xCC);  // LIBCRT_unmatched_00bf6713
at52624C:
    eax = memory<u32>(esi + 4);
    { const u32 result = u32(eax); zero = result == 0; }
    ecx = memory<u32>(edi + 0x14);
    if (zero) goto at52626C;
    edx = memory<u32>(esi + 8);
    edx -= eax;
    eax = 0x2AAAAAABu;
    { const int64_t product = int64_t(s32(eax)) * s32(edx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 2);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
at52626C:
    edx = memory<u32>(esp + 0x14);
    edx = memory<u32>(edx + 0xD4);
    push(c, edx);
    edx = memory<u32>(ecx);
    push(c, eax);
    eax = memory<u32>(esp + 0x20);
    push(c, eax);
    eax = memory<u32>(edx + 0x10);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudUnitPickScreen_RefreshCycleList + 0x104);
    push(c, eax);
    push(c, game::exe::var::text::target_cycle_removing_s_from_pos_d_of_d);  // "target cycle: removing %s from pos %d of %d ptr %d"
    enter(c, esp, game::exe::fn::planes::complain, game::exe::fn::hud::BSP_HudUnitPickScreen_RefreshCycleList + 0x10F);
    esp += 0x14u;
    goto at5262CF;
at526294:
    eax = memory<u32>(esi + 4);
    if (eax == 0) goto at5262B1;
    ecx = memory<u32>(esi + 8);
    ecx -= eax;
    eax = 0x2AAAAAABu;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 2);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
at5262B1:
    ecx = memory<u32>(esp + 0x14);
    edx = memory<u32>(ecx + 0xD4);
    push(c, edx);
    push(c, eax);
    eax = memory<u32>(esp + 0x20);
    push(c, eax);
    push(c, game::exe::var::text::target_cycle_removing_DEAD_from_pos_d_of);  // "target cycle: removing DEAD from pos %d of %d ptr %d"
    enter(c, esp, game::exe::fn::planes::complain, game::exe::fn::hud::BSP_HudUnitPickScreen_RefreshCycleList + 0x14C);
    esp += 0x10u;
at5262CF:
    memory<u8>(esp + 0x20) = u8(0);
    ecx = memory<u32>(esp + 0x20);
    push(c, ecx);
    ecx = memory<u32>(esi + 8);
    memory<u8>(esp + 0x28) = u8(0);
    edx = memory<u32>(esp + 0x28);
    eax = memory<u32>(esp + 0x28);
    push(c, edx);
    push(c, eax);
    push(c, edi);
    memory<u32>(esp + 0x3C) = edi;
    push(c, ecx);
    edi += 0x18u;
    push(c, edi);
    enter(c, esp, game::exe::fn::other::TMPL_ObserverHandle_CopyRange_00524000, game::exe::fn::hud::BSP_HudUnitPickScreen_RefreshCycleList + 0x17A);  // TMPL_ObserverHandle_CopyRange_00524000
    ebp = memory<u32>(esi + 8);
    edi = ebp - 0x18;
    esp += 0x18u;
    if (edi == ebp) goto at526318;
at526307:
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    push(c, 0);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudUnitPickScreen_RefreshCycleList + 0x191);
    edi += 0x18u;
    if (edi != ebp) goto at526307;
at526318:
    memory<u32>(esi + 8) += u32(-24);
    ecx = memory<u32>(esp + 0x14);
    eax = memory<u32>(ecx + 0xD4);
    edx = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = edx, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    edi = memory<u32>(esp + 0x2C);
    if (less || zero) goto at52633D;
    eax += 0xFFFFFFFFu;
    memory<u32>(ecx + 0xD4) = eax;
    goto at526349;
at52633D:
    if (!zero) goto at526349;
    memory<u32>(ecx + 0xD4) = 0xFFFFFFFFu;
at526349:
    ecx = memory<u32>(ecx + 0xD4);
    push(c, ecx);
    push(c, game::exe::var::text::new_ptr_d);  // "             new ptr %d"
    enter(c, esp, game::exe::fn::planes::complain, game::exe::fn::hud::BSP_HudUnitPickScreen_RefreshCycleList + 0x1DA);
    esp += 8;
    goto at5261C5;
at526362:
    ecx = memory<u32>(game::exe::var::playerObject);
    edx = memory<u32>(ecx);
    ebx = memory<u32>(game::exe::var::theGame);
    eax = memory<u32>(edx + 0x5C);
    push(c, 5);
    ebx += 0x19B8u;
    edi = ecx;
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudUnitPickScreen_RefreshCycleList + 0x1FF);
    if (u8(eax) != 0) goto at52638E;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x18u);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudUnitPickScreen_RefreshCycleList + 0x20E);
at52638E:
    ebp = 0;
    memory<u32>(esp + 0x34) = ebp;
    memory<u32>(esp + 0x38) = ebp;
    memory<u32>(esp + 0x3C) = ebp;
    edi = memory<u32>(ebx + 4);
    { const u32 left = edi, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x64) = ebp;
    memory<u32>(esp + 0x18) = edi;
    if (zero) goto at526707;
at5263B0:
    ebx = memory<u32>(edi + 8);
    ecx = memory<u32>(esp + 0x14);
    push(c, ebx);
    enter(c, esp, game::exe::fn::hud::BSP_HudUnitPick_IsCommandCandidate, game::exe::fn::hud::BSP_HudUnitPickScreen_RefreshCycleList + 0x23D);  // HudUnitPick_IsCommandCandidate
    if (u8(eax) == 0) goto at526457;
    edi = 0;
    ebp = 0;
at5263C9:
    eax = memory<u32>(esi + 4);
    if (eax == 0) goto at526426;
    ecx = memory<u32>(esi + 8);
    ecx -= eax;
    eax = 0x2AAAAAABu;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 2);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (edi >= eax) goto at526426;
    eax = memory<u32>(esi + 4);
    if (eax == 0) goto at52640B;
    ecx = memory<u32>(esi + 8);
    ecx -= eax;
    eax = 0x2AAAAAABu;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 2);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (edi < eax) goto at526410;
at52640B:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudUnitPickScreen_RefreshCycleList + 0x290);  // LIBCRT_unmatched_00bf6713
at526410:
    ecx = memory<u32>(esi + 4);
    setLow(eax, (memory<u32>(ecx + ebp + 0x14) == ebx) ? 1 : 0);
    edi += 1;
    ebp += 0x18u;
    if (u8(eax) == 0) goto at5263C9;
    goto at526451;
at526426:
    push(c, ebx);
    ecx = esp + 0x2C;
    enter(c, esp, game::exe::fn::other::BSP_UnitDistanceRecord_Set, game::exe::fn::hud::BSP_HudUnitPickScreen_RefreshCycleList + 0x2B0);  // UnitDistanceRecord_Set
    push(c, eax);
    ecx = esp + 0x34;
    enter(c, esp, game::exe::fn::other::fn_525D90, game::exe::fn::hud::BSP_HudUnitPickScreen_RefreshCycleList + 0x2BA);
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx + 0x10);
    ecx = ebx;
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudUnitPickScreen_RefreshCycleList + 0x2C3);
    push(c, eax);
    push(c, game::exe::var::text::target_cycle_adding_s);  // "target cycle: adding %s"
    enter(c, esp, game::exe::fn::planes::complain, game::exe::fn::hud::BSP_HudUnitPickScreen_RefreshCycleList + 0x2CE);
    esp += 8;
at526451:
    edi = memory<u32>(esp + 0x18);
    ebp = 0;
at526457:
    edi = memory<u32>(edi + 4);
    { const u32 left = edi, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x18) = edi;
    if (!zero) goto at5263B0;
    eax = memory<u32>(esp + 0x34);
    if (eax == ebp) goto at526707;
    ecx = memory<u32>(esp + 0x38);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 3)); ecx = result; zero = result == 0; }
    if (zero) goto at5266FE;
    edx = memory<u32>(esp + 0x14);
    edi = memory<u32>(edx + 0xD4);
    if (s32(edi) < s32(ebp)) goto at5264C0;
    eax = memory<u32>(esi + 4);
    if (eax == ebp) goto at5264B0;
    ecx = memory<u32>(esi + 8);
    ecx -= eax;
    eax = 0x2AAAAAABu;
    { const int64_t product = int64_t(s32(eax)) * s32(ecx); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 2);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    if (edi < eax) goto at5264B5;
at5264B0:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudUnitPickScreen_RefreshCycleList + 0x335);  // LIBCRT_unmatched_00bf6713
at5264B5:
    ecx = memory<u32>(esi + 4);
    eax = edi + edi * 2;
    eax = ecx + eax * 8;
    goto at5264EE;
at5264C0:
    memory<u32>(esp + 0x44) = ebp;
    memory<u32>(esp + 0x48) = ebp;
    memory<u32>(esp + 0x4C) = ebp;
    memory<u32>(esp + 0x54) = ebp;
    memory<u8>(esp + 0x50) = u8(1);
    memory<u8>(esp + 0x64) = u8(0);
    memory<u32>(esp + 0x40) = game::exe::vtable::EntityWatcherB;
    eax = esp + 0x40;
    memory<u32>(esp + 0x1C) = 1;
at5264EE:
    { const u8 result = u8(memory<u8>(esp + 0x1C) & 1); zero = result == 0; }
    edx = memory<u32>(eax + 0x14);
    memory<u32>(esp + 0x24) = edx;
    if (zero) goto at526505;
    ecx = esp + 0x40;
    enter(c, esp, game::exe::fn::mission::endLink, game::exe::fn::hud::BSP_HudUnitPickScreen_RefreshCycleList + 0x385);  // ObserverLink_DestroyBase
at526505:
    edi = memory<u32>(esi + 4);
    if (edi <= memory<u32>(esi + 8)) goto at526512;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudUnitPickScreen_RefreshCycleList + 0x392);  // LIBCRT_unmatched_00bf6713
at526512:
    ebx = memory<u32>(esi + 8);
    if (memory<u32>(esi + 4) <= ebx) goto at526520;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudUnitPickScreen_RefreshCycleList + 0x39F);  // LIBCRT_unmatched_00bf6713
at526520:
    if (esi == esi) goto at526529;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudUnitPickScreen_RefreshCycleList + 0x3A9);  // LIBCRT_unmatched_00bf6713
at526529:
    if (edi == ebx) goto at52655D;
    if (edi < memory<u32>(esi + 8)) goto at526537;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudUnitPickScreen_RefreshCycleList + 0x3B7);  // LIBCRT_unmatched_00bf6713
at526537:
    eax = memory<u32>(edi + 0x14);
    push(c, eax);
    ecx = esp + 0x2C;
    enter(c, esp, game::exe::fn::other::BSP_UnitDistanceRecord_Set, game::exe::fn::hud::BSP_HudUnitPickScreen_RefreshCycleList + 0x3C4);  // UnitDistanceRecord_Set
    push(c, eax);
    ecx = esp + 0x34;
    enter(c, esp, game::exe::fn::other::fn_525D90, game::exe::fn::hud::BSP_HudUnitPickScreen_RefreshCycleList + 0x3CE);
    if (edi < memory<u32>(esi + 8)) goto at526558;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudUnitPickScreen_RefreshCycleList + 0x3D8);  // LIBCRT_unmatched_00bf6713
at526558:
    edi += 0x18u;
    goto at526520;
at52655D:
    edi = memory<u32>(esp + 0x14);
    memory<u32>(edi + 0xC0) = ebp;
    ebx = memory<u32>(edi + 0xCC);
    edi += 0xC4u;
    if (memory<u32>(edi + 4) <= ebx) goto at52657D;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudUnitPickScreen_RefreshCycleList + 0x3FD);  // LIBCRT_unmatched_00bf6713
at52657D:
    ebp = memory<u32>(edi + 4);
    if (ebp <= memory<u32>(edi + 8)) goto at52658A;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudUnitPickScreen_RefreshCycleList + 0x40A);  // LIBCRT_unmatched_00bf6713
at52658A:
    push(c, ebx);
    push(c, edi);
    push(c, ebp);
    push(c, edi);
    eax = esp + 0x38;
    push(c, eax);
    ecx = edi;
    enter(c, esp, game::exe::fn::menu::fn_524DC0, game::exe::fn::hud::BSP_HudUnitPickScreen_RefreshCycleList + 0x41A);
    eax = memory<u32>(esp + 0x14);
    memory<u32>(eax + 0xD4) = 0xFFFFFFFFu;
    ecx = memory<u32>(game::exe::var::playerObject);
    memory<u32>(eax + 0xC0) = ecx;
    eax = memory<u32>(esp + 0x38);
    ecx = memory<u32>(esp + 0x34);
    { const u32 left = ecx, right = eax, result = u32(left - right); carry = left < right; zero = result == 0; }
    edi = eax;
    if (carry || zero) goto at5265CF;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudUnitPickScreen_RefreshCycleList + 0x447);  // LIBCRT_unmatched_00bf6713
    eax = memory<u32>(esp + 0x38);
    ecx = memory<u32>(esp + 0x34);
at5265CF:
    { const u32 left = ecx, right = eax, result = u32(left - right); carry = left < right; zero = result == 0; }
    ebx = ecx;
    if (carry || zero) goto at5265DA;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudUnitPickScreen_RefreshCycleList + 0x45A);  // LIBCRT_unmatched_00bf6713
at5265DA:
    edx = edi;
    edx -= ebx;
    edx = u32(s32(edx) >> 3);
    push(c, edx);
    edx = edi;
    ecx = ebx;
    enter(c, esp, game::exe::fn::other::TMPL_PtrFloat_IntroSortLoop_00524e90, game::exe::fn::hud::BSP_HudUnitPickScreen_RefreshCycleList + 0x46B);  // TMPL_PtrFloat_IntroSortLoop_00524e90
    ecx = memory<u32>(esp + 0x38);
    eax = memory<u32>(esp + 0x34);
    ebp = 0;
    edi = 0;
    ebx = game::exe::vtable::EntityWatcher;
    esp = esp;
at526600:
    if (eax == ebp) goto at526707;
    ecx -= eax;
    ecx = u32(s32(ecx) >> 3);
    if (edi >= ecx) goto at5266FE;
    eax = memory<u32>(eax + edi * 8);
    memory<u32>(esp + 0x44) = ebp;
    memory<u32>(esp + 0x48) = ebp;
    memory<u32>(esp + 0x4C) = ebp;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x64) = u8(2);
    memory<u32>(esp + 0x40) = ebx;
    memory<u32>(esp + 0x54) = eax;
    memory<u8>(esp + 0x50) = u8(1);
    if (zero) goto at526645;
    edx = esp + 0x40;
    ecx = eax;
    enter(c, esp, game::exe::fn::entity::watch, game::exe::fn::hud::BSP_HudUnitPickScreen_RefreshCycleList + 0x4C5);  // Observer_RegisterPair
at526645:
    memory<u32>(esp + 0x40) = game::exe::vtable::EntityWatcherB;
    eax = esp + 0x40;
    push(c, eax);
    ecx = esi;
    memory<u8>(esp + 0x68) = u8(3);
    enter(c, esp, game::exe::fn::other::fn_525ED0, game::exe::fn::hud::BSP_HudUnitPickScreen_RefreshCycleList + 0x4DE);
    memory<u32>(esp + 0x40) = ebx;
    ecx = memory<u32>(esp + 0x54);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x64) = u8(4);
    if (zero) goto at526678;
    edx = esp + 0x40;
    enter(c, esp, game::exe::fn::entity::watchEnds, game::exe::fn::hud::BSP_HudUnitPickScreen_RefreshCycleList + 0x4F8);  // Observer_UnregisterPair
at526678:
    ecx = esp + 0x40;
    memory<u8>(esp + 0x64) = u8(0);
    enter(c, esp, game::exe::fn::observer::end, game::exe::fn::hud::BSP_HudUnitPickScreen_RefreshCycleList + 0x506);  // CallbackOwner_Destroy
    eax = memory<u32>(esp + 0x34);
    if (eax == ebp) goto at52669D;
    ecx = memory<u32>(esp + 0x38);
    edx = ecx;
    edx -= eax;
    edx = u32(s32(edx) >> 3);
    if (edi < edx) goto at5266AA;
at52669D:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudUnitPickScreen_RefreshCycleList + 0x522);  // LIBCRT_unmatched_00bf6713
    ecx = memory<u32>(esp + 0x38);
    eax = memory<u32>(esp + 0x34);
at5266AA:
    edx = memory<u32>(esp + 0x24);
    if (memory<u32>(eax + edi * 8) != edx) goto at5266F6;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    edx = memory<u32>(esp + 0x14);
    memory<u32>(edx + 0xD4) = edi;
    if (zero) goto at5266CA;
    ecx -= eax;
    ecx = u32(s32(ecx) >> 3);
    if (edi < ecx) goto at5266D3;
at5266CA:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudUnitPickScreen_RefreshCycleList + 0x54F);  // LIBCRT_unmatched_00bf6713
    eax = memory<u32>(esp + 0x34);
at5266D3:
    eax = memory<u32>(eax + edi * 8);
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x10);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudUnitPickScreen_RefreshCycleList + 0x55F);
    push(c, eax);
    push(c, edi);
    push(c, game::exe::var::text::target_cycle_new_pointer_is_d_for_s);  // "target cycle: new pointer is %d for %s"
    enter(c, esp, game::exe::fn::planes::complain, game::exe::fn::hud::BSP_HudUnitPickScreen_RefreshCycleList + 0x56B);
    ecx = memory<u32>(esp + 0x44);
    eax = memory<u32>(esp + 0x40);
    esp += 0xCu;
at5266F6:
    edi += 1;
    goto at526600;
at5266FE:
    push(c, eax);
    enter(c, esp, game::exe::fn::ship::deleteSlot, game::exe::fn::hud::BSP_HudUnitPickScreen_RefreshCycleList + 0x584);  // _free
    esp += 4;
at526707:
    ecx = memory<u32>(esp + 0x5C);
    edi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
}

// 526A40
// to polish: block left with break, long
EntityPose* HudUnitPickScreen_PickUnit(HudUnitPickScreen* self, EntityPose* entityPose, u8* to, float x3) {
    self->entityPose_50.address = 0;
    *to = 0;
    if (1.0f > x3) {
        auto* singleton = exe::GlobalConfig_GetSingleton(self);
        float x_5C = singleton->field_5C;
        if (0.1f > x_5C) x_5C = 0.1f;
        x3 = exe::Math_InterpolateClamped(1.0f, 1.0f, 0, 1.0f / x_5C, x3) * x3;
    }
    Vec3 place{};
    struct { Object_18 part; u8 rest[8]; } local_{};
    Object_18& local = local_.part;
    struct { HitRecord part; u8 rest[24]; } hitRecord_{};
    HitRecord& hitRecord = hitRecord_.part;
    EntityPose* unit2{};
    do {
        if (g_E188A8->field_19C4 == 0) {
            EntityPose* controlledVehicle{};
            u32 value{};
            do {
                controlledVehicle = exe::Game_GetControlledVehicle();
                if (controlledVehicle && callVirtual<bool>(controlledVehicle, 23, {15})) {
                    const s32 value_1B4 = controlledVehicle->field_1B4;
                    if (value_1B4 == 8 || exe::PartySlot_IsAiHeld(value_1B4)) {
                        value = 0x1000000u;
                        break;
                    }
                }
                value = 0u;
            } while (false);
            self->field_54 = kText_none;
            exe::HitRecord_Reset(&hitRecord);
            auto* transform_19FC = g_E188A8->transform_19FC.get();
            if (!(transform_19FC->flags & 2)) exe::Transform_RefreshWorldMatrix(transform_19FC);
            local.field_0 = transform_19FC->field_120;
            local.field_4 = transform_19FC->field_124;
            local.field_8 = transform_19FC->field_128;
            auto* transform_19FC2 = g_E188A8->transform_19FC.get();
            if (!(transform_19FC2->flags & 2)) exe::Transform_RefreshWorldMatrix(transform_19FC2);
            bool leave{};
            do {
                const float x = local.field_4 + transform_19FC2->field_114 * 1e+04f;
                const float x2 = local.field_8 + 1e+04f * transform_19FC2->field_118;
                local.field_10 = transform_19FC2->field_110 * 1e+04f + local.field_0;
                local.field_14 = x;
                local.field_18 = x2;
                leave = false;
                if (exe::SpatialIndex_QuerySegmentExcluding(&local, &local.field_10, &hitRecord, controlledVehicle, 0) && value >> 24 == 0u) {
                    unit2 = hitRecord.unit.get();
                    if (unit2) {
                        auto* element = hitRecord.element.get();
                        if (callVirtual<bool>(unit2, 23, {6})) {
                            const s32 value_4 = element->field_4;
                            if (value_4 != 9) {
                                if (value_4 == 8) {
                                    self->field_54 = kText_ingame_sections_magazine;
                                }
                                else if (value_4 == 7) {
                                    self->field_54 = kText_Stearring;
                                }
                                else if (value_4 == 5) {
                                    self->field_54 = kText_ingame_sections_engine;
                                }
                                else if (value_4 == 6) {
                                    self->field_54 = kText_ingame_sections_fuel;
                                }
                                else {
                                    self->field_54 = kText_none;
                                }
                                auto* child_24 = element->field_24.get();
                                self->field_64 = child_24->x;
                                self->field_68 = child_24->y;
                                self->field_6C = child_24->z;
                                auto* child_20 = element->field_20.get();
                                self->field_58 = child_20->x;
                                self->field_5C = child_20->y;
                                self->field_60 = child_20->z;
                                if (unit2->worldValid == 0) exe::EntityPose_RefreshWorld(unit2, child_20);
                                exe::Matrix_Copy4x4X87(&self->field_70, &unit2->world);
                            }
                        }
                        if (!callVirtual<bool>(unit2, 23, {6}) && !callVirtual<bool>(unit2, 23, {15}) && !callVirtual<bool>(unit2, 23, {69}) && !callVirtual<bool>(unit2, 23, {70}) && !callVirtual<bool>(unit2, 23, {27}) && !callVirtual<bool>(unit2, 23, {53})) {
                            if (!callVirtual<bool>(unit2, 23, {30})) {
                                unit2 = nullptr;
                                break;
                            }
                            self->entityPose_50.address = addressOf(unit2);
                            unit2 = exe::EntityAncestor(unit2, 1);
                        }
                        if (unit2) {
                            *to = 1;
                            leave = true;
                        }
                    }
                }
                else {
                    unit2 = nullptr;
                }
            } while (false);
            if (!leave) {
                auto* object_21 = g_E188A8.get();
                const s32 value2 = object_21->field_1FE4 != 0 ? 2 : object_21->field_6AC;
                auto* singleton2 = exe::GlobalConfig_GetSingleton(0);
                checked::checkIndex<4>(advance(singleton2, 0x3C), value2);
                auto* child_1974 = g_E188A8->field_1974.get();
                const float x4 = singleton2->field_40.get()[value2] * 0.03f / x3;
                float x5 = x4 * x4;
                EntityPose* entityPose_0{};
                s32 result{};
                float screenCentreDistanceSq{};
                s32 value3{};
                EntityPose* entityPose_8{};
                Object_21* object_212{};
                Vec3* result2{};
                while (child_1974) {
                    do {
                        entityPose_8 = child_1974->entityPose_8.get();
                        if (entityPose_8 && callVirtual<bool>(entityPose_8, 23, {1})) {
                            if (callVirtual<bool>(entityPose_8, 23, {24})) {
                                entityPose_0 = entityPose_8;
                                break;
                            }
                        }
                        else {
                            entityPose_8 = nullptr;
                        }
                        entityPose_0 = entityPose_8;
                        entityPose_8 = nullptr;
                    } while (false);
                    if (entityPose_8) entityPose_0 = entityPose_8->field_3D0.entityPose_0.get();
                    auto* object = &entityPose_8->field_3D0;
                    s32 value4 = 0;
                    while (entityPose_0) {
                        do {
                            object_212 = g_E188A8.get();
                            value3 = exe::SzurkeNyil_ContainsUnit(object_212->szurkeNyil_21A4[object_212->field_18EC], entityPose_0);
                            if (entityPose_0 != entityPose && entityPose_0->field_5D == 0) {
                                result2 = callVirtual<Vec3*>(entityPose_0, 23, {5});
                                if (u8(addressOf(result2)) != 0) {
                                    if (u8(value3) == 0) {
                                        if (callVirtual<bool>(entityPose_0, 23, {26})) break;
                                        result2 = callVirtual<Vec3*>(entityPose_0, 23, {25});
                                        if (u8(addressOf(result2)) != 0) break;
                                    }
                                    if (value >> 24 == 0u) {
                                        if (entityPose_0->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_0, result2);
                                        place.x = entityPose_0->field_FC.field_0;
                                        place.y = entityPose_0->field_100;
                                        place.z = entityPose_0->field_104;
                                    }
                                    else {
                                        if (controlledVehicle->worldValid == 0) exe::EntityPose_RefreshWorld(controlledVehicle, result2);
                                        result = callVirtual<s32>(controlledVehicle, 13, {&local.field_1C});
                                        exe::GunBot_InterceptSolution(&controlledVehicle->field_FC, entityPose_0, controlledVehicle->field_498, result, &place, &local.field_C);
                                    }
                                    screenCentreDistanceSq = exe::HudUnitPickScreen_ScreenCentreDistanceSq(&place);
                                    if (x5 > screenCentreDistanceSq) {
                                        unit2 = entityPose_0;
                                        x5 = screenCentreDistanceSq;
                                    }
                                }
                            }
                        } while (false);
                        object = advance(object, 4);
                        ++value4;
                        if (!entityPose_8 || value4 >= entityPose_8->field_3CC || u32(value4) > 4u) break;
                        entityPose_0 = object->entityPose_0.get();
                    }
                    child_1974 = child_1974->field_4.get();
                }
                auto* child_19BC = g_E188A8->field_19BC.get();
                float screenCentreDistanceSq2{};
                EntityPose* entityPose_02{};
                s32 result3{};
                s32 value5{};
                EntityPose* entityPose_82{};
                Object_21* object_213{};
                Vec3* result4{};
                while (child_19BC) {
                    do {
                        entityPose_82 = child_19BC->entityPose_8.get();
                        if (entityPose_82 && callVirtual<bool>(entityPose_82, 23, {1})) {
                            if (callVirtual<bool>(entityPose_82, 23, {24})) {
                                entityPose_02 = entityPose_82;
                                break;
                            }
                        }
                        else {
                            entityPose_82 = nullptr;
                        }
                        entityPose_02 = entityPose_82;
                        entityPose_82 = nullptr;
                    } while (false);
                    if (entityPose_82) entityPose_02 = entityPose_82->field_3D0.entityPose_0.get();
                    auto* object2 = &entityPose_82->field_3D0;
                    s32 value6 = 0;
                    while (entityPose_02) {
                        do {
                            object_213 = g_E188A8.get();
                            value5 = exe::SzurkeNyil_ContainsUnit(object_213->szurkeNyil_21A4[object_213->field_18EC], entityPose_02);
                            if (entityPose_02 != entityPose && entityPose_02->field_5D == 0) {
                                result4 = callVirtual<Vec3*>(entityPose_02, 23, {5});
                                if (u8(addressOf(result4)) != 0) {
                                    if (u8(value5) == 0) {
                                        if (callVirtual<bool>(entityPose_02, 23, {26})) break;
                                        result4 = callVirtual<Vec3*>(entityPose_02, 23, {25});
                                        if (u8(addressOf(result4)) != 0) break;
                                    }
                                    if (value >> 24 == 0u) {
                                        if (entityPose_02->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_02, result4);
                                        place.x = entityPose_02->field_FC.field_0;
                                        place.y = entityPose_02->field_100;
                                        place.z = entityPose_02->field_104;
                                    }
                                    else {
                                        if (controlledVehicle->worldValid == 0) exe::EntityPose_RefreshWorld(controlledVehicle, result4);
                                        result3 = callVirtual<s32>(controlledVehicle, 13, {&local.field_1C});
                                        exe::GunBot_InterceptSolution(&controlledVehicle->field_FC, entityPose_02, controlledVehicle->field_498, result3, &place, &local.field_C);
                                    }
                                    screenCentreDistanceSq2 = exe::HudUnitPickScreen_ScreenCentreDistanceSq(&place);
                                    if (x5 > screenCentreDistanceSq2) {
                                        unit2 = entityPose_02;
                                        x5 = screenCentreDistanceSq2;
                                    }
                                }
                            }
                        } while (false);
                        object2 = advance(object2, 4);
                        ++value6;
                        if (!entityPose_82 || value6 >= entityPose_82->field_3CC || u32(value6) > 4u) break;
                        entityPose_02 = object2->entityPose_0.get();
                    }
                    child_19BC = child_19BC->field_4.get();
                }
                if (!unit2) {
                    exe::HitRecord_Destroy(&hitRecord);
                    break;
                }
            }
            auto* unit3 = hitRecord.unit.get();
            if (unit3 && unit2 != unit3 && callVirtual<bool>(unit3, 23, {68}) && !exe::HudUnitPick_UnitInLineOfSight(unit2)) {
                unit2 = nullptr;
                exe::HitRecord_Destroy(&hitRecord);
            }
            else {
                exe::HitRecord_Destroy(&hitRecord);
            }
        }
        else {
            unit2 = exe::HudMapScreen_PickNearestUnit(g_E198C4->hudMapScreen_54, 0);
        }
    } while (false);
    if (unit2 && (unit2->field_5C == 0 || unit2->field_5D != 0 || unit2->field_60 != 0 || unit2->field_5E != 0)) return nullptr;
    return unit2;
}

// 527C30
s32 ControlLayoutWidgetListener_Current18(Object_27* object, s32 arg2) {
    const s32 result = callVirtual<s32>(object, 23);
    if (result != 3) return result;
    const float x = u8(arg2) == 0 ? 1.0f : 0.5f;
    const s32 result2 = callVirtual<s32>(object, 19, {x});
    return result2;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::fn_524DC0), "auto_menu", "function_524DC0", GAME_MEMBER(function_524DC0)},
    {EXE_ROW(fn::other::TMPL_PtrFloat_IntroSortLoop_00524e90), "auto_menu", "TMPL_PtrFloat_IntroSortLoop", GAME_REGISTERS(TMPL_PtrFloat_IntroSortLoop)},
    {EXE_ROW(fn::menu::fn_524FF0), "auto_menu", "function_524FF0", GAME_MEMBER(function_524FF0)},
    {EXE_ROW(fn::menu::fn_525030), "auto_menu", "function_525030", GAME_STDCALL(function_525030)},
    {EXE_ROW(fn::menu::fn_525170), "auto_menu", "function_525170", GAME_MEMBER(function_525170)},
    {EXE_ROW(fn::unitPick::push), "auto_menu", "HudUnitPickScreen_ResetSelection", GAME_MEMBER(HudUnitPickScreen_ResetSelection)},
    {EXE_ROW(fn::menu::TMPL_ObserverHandleVector_InsertN), "auto_menu", "TMPL_ObserverHandleVector_InsertN", GAME_MEMBER(TMPL_ObserverHandleVector_InsertN)},
    {EXE_ROW(fn::menu::UnitPickSelection_Construct), "auto_menu", "UnitPickSelection_Construct", GAME_MEMBER(UnitPickSelection_Construct)},
    {s32(game::exe::fn::hud::BSP_HudUnitPickScreen_RefreshCycleList), "auto_menu", "HudUnitPickScreen_RefreshCycleList", enter_526180},
    {EXE_ROW(fn::hud::BSP_HudUnitPickScreen_PickUnit), "auto_menu", "HudUnitPickScreen_PickUnit", GAME_MEMBER(HudUnitPickScreen_PickUnit)},
    {EXE_ROW(fn::menu::ControlLayoutWidgetListener_Current18), "auto_menu", "ControlLayoutWidgetListener_Current18", GAME_STDCALL(ControlLayoutWidgetListener_Current18)},
};
extern "C" const x32::Fn k3a_00524DC0 = GAME_MEMBER(function_524DC0); extern "C" void k3_00524DC0(x32::Cpu& c) { k3a_00524DC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00524E90 = GAME_REGISTERS(TMPL_PtrFloat_IntroSortLoop); extern "C" void k3_00524E90(x32::Cpu& c) { k3a_00524E90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00524FF0 = GAME_MEMBER(function_524FF0); extern "C" void k3_00524FF0(x32::Cpu& c) { k3a_00524FF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00525030 = GAME_STDCALL(function_525030); extern "C" void k3_00525030(x32::Cpu& c) { k3a_00525030(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00525170 = GAME_MEMBER(function_525170); extern "C" void k3_00525170(x32::Cpu& c) { k3a_00525170(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005251C0 = GAME_MEMBER(HudUnitPickScreen_ResetSelection); extern "C" void k3_005251C0(x32::Cpu& c) { k3a_005251C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00526180 = &::game::xmenu524dc0e::enter_526180; extern "C" void k3_00526180(x32::Cpu& c) { k3a_00526180(c); }   // K3 direct target (batch 6: adapter of this module)
