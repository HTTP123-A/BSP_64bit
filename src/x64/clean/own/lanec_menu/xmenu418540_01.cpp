// xmenu418540_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/ships/lever_rates.h"
#include "own/auto/checked_iterators.h"
#include "xmenu418540_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmenu418540 {
namespace {
// 418540
s32 STL_allocator_allocate(u32 arg1) {
    u32 local{};
    local = arg1;
    u32 local2 = local;
    if (local2 == 0u) {
        local2 = 0u;
    }
    else if (0xFFFFFFFFu / local2 == 0u) {
        local = 0u;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, s32(game::exe::var::rdata::rdata_E03CC0));
        return {};
    }
    return addressOf(allocate(local2));
}

// 41C630
void STL_ByteRange_Fill(u8* first, u8* last, u8* value) {
    for (; first != last; ++first) *first = *value;
}

// 41C650
s32 STL_ByteRange_CopyBackwardMemmove(s32 arg1, s32 arg2, s32 arg3) {
    const s32 value = arg2 - arg1;
    const s32 value2 = arg3 - value;
    if (value > 0) exe::memmove_s(value2, value, arg1, value);
    return value2;
}

// 41D7D0
Object_42* STL_inst_41D7D0(Object_41* self, Object_42* object, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    checked::checkIteratorOwner(arg2, arg4);
    if (arg3 != arg5) {
        const s32 value = self->field_8 - arg5;
        const s32 value2 = value + arg3;
        if (value > 0) exe::memmove_s(arg3, value, arg5, value);
        self->field_8 = value2;
    }
    object->field_4 = arg3;
    object->field_0 = arg2;
    return object;
}

// 41E630
s32 STL_ByteRange_CopyMemmove(s32 arg1, s32 arg2, s32 arg3) {
    const s32 value = arg2 - arg1;
    const s32 value2 = value + arg3;
    if (arg2 != arg1) exe::memmove_s(arg3, value, arg1, value);
    return value2;
}

// 41F450
void* STL_ByteRange_FillN(Object_43* first, s32 count, u8* value) {
    auto* object = first;
    for (s32 i = count; i != 0; --i) {
        object->items_0[0] = *value;
        object = advance(object, 1);
    }
    return as<void>(advance(first, count));
}

// 420DD0
void STL_inst_420DD0(Object_44* self, u32, s32 arg2, u32 arg3, u8* to) {
    Object_45 local{};
    local.field_0.address = addressOf(to);
    const s32 value_4 = self->field_4;
    part<u8>(local.field_0, 0) = *local.field_0.get();
    const u32 value = value_4 != 0 ? u32(self->field_C - value_4) : 0u;
    if (arg3 == 0u) return;
    const s32 value2 = value_4 != 0 ? self->field_8 - value_4 : 0;
    if (u32(-1 - value2) < arg3) exe::function_4200D0();
    const s32 value3 = value_4 != 0 ? self->field_8 - value_4 : 0;
    if (value >= u32(value3 + s32(arg3))) {
        const s32 value_8 = self->field_8;
        if (u32(value_8 - arg2) >= arg3) {
            const s32 value4 = value_8 - s32(arg3);
            self->field_8 = exe::STL_ByteRange_CopyMemmove(value4, value_8, value_8);
            exe::STL_ByteRange_CopyBackwardMemmove(arg2, value4, value_8);
            exe::STL_ByteRange_Fill(arg2, arg2 + s32(arg3), &local);
            return;
        }
        exe::STL_ByteRange_CopyMemmove(arg2, value_8, arg2 + s32(arg3));
        const s32 value_82 = self->field_8;
        exe::STL_ByteRange_FillN(value_82, arg2 - value_82 + s32(arg3), &local);
        self->field_8 += s32(arg3);
        exe::STL_ByteRange_Fill(arg2, self->field_8 - s32(arg3), &local);
        return;
    }
    const s32 value5 = value >> 1;
    u32 value6 = u32(-1 - value5) >= value ? u32(s32(value) + value5) : 0u;
    const s32 value7 = value_4 != 0 ? self->field_8 - value_4 : 0;
    if (value6 < u32(value7 + s32(arg3))) {
        const s32 value8 = value_4 != 0 ? self->field_8 - value_4 : 0;
        value6 = value8 + s32(arg3);
    }
    const s32 allocate2 = exe::STL_allocator_allocate(value6);
    const s32 value_42 = self->field_4;
    const s32 value9 = arg2 - value_42;
    const s32 value10 = value9 + allocate2;
    if (arg2 != value_42) exe::memmove_s(allocate2, value9, value_42, value9);
    const s32 fillN = exe::STL_ByteRange_FillN(value10, arg3, &local);
    const s32 value_83 = self->field_8;
    const s32 value11 = value_83 - arg2;
    if (value_83 != arg2) exe::memmove_s(fillN, value11, arg2, value11);
    const s32 value_43 = self->field_4;
    const s32 value12 = value_43 != 0 ? self->field_8 - value_43 : 0;
    const s32 value13 = s32(arg3) + value12;
    if (value_43 != 0) exe::free(value_43);
    self->field_4 = allocate2;
    self->field_C = allocate2 + s32(value6);
    self->field_8 = allocate2 + value13;
}

