// xsave96d4d0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsave96d4d0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsave96d4d0e {
namespace {
// 96D4D0
s32 HitWarning_SaveArchive(HitWarning* self, Object_2* object) {
    exe::Warning_SaveArchive(self, object);
    callVirtual(object, 3, {0, kText_entity, 4, self->field_80});
    return callVirtual<s32>(object, 3, {0, kText_areaexclusion, 3, self->field_84});
}

// 96E3A0
void ArchiveWriter_SaveEntitySet(ArchiveWriter* self, Object_4* object, s32 arg1, s32 arg2) {
    callVirtual(self, 1, {arg1, arg2});
    auto* child_0 = object->field_4.field_4->field_0.get();
    auto* object2 = &object->field_4;
    Object_6 local{};
    local.field_4.address = addressOf(child_0);
    local.field_0.address = addressOf(object2);
    s32 value = 0;
    for (;;) {
        local.field_C.address = object2->field_4.address;
        if (!local.field_0.address || local.field_0.address != addressOf(object2))
            call(::game::exe::fn::crt::invalidParameter, 0);
        if (child_0 == local.field_C.get()) {
            callVirtual(self, 2);
            return;
        }
        if (!local.field_0.address) call(::game::exe::fn::crt::invalidParameter, 0);
        if (local.field_4.address == at<u32>(local.field_0.address, 4))
            call(::game::exe::fn::crt::invalidParameter, 0);
        callVirtual(self, 3, {1, value, 1, child_0->field_C});
        exe::function_96A070(&local);
        child_0 = local.field_4.get();
        ++value;
    }
}

// 96E460
void ArchiveWriter_SaveIntSet(ArchiveWriter* self, Object_8* object, s32 arg1, s32 arg2) {
    callVirtual(self, 1, {arg1, arg2});
    auto* child_0 = object->field_4.field_4->field_0.get();
    auto* object2 = &object->field_4;
    Object_10 local{};
    local.field_4.address = addressOf(child_0);
    local.field_0.address = addressOf(object2);
    s32 value = 0;
    for (;;) {
        local.field_C.address = object2->field_4.address;
        if (!local.field_0.address || local.field_0.address != addressOf(object2))
            call(::game::exe::fn::crt::invalidParameter, 0);
        if (child_0 == local.field_C.get()) {
            callVirtual(self, 2);
            return;
        }
        if (!local.field_0.address) call(::game::exe::fn::crt::invalidParameter, 0);
        if (local.field_4.address == at<u32>(local.field_0.address, 4))
            call(::game::exe::fn::crt::invalidParameter, 0);
        callVirtual(self, 3, {1, value, 1, child_0->field_C});
        exe::function_969B50(&local);
        child_0 = local.field_4.get();
        ++value;
    }
}

// 96E520
void ArchiveWriter_SaveBoolSet(ArchiveWriter* self, Object_12* object, s32 arg1, s32 arg2) {
    callVirtual(self, 1, {arg1, arg2});
    auto* object2 = as<Object_14>(advance(object, 4));
    auto* child_4 = (*object->field_8.get()).get();
    Object_13 local{};
    local.field_4.address = addressOf(child_4);
    local.field_0.address = addressOf(object2);
    s32 value = 0;
    for (;;) {
        local.field_C.address = object2->field_4.address;
        if (!local.field_0.address || local.field_0.address != addressOf(object2))
            call(::game::exe::fn::crt::invalidParameter, 0);
        if (child_4 == local.field_C.get()) {
            callVirtual(self, 2);
            return;
        }
        if (!local.field_0.address) call(::game::exe::fn::crt::invalidParameter, 0);
        if (local.field_4.address == at<u32>(local.field_0.address, 4))
            call(::game::exe::fn::crt::invalidParameter, 0);
        callVirtual(self, 3, {1, value, 3, child_4->field_C});
        exe::function_96A200(&local);
        child_4 = local.field_4.get();
        ++value;
    }
}

// 96F6A0
Object_17* function_96F6A0(Length_error_std* self, Object_17* object, u32 arg2, Object_18* object2, u8* to) {
    if (u32(self->field_8) >= u32(-2)) {
        CharacterString characterString{};
        characterString.field_18 = 15;
        characterString.field_14 = 0;
        characterString.field_4 = 0;
        exe::CharacterString_AssignCounted(&characterString, kText_map_set_T_too_long, 19);
        struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
        Logic_error_std& logic_error_std = logic_error_std_.part;
        exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
        logic_error_std.field_0 = kTable_length_error_std;
        exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    }
    auto* child_4 = self->field_4.get();
    auto* result = exe::function_96B640(child_4, object2, child_4, to, 0);
    auto* child_42 = self->field_4.get();
    ++self->field_8;
    if (object2 == child_42) {
        child_42->field_4.address = addressOf(result);
        self->field_4->field_0.address = addressOf(result);
        self->field_4->field_8.address = addressOf(result);
    }
    else if (u8(arg2) == 0) {
        object2->field_8.address = addressOf(result);
        auto* child_43 = self->field_4.get();
        if (object2 == child_43->field_8.get()) child_43->field_8.address = addressOf(result);
    }
    else {
        object2->field_0.address = addressOf(result);
        auto* child_44 = self->field_4.get();
        if (object2 == child_44->field_0.get()) child_44->field_0.address = addressOf(result);
    }
    auto* p = &result->field_4;
    auto* child_45 = result;
    while (child_45->field_4->field_D == 0) {
        auto* p2 = (*p).get();
        auto* child_46 = p2->field_4.get();
        if (p2 == child_46->field_0.get()) {
            auto* child_8 = child_46->field_8.get();
            if (child_8->field_D == 0) {
                p2->field_D = 1;
                child_8->field_D = 1;
                (*p)->field_4->field_D = 0;
                child_45 = (*p)->field_4.get();
            }
            else {
                if (child_45 == p2->field_8.get()) {
                    exe::function_9699A0(self, p2);
                }
                else {
                    p2 = child_45;
                }
                p2->field_4->field_D = 1;
                p2->field_4->field_4->field_D = 0;
                exe::function_9699F0(self, p2->field_4->field_4);
                child_45 = p2;
            }
        }
        else {
            auto* child_0 = child_46->field_0.get();
            if (child_0->field_D == 0) {
                p2->field_D = 1;
                child_0->field_D = 1;
                (*p)->field_4->field_D = 0;
                child_45 = (*p)->field_4.get();
            }
            else {
                if (child_45 == p2->field_0.get()) {
                    exe::function_9699F0(self, p2);
                }
                else {
                    p2 = child_45;
                }
                p2->field_4->field_D = 1;
                p2->field_4->field_4->field_D = 0;
                auto* child_47 = p2->field_4->field_4.get();
                auto* child_82 = child_47->field_8.get();
                child_47->field_8.address = child_82->field_0.address;
                auto* child_02 = child_82->field_0.get();
                if (child_02->field_E == 0) child_02->field_4.address = addressOf(child_47);
                child_82->field_4.address = child_47->field_4.address;
                auto* child_48 = self->field_4.get();
                if (child_47 == child_48->field_4.get()) {
                    child_48->field_4.address = addressOf(child_82);
                }
                else {
                    auto* child_49 = child_47->field_4.get();
                    if (child_47 == child_49->field_0.get()) {
                        child_49->field_0.address = addressOf(child_82);
                    }
                    else {
                        child_49->field_8.address = addressOf(child_82);
                    }
                }
                child_82->field_0.address = addressOf(child_47);
                child_47->field_4.address = addressOf(child_82);
                child_45 = p2;
            }
        }
        p = &child_45->field_4;
    }
    self->field_4->field_4->field_D = 1;
    object->field_4.address = addressOf(result);
    object->length_error_std_0.address = addressOf(self);
    return object;
}

// 970F00
s32 function_970F00(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    const s32 allocate2 = addressOf(allocate(28u));
    if (allocate2 != 0) exe::function_96F0E0(allocate2, arg1, arg2, arg3, arg4, arg5);
    return allocate2;
}

// 971190
Object_21* function_971190(Length_error_std* self, Object_21* object, u16* to) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    u32 value{};
    bool yes{};
    if (child_42->field_F == 0) {
        const u32 to2 = *to;
        value = 1u;
        for (;;) {
            yes = u16(to2) < at<u16>(child_42, 12);
            value = (value & 0xFFFFFF00u) | yes;
            auto* object2 = !yes ? child_42->field_8.get() : child_42->field_0.get();
            if (object2->field_F != 0) break;
            child_42 = object2;
        }
    }
    else {
        yes = true;
        child_42 = child_4;
        value = 1u;
    }
    Object_22 local{};
    local.field_4.address = addressOf(child_42);
    local.length_error_std_0.address = addressOf(self);
    Object_18* child_43{};
    Object_23* result{};
    Object_18* child_44{};
    if (!yes) {
        child_44 = child_42;
    }
    else {
        if (child_42 == self->field_4->field_0.get()) {
            value = 1u;
            result = exe::function_96F2C0(self, &local, value, child_42, to);
            child_43 = result->field_4.get();
            object->length_error_std_0.address = result->length_error_std_0.address;
            object->field_4.address = addressOf(child_43);
            object->field_8 = 1;
            return object;
        }
        exe::function_969FE0(&local);
        child_44 = local.field_4.get();
    }
    if (at<u16>(child_44, 12) >= *to) {
        object->length_error_std_0.address = local.length_error_std_0.address;
        object->field_4.address = addressOf(child_44);
        object->field_8 = 0;
        return object;
    }
    result = exe::function_96F2C0(self, &local, value, child_42, to);
    child_43 = result->field_4.get();
    object->length_error_std_0.address = result->length_error_std_0.address;
    object->field_4.address = addressOf(child_43);
    object->field_8 = 1;
    return object;
}

