// xaia05870e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xaia05870e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xaia05870e {
namespace {
// A05870
// to polish: block left with break
Object_2* function_A05870(Length_error_std* self, Object_2* object, Object_3* object2) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    u32 value{};
    s32 value2{};
    if (child_42->field_21 == 0) {
        const u32 value_0 = object2->field_0;
        value = 1u;
        u32 value_14{};
        s32 value_4{};
        s32 value_10{};
        u32 value_C{};
        u32 value_8{};
        for (;;) {
            do {
                value_C = child_42->field_C;
                if (value_0 >= value_C) {
                    if (value_0 <= value_C) {
                        value_4 = object2->field_4;
                        value_10 = child_42->field_10;
                        if (value_4 < value_10) {
                            value2 = 1;
                            break;
                        }
                        if (value_4 <= value_10) {
                            value_8 = object2->field_8;
                            value_14 = child_42->field_14;
                            if (value_8 < value_14 || (value_8 <= value_14 && object2->field_C < child_42->field_18)) {
                                value2 = 1;
                                break;
                            }
                        }
                    }
                    value2 = 0;
                }
                else {
                    value2 = 1;
                }
            } while (false);
            value = (value & 0xFFFFFF00u) | u8(value2);
            auto* object3 = u8(value2) == 0 ? child_42->field_8.get() : child_42->field_0.get();
            if (object3->field_21 != 0) break;
            child_42 = object3;
        }
    }
    else {
        value2 = 1;
        child_42 = child_4;
        value = 1u;
    }
    Object_4 local{};
    do {
        local.field_4.address = addressOf(child_42);
        local.length_error_std_0.address = addressOf(self);
        Object_5* child_43{};
        if (u8(value2) == 0) {
            child_43 = child_42;
        }
        else {
            if (child_42 == self->field_4->field_0.get()) {
                value = 1u;
                break;
            }
            exe::function_9FF140(&local);
            child_43 = local.field_4.get();
        }
        const u32 value_C2 = child_43->field_C;
        const u32 value_02 = object2->field_0;
        if (value_C2 >= value_02) {
            if (value_C2 <= value_02) {
                const s32 value_102 = child_43->field_10;
                const s32 value_42 = object2->field_4;
                if (value_102 < value_42) break;
                if (value_102 <= value_42) {
                    const u32 value_142 = child_43->field_14;
                    const u32 value_82 = object2->field_8;
                    if (value_142 < value_82 || (value_142 <= value_82 && child_43->field_18 < object2->field_C)) break;
                }
            }
            auto* length_error_std_0 = local.length_error_std_0.get();
            object->field_8 = 0;
            object->length_error_std_0.address = addressOf(length_error_std_0);
            object->field_4.address = addressOf(child_43);
            return object;
        }
    } while (false);
    auto* result = exe::function_A050A0(self, &local, value, child_42, object2);
    auto* length_error_std_02 = result->length_error_std_0.get();
    auto* child_44 = result->field_4.get();
    object->field_8 = 1;
    object->length_error_std_0.address = addressOf(length_error_std_02);
    object->field_4.address = addressOf(child_44);
    return object;
}