// 4219A0
void STL_ByteVector_ResizeFill(Object_46* self, u32 arg1, s32 arg2) {
    s32 local2{};
    local2 = arg2;
    const s32 value_4 = self->field_4;
    const u32 value = value_4 != 0 ? u32(self->field_8 - value_4) : 0u;
    if (value < arg1) {
        const s32 value2 = value_4 != 0 ? self->field_8 - value_4 : 0;
        const s32 value_8 = self->field_8;
        checked::checkIteratorRange(value_4, value_8);
        exe::STL_inst(self, self, value_8, s32(arg1) - value2, &local2);
        return;
    }
    if (value_4 != 0) {
        const s32 value_82 = self->field_8;
        if (arg1 < u32(value_82 - value_4)) {
            checked::checkIteratorRange(value_4, value_82);
            const s32 value_42 = self->field_4;
            checked::checkIteratorRange(value_42, self->field_8);
            const s32 value3 = s32(arg1) + value_42;
            checked::checkIteratorPoint(self, value3);
            Object_47 local{};
            local.field_4 = value_42;
            exe::STL_inst_41D7D0(self, &local, self, value3, self, value_82);
        }
    }
}

// 460750
void STL_Vector_InsertN(Object_1* self, u32, s32 arg2, u32 arg3, s32 arg4) {
    struct { MovieRecord part; u8 rest[4]; } movieRecord_{};
    MovieRecord& movieRecord = movieRecord_.part;
    movieRecord.field_5C.address = addressOf(self);
    exe::MovieRecord_CopyConstruct(&movieRecord, arg4);
    const s32 value_4 = self->field_4;
    u32 value{};
    if (value_4 == 0) {
        value = 0u;
    }
    else {
        const u32 value2 = (self->field_C - value_4) / 88;
        value = value2;
    }
    if (arg3 != 0u) {
        s32 value3{};
        if (value_4 == 0) {
            value3 = 0;
        }
        else {
            const s32 value4 = (self->field_8 - value_4) / 88;
            value3 = value4;
        }
        if (u32(s32(maxItems(88)) - value3) < arg3) exe::function_45FCA0();
        s32 value5{};
        if (value_4 == 0) {
            value5 = 0;
        }
        else {
            const s32 value6 = (self->field_8 - value_4) / 88;
            value5 = value6;
        }
        if (value >= u32(value5 + s32(arg3))) {
            const s32 value_8 = self->field_8;
            const u32 value7 = (value_8 - arg2) / 88;
            if (value7 >= arg3) {
                const s32 value8 = arg3 * 88;
                const s32 value9 = value_8 - value8;
                self->field_8 = exe::function_460280(self, value9, value_8, value_8);
                exe::function_45FD10(arg2, value9, value_8);
                exe::function_45FAF0(arg2, value8 + arg2, &movieRecord);
            }
            else {
                const s32 value10 = arg3 * 88;
                exe::function_460280(self, arg2, value_8, value10 + arg2);
                const s32 value_82 = self->field_8;
                const s32 value11 = (value_82 - arg2) / 88;
                exe::function_4600E0(self, value_82, s32(arg3) - value11, &movieRecord);
                self->field_8 += value10;
                exe::function_45FAF0(arg2, self->field_8 - value10, &movieRecord);
            }
        }
        else {
            const s32 value12 = value >> 1;
            auto* bad_alloc_std = u32(s32(maxItems(88)) - value12) >= value ? pointer<Bad_alloc_std>(s32(value) + value12) : nullptr;
            s32 value13{};
            if (value_4 == 0) {
                value13 = 0;
            }
            else {
                const s32 value14 = (self->field_8 - value_4) / 88;
                value13 = value14;
            }
            if (addressOf(bad_alloc_std) < u32(value13 + s32(arg3))) {
                bad_alloc_std = pointer<Bad_alloc_std>(exe::function_453710(self) + s32(arg3));
            }
            const s32 result = exe::function_45C220(bad_alloc_std);
            const s32 value_42 = self->field_4;
            movieRecord.field_58 = 0;
            const s32 result2 = exe::function_4600E0(self, exe::function_45FBA0(value_42, arg2, result, self, result, at<s32>(&movieRecord, 88)), arg3, &movieRecord);
            const s32 value_83 = self->field_8;
            movieRecord.field_58 = 0;
            exe::function_45FBA0(arg2, value_83, result2, self, result2, at<s32>(&movieRecord, 88));
            const s32 value_43 = self->field_4;
            s32 value15{};
            if (value_43 == 0) {
                value15 = 0;
            }
            else {
                const s32 value16 = (self->field_8 - value_43) / 88;
                value15 = value16;
            }
            const s32 value17 = s32(arg3) + value15;
            if (value_43 != 0) {
                exe::function_4601B0(value_43, self->field_8);
                exe::free(self->field_4);
            }
            self->field_C = s32(addressOf(bad_alloc_std)) * 88 + result;
            self->field_8 = value17 * 88 + result;
            self->field_4 = result;
        }
    }
    exe::SceneRecord_DestroyEightStrings(&movieRecord);
}