// 971310
Object_24* function_971310(Length_error_std* self, Object_24* object, u8* to) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    u32 value{};
    bool yes{};
    if (child_42->field_E == 0) {
        const u32 to2 = *to;
        value = 1u;
        for (;;) {
            yes = u8(to2) < child_42->field_C;
            value = (value & 0xFFFFFF00u) | yes;
            auto* object2 = !yes ? child_42->field_8.get() : child_42->field_0.get();
            if (object2->field_E != 0) break;
            child_42 = object2;
        }
    }
    else {
        yes = true;
        child_42 = child_4;
        value = 1u;
    }
    Object_17 local{};
    local.field_4.address = addressOf(child_42);
    local.length_error_std_0.address = addressOf(self);
    Object_17* result{};
    Object_18* child_43{};
    Object_18* child_44{};
    if (!yes) {
        child_43 = child_42;
    }
    else {
        if (child_42 == self->field_4->field_0.get()) {
            value = 1u;
            result = exe::function_96F6A0(self, &local, value, child_42, to);
            child_44 = result->field_4.get();
            object->length_error_std_0.address = result->length_error_std_0.address;
            object->field_4.address = addressOf(child_44);
            object->field_8 = 1;
            return object;
        }
        exe::function_96A170(&local);
        child_43 = local.field_4.get();
    }
    if (child_43->field_C >= *to) {
        object->length_error_std_0.address = local.length_error_std_0.address;
        object->field_4.address = addressOf(child_43);
        object->field_8 = 0;
        return object;
    }
    result = exe::function_96F6A0(self, &local, value, child_42, to);
    child_44 = result->field_4.get();
    object->length_error_std_0.address = result->length_error_std_0.address;
    object->field_4.address = addressOf(child_44);
    object->field_8 = 1;
    return object;
}

