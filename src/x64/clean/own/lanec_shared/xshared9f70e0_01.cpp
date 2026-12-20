// xshared9f70e0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "../auto/checked_iterators.h"
#include "xshared9f70e0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xshared9f70e0 {
namespace {
// 9F70E0
bool function_9F70E0() {
    return true;
}

// 9F70F0
SquadronAutoTarget* function_9F70F0(SquadronAutoTarget* self, u32 arg1) {
    self->vtable00 = kTable_CG;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 9F7110
SquadronAutoTarget* CG_SquadronFilter_ScalarDeletingDestructor_9F7110(SquadronAutoTarget* self, u32 arg1) {
    self->vtable00 = kTable_CG;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 9F7130
SquadronAutoTarget* CG_SquadronFilter_ScalarDeletingDestructor_9F7130(SquadronAutoTarget* self, u32 arg1) {
    self->vtable00 = kTable_CG;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 9F7270
bool AutoTargetFilterC_Slot4False() {
    return false;
}

// 9F7280
AutoTargetFilterC* CG_SquadronFilter_ScalarDeletingDestructor_9F7280(AutoTargetFilterC* self, u32 arg1) {
    self->field_0 = kTable_CG;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 9F9ED0
void PilotBot_CommandPitchToPoint_Provisional(PilotBot* self, float x1, float x2) {
    float x = 1.5707964f - float(std::atan2(double(x2), double(x1)));
    if (0.0f > x) x += 6.2831855f;
    if (x > 3.1415927f) x -= 6.2831855f;
    auto* child_0 = self->field_0.get();
    float x_1E4 = child_0->field_8->field_1E4;
    if (x_1E4 > x) x_1E4 = x;
    auto* child_18 = child_0->field_18.get();
    child_18->field_2BC = x_1E4;
    child_18->field_2D0 = 2;
}

// 9FB670
void BotApproachTargetRef_OnVehicleDestroyed(PilotBot* self, Object_7* object) {
    auto* result = callVirtual<Observer*>(object, 1);
    if (result == self->observer_14.get()) {
        self->observer_14.address = 0;
        exe::Observer_UnregisterPair(result, self);
    }
}

// 9FE270
// to polish: long
float Ai_BulletTypeAccuracyForTarget(Ai* self, TargetState* targetState, VehicleClass* vehicleClass) {
    const s32 value_8 = targetState->field_8;
    const s32 result = callVirtual<s32>(vehicleClass, 7);
    const s32 value = value_8 - 2;
    Object_12* activeModeTuning{};
    Object_12* activeModeTuning2{};
    Object_12* activeModeTuning3{};
    switch (value) {
    case 0: case 1: {
        if (callVirtual<bool>(vehicleClass, 6 /* IsKindOf */, {15})) {
            auto* activeModeTuning4 = exe::Ai_ActiveModeTuning();
            return activeModeTuning4->field_110;
        }
        if (!callVirtual<bool>(vehicleClass, 6 /* IsKindOf */, {6})) {
            auto* activeModeTuning5 = exe::Ai_ActiveModeTuning();
            return activeModeTuning5->field_11C;
        }
        if (!exe::VehicleClass_IsTorpedoBoatOrSmallLandingShip(vehicleClass)) {
            auto* activeModeTuning6 = exe::Ai_ActiveModeTuning();
            return activeModeTuning6->field_118;
        }
        auto* activeModeTuning7 = exe::Ai_ActiveModeTuning();
        return activeModeTuning7->field_114;
    }
    case 3: case 4: case 5: {
        if (!callVirtual<bool>(vehicleClass, 6 /* IsKindOf */, {15})) {
            if (!callVirtual<bool>(vehicleClass, 6 /* IsKindOf */, {6})) {
                activeModeTuning2 = exe::Ai_ActiveModeTuning();
                return activeModeTuning2->field_12C;
            }
            if (!exe::VehicleClass_IsTorpedoBoatOrSmallLandingShip(vehicleClass)) {
                activeModeTuning3 = exe::Ai_ActiveModeTuning();
                return activeModeTuning3->field_128;
            }
            activeModeTuning = exe::Ai_ActiveModeTuning();
            return activeModeTuning->field_124;
        }
        break;
    }
    case 7: {
        if (callVirtual<bool>(vehicleClass, 6 /* IsKindOf */, {15})) {
            auto* activeModeTuning8 = exe::Ai_ActiveModeTuning();
            return activeModeTuning8->field_130;
        }
        if (!callVirtual<bool>(vehicleClass, 6 /* IsKindOf */, {6})) {
            auto* activeModeTuning9 = exe::Ai_ActiveModeTuning();
            return activeModeTuning9->field_13C;
        }
        if (!exe::VehicleClass_IsTorpedoBoatOrSmallLandingShip(vehicleClass)) {
            auto* activeModeTuning10 = exe::Ai_ActiveModeTuning();
            return activeModeTuning10->field_138;
        }
        auto* activeModeTuning11 = exe::Ai_ActiveModeTuning();
        return activeModeTuning11->field_134;
    }
    case 8: {
        if (callVirtual<bool>(vehicleClass, 6 /* IsKindOf */, {8})) {
            auto* activeModeTuning12 = exe::Ai_ActiveModeTuning();
            return activeModeTuning12->field_144;
        }
        if (!callVirtual<bool>(vehicleClass, 6 /* IsKindOf */, {6}) || exe::VehicleClass_IsTorpedoBoatOrSmallLandingShip(vehicleClass)) {
            return 0.0f;
        }
        auto* activeModeTuning13 = exe::Ai_ActiveModeTuning();
        return activeModeTuning13->field_140;
    }
    case 9: {
        if (result != 8) return 0.0f;
        auto* activeModeTuning14 = exe::Ai_ActiveModeTuning();
        return activeModeTuning14->field_148;
    }
    case 11: case 15: {
        if (callVirtual<bool>(vehicleClass, 6 /* IsKindOf */, {15})) {
            auto* activeModeTuning15 = exe::Ai_ActiveModeTuning();
            return activeModeTuning15->field_150;
        }
        if (!callVirtual<bool>(vehicleClass, 6 /* IsKindOf */, {6})) {
            auto* activeModeTuning16 = exe::Ai_ActiveModeTuning();
            return activeModeTuning16->field_15C;
        }
        if (!exe::VehicleClass_IsTorpedoBoatOrSmallLandingShip(vehicleClass)) {
            auto* activeModeTuning17 = exe::Ai_ActiveModeTuning();
            return activeModeTuning17->field_158;
        }
        auto* activeModeTuning18 = exe::Ai_ActiveModeTuning();
        return activeModeTuning18->field_154;
    }
    case 13: {
        if (result != 28) return 0.0f;
        auto* activeModeTuning19 = exe::Ai_ActiveModeTuning();
        return activeModeTuning19->field_14C;
    }
    case 14: {
        if (callVirtual<bool>(vehicleClass, 6 /* IsKindOf */, {15})) {
            auto* activeModeTuning20 = exe::Ai_ActiveModeTuning();
            return activeModeTuning20->field_180;
        }
        if (!callVirtual<bool>(vehicleClass, 6 /* IsKindOf */, {6})) {
            auto* activeModeTuning21 = exe::Ai_ActiveModeTuning();
            return activeModeTuning21->field_18C;
        }
        if (!exe::VehicleClass_IsTorpedoBoatOrSmallLandingShip(vehicleClass)) {
            auto* activeModeTuning22 = exe::Ai_ActiveModeTuning();
            return activeModeTuning22->field_188;
        }
        auto* activeModeTuning23 = exe::Ai_ActiveModeTuning();
        return activeModeTuning23->field_184;
    }
    case 16: {
        if (callVirtual<bool>(self, 6, {15})) {
            if (!exe::TargetState_FieldE0NotPositive(targetState)) {
                if (callVirtual<bool>(vehicleClass, 6 /* IsKindOf */, {15})) {
                    auto* activeModeTuning24 = exe::Ai_ActiveModeTuning();
                    return activeModeTuning24->field_170;
                }
                if (!callVirtual<bool>(vehicleClass, 6 /* IsKindOf */, {6})) {
                    auto* activeModeTuning25 = exe::Ai_ActiveModeTuning();
                    return activeModeTuning25->field_17C;
                }
                if (!exe::VehicleClass_IsTorpedoBoatOrSmallLandingShip(vehicleClass)) {
                    auto* activeModeTuning26 = exe::Ai_ActiveModeTuning();
                    return activeModeTuning26->field_178;
                }
                auto* activeModeTuning27 = exe::Ai_ActiveModeTuning();
                return activeModeTuning27->field_174;
            }
            if ((!exe::Target_FlagE4SetOrGlobalF874FD(targetState) || !callVirtual<bool>(vehicleClass, 6 /* IsKindOf */, {15})) && (!exe::Target_FlagE4ClearOrGlobalF874FD(targetState) || callVirtual<bool>(vehicleClass, 6 /* IsKindOf */, {15}))) {
                return 0.0f;
            }
            if (callVirtual<bool>(vehicleClass, 6 /* IsKindOf */, {15})) {
                auto* activeModeTuning28 = exe::Ai_ActiveModeTuning();
                return activeModeTuning28->field_160;
            }
            if (!callVirtual<bool>(vehicleClass, 6 /* IsKindOf */, {6})) {
                auto* activeModeTuning29 = exe::Ai_ActiveModeTuning();
                return activeModeTuning29->field_16C;
            }
            if (!exe::VehicleClass_IsTorpedoBoatOrSmallLandingShip(vehicleClass)) {
                auto* activeModeTuning30 = exe::Ai_ActiveModeTuning();
                return activeModeTuning30->field_168;
            }
            auto* activeModeTuning31 = exe::Ai_ActiveModeTuning();
            return activeModeTuning31->field_164;
        }
        if (!callVirtual<bool>(vehicleClass, 6 /* IsKindOf */, {15})) {
            if (!callVirtual<bool>(vehicleClass, 6 /* IsKindOf */, {6})) {
                activeModeTuning2 = exe::Ai_ActiveModeTuning();
                return activeModeTuning2->field_12C;
            }
            if (!exe::VehicleClass_IsTorpedoBoatOrSmallLandingShip(vehicleClass)) {
                activeModeTuning3 = exe::Ai_ActiveModeTuning();
                return activeModeTuning3->field_128;
            }
            activeModeTuning = exe::Ai_ActiveModeTuning();
            return activeModeTuning->field_124;
        }
        break;
    }
    default: {
        return 0.0f;
    }
    }
    auto* activeModeTuning32 = exe::Ai_ActiveModeTuning();
    return activeModeTuning32->field_120;
}

// 9FE860
s32 function_9FE860(Object_13* self) {
    const s32 value_4 = self->field_4;
    if (value_4 != 0) return self->field_8 - value_4 >> 5;
    return 0;
}

// 9FE940
s32 function_9FE940(Object_14* self) {
    const s32 value_4 = self->field_4;
    if (value_4 == 0) return value_4;
    const s32 value = self->field_8 - value_4;
    const s32 value2 = value / 120;
    return value2;
}

// 9FE9C0
s32 function_9FE9C0(Object_15* self) {
    const s32 value_4 = self->field_4;
    if (value_4 == 0) return value_4;
    const s32 value = self->field_8 - value_4;
    const s32 value2 = value / 120;
    return value2;
}

// 9FF3A0
s32 Math_MinFloatToInt(Math* self, float x1) {
    const float x = float(s32(addressOf(self)));
    if (!(x1 > x)) return s32(x1);
    return s32(x);
}

// 9FF420
s32 function_9FF420(Bad_alloc_std* self) {
    if (!self) {
        self = nullptr;
    }
    else if (0xFFFFFFFFu / addressOf(self) < 32u) {
        s32 local{};
        local = 0;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, s32(game::exe::var::rdata::rdata_E03CC0));
        return {};
    }
    return addressOf(allocate(u32(s32(addressOf(self)) * 32)));
}

// 9FF550
s32 function_9FF550(Bad_alloc_std* self) {
    if (!self) {
        self = nullptr;
    }
    else if (0xFFFFFFFFu / addressOf(self) < 120u) {
        s32 local{};
        local = 0;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, s32(game::exe::var::rdata::rdata_E03CC0));
        return {};
    }
    return addressOf(allocate(u32(s32(addressOf(self)) * 120)));
}

// 9FF6B0
Object_19* function_9FF6B0(Object_19* object, Object_19* object2, Object_20* object3) {
    for (; object != object2; ++object) {
        object->field_0 = object3->field_0;
        object->field_4 = object3->field_4;
        object->field_8 = object3->field_8;
        object->field_C = object3->field_C;
        object->field_10 = object3->field_10;
    }
    return object;
}

// 9FF7C0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_9FF7C0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    ecx = arg1;
    edx = arg2;
    { const u32 left = ecx, right = edx, result = u32(left - right); zero = result == 0; }
    eax = arg3;
    if (zero) goto at9FF7F8;
    word4 = esi;
at9FF7D1:
    esi = memory<u32>(ecx);
    memory<u32>(eax) = esi;
    esi = memory<u32>(ecx + 4);
    memory<u32>(eax + 4) = esi;
    esi = memory<u32>(ecx + 8);
    memory<u32>(eax + 8) = esi;
    esi = memory<u32>(ecx + 0xC);
    memory<u32>(eax + 0xC) = esi;
    esi = memory<u32>(ecx + 0x10);
    memory<u32>(eax + 0x10) = esi;
    ecx += 0x14u;
    eax += 0x14u;
    if (ecx != edx) goto at9FF7D1;
    esi = word4;
at9FF7F8:
    c.esp = entry + 4; return;
}

// 9FF9B0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_9FF9B0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    edx = arg1;
    ecx = arg2;
    { const u32 left = edx, right = ecx, result = u32(left - right); zero = result == 0; }
    eax = arg3;
    if (zero) goto at9FF9E9;
    word4 = esi;
at9FF9C1:
    esi = memory<u32>(ecx - 0x14);
    ecx -= 0x14u;
    eax -= 0x14u;
    { const u32 left = ecx, right = edx, result = u32(left - right); zero = result == 0; }
    memory<u32>(eax) = esi;
    esi = memory<u32>(ecx + 4);
    memory<u32>(eax + 4) = esi;
    esi = memory<u32>(ecx + 8);
    memory<u32>(eax + 8) = esi;
    esi = memory<u32>(ecx + 0xC);
    memory<u32>(eax + 0xC) = esi;
    esi = memory<u32>(ecx + 0x10);
    memory<u32>(eax + 0x10) = esi;
    if (!zero) goto at9FF9C1;
    esi = word4;
at9FF9E9:
    c.esp = entry + 4; return;
}

// 9FFAD0
// to polish: 2 places without a name
s32 function_9FFAD0(Object_21* self, s32 extra, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, s32 arg12, s32 arg13, s32 arg14, s32 arg15, s32 arg16, s32 arg17, s32 arg18, s32 arg19, s32 arg20, s32 arg21, s32 arg22, s32 arg23, s32 arg24, s32 arg25, s32 arg26, s32 arg27, s32 arg28, s32 arg29, s32 arg30, s32 arg31) {
    Object_22& local = argumentObject<Object_22>(2);
    const s32 value = extra - 1;
    s32 value2 = value - (value >> 31);
    s32 value3 = value2 >> 1;
    if (arg1 < extra) {
        const float x_64 = local.field_64;
        for (;;) {
            value2 = value3 * 15;
            const s32 value4 = addressOf(advance(self, value2 * 8));
            if (!(at<float>(self, value2 * 8 + 100) > x_64)) break;
            const s32 value5 = value3 - 1;
            std::memcpy(self + extra, pointer<void>(value4), 120u);
            value2 = value5 - (value5 >> 31) >> 1;
            if (arg1 >= value3) {
                std::memcpy(self + value3, &local, 120u);
                return value2;
            }
            extra = value3;
            value3 = value2;
        }
    }
    value3 = extra;
    std::memcpy(self + value3, &local, 120u);
    return value2;
}

// 9FFB40
// to polish: 2 places without a name
s32 function_9FFB40(Object_23* self, s32 extra, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, s32 arg12, s32 arg13, s32 arg14, s32 arg15, s32 arg16, s32 arg17, s32 arg18, s32 arg19, s32 arg20, s32 arg21, s32 arg22, s32 arg23, s32 arg24, s32 arg25, s32 arg26, s32 arg27, s32 arg28, s32 arg29, s32 arg30, s32 arg31) {
    Object_24& local = argumentObject<Object_24>(2);
    const s32 value = extra - 1;
    s32 value2 = value - (value >> 31);
    s32 value3 = value2 >> 1;
    if (arg1 < extra) {
        const float x_64 = local.field_64;
        for (;;) {
            value2 = value3 * 15;
            const s32 value4 = addressOf(advance(self, value2 * 8));
            if (!(at<float>(self, value2 * 8 + 100) > x_64)) break;
            const s32 value5 = value3 - 1;
            std::memcpy(self + extra, pointer<void>(value4), 120u);
            value2 = value5 - (value5 >> 31) >> 1;
            if (arg1 >= value3) {
                std::memcpy(self + value3, &local, 120u);
                return value2;
            }
            extra = value3;
            value3 = value2;
        }
    }
    value3 = extra;
    std::memcpy(self + value3, &local, 120u);
    return value2;
}

// 9FFE50
bool Ai_IsPartyAiEnabled(Ai* self) {
    auto* game2 = g_E188A8.get();
    if (game2->oneSlotAlways == 0) {
        if (game2->sessionMode == 0) return self != nullptr;
        if (self <= pointer<Ai>(0x7)) return exe::ParticipantSlot_IsActiveAi(at<s32>(game2, s32(addressOf(self)) * 4 + 6348));
    }
    else if (exe::Game_GetEffectiveGameMode(game2) > 3u || !self || self == pointer<Ai>(0x4)) return true;
    return false;
}

// 9FFF70
float function_9FFF70(Object_26* self, float x1) {
    float x{};
    if (exe::function_9413B0(self) == 0u) {
        x = 0.0f;
    }
    else {
        u32 value = 0u;
        x = 0.0f;
        for (;;) {
            const u32 value2 = value + 1;
            checked::checkIndex<4>(self, value);
            x = float((*advance(self->field_4, s32(value * 4)))->field_124) + x;
            if (value2 >= exe::function_9413B0(self)) break;
            value = value2;
        }
    }
    return x * x1;
}

// A001D0
s32 function_A001D0(Object_28* self, s32 arg1) {
    checked::checkIndex<20>(self, arg1);
    return s32(u32(self->field_4) + u32(arg1) * 20);
}

// A00800
s32 AiCallback_FirstWord_Provisional(s32* value) {
    return *value;
}

// A00A50
// to be polished: plain form, because: argument nobody takes at A00A78
void enter_A00A50(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    u32 &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24);
    u32 &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    edx = arg3;
    wordC = ebx;
    ebx = arg1;
    word10 = esi;
    esi = arg2;
    word14 = edi;
    edi = arg3;
    setLow(eax, 0);
    part<u8>(word4, 0) = u8(u8(eax));
    ecx = word4;
    part<u8>(word8, 0) = u8(u8(eax));
    eax = word8;
    word18 = eax;
    word1C = ecx;
    word20 = edx;
    word24 = edi;
    word28 = esi;
    word2C = ebx;
    enter(c, entry - 0x2C, game::exe::fn::shared::fn_9FF9B0, game::exe::fn::shared::fn_A00A50 + 0x33);
    esi -= ebx;
    eax = 0x66666667u;
    { const int64_t product = int64_t(s32(eax)) * s32(esi); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 3);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    eax = eax + eax * 4;
    eax += eax;
    eax += eax;
    ecx = eax;
    eax = edi;
    edi = word14;
    esi = word10;
    eax -= ecx;
    ebx = wordC;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::function_9F70E0), "lanec_shared", "function_9F70E0", GAME_STDCALL(function_9F70E0)},
    {EXE_ROW(fn::shared::function_9F70F0), "lanec_shared", "function_9F70F0", GAME_MEMBER(function_9F70F0)},
    {EXE_ROW(fn::shared::CG_SquadronFilter_ScalarDeletingDestructor_9F711), "lanec_shared", "CG_SquadronFilter_ScalarDeletingDestructor_9F7110", GAME_MEMBER(CG_SquadronFilter_ScalarDeletingDestructor_9F7110)},
    {EXE_ROW(fn::shared::CG_SquadronFilter_ScalarDeletingDestructor_9F713), "lanec_shared", "CG_SquadronFilter_ScalarDeletingDestructor_9F7130", GAME_MEMBER(CG_SquadronFilter_ScalarDeletingDestructor_9F7130)},
    {EXE_ROW(fn::shared::AutoTargetFilterC_Slot4False), "lanec_shared", "AutoTargetFilterC_Slot4False", GAME_STDCALL(AutoTargetFilterC_Slot4False)},
    {EXE_ROW(fn::shared::CG_SquadronFilter_ScalarDeletingDestructor_9F728), "lanec_shared", "CG_SquadronFilter_ScalarDeletingDestructor_9F7280", GAME_MEMBER(CG_SquadronFilter_ScalarDeletingDestructor_9F7280)},
    {EXE_ROW(fn::planes::BSP_PilotBot_CommandPitchToPoint_Provisional), "lanec_shared", "PilotBot_CommandPitchToPoint_Provisional", GAME_MEMBER(PilotBot_CommandPitchToPoint_Provisional)},
    {EXE_ROW(fn::shared::BotApproachTargetRef_OnVehicleDestroyed), "lanec_shared", "BotApproachTargetRef_OnVehicleDestroyed", GAME_MEMBER(BotApproachTargetRef_OnVehicleDestroyed)},
    {EXE_ROW(fn::shared::Ai_BulletTypeAccuracyForTarget), "lanec_shared", "Ai_BulletTypeAccuracyForTarget", GAME_REGISTERS(Ai_BulletTypeAccuracyForTarget)},
    {EXE_ROW(fn::shared::function_9FE860), "lanec_shared", "function_9FE860", GAME_MEMBER(function_9FE860)},
    {EXE_ROW(fn::AI::fn_9FE940), "lanec_shared", "function_9FE940", GAME_MEMBER(function_9FE940)},
    {EXE_ROW(fn::AI::fn_9FE9C0), "lanec_shared", "function_9FE9C0", GAME_MEMBER(function_9FE9C0)},
    {EXE_ROW(fn::shared::Math_MinFloatToInt), "lanec_shared", "Math_MinFloatToInt", GAME_MEMBER(Math_MinFloatToInt)},
    {EXE_ROW(fn::AI::fn_9FF420), "lanec_shared", "function_9FF420", GAME_MEMBER(function_9FF420)},
    {EXE_ROW(fn::AI::fn_9FF550), "lanec_shared", "function_9FF550", GAME_MEMBER(function_9FF550)},
    {EXE_ROW(fn::AI::fn_9FF6B0), "lanec_shared", "function_9FF6B0", GAME_CDECL(function_9FF6B0)},
    {s32(game::exe::fn::shared::fn_9FF7C0), "lanec_shared", "sub_9FF7C0", enter_9FF7C0},
    {s32(game::exe::fn::shared::fn_9FF9B0), "lanec_shared", "sub_9FF9B0", enter_9FF9B0},
    {EXE_ROW(fn::AI::fn_9FFAD0), "lanec_shared", "function_9FFAD0", GAME_REGISTERS(function_9FFAD0)},
    {EXE_ROW(fn::AI::fn_9FFB40), "lanec_shared", "function_9FFB40", GAME_REGISTERS(function_9FFB40)},
    {EXE_ROW(fn::ai::isPartyAiEnabled), "lanec_shared", "Ai_IsPartyAiEnabled", GAME_MEMBER(Ai_IsPartyAiEnabled)},
    {EXE_ROW(fn::AI::fn_9FFF70), "lanec_shared", "function_9FFF70", GAME_MEMBER(function_9FFF70)},
    {EXE_ROW(fn::shared::function_A001D0), "lanec_shared", "function_A001D0", GAME_MEMBER(function_A001D0)},
    {EXE_ROW(fn::shared::AiCallback_FirstWord_Provisional), "lanec_shared", "AiCallback_FirstWord_Provisional", GAME_CDECL(AiCallback_FirstWord_Provisional)},
    {s32(game::exe::fn::shared::fn_A00A50), "lanec_shared", "sub_A00A50", enter_A00A50},
};
extern "C" const x32::Fn k3a_009FE940 = GAME_MEMBER(function_9FE940); extern "C" void k3_009FE940(x32::Cpu& c) { k3a_009FE940(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009FE9C0 = GAME_MEMBER(function_9FE9C0); extern "C" void k3_009FE9C0(x32::Cpu& c) { k3a_009FE9C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009FF420 = GAME_MEMBER(function_9FF420); extern "C" void k3_009FF420(x32::Cpu& c) { k3a_009FF420(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009FF550 = GAME_MEMBER(function_9FF550); extern "C" void k3_009FF550(x32::Cpu& c) { k3a_009FF550(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009FF6B0 = GAME_CDECL(function_9FF6B0); extern "C" void k3_009FF6B0(x32::Cpu& c) { k3a_009FF6B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009FFAD0 = GAME_REGISTERS(function_9FFAD0); extern "C" void k3_009FFAD0(x32::Cpu& c) { k3a_009FFAD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009FFB40 = GAME_REGISTERS(function_9FFB40); extern "C" void k3_009FFB40(x32::Cpu& c) { k3a_009FFB40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009FFF70 = GAME_MEMBER(function_9FFF70); extern "C" void k3_009FFF70(x32::Cpu& c) { k3a_009FFF70(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_009FF7C0 = &::game::xshared9f70e0::enter_9FF7C0; extern "C" void k3_009FF7C0(x32::Cpu& c) { k3a_009FF7C0(c); }   // K3 direct target (batch 6: adapter of this module)