// 5C2E10
s32 function_5C2E10(Bad_alloc_std* self) {
    if (!self) {
        self = nullptr;
    }
    else if (0xFFFFFFFFu / addressOf(self) < 52u) {
        u32 local{};
        local = 0u;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, s32(game::exe::var::rdata::rdata_E03CC0));
        return {};
    }
    return addressOf(allocate(u32(s32(addressOf(self)) * 52)));
}

// 64AE20
void HudShipScreen45_ApplyUnit(HudShipScreen45* self) {
    struct { LuaObject part; u8 rest[16]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    struct { LuaObject part; u8 rest[13]; } luaObject4_{};
    LuaObject& luaObject4 = luaObject4_.part;
    exe::LuaObject_Destruct(&luaObject4, exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(g_E188A8 + 6668, &luaObject4), &luaObject3, kText_VehicleClass));
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    exe::LuaObject_Construct(&luaObject2);
    struct { LuaObject part; u8 rest[16]; } luaObject5_{};
    LuaObject& luaObject5 = luaObject5_.part;
    exe::LuaObject_Destruct(&luaObject5, exe::LuaObject_Assign(&luaObject2, exe::LuaObject_GetByIndex(&luaObject3, &luaObject5, self->unit_184->unitClass->field_70)));
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_GetByName(&luaObject2, &luaObject, kText_NoRepairGUI);
    s32 value{};
    if (exe::LuaObject_IsBoolean(&luaObject) && exe::LuaObject_GetBoolean(&luaObject) == 1) {
        value = 0;
    }
    else {
        value = 1;
    }
    callVirtual(self->field_40.get(), 13, {value});
    float x = (::ships::controlsOf(self->unit_184.get()).throttle + 0.5f) / 1.5f;
    if (0.0f > x) {
        x = 0.0f;
    }
    else if (x > 1.0f) x = 1.0f;
    self->field_44 = x;
    self->field_78->field_18 = 0;
    self->field_7C->field_18 = 0;
    self->field_80->field_18 = 0;
    self->field_128 = exe::HudShipScreen45_UpdateDirIcon(self);
    self->field_12C = 0.0f;
    exe::HudShipScreen45_UpdateThrottleIndicator(self, 0);
    auto* unit_184 = self->unit_184.get();
    self->field_105 = unit_184->unitClass->field_C8 > 0;
    self->field_107 = exe::Unit_TorpedoBarrelCount(unit_184) != 0;
    u32 value2{};
    if (self->field_105 == 0 && exe::Unit_GetHudIconIndex(self->unit_184, 0) == 22) {
        value2 = 1u;
    }
    else {
        value2 = 0u;
    }
    self->field_106 = u8(value2);
    const s32 value3 = self->field_105 == 0 && u8(value2) == 0 ? s32(value2 & 0xFFFFFF00u) : 1;
    callVirtual(self->field_54.get(), 13, {value3});
    const u32 result = callVirtual<u32>(self->field_54.get(), 34, {self->field_106 != 0, 0, 1.0f});
    s32 value4{};
    if (self->field_105 == 0 && self->field_106 == 0) {
        value4 = result & 0xFFFFFF00u;
    }
    else {
        value4 = 1;
    }
    const u32 result2 = callVirtual<u32>(self->field_68.get(), 13, {value4});
    s32 value5{};
    if (self->field_105 == 0 && self->field_106 == 0) {
        value5 = result2 & 0xFFFFFF00u;
    }
    else {
        value5 = 1;
    }
    callVirtual(self->field_6C.get(), 13, {value5});
    if (self->field_105 == 0 && self->field_106 == 0 && callVirtual<bool>(self->unit_184.get(), 23, {8})) {
        const u32 result3 = exe::Unit_CountBombPlatformChildren(self->unit_184);
        const s32 value6 = (result3 & 0xFFFFFF00u) | (result3 != 0u);
        self->field_104 = u8(value6);
        callVirtual(self->field_54.get(), 13, {value6});
        callVirtual(self->field_54.get(), 34, {2, 0, 1.0f});
        callVirtual(self->field_68.get(), 13, {self->field_104});
        callVirtual(self->field_6C.get(), 13, {self->field_104});
    }
    callVirtual(self->field_58.get(), 13, {self->field_107});
    callVirtual(self->field_70.get(), 13, {self->field_107});
    callVirtual(self->field_74.get(), 13, {self->field_107});
    exe::LuaObject_Destruct(&luaObject3, exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(&luaObject, exe::HudShipScreen45_UpdateFormationIcon(self))));
}