// 976C60
void EntityWarning_LoadArchive(EntityWarning* self, Observer* observer) {
    Ref<Observer> local{};
    local.address = addressOf(observer);
    auto* local2 = local.get();
    exe::Warning_LoadArchive(self, local2);
    struct { Observer part; u8 rest[4]; } observer2_{};
    Observer& observer2 = observer2_.part;
    local.address = addressOf(&observer2);
    callVirtual(local2, 4, {0, kText_entity, 4, &local});
    auto* local3 = local.get();
    self->observer_80.address = addressOf(local3);
    exe::Observer_RegisterPair(local3, &self->field_6C);
}

// 976E40
s32 ReconWarning_LoadArchive(ReconWarning* self, Observer* observer) {
    Ref<Observer> local{};
    local.address = addressOf(observer);
    auto* local2 = local.get();
    exe::EntityWarning_LoadArchive(self, local2);
    callVirtual(local2, 4, {0, kText_oldLevel, 1, &local});
    self->observer_84.address = local.address;
    callVirtual(local2, 4, {0, kText_newLevel, 1, &local});
    self->observer_88.address = local.address;
    callVirtual(local2, 4, {0, kText_position, 5, &self->field_8C});
    return callVirtual<s32>(local2, 4, {0, kText_player, 3, &self->field_98});
}