// A05990
u32 function_A05990(Object_7* self, u32, u32 arg2, u32 arg3, Object_8* object) {
    const u32 value_4 = object->field_4;
    Object_9 local{};
    local.field_0 = object->field_0;
    const s32 value_8 = object->field_8;
    local.field_4 = value_4;
    const s32 value_C = object->field_C;
    u32 value_10 = object->field_10;
    local.field_8 = value_8;
    const u32 value_42 = self->field_4;
    local.field_C = value_C;
    local.field_10 = value_10;
    u32 value{};
    if (value_42 == 0u) {
        value = 0u;
    }
    else {
        const s32 value2 = self->field_C - s32(value_42);
        value_10 = value2 * 0x66666667;
        const u32 value3 = value2 / 20;
        value = value3;
    }
    if (arg3 == 0u) return value_10;
    s32 value4{};
    if (value_42 == 0u) {
        value4 = 0;
    }
    else {
        const s32 value5 = s32(self->field_8 - value_42) / 20;
        value4 = value5;
    }
    if (u32(s32(maxItems(20)) - value4) < arg3) exe::function_A05290();
    s32 value6{};
    if (value_42 == 0u) {
        value6 = 0;
    }
    else {
        const s32 value7 = s32(self->field_8 - value_42) / 20;
        value6 = value7;
    }
    if (value >= u32(value6 + s32(arg3))) {
        const u32 value_82 = self->field_8;
        const u32 value8 = s32(value_82 - arg2) / 20;
        if (value8 >= arg3) {
            const s32 value9 = arg3 * 20;
            const u32 value10 = s32(value_82) - value9;
            self->field_8 = exe::function_A04480(self, value10, value_82, value_82);
            exe::function_A02600(arg2, value10, value_82);
            const u32 result = exe::function_9FF6B0(arg2, value9 + s32(arg2), &local);
            return result;
        }
        const s32 value11 = arg3 * 20;
        exe::function_A04480(self, arg2, value_82, value11 + s32(arg2));
        const u32 value_83 = self->field_8;
        const s32 value12 = s32(value_83 - arg2) / 20;
        exe::function_A03E60(self, value_83, s32(arg3) - value12, &local);
        self->field_8 = s32(self->field_8) + value11;
        return exe::function_9FF6B0(arg2, s32(self->field_8) - value11, &local);
    }
    const s32 value13 = value >> 1;
    auto* bad_alloc_std = u32(s32(maxItems(20)) - value13) >= value ? pointer<Bad_alloc_std>(s32(value) + value13) : nullptr;
    s32 value14{};
    if (value_42 == 0u) {
        value14 = 0;
    }
    else {
        const s32 value15 = s32(self->field_8 - value_42) / 20;
        value14 = value15;
    }
    if (addressOf(bad_alloc_std) < u32(value14 + s32(arg3))) {
        bad_alloc_std = pointer<Bad_alloc_std>(exe::function_9FED00(self) + s32(arg3));
    }
    const u32 result2 = exe::function_9FF490(bad_alloc_std);
    const u32 value16 = arg3 & 0xFFFFFF00u;
    const u32 result3 = exe::function_A03E60(self, exe::function_A00FB0(self->field_4, arg2, result2, self, result2, value16), arg3, &local);
    exe::function_A00FB0(arg2, self->field_8, result3, self, result2, value16 & 0xFFFFFF00u);
    const u32 value_43 = self->field_4;
    s32 value17{};
    if (value_43 == 0u) {
        value17 = 0;
    }
    else {
        const s32 value18 = s32(self->field_8 - value_43) / 20;
        value17 = value18;
    }
    const s32 value19 = s32(arg3) + value17;
    if (value_43 != 0u) exe::free(value_43);
    self->field_C = s32(result2) + s32(addressOf(bad_alloc_std)) * 20;
    self->field_8 = s32(result2) + value19 * 20;
    self->field_4 = result2;
    return result2;
}

// A06260
void function_A06260(Object_11* self, u32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9) {
    Object_12& local = argumentObject<Object_12>(2);
    const s32 value_4 = self->field_4;
    const u32 value = value_4 != 0 ? u32(self->field_8 - value_4 >> 5) : 0u;
    if (value < arg1) {
        const s32 value2 = value_4 != 0 ? self->field_8 - value_4 >> 5 : 0;
        const s32 value_8 = self->field_8;
        checked::checkIteratorRange(value_4, value_8);
        exe::function_A05600(self, self, value_8, s32(arg1) - value2, &local);
        return;
    }
    if (value_4 != 0) {
        const s32 value_82 = self->field_8;
        if (arg1 < u32(value_82 - value_4 >> 5)) {
            checked::checkIteratorRange(value_4, value_82);
            const s32 value_42 = self->field_4;
            checked::checkIteratorRange(value_42, self->field_8);
            const s32 value3 = s32(arg1 * 32 + value_42);
            local.field_4 = value_42;
            checked::checkIteratorPoint(self, value3);
            exe::function_A03DE0(self, &local, self, value3, self, value_82);
        }
    }
}

