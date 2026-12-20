// xscene66cf20e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscene66cf20e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene66cf20e {
namespace {
// 66CF20
Object_2* function_66CF20(Length_error_std* self, Object_2* object, u16* to) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    bool yes{};
    u32 value{};
    if (child_42->field_1D == 0) {
        const u32 to2 = *to;
        value = 1u;
        for (;;) {
            yes = u16(to2) < child_42->field_C;
            value = (value & 0xFFFFFF00u) | yes;
            auto* object2 = !yes ? child_42->field_8.get() : child_42->field_0.get();
            if (object2->field_1D != 0) break;
            child_42 = object2;
        }
    }
    else {
        yes = true;
        child_42 = child_4;
        value = 1u;
    }
    Object_3 local{};
    local.field_4.address = addressOf(child_42);
    local.length_error_std_0.address = addressOf(self);
    Object_4* child_43{};
    Object_5* result{};
    Object_4* child_44{};
    if (!yes) {
        child_44 = child_42;
    }
    else {
        if (child_42 == self->field_4->field_0.get()) {
            value = 1u;
            result = exe::function_66B030(self, &local, value, child_42, to);
            child_43 = result->field_4.get();
            object->length_error_std_0.address = result->length_error_std_0.address;
            object->field_4.address = addressOf(child_43);
            object->field_8 = 1;
            return object;
        }
        exe::function_655310(&local);
        child_44 = local.field_4.get();
    }
    if (child_44->field_C >= *to) {
        object->length_error_std_0.address = local.length_error_std_0.address;
        object->field_4.address = addressOf(child_44);
        object->field_8 = 0;
        return object;
    }
    result = exe::function_66B030(self, &local, value, child_42, to);
    child_43 = result->field_4.get();
    object->length_error_std_0.address = result->length_error_std_0.address;
    object->field_4.address = addressOf(child_43);
    object->field_8 = 1;
    return object;
}

// 66D650
Object_3* function_66D650(Length_error_std* self, Object_3* object, Length_error_std* length_error_std, Object_4* object2, u16* to) {
    Object_3& local2 = argumentObject<Object_3>(2);
    if (self->field_8 == 0) {
        exe::function_66B030(self, object, 1, self->field_4, local2.field_8);
        return object;
    }
    auto* child_0 = self->field_4->field_0.get();
    auto* length_error_std_0 = local2.length_error_std_0.get();
    ::game::checked::checkIteratorOwner(addressOf(length_error_std_0), addressOf(self));
    auto* child_4 = local2.field_4.get();
    Object_2 local{};
    u16* child_8{};
    if (child_4 == child_0) {
        child_8 = local2.field_8.get();
        if (*child_8 < child_4->field_C) {
            exe::function_66B030(self, object, 1, child_4, child_8);
            return object;
        }
    }
    else {
        auto* child_42 = self->field_4.get();
        ::game::checked::checkIteratorOwner(addressOf(length_error_std_0), addressOf(self));
        child_8 = local2.field_8.get();
        if (child_4 == child_42) {
            auto* child_82 = self->field_4->field_8.get();
            if (child_82->field_C < *child_8) {
                exe::function_66B030(self, object, 0, child_82, child_8);
                return object;
            }
        }
        else {
            const u32 child_83 = *child_8;
            const u32 value_C = child_4->field_C;
            bool yes = value_C >= u16(child_83);
            if (value_C > u16(child_83)) {
                local2.length_error_std_0.address = addressOf(length_error_std_0);
                local2.field_4.address = addressOf(child_4);
                exe::function_655310(&local2);
                const u32 child_84 = *child_8;
                auto* child_43 = local2.field_4.get();
                if (child_43->field_C < u16(child_84)) {
                    if (child_43->field_8->field_1D == 0) {
                        exe::function_66B030(self, object, 1, child_4, child_8);
                        return object;
                    }
                    exe::function_66B030(self, object, 0, child_43, child_8);
                    return object;
                }
                yes = child_4->field_C >= u16(child_84);
            }
            if (!yes) {
                local.field_4.address = self->field_4.address;
                local2.length_error_std_0.address = addressOf(length_error_std_0);
                local2.field_4.address = addressOf(child_4);
                local.length_error_std_0.address = addressOf(self);
                exe::function_6582D0(&local2);
                const bool result = exe::function_653E80(&local2, &local);
                auto* child_44 = local2.field_4.get();
                if (result || *child_8 < child_44->field_C) {
                    if (child_4->field_8->field_1D == 0) {
                        exe::function_66B030(self, object, 1, child_44, child_8);
                        return object;
                    }
                    exe::function_66B030(self, object, 0, child_4, child_8);
                    return object;
                }
            }
        }
    }
    auto* result2 = exe::function_66CF20(self, &local, child_8);
    object->length_error_std_0.address = result2->length_error_std_0.address;
    object->field_4.address = result2->field_4.address;
    return object;
}