x32::Rep rows[] = {
    {EXE_ROW(fn::save::HitWarning_SaveArchive), "auto_save", "HitWarning_SaveArchive", GAME_MEMBER(HitWarning_SaveArchive)},
    {EXE_ROW(fn::files::BSP_ArchiveWriter_SaveEntitySet), "auto_save", "ArchiveWriter_SaveEntitySet", GAME_REGISTERS(ArchiveWriter_SaveEntitySet)},
    {EXE_ROW(fn::files::BSP_ArchiveWriter_SaveIntSet), "auto_save", "ArchiveWriter_SaveIntSet", GAME_REGISTERS(ArchiveWriter_SaveIntSet)},
    {EXE_ROW(fn::files::BSP_ArchiveWriter_SaveBoolSet), "auto_save", "ArchiveWriter_SaveBoolSet", GAME_REGISTERS(ArchiveWriter_SaveBoolSet)},
    {EXE_ROW(fn::save::fn_96F6A0), "auto_save", "function_96F6A0", GAME_MEMBER(function_96F6A0)},
    {EXE_ROW(fn::save::function_970F00), "auto_save", "function_970F00", GAME_STDCALL(function_970F00)},
    {EXE_ROW(fn::save::function_971190), "auto_save", "function_971190", GAME_MEMBER(function_971190)},
    {EXE_ROW(fn::save::fn_971310), "auto_save", "function_971310", GAME_MEMBER(function_971310)},
    {EXE_ROW(fn::files::BSP_EntityWarning_LoadArchive), "auto_save", "EntityWarning_LoadArchive", GAME_MEMBER(EntityWarning_LoadArchive)},
    {EXE_ROW(fn::save::ReconWarning_LoadArchive), "auto_save", "ReconWarning_LoadArchive", GAME_MEMBER(ReconWarning_LoadArchive)},
};
extern "C" const x32::Fn k3a_0096E3A0 = GAME_REGISTERS(ArchiveWriter_SaveEntitySet); extern "C" void k3_0096E3A0(x32::Cpu& c) { k3a_0096E3A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0096E460 = GAME_REGISTERS(ArchiveWriter_SaveIntSet); extern "C" void k3_0096E460(x32::Cpu& c) { k3a_0096E460(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0096E520 = GAME_REGISTERS(ArchiveWriter_SaveBoolSet); extern "C" void k3_0096E520(x32::Cpu& c) { k3a_0096E520(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0096F6A0 = GAME_MEMBER(function_96F6A0); extern "C" void k3_0096F6A0(x32::Cpu& c) { k3a_0096F6A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00971310 = GAME_MEMBER(function_971310); extern "C" void k3_00971310(x32::Cpu& c) { k3a_00971310(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00976C60 = GAME_MEMBER(EntityWarning_LoadArchive); extern "C" void k3_00976C60(x32::Cpu& c) { k3a_00976C60(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