// A065A0
u32 function_A065A0(Object_7* self, u32 arg1, s32 arg2, u32 arg3, s32 arg4, s32 arg5, u32 arg6) {
    Object_8& local = argumentObject<Object_8>(2);
    const u32 value_4 = self->field_4;
    u32 value{};
    if (value_4 == 0u) {
        value = 0u;
    }
    else {
        const u32 value2 = s32(self->field_8 - value_4) / 20;
        value = value2;
    }
    if (value < arg1) {
        s32 value3{};
        if (value_4 == 0u) {
            value3 = 0;
        }
        else {
            const s32 value4 = s32(self->field_8 - value_4) / 20;
            value3 = value4;
        }
        const u32 value_8 = self->field_8;
        checked::checkIteratorRange(value_4, value_8);
        return exe::function_A05990(self, self, value_8, s32(arg1) - value3, &local);
    }
    if (value_4 == 0u) return value;
    const u32 value_82 = self->field_8;
    const u32 value5 = s32(value_82 - value_4) / 20;
    const u32 value6 = value5;
    if (arg1 >= value6) return value6;
    checked::checkIteratorRange(value_4, value_82);
    const u32 value_42 = self->field_4;
    checked::checkIteratorRange(value_42, self->field_8);
    const s32 value7 = value_42 + arg1 * 20;
    local.field_4 = value_42;
    checked::checkIteratorPoint(self, value7);
    const u32 result = exe::function_A04400(self, &local, self, value7, self, value_82);
    return result;
}

// A07A60
void function_A07A60(Object_7* self, u32 arg1) {
    exe::function_A065A0(self, arg1, 0, 0, 0, 0, 0);
}

// A12580
void AiCautiousApproach_VisitRoutePoints(AiCommand* self, AiGroup* aiGroup, u32) {
    if (part<u8>(self->ownerGroup, 0) != 0) {
        auto* aiGroup_5640 = aiGroup->aiGroup_5640.get();
        auto* vtable = aiGroup_5640->vtable.get();
        checked::checkIterator(addressOf(vtable) != addressOf(aiGroup_5640));
        auto* directorPathObject0 = exe::Unit_DirectorPathObject0(vtable->entityPose_8);
        if (callVirtual<bool>(directorPathObject0, 3)) {
            auto* result = callVirtual<Object_17*>(directorPathObject0, 2);
            u32 local[3]{};
            exe::function_59CAE0(result, local, 0);
            exe::AiGroup_LeaderPoint(aiGroup);
            for (s32 i = 0; i < exe::function_59CAC0(result) - 1; ++i) {
                checked::checkIndex<12>(result, u32(i) + 1);
                checked::checkIndex<12>(result, i);
            }
        }
    }
}

// A12660
void function_A12660(AiCommand* self) {
    u32 local{};
    auto* visitRoutePoints = exe::AiCautiousApproach_VisitRoutePoints(advance(self, 20), self->ownerGroup, &local);
    if (self->routeFlag24 == 0) {
        auto* ownerGroup = self->ownerGroup.get();
        if (ownerGroup->field_5644 != 0) {
            auto* aiGroup_5640 = ownerGroup->aiGroup_5640.get();
            auto* vtable = aiGroup_5640->vtable.get();
            checked::checkIterator(addressOf(vtable) != addressOf(aiGroup_5640));
            auto* entityPose_8 = as<Unit>(vtable->entityPose_8.get());
            if (entityPose_8->poseIsFresh == 0) exe::EntityPose_RefreshWorld(entityPose_8, visitRoutePoints);
        }
    }
}

// A12DB0
AiGroup* AiCommand_CautiousAttack_DebugDrawStripped(AiCommand* self) {
    u32 local{};
    auto* visitRoutePoints = exe::AiCautiousApproach_VisitRoutePoints(advance(self, 32), self->ownerGroup, &local);
    if (self->field_24 != 0) return visitRoutePoints;
    auto* routeCounter28 = self->routeCounter28.get();
    if (routeCounter28->field_5644 != 0) {
        auto* aiGroup_5640 = routeCounter28->aiGroup_5640.get();
        auto* vtable = aiGroup_5640->vtable.get();
        checked::checkIterator(addressOf(vtable) != addressOf(aiGroup_5640));
        auto* entityPose_8 = vtable->entityPose_8.get();
        if (entityPose_8->worldValid == 0) routeCounter28 = exe::EntityPose_RefreshWorld(entityPose_8, routeCounter28);
    }
    auto* ownerGroup = self->ownerGroup.get();
    if (ownerGroup->field_5644 == 0) return routeCounter28;
    auto* aiGroup_56402 = ownerGroup->aiGroup_5640.get();
    auto* vtable2 = aiGroup_56402->vtable.get();
    checked::checkIterator(addressOf(vtable2) != addressOf(aiGroup_56402));
    auto* entityPose_82 = as<Unit>(vtable2->entityPose_8.get());
    if (entityPose_82->poseIsFresh != 0) return aiGroup_56402;
    auto* refreshWorld = exe::EntityPose_RefreshWorld(entityPose_82, aiGroup_56402);
    return refreshWorld;
}