// 66D820
Object_6* function_66D820(Length_error_std* self, Object_6* object, u16* to) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    bool yes{};
    u32 value{};
    if (child_42->field_21 == 0) {
        const u32 to2 = *to;
        value = 1u;
        for (;;) {
            yes = u16(to2) < child_42->field_C;
            value = (value & 0xFFFFFF00u) | yes;
            auto* object2 = !yes ? child_42->field_8.get() : child_42->field_0.get();
            if (object2->field_21 != 0) break;
            child_42 = object2;
        }
    }
    else {
        yes = true;
        child_42 = child_4;
        value = 1u;
    }
    Object_7 local{};
    local.field_4.address = addressOf(child_42);
    local.length_error_std_0.address = addressOf(self);
    Object_8* result{};
    Object_4* child_43{};
    Object_4* child_44{};
    if (!yes) {
        child_43 = child_42;
    }
    else {
        if (child_42 == self->field_4->field_0.get()) {
            value = 1u;
            result = exe::function_66CD30(self, &local, value, child_42, to);
            child_44 = result->field_4.get();
            object->length_error_std_0.address = result->length_error_std_0.address;
            object->field_4.address = addressOf(child_44);
            object->field_8 = 1;
            return object;
        }
        exe::function_655450(&local);
        child_43 = local.field_4.get();
    }
    if (child_43->field_C >= *to) {
        object->length_error_std_0.address = local.length_error_std_0.address;
        object->field_4.address = addressOf(child_43);
        object->field_8 = 0;
        return object;
    }
    result = exe::function_66CD30(self, &local, value, child_42, to);
    child_44 = result->field_4.get();
    object->length_error_std_0.address = result->length_error_std_0.address;
    object->field_4.address = addressOf(child_44);
    object->field_8 = 1;
    return object;
}

// 66E770
Object_7* function_66E770(Length_error_std* self, Object_7* object, Length_error_std* length_error_std, Object_4* object2, u16* to) {
    Object_7& local2 = argumentObject<Object_7>(2);
    if (self->field_8 == 0) {
        exe::function_66CD30(self, object, 1, self->field_4, local2.field_8);
        return object;
    }
    auto* child_0 = self->field_4->field_0.get();
    auto* length_error_std_0 = local2.length_error_std_0.get();
    ::game::checked::checkIteratorOwner(addressOf(length_error_std_0), addressOf(self));
    auto* child_4 = local2.field_4.get();
    Object_6 local{};
    u16* child_8{};
    if (child_4 == child_0) {
        child_8 = local2.field_8.get();
        if (*child_8 < child_4->field_C) {
            exe::function_66CD30(self, object, 1, child_4, child_8);
            return object;
        }
    }
    else {
        auto* child_42 = self->field_4.get();
        ::game::checked::checkIteratorOwner(addressOf(length_error_std_0), addressOf(self));
        child_8 = local2.field_8.get();
        if (child_4 == child_42) {
            auto* child_82 = self->field_4->field_8.get();
            if (child_82->field_C < *child_8) {
                exe::function_66CD30(self, object, 0, child_82, child_8);
                return object;
            }
        }
        else {
            const u32 child_83 = *child_8;
            const u32 value_C = child_4->field_C;
            bool yes = value_C >= u16(child_83);
            if (value_C > u16(child_83)) {
                local2.length_error_std_0.address = addressOf(length_error_std_0);
                local2.field_4.address = addressOf(child_4);
                exe::function_655450(&local2);
                const u32 child_84 = *child_8;
                auto* child_43 = local2.field_4.get();
                if (child_43->field_C < u16(child_84)) {
                    if (child_43->field_8->field_21 == 0) {
                        exe::function_66CD30(self, object, 1, child_4, child_8);
                        return object;
                    }
                    exe::function_66CD30(self, object, 0, child_43, child_8);
                    return object;
                }
                yes = child_4->field_C >= u16(child_84);
            }
            if (!yes) {
                local.field_4.address = self->field_4.address;
                local2.length_error_std_0.address = addressOf(length_error_std_0);
                local2.field_4.address = addressOf(child_4);
                local.length_error_std_0.address = addressOf(self);
                exe::function_654F20(&local2);
                const bool result = exe::function_653F60(&local2, &local);
                auto* child_44 = local2.field_4.get();
                if (result || *child_8 < child_44->field_C) {
                    if (child_4->field_8->field_21 == 0) {
                        exe::function_66CD30(self, object, 1, child_44, child_8);
                        return object;
                    }
                    exe::function_66CD30(self, object, 0, child_4, child_8);
                    return object;
                }
            }
        }
    }
    auto* result2 = exe::function_66D820(self, &local, child_8);
    object->length_error_std_0.address = result2->length_error_std_0.address;
    object->field_4.address = result2->field_4.address;
    return object;
}

