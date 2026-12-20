// xscene5ca970e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscene5ca970e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene5ca970e {
namespace {
// 5CA970
Object_2* function_5CA970(Object_1* self, Object_2* object, s32 arg2, s32 arg3, s32 arg4) {
    const s32 value_4 = self->field_4;
    s32 value_42{};
    s32 value{};
    s32 value2{};
    if (value_4 != 0) {
        const s32 value_8 = self->field_8;
        const s32 value3 = (value_8 - value_4) / 52;
        if (value3 != 0) {
            ::game::checked::checkIteratorRange(value_4, value_8);
            ::game::checked::checkIteratorOwner(arg2, addressOf(self));
            const s32 value4 = (arg3 - value_4) / 52;
            value2 = value4;
            exe::function_5CA5B0(self, arg2, arg3, 1, arg4);
            value_42 = self->field_4;
            ::game::checked::checkIteratorRange(value_42, self->field_8);
            value = s32(u32(value_42) + u32(value2) * 52u);
            ::game::checked::checkIteratorPoint(self, value);
            object->field_0.address = addressOf(self);
            object->field_4 = value;
            return object;
        }
    }
    value2 = 0;
    exe::function_5CA5B0(self, arg2, arg3, 1, arg4);
    value_42 = self->field_4;
    ::game::checked::checkIteratorRange(value_42, self->field_8);
    value = s32(u32(value_42) + u32(value2) * 52u);
    ::game::checked::checkIteratorPoint(self, value);
    object->field_0.address = addressOf(self);
    object->field_4 = value;
    return object;
}

// 5CF460
ChatOverlayLine* ChatOverlayLine_CopyConstruct(ChatOverlayLine* self, Object_6* object) {
    self->field_0 = object->field_0;
    exe::WideString_CopyConstruct(&self->field_4, &object->field_4);
    auto* string = &self->field_C;
    auto* string2 = &object->field_4.field_8;
    string->length = 0;
    string->characters.address = 0;
    string->assign(*string2);
    self->field_14 = object->field_4.field_10;
    return self;
}

// 5CF4F0
ChatHistoryLine* ChatHistoryLine_CopyConstruct(ChatHistoryLine* self, Object_7* object) {
    exe::WideString_CopyConstruct(self, object);
    auto* string = &self->field_8;
    auto* string2 = &object->field_8;
    string->length = 0;
    string->characters.address = 0;
    string->assign(*string2);
    self->field_10 = object->field_10;
    return self;
}

// 5F9710
bool Unit_IsKind9Or45Or46(Unit* self) {
    if (!callVirtual<bool>(self, 23, {9}) && !callVirtual<bool>(self, 23, {69}) && !callVirtual<bool>(self, 23, {70})) return false;
    return true;
}

// 5FF330
StringMapCI* StringMapCI_NodeValue_Construct(StringMapCI* self, String* string, PooledStringList* pooledStringList) {
    self->field_0 = 0;
    self->field_4 = 0;
    as<String>(self)->assign(*string);
    exe::PooledStringList_CopyConstruct(&self->field_8, pooledStringList);
    return self;
}

// 5FF4D0
// to polish: 2 places without a name
String* NativeStringRecord_CopyConstruct(String* self, String* string) {
    self->length = 0;
    self->characters.address = 0;
    self->assign(*string);
    exe::PooledStringList_CopyConstruct(advance(self, 8), advance(string, 8));
    return self;
}

// 604A50
bool Entity_IsKind17AndReady(Entity* self) {
    if (callVirtual<bool>(self, 23 /* IsKindOf */, {23}) && self->field_C24 == 0) return true;
    return false;
}

// 60C610
void Entity_InheritRaceAndActivate(Entity* self) {
    exe::Entity_InheritRaceAndActivate(self);
}

// 622F90
// to polish: 2 places without a name
String* NativeStringPairInt_Construct(String* self, String* string, String* string2) {
    self->length = 0;
    self->characters.address = 0;
    self->assign(*string);
    auto* pooledStringList = as<PooledStringList>(advance(self, 8));
    pooledStringList->field_0 = 0;
    pooledStringList->field_4 = 0;
    as<String>(pooledStringList)->assign(*string2);
    pooledStringList->field_8 = at<s32>(string2, 8);
    return self;
}

// 6646F0
Object_14* function_6646F0(Length_error_std* self, Object_14* object, u16* to) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    bool yes{};
    u32 value{};
    if (child_42->field_15 == 0) {
        const u32 to2 = *to;
        value = 1u;
        for (;;) {
            yes = u16(to2) < child_42->field_C;
            value = (value & 0xFFFFFF00u) | yes;
            auto* object2 = !yes ? child_42->field_8.get() : child_42->field_0.get();
            if (object2->field_15 != 0) break;
            child_42 = object2;
        }
    }
    else {
        yes = true;
        child_42 = child_4;
        value = 1u;
    }
    Object_15 local{};
    local.field_4.address = addressOf(child_42);
    local.length_error_std_0.address = addressOf(self);
    Object_16* child_43{};
    Object_17* result{};
    Object_16* child_44{};
    if (!yes) {
        child_44 = child_42;
    }
    else {
        if (child_42 == self->field_4->field_0.get()) {
            value = 1u;
            result = exe::function_663630(self, &local, value, child_42, to);
            child_43 = result->field_4.get();
            object->length_error_std_0.address = result->length_error_std_0.address;
            object->field_4.address = addressOf(child_43);
            object->field_8 = 1;
            return object;
        }
        exe::function_655280(&local);
        child_44 = local.field_4.get();
    }
    if (child_44->field_C >= *to) {
        object->length_error_std_0.address = local.length_error_std_0.address;
        object->field_4.address = addressOf(child_44);
        object->field_8 = 0;
        return object;
    }
    result = exe::function_663630(self, &local, value, child_42, to);
    child_43 = result->field_4.get();
    object->length_error_std_0.address = result->length_error_std_0.address;
    object->field_4.address = addressOf(child_43);
    object->field_8 = 1;
    return object;
}