// A12F10
// to be polished: plain form, because: plain form asked for
void enter_A12F10(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    word10 = esi;
    word14 = edi;
    edi = ecx;
    eax = memory<u32>(edi + 4);
    if (memory<u32>(eax + 0x5644) == 0) goto atA12F45;
    ecx = memory<u32>(eax + 0x5640);
    esi = memory<u32>(ecx);
    if (esi != ecx) goto atA12F34;
    enter(c, entry - 0x14, game::exe::fn::crt::invalidParameter, game::exe::fn::render::BSP_AiCommand_DefendPosition_DebugDrawStripped + 0x24);  // LIBCRT_unmatched_00bf6713
atA12F34:
    ecx = memory<u32>(esi + 8);
    if (memory<u8>(ecx + 0xC8) != 0) goto atA12F45;
    enter(c, entry - 0x14, game::exe::fn::entity::refreshWorld, game::exe::fn::render::BSP_AiCommand_DefendPosition_DebugDrawStripped + 0x35);  // EntityPose_RefreshWorld
atA12F45:
    eax = memory<u32>(edi + 4);
    if (memory<u32>(eax + 0x5644) == 0) goto atA12F73;
    edx = memory<u32>(eax + 0x5640);
    esi = memory<u32>(edx);
    if (esi != edx) goto atA12F62;
    enter(c, entry - 0x14, game::exe::fn::crt::invalidParameter, game::exe::fn::render::BSP_AiCommand_DefendPosition_DebugDrawStripped + 0x52);  // LIBCRT_unmatched_00bf6713
atA12F62:
    ecx = memory<u32>(esi + 8);
    if (memory<u8>(ecx + 0xC8) != 0) goto atA12F73;
    enter(c, entry - 0x14, game::exe::fn::entity::refreshWorld, game::exe::fn::render::BSP_AiCommand_DefendPosition_DebugDrawStripped + 0x63);  // EntityPose_RefreshWorld
atA12F73:
    eax = entry - 0xC;
    word18 = eax;
    ecx = edi;
    enter(c, entry - 0x18, game::exe::fn::other::BSP_AiCommand_WedgeThreatDirection, game::exe::fn::render::BSP_AiCommand_DefendPosition_DebugDrawStripped + 0x6F);  // AiCommand_WedgeThreatDirection
    edi = word14;
    esi = word10;
    c.esp = entry + 4; return;
}

// A12FD0
AiGroup* AiCommand_Retreat_DebugDrawStripped(AiCommand* self) {
    auto* ownerGroup = self->ownerGroup.get();
    if (ownerGroup->field_5644 != 0) {
        auto* aiGroup_5640 = ownerGroup->aiGroup_5640.get();
        auto* vtable = aiGroup_5640->vtable.get();
        checked::checkIterator(addressOf(vtable) != addressOf(aiGroup_5640));
        auto* entityPose_8 = as<Unit>(vtable->entityPose_8.get());
        if (entityPose_8->poseIsFresh == 0) exe::EntityPose_RefreshWorld(entityPose_8, ownerGroup);
    }
    u32 local[3]{};
    exe::AiCommand_RetreatPickDirection(self, local);
    auto* ownerGroup2 = self->ownerGroup.get();
    if (ownerGroup2->field_5644 != 0) {
        auto* aiGroup_56402 = ownerGroup2->aiGroup_5640.get();
        auto* vtable2 = aiGroup_56402->vtable.get();
        checked::checkIterator(addressOf(vtable2) != addressOf(aiGroup_56402));
        auto* entityPose_82 = vtable2->entityPose_8.get();
        if (entityPose_82->worldValid == 0) {
            auto* refreshWorld = exe::EntityPose_RefreshWorld(entityPose_82, ownerGroup2);
            return refreshWorld;
        }
    }
    return ownerGroup2;
}