// 6845A0
Object_14* STL_Tree_EqualRange(Object_13* self, Object_14* object, u32* to) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_11 == 0) {
        const u32 to2 = *to;
        do {
            if (to2 >= child_42->field_C) {
                child_42 = child_42->field_8.get();
            }
            else {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
        } while (child_42->field_11 == 0);
    }
    auto* child_43 = self->field_4.get();
    auto* child_44 = child_43->field_4.get();
    if (child_44->field_11 == 0) {
        const u32 to3 = *to;
        do {
            if (child_44->field_C >= to3) {
                auto* child_02 = child_44->field_0.get();
                child_43 = child_44;
                child_44 = child_02;
            }
            else {
                child_44 = child_44->field_8.get();
            }
        } while (child_44->field_11 == 0);
    }
    object->field_4.address = addressOf(child_43);
    object->field_0.address = addressOf(self);
    object->field_8.address = addressOf(self);
    object->field_C.address = addressOf(child_4);
    return object;
}

// 684EF0
void STL_Tree_EraseKey(s32 value, s32 arg1) {
    s32 local2{};
    local2 = arg1;
    Object_16 local{};
    exe::STL_Tree_EqualRange(value, &local, local2);
    const s32 value_C = local.field_C;
    const s32 value_8 = local.field_8;
    const s32 value_4 = local.field_4;
    local2 = 0;
    exe::function_684340(local.field_0, value_4, value_8, value_C, &local2);
    exe::function_684D00(value, &local, local.field_0, value_4, value_8, value_C);
}

// 697080
void STL_CopyDwords(s32* to, s32* to2, s32 arg3) {
    Object_49* object = pointer<Object_49>(arg3 - s32(addressOf(to)));
    for (; to != to2; ++to) at<s32>(object, s32(addressOf(to))) = *to;
}

// 697890
void STL_Vector_Clear(Object_50* self) {
    const s32 value_8 = self->field_8;
    checked::checkIteratorRange(self->field_4, value_8);
    const s32 value_4 = self->field_4;
    checked::checkIteratorRange(value_4, self->field_8);
    u32 local[2]{};
    exe::STL_Vector_EraseRange(self, local, self, value_4, self, value_8);
}

// 697BD0
Object_51* STL_Vector_Assign(Object_51* self, Object_51* object) {
    if (self != object) {
        const s32 value_4 = object->field_4;
        if (value_4 != 0) {
            const s32 value_8 = object->field_8;
            const u32 value = value_8 - value_4 >> 2;
            if (value != 0u) {
                const s32 value_42 = self->field_4;
                const u32 value2 = value_42 != 0 ? u32(self->field_8 - value_42 >> 2) : 0u;
                if (value <= value2) {
                    exe::STL_CopyDwords(value_4, value_8, value_42);
                    const s32 value_43 = object->field_4;
                    if (value_43 == 0) {
                        self->field_8 = self->field_4;
                        return self;
                    }
                    const s32 value3 = self->field_4 + (object->field_8 - value_43 >> 2) * 4;
                    self->field_8 = value3;
                    return self;
                }
                const u32 value4 = value_42 != 0 ? u32(self->field_C - value_42 >> 2) : 0u;
                if (value <= value4) {
                    const s32 value5 = value_42 != 0 ? self->field_8 - value_42 >> 2 : 0;
                    const s32 value6 = value_4 + value5 * 4;
                    exe::STL_CopyDwords(value_4, value6, value_42);
                    self->field_8 = exe::STL_TagDispatch(self, value6, object->field_8, self->field_8);
                    return self;
                }
                if (value_42 != 0) exe::free(value_42);
                const s32 value_44 = object->field_4;
                const s32 value7 = value_44 != 0 ? object->field_8 - value_44 >> 2 : 0;
                if (exe::TMPL_Vector_ConstructN(self, value7)) {
                    self->field_8 = exe::STL_TagDispatch(self, object->field_4, object->field_8, self->field_4);
                }
                return self;
            }
        }
        exe::STL_Vector_Clear(self);
    }
    return self;
}