// 6658D0
Object_15* function_6658D0(Length_error_std* self, Object_15* object, Length_error_std* length_error_std, Object_16* object2, u16* to) {
    Object_15& local2 = argumentObject<Object_15>(2);
    if (self->field_8 == 0) {
        exe::function_663630(self, object, 1, self->field_4, local2.field_8);
        return object;
    }
    auto* child_0 = self->field_4->field_0.get();
    auto* length_error_std_0 = local2.length_error_std_0.get();
    ::game::checked::checkIteratorOwner(addressOf(length_error_std_0), addressOf(self));
    auto* child_4 = local2.field_4.get();
    Object_14 local{};
    u16* child_8{};
    if (child_4 == child_0) {
        child_8 = local2.field_8.get();
        if (*child_8 < child_4->field_C) {
            exe::function_663630(self, object, 1, child_4, child_8);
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
                exe::function_663630(self, object, 0, child_82, child_8);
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
                exe::function_655280(&local2);
                const u32 child_84 = *child_8;
                auto* child_43 = local2.field_4.get();
                if (child_43->field_C < u16(child_84)) {
                    if (child_43->field_8->field_15 == 0) {
                        exe::function_663630(self, object, 1, child_4, child_8);
                        return object;
                    }
                    exe::function_663630(self, object, 0, child_43, child_8);
                    return object;
                }
                yes = child_4->field_C >= u16(child_84);
            }
            if (!yes) {
                local.field_4.address = self->field_4.address;
                local2.length_error_std_0.address = addressOf(length_error_std_0);
                local2.field_4.address = addressOf(child_4);
                local.length_error_std_0.address = addressOf(self);
                exe::function_57F5F0(&local2);
                const bool result = exe::function_57E840(&local2, &local);
                auto* child_44 = local2.field_4.get();
                if (result || *child_8 < child_44->field_C) {
                    if (child_4->field_8->field_15 == 0) {
                        exe::function_663630(self, object, 1, child_44, child_8);
                        return object;
                    }
                    exe::function_663630(self, object, 0, child_4, child_8);
                    return object;
                }
            }
        }
    }
    auto* result2 = exe::function_6646F0(self, &local, child_8);
    object->length_error_std_0.address = result2->length_error_std_0.address;
    object->field_4.address = result2->field_4.address;
    return object;
}