// A167C0
s32 function_A167C0(s32 arg1, s32 arg2, s32 arg3) {
    const s32 value = arg2 - arg1;
    const s32 value2 = value / 28;
    const s32 value3 = arg3 - value2 * 28;
    if (arg1 != arg2) {
        const s32 value4 = arg3 - arg2;
        do {
            arg2 -= 28;
            std::memcpy(pointer<void>(arg2 + value4), pointer<void>(arg2), 28u);
        } while (arg2 != arg1);
    }
    return value3;
}

// A16820
Object_20* function_A16820(s32 value, s32 extra, Object_20* object, u32, u32, u32) {
    for (; value != extra; value += 28) {
        if (object) std::memcpy(object, pointer<void>(value), 28u);
        object = advance(object, 28);
    }
    return object;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::AI::fn_A05870), "auto_ai", "function_A05870", GAME_MEMBER(function_A05870)},
    {EXE_ROW(fn::AI::fn_A05990), "auto_ai", "function_A05990", GAME_MEMBER(function_A05990)},
    {EXE_ROW(fn::AI::fn_A06260), "auto_ai", "function_A06260", GAME_MEMBER(function_A06260)},
    {EXE_ROW(fn::AI::fn_A065A0), "auto_ai", "function_A065A0", GAME_MEMBER(function_A065A0)},
    {EXE_ROW(fn::ai::function_A07A60), "auto_ai", "function_A07A60", GAME_MEMBER(function_A07A60)},
    {EXE_ROW(fn::other::BSP_AiCautiousApproach_VisitRoutePoints), "auto_ai", "AiCautiousApproach_VisitRoutePoints", GAME_MEMBER(AiCautiousApproach_VisitRoutePoints)},
    {EXE_ROW(fn::ai::function_A12660), "auto_ai", "function_A12660", GAME_MEMBER(function_A12660)},
    {EXE_ROW(fn::ai::AiCommand_CautiousAttack_DebugDrawStripped), "auto_ai", "AiCommand_CautiousAttack_DebugDrawStripped", GAME_MEMBER(AiCommand_CautiousAttack_DebugDrawStripped)},
    {s32(game::exe::fn::render::BSP_AiCommand_DefendPosition_DebugDrawStripped), "auto_ai", "AiCommand_DefendPosition_DebugDrawStripped", enter_A12F10},
    {EXE_ROW(fn::ai::AiCommand_Retreat_DebugDrawStripped), "auto_ai", "AiCommand_Retreat_DebugDrawStripped", GAME_MEMBER(AiCommand_Retreat_DebugDrawStripped)},
    {EXE_ROW(fn::ai::function_A167C0), "auto_ai", "function_A167C0", GAME_CDECL(function_A167C0)},
    {EXE_ROW(fn::AI::fn_A16820), "auto_ai", "function_A16820", GAME_REGISTERS(function_A16820)},
};
extern "C" const x32::Fn k3a_00A05870 = GAME_MEMBER(function_A05870); extern "C" void k3_00A05870(x32::Cpu& c) { k3a_00A05870(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A05990 = GAME_MEMBER(function_A05990); extern "C" void k3_00A05990(x32::Cpu& c) { k3a_00A05990(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A06260 = GAME_MEMBER(function_A06260); extern "C" void k3_00A06260(x32::Cpu& c) { k3a_00A06260(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A065A0 = GAME_MEMBER(function_A065A0); extern "C" void k3_00A065A0(x32::Cpu& c) { k3a_00A065A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A12580 = GAME_MEMBER(AiCautiousApproach_VisitRoutePoints); extern "C" void k3_00A12580(x32::Cpu& c) { k3a_00A12580(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A16820 = GAME_REGISTERS(function_A16820); extern "C" void k3_00A16820(x32::Cpu& c) { k3a_00A16820(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