// 6BFAE0
Object_8* STL_List_BuyNode12(s32 arg1, s32 arg2, Object_7* object) {
    auto* allocate2 = as<Object_8>(allocate(20u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    auto* object2 = &allocate2->field_8;
    if (object2) {
        object2->field_0 = object->field_0;
        object2->field_4 = object->field_4;
        object2->field_8 = object->field_8;
    }
    return allocate2;
}

// 6E7850
void BulletBase_ReadState(BulletBase* self, SaveReader* saveReader) {
    Ref<SaveReader> local2{};
    local2.address = addressOf(saveReader);
    auto* local22 = local2.get();
    Object_6 local{};
    callVirtual(local22, 4, {0, kText_bbv, 5, &local.field_4});
    self->field_8 = local.field_4;
    self->field_C = local.field_8;
    self->field_10 = local.field_C;
    callVirtual(local22, 4, {0, kText_bberror, 5, &self->field_38});
    callVirtual(local22, 1, {0, kText_owner});
    exe::SaveReader_ReadUnitHandle(&self->field_98, local22);
    callVirtual(local22, 2);
    exe::SaveReader_ReadObserverRef(local22, &self->field_B4, 0, kText_collOwner);
    callVirtual(local22, 4, {0, kText_ownerTime, 2, &self->field_94});
    callVirtual(local22, 4, {0, kText_ownerType, 1, &local2});
    self->saveReader_14.address = local2.address;
    callVirtual(local22, 4, {0, kText_partyIndex, 1, &self->field_18});
    callVirtual(local22, 4, {0, kText_playerIndex, 1, &self->field_1C});
    callVirtual(local22, 4, {0, kText_hitAnything, 3, &self->field_20});
    callVirtual(local22, 4, {0, kText_underWater, 3, &self->field_44});
    callVirtual(local22, 4, {0, kText_flyTime, 2, &self->field_54});
    callVirtual(local22, 4, {0, kText_penetration, 2, &self->field_58});
    callVirtual(local22, 4, {0, kText_hitDamageMul, 2, &self->field_D0});
    callVirtual(local22, 4, {0, kText_tracers, 3, &local.field_3});
    if (local.field_3 != 0) callVirtual(self, 15);
}

// 71EDD0
// to polish: 4 places without a name, block left with break
bool WeaponDirector_TargetStillValid(CommandControllerBase* self, CommandTarget* commandTarget, u32) {
    if (commandTarget->isUnit == 0) return true;
    Observer* resolveObject{};
    void* p{};
    EntityPose* entityPose{};
    do {
        resolveObject = exe::CommandTarget_ResolveObject(commandTarget);
        if (resolveObject && callVirtual<bool>(resolveObject, 23, {15})) {
            const bool result = callVirtual<bool>(resolveObject, 23, {15});
            auto* child_9D4 = (result ? resolveObject : nullptr)->field_9D4.get();
            if (child_9D4 && child_9D4->field_3CC > 0) {
                auto* object = &child_9D4->field_3D0;
                Object_25* object2 = nullptr;
                entityPose = nullptr;
                do {
                    Object_25* refreshWorld{};
                    EntityPose* entityPose2{};
                    if (object2 > pointer<Object_25>(0x4)) {
                        entityPose2 = nullptr;
                        refreshWorld = object2;
                    }
                    else {
                        entityPose2 = pointer<EntityPose>(at<s32>(object, 0));
                        refreshWorld = object;
                    }
                    if (entityPose2->field_5D == 0) {
                        auto* entityPose_34 = self->entityPose_34.get();
                        if (entityPose_34->worldValid == 0) refreshWorld = exe::EntityPose_RefreshWorld(entityPose_34, refreshWorld);
                        if (entityPose2->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose2, refreshWorld);
                        const float x = entityPose2->field_100 - entityPose_34->field_100;
                        const float x2 = entityPose2->field_FC - entityPose_34->field_FC;
                        const float x3 = entityPose2->field_104 - entityPose_34->field_104;
                        if (3.4028235e+38f > x * x + x2 * x2 + x3 * x3) entityPose = entityPose2;
                    }
                    object = advance(object, 4);
                    object2 = advance(object2, 1);
                } while (s32(addressOf(object2)) < child_9D4->field_3CC);
                if (!self) {
                    p = nullptr;
                    break;
                }
                p = &self->field_1C;
                break;
            }
        }
        entityPose = nullptr;
        p = !self ? nullptr : &self->field_1C;
    } while (false);
    auto* unregisterPair = exe::Observer_UnregisterPair(resolveObject, p);
    if (entityPose) {
        void* p2 = !self ? nullptr : &self->field_1C;
        exe::Observer_RegisterPair(entityPose, p2);
        commandTarget->place = g_F87574;
        commandTarget->field_C = g_F87578;
        commandTarget->field_10 = g_F8757C;
        at<u16>(commandTarget, 0) = 0;
        commandTarget->unit.address = addressOf(entityPose);
        commandTarget->isUnit = 1;
        commandTarget->unitId = entityPose->field_174;
        commandTarget->radius = 0.0f;
        return false;
    }
    if (resolveObject->field_C8 == 0) exe::EntityPose_RefreshWorld(resolveObject, unregisterPair);
    at<u16>(commandTarget, 0) = 0;
    commandTarget->isPlace = 1;
    commandTarget->place = resolveObject->field_FC;
    commandTarget->field_C = resolveObject->field_100;
    commandTarget->field_10 = resolveObject->field_104;
    commandTarget->unit.address = 0;
    commandTarget->isUnit = 0;
    commandTarget->unitId = 0;
    commandTarget->radius = 0.0f;
    return true;
}

// 8FDF30
Object_18* STL_Tree_BuyNode(s32 arg1, s32 arg2, s32 arg3, Object_17* object, s32 arg5) {
    auto* allocate2 = as<Object_18>(allocate(28u));
    if (!allocate2) return allocate2;
    allocate2->field_4 = arg2;
    auto* object2 = &allocate2->field_C;
    allocate2->field_0 = arg1;
    allocate2->field_8 = arg3;
    exe::transfer_cstring_key(object2, object);
    object2->field_8 = object->field_8;
    allocate2->field_18 = u8(arg5);
    allocate2->field_19 = 0;
    return allocate2;
}

// 901210
Object_37* STL_robot_registry_insert_unique(Length_error_std* self, Object_37* object, void* to) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    s32 casefold{};
    u32 value{};
    if (child_42->field_19 == 0) {
        value = 1u;
        for (;;) {
            casefold = exe::compare_cstring_key_casefold(to, &child_42->field_C);
            value = (value & 0xFFFFFF00u) | u8(casefold);
            auto* object2 = u8(casefold) == 0 ? child_42->field_8.get() : child_42->field_0.get();
            if (object2->field_19 != 0) break;
            child_42 = object2;
        }
    }
    else {
        casefold = 1;
        child_42 = child_4;
        value = 1u;
    }
    Object_38 local{};
    local.field_4.address = addressOf(child_42);
    local.length_error_std_0.address = addressOf(self);
    Object_39* child_43{};
    if (u8(casefold) == 0) {
        child_43 = child_42;
    }
    else {
        if (child_42 == self->field_4->field_0.get()) {
            auto* result = exe::function_900D60(self, &local, 1, child_42, to);
            auto* length_error_std_0 = result->length_error_std_0.get();
            object->field_4.address = result->field_4.address;
            object->field_8 = 1;
            object->length_error_std_0.address = addressOf(length_error_std_0);
            return object;
        }
        exe::function_8FE020(&local);
        child_43 = local.field_4.get();
    }
    if (exe::compare_cstring_key_casefold(&child_43->field_C, to) == 0) {
        auto* length_error_std_02 = local.length_error_std_0.get();
        object->field_4.address = addressOf(child_43);
        object->field_8 = 0;
        object->length_error_std_0.address = addressOf(length_error_std_02);
        return object;
    }
    auto* result2 = exe::function_900D60(self, &local, value, child_42, to);
    auto* length_error_std_03 = result2->length_error_std_0.get();
    object->field_4.address = result2->field_4.address;
    object->field_8 = 1;
    object->length_error_std_0.address = addressOf(length_error_std_03);
    return object;
}

// 954DF0
s32 list_value_at(Object_34* self, s32 arg1) {
    auto* child_4 = self->field_4.get();
    Object_35* child_42{};
    if (arg1 <= 0) {
        child_42 = child_4;
    }
    else {
        for (;;) {
            if (!child_4) return 0;
            child_42 = child_4->field_4.get();
            if (!child_42) {
                child_42 = child_4;
                return child_42->field_8;
            }
            --arg1;
            if (arg1 <= 0) break;
            child_4 = child_42;
        }
    }
    if (child_42) return child_42->field_8;
    return 0;
}

// 9FAAD0
BotTaskGun* BotTaskGun_Construct(BotTaskGun* self, s32 arg1) {
    auto* botTaskGun = as<BotTaskGun>(&self->field_4);
    self->owner00 = floatOf(arg1);
    botTaskGun->owner00 = 0.5f;
    botTaskGun->field_4 = 0.02f;
    botTaskGun->field_8 = 0.0f;
    exe::BotTaskGun_ReseedAimWander(botTaskGun);
    self->f28 = -1.0f;
    self->b48 = 0;
    self->b49 = 0;
    self->b4b = 0;
    self->u74 = 0;
    self->f2c = 0.0f;
    self->f30 = 0.0f;
    self->f34 = 0.0f;
    self->f38 = 0.0f;
    self->f3c = 0.0f;
    self->field_40 = 0.0f;
    self->f44 = 999999.0f;
    self->f4c = 0.0f;
    self->f50 = 0.0f;
    return self;
}

// B19D60
Object_11* ResourceFactoryTree_Find(ResourceFactoryTree* self, Object_11* object, s32 arg2) {
    const s32 lowerBound = exe::ResourceFactoryTree_LowerBound(self, arg2);
    Object_12 local{};
    local.field_4 = lowerBound;
    checked::checkIterator(self != nullptr);
    const s32 value_4 = self->field_4;
    local.resourceFactoryTree_0.address = addressOf(self);
    Object_12 local2{};
    Object_12* object2{};
    if (lowerBound != value_4 && !exe::NativeString_LessCaseInsensitive(arg2, lowerBound + 12)) {
        object2 = &local;
    }
    else {
        local2.field_4 = self->field_4;
        local2.resourceFactoryTree_0.address = addressOf(self);
        object2 = &local2;
    }
    const s32 value_42 = object2->field_4;
    object->resourceFactoryTree_0.address = object2->resourceFactoryTree_0.address;
    object->field_4 = value_42;
    return object;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::STL_allocator_allocate_00418540), "lanec_menu", "STL_allocator_allocate", GAME_STDCALL(STL_allocator_allocate)},
    {EXE_ROW(fn::other::STL_ByteRange_Fill_0041C630), "lanec_menu", "STL_ByteRange_Fill", GAME_CDECL(STL_ByteRange_Fill)},
    {EXE_ROW(fn::other::STL_ByteRange_CopyBackwardMemmove_0041C650), "lanec_menu", "STL_ByteRange_CopyBackwardMemmove", GAME_CDECL(STL_ByteRange_CopyBackwardMemmove)},
    {EXE_ROW(fn::other::STL_inst_0041d7d0), "lanec_menu", "STL_inst_41D7D0", GAME_MEMBER(STL_inst_41D7D0)},
    {EXE_ROW(fn::other::STL_ByteRange_CopyMemmove_0041E630), "lanec_menu", "STL_ByteRange_CopyMemmove", GAME_STDCALL(STL_ByteRange_CopyMemmove)},
    {EXE_ROW(fn::other::STL_ByteRange_FillN_0041F450), "lanec_menu", "STL_ByteRange_FillN", GAME_STDCALL(STL_ByteRange_FillN)},
    {EXE_ROW(fn::other::STL_inst_00420dd0), "lanec_menu", "STL_inst_420DD0", GAME_MEMBER(STL_inst_420DD0)},
    {EXE_ROW(fn::other::STL_ByteVector_ResizeFill_004219A0), "lanec_menu", "STL_ByteVector_ResizeFill", GAME_MEMBER(STL_ByteVector_ResizeFill)},
    {EXE_ROW(fn::other::STL_Vector_InsertN_00460750), "lanec_menu", "STL_Vector_InsertN", GAME_MEMBER(STL_Vector_InsertN)},
    {EXE_ROW(fn::scene::fn_5C2E10), "lanec_menu", "function_5C2E10", GAME_MEMBER(function_5C2E10)},
    {EXE_ROW(fn::ships::BSP_HudShipScreen45_ApplyUnit), "lanec_menu", "HudShipScreen45_ApplyUnit", GAME_MEMBER(HudShipScreen45_ApplyUnit)},
    {EXE_ROW(fn::other::STL_Tree_EqualRange_006845a0), "lanec_menu", "STL_Tree_EqualRange", GAME_MEMBER(STL_Tree_EqualRange)},
    {EXE_ROW(fn::menu::STL_Tree_EraseKey), "lanec_menu", "STL_Tree_EraseKey", GAME_MEMBER(STL_Tree_EraseKey)},
    {EXE_ROW(fn::other::STL_CopyDwords_00697080), "lanec_menu", "STL_CopyDwords", GAME_CDECL(STL_CopyDwords)},
    {EXE_ROW(fn::other::STL_Vector_Clear_00697890), "lanec_menu", "STL_Vector_Clear", GAME_MEMBER(STL_Vector_Clear)},
    {EXE_ROW(fn::other::STL_Vector_Assign_00697bd0), "lanec_menu", "STL_Vector_Assign", GAME_MEMBER(STL_Vector_Assign)},
    {EXE_ROW(fn::menu::STL_List_BuyNode12), "lanec_menu", "STL_List_BuyNode12", GAME_STDCALL(STL_List_BuyNode12)},
    {EXE_ROW(fn::weapons::BSP_BulletBase_ReadState), "lanec_menu", "BulletBase_ReadState", GAME_MEMBER(BulletBase_ReadState)},
    {EXE_ROW(fn::director::stillValid), "lanec_menu", "WeaponDirector_TargetStillValid", GAME_MEMBER(WeaponDirector_TargetStillValid)},
    {EXE_ROW(fn::menu::STL_Tree_BuyNode), "lanec_menu", "STL_Tree_BuyNode", GAME_STDCALL(STL_Tree_BuyNode)},
    {EXE_ROW(fn::ai::STL_robot_registry_insert_unique_00901210), "lanec_menu", "STL_robot_registry_insert_unique", GAME_MEMBER(STL_robot_registry_insert_unique)},
    {EXE_ROW(fn::units::loadoutAt), "lanec_menu", "list_value_at", GAME_MEMBER(list_value_at)},
    {EXE_ROW(fn::weapons::BSP_BotTaskGun_Construct), "lanec_menu", "BotTaskGun_Construct", GAME_MEMBER(BotTaskGun_Construct)},
    {EXE_ROW(fn::scene::factoryFind), "lanec_menu", "ResourceFactoryTree_Find", GAME_MEMBER(ResourceFactoryTree_Find)},
};
extern "C" const x32::Fn k3a_00418540 = GAME_STDCALL(STL_allocator_allocate); extern "C" void k3_00418540(x32::Cpu& c) { k3a_00418540(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0041C630 = GAME_CDECL(STL_ByteRange_Fill); extern "C" void k3_0041C630(x32::Cpu& c) { k3a_0041C630(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0041C650 = GAME_CDECL(STL_ByteRange_CopyBackwardMemmove); extern "C" void k3_0041C650(x32::Cpu& c) { k3a_0041C650(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0041D7D0 = GAME_MEMBER(STL_inst_41D7D0); extern "C" void k3_0041D7D0(x32::Cpu& c) { k3a_0041D7D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0041E630 = GAME_STDCALL(STL_ByteRange_CopyMemmove); extern "C" void k3_0041E630(x32::Cpu& c) { k3a_0041E630(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0041F450 = GAME_STDCALL(STL_ByteRange_FillN); extern "C" void k3_0041F450(x32::Cpu& c) { k3a_0041F450(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00420DD0 = GAME_MEMBER(STL_inst_420DD0); extern "C" void k3_00420DD0(x32::Cpu& c) { k3a_00420DD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004219A0 = GAME_MEMBER(STL_ByteVector_ResizeFill); extern "C" void k3_004219A0(x32::Cpu& c) { k3a_004219A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00460750 = GAME_MEMBER(STL_Vector_InsertN); extern "C" void k3_00460750(x32::Cpu& c) { k3a_00460750(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005C2E10 = GAME_MEMBER(function_5C2E10); extern "C" void k3_005C2E10(x32::Cpu& c) { k3a_005C2E10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006845A0 = GAME_MEMBER(STL_Tree_EqualRange); extern "C" void k3_006845A0(x32::Cpu& c) { k3a_006845A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00697080 = GAME_CDECL(STL_CopyDwords); extern "C" void k3_00697080(x32::Cpu& c) { k3a_00697080(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00697890 = GAME_MEMBER(STL_Vector_Clear); extern "C" void k3_00697890(x32::Cpu& c) { k3a_00697890(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00697BD0 = GAME_MEMBER(STL_Vector_Assign); extern "C" void k3_00697BD0(x32::Cpu& c) { k3a_00697BD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00901210 = GAME_MEMBER(STL_robot_registry_insert_unique); extern "C" void k3_00901210(x32::Cpu& c) { k3a_00901210(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