// 684340
void function_684340(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32* to) {
    Object_9& local = argumentObject<Object_9>(1);
    const s32 value_C = local.field_C;
    auto* child_10 = local.field_10.get();
    for (;;) {
        ::game::checked::checkIteratorOwner(at<u32>(&local, 0), arg3);
        if (local.field_4 == value_C) return;
        ++*child_10;
        exe::STL_TreeIterator_Increment(&local);
    }
}

// 693CA0
CG* CG_scalar_deleting_dtor(CG* self, u32 arg1) {
    self->vtable = kTable_CG;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 694200
ObserverLockOwner* ObserverLockOwner_Construct(ObserverLockOwner* self) {
    self->field_0 = kTable_ObserverLockOwner;
    self->field_4 = exe::CriticalSection_Create();
    return self;
}

// 694760
Object_12* function_694760(Object_12* self, s32* to, s32* to2, s32 arg2, s32* to3, s32* to4, u32) {
    for (; to != to2; to = advance(to, 4)) {
        if (*to != *to4) {
            ::game::checked::checkIterator(arg2 != 0);
            ::game::checked::checkIterator(addressOf(to3) < at<u32>(u32(arg2), 8));
            auto* p = advance(to3, 4);
            ::game::checked::checkIterator(arg2 != 0);
            ::game::checked::checkIterator(addressOf(to3) < at<u32>(u32(arg2), 8));
            *to3 = *to;
            to3 = p;
        }
    }
    self->field_4.address = addressOf(to3);
    self->field_0 = arg2;
    return self;
}

// 694F60
void ObserverEdgeArray_Erase(ObserverEdgeArray* self, s32 extra) {
    const u32 value_4 = self->field_4;
    auto* child_0 = self->field_0.get();
    s32 local{};
    local = extra;
    const s32 ptr = exe::STL_remove_observer_edge_ptr(child_0, child_0 + s32(value_4), &local);
    const u32 value = ptr - s32(self->field_0.address) >> 2;
    if (value > self->field_4) {
        if (value > self->field_8) {
            self->field_8 = value;
            auto* new_ = exe::operator_new(value * 4);
            auto* p = new_;
            for (u32 i = 0u; i < self->field_4; ++i) {
                if (p) p[i] = self->field_0.get()[i];
            }
            auto* child_02 = self->field_0.get();
            if (child_02) exe::free_BF6989(child_02);
            self->field_0.address = addressOf(new_);
        }
        for (u32 j = self->field_4; j < value; ++j) {
            auto* p2 = self->field_0.get() + j;
            if (p2) *p2 = 0;
        }
    }
    self->field_4 = value;
}

// 695940
void function_695940() {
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

// 696120
void ObserverDispatch_Slot0C(ObserverDispatch* self, s32 arg1, s32 arg2) {
    auto* get = exe::ObserverLockOwner_Get(self);
    auto* child_4 = get->field_4.get();
    struct { Object_17 part; u8 rest[4]; } local_{};
    Object_17& local = local_.part;
    local.field_4.address = addressOf(child_4);
    local.field_8 = kTable_WarningManager;
    local.field_C.address = addressOf(child_4);
    if (child_4) {
        call(imported(kImport_EnterCriticalSection), 0, {child_4});
        ++child_4->field_18;
    }
    auto* object_20 = g_E198E4.get();
    auto* child_42 = object_20->field_4.get();
    const u32 value = child_42 ? u32(s32(object_20->field_8.address - addressOf(child_42)) >> 2) : 0u;
    auto* child_43 = self->field_4.get();
    if (child_43 != advance(child_43, self->field_8 * 4)) {
        do {
            auto* child_44 = object_20->field_4.get();
            const s32 value_0 = child_43->field_0;
            local.field_0 = value_0;
            const u32 value2 = child_44 ? u32(s32(object_20->field_8.address - addressOf(child_44)) >> 2) : 0u;
            if (child_44 && value2 < u32(object_20->field_C - s32(addressOf(child_44)) >> 2)) {
                auto* p = &object_20->field_8;
                auto* p2 = (*p).get();
                p2->field_0 = value_0;
                (*p).address = addressOf(&p2->field_4);
            }
            else {
                auto* child_8 = object_20->field_8.get();
                ::game::checked::checkIteratorRange(addressOf(child_44), addressOf(child_8));
                exe::STL_inst(object_20, &local.field_10, object_20, child_8, &local);
            }
            object_20 = g_E198E4.get();
            child_43 = advance(child_43, 4);
        } while (child_43 != advance(self->field_4.get(), self->field_8 * 4));
    }
    auto* child_45 = object_20->field_4.get();
    const u32 value3 = child_45 ? u32(s32(object_20->field_8.address - addressOf(child_45)) >> 2) : 0u;
    for (u32 i = value; i != value3; ++i) {
        ::game::checked::checkIndex<4>(object_20, i);
        auto* p3 = &object_20->field_4;
        auto* object = advance((*p3).get(), s32(i * 4u))->get();
        if (object) {
            callVirtual(object->field_8.get(), 3, {self, arg1, arg2});
            object_20 = g_E198E4.get();
        }
    }
    exe::function_695D00(object_20, value, 0);
    auto* child_47 = local.field_4.get();
    if (child_47) {
        --child_47->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_47});
    }
}