// 669350
IntMapRecord* IntMapRecord_Assign(IntMapRecord* self, s32* to) {
    auto* object = as<Object_19>(to + 1);
    auto* object2 = &self->field_4;
    self->field_0 = *to;
    if (object2 != object) {
        auto* child_4 = object2->field_4.get();
        u32 local[2]{};
        exe::function_6641B0(object2, local, object2, *child_4, object2, child_4);
        exe::function_65CE20(object2, object);
    }
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::function_5CA970), "auto_scene", "function_5CA970", GAME_MEMBER(function_5CA970)},
    {EXE_ROW(fn::other::BSP_ChatOverlayLine_CopyConstruct), "auto_scene", "ChatOverlayLine_CopyConstruct", GAME_MEMBER(ChatOverlayLine_CopyConstruct)},
    {EXE_ROW(fn::other::BSP_ChatHistoryLine_CopyConstruct), "auto_scene", "ChatHistoryLine_CopyConstruct", GAME_MEMBER(ChatHistoryLine_CopyConstruct)},
    {EXE_ROW(fn::models::BSP_Unit_IsKind9Or45Or46), "auto_scene", "Unit_IsKind9Or45Or46", GAME_MEMBER(Unit_IsKind9Or45Or46)},
    {EXE_ROW(fn::other::BSP_StringMapCI_NodeValue_Construct), "auto_scene", "StringMapCI_NodeValue_Construct", GAME_MEMBER(StringMapCI_NodeValue_Construct)},
    {EXE_ROW(fn::scene::NativeStringRecord_CopyConstruct), "auto_scene", "NativeStringRecord_CopyConstruct", GAME_MEMBER(NativeStringRecord_CopyConstruct)},
    {EXE_ROW(fn::models::BSP_Entity_IsKind17AndReady), "auto_scene", "Entity_IsKind17AndReady", GAME_MEMBER(Entity_IsKind17AndReady)},
    {EXE_ROW(fn::scene::Entity_InheritRaceAndActivate), "auto_scene", "Entity_InheritRaceAndActivate", GAME_MEMBER(Entity_InheritRaceAndActivate)},
    {EXE_ROW(fn::other::BSP_NativeStringPairInt_Construct_00622F90), "auto_scene", "NativeStringPairInt_Construct", GAME_MEMBER(NativeStringPairInt_Construct)},
    {EXE_ROW(fn::scene::fn_6646F0), "auto_scene", "function_6646F0", GAME_MEMBER(function_6646F0)},
    {EXE_ROW(fn::scene::function_6658D0), "auto_scene", "function_6658D0", GAME_MEMBER(function_6658D0)},
    {EXE_ROW(fn::other::BSP_IntMapRecord_Assign_00669350), "auto_scene", "IntMapRecord_Assign", GAME_MEMBER(IntMapRecord_Assign)},
};
extern "C" const x32::Fn k3a_005CF460 = GAME_MEMBER(ChatOverlayLine_CopyConstruct); extern "C" void k3_005CF460(x32::Cpu& c) { k3a_005CF460(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005CF4F0 = GAME_MEMBER(ChatHistoryLine_CopyConstruct); extern "C" void k3_005CF4F0(x32::Cpu& c) { k3a_005CF4F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005F9710 = GAME_MEMBER(Unit_IsKind9Or45Or46); extern "C" void k3_005F9710(x32::Cpu& c) { k3a_005F9710(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005FF330 = GAME_MEMBER(StringMapCI_NodeValue_Construct); extern "C" void k3_005FF330(x32::Cpu& c) { k3a_005FF330(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00622F90 = GAME_MEMBER(NativeStringPairInt_Construct); extern "C" void k3_00622F90(x32::Cpu& c) { k3a_00622F90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006646F0 = GAME_MEMBER(function_6646F0); extern "C" void k3_006646F0(x32::Cpu& c) { k3a_006646F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00669350 = GAME_MEMBER(IntMapRecord_Assign); extern "C" void k3_00669350(x32::Cpu& c) { k3a_00669350(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