// 696330
void ObserverEndpoint_NotifySlot04(ObserverEndpoint* self) {
    exe::ObserverEdges_DispatchSchedule(self, kFunction_ObserverEndpoint_InvokeCallbackSlot04);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::fn_66CF20), "auto_scene", "function_66CF20", GAME_MEMBER(function_66CF20)},
    {EXE_ROW(fn::scene::function_66D650), "auto_scene", "function_66D650", GAME_MEMBER(function_66D650)},
    {EXE_ROW(fn::scene::fn_66D820), "auto_scene", "function_66D820", GAME_MEMBER(function_66D820)},
    {EXE_ROW(fn::scene::fn_66E770), "auto_scene", "function_66E770", GAME_MEMBER(function_66E770)},
    {EXE_ROW(fn::scene::fn_684340), "auto_scene", "function_684340", GAME_CDECL(function_684340)},
    {EXE_ROW(fn::scene::CG_scalar_deleting_dtor), "auto_scene", "CG_scalar_deleting_dtor", GAME_MEMBER(CG_scalar_deleting_dtor)},
    {EXE_ROW(fn::scene::ObserverLockOwner_Construct), "auto_scene", "ObserverLockOwner_Construct", GAME_MEMBER(ObserverLockOwner_Construct)},
    {EXE_ROW(fn::scene::function_694760), "auto_scene", "function_694760", GAME_REGISTERS(function_694760)},
    {EXE_ROW(fn::other::BSP_ObserverEdgeArray_Erase), "auto_scene", "ObserverEdgeArray_Erase", GAME_REGISTERS(ObserverEdgeArray_Erase)},
    {EXE_ROW(fn::scene::fn_695940), "auto_scene", "function_695940", GAME_STDCALL(function_695940)},
    {EXE_ROW(fn::other::BSP_ObserverDispatch_Slot0C), "auto_scene", "ObserverDispatch_Slot0C", GAME_MEMBER(ObserverDispatch_Slot0C)},
    {EXE_ROW(fn::observerEndpoint::notifySlot04), "auto_scene", "ObserverEndpoint_NotifySlot04", GAME_MEMBER(ObserverEndpoint_NotifySlot04)},
};
extern "C" const x32::Fn k3a_0066CF20 = GAME_MEMBER(function_66CF20); extern "C" void k3_0066CF20(x32::Cpu& c) { k3a_0066CF20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0066D820 = GAME_MEMBER(function_66D820); extern "C" void k3_0066D820(x32::Cpu& c) { k3a_0066D820(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0066E770 = GAME_MEMBER(function_66E770); extern "C" void k3_0066E770(x32::Cpu& c) { k3a_0066E770(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00684340 = GAME_CDECL(function_684340); extern "C" void k3_00684340(x32::Cpu& c) { k3a_00684340(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00694F60 = GAME_REGISTERS(ObserverEdgeArray_Erase); extern "C" void k3_00694F60(x32::Cpu& c) { k3a_00694F60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00695940 = GAME_STDCALL(function_695940); extern "C" void k3_00695940(x32::Cpu& c) { k3a_00695940(c); }   // K3 direct target
// k3_00696120 moved to shared/observers.cpp (17/12 lane B: laneE7 d1ab0ac94 made that row the winner; k3verify B10.62)
extern "C" const x32::Fn k3a_00696330 = GAME_MEMBER(ObserverEndpoint_NotifySlot04); extern "C" void k3_00696330(x32::Cpu& c) { k3a_00696330(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
