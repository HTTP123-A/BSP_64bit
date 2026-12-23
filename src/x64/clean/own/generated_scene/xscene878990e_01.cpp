// xscene878990e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscene878990e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene878990e {
namespace {
// 878990
void UnitTickableEntity_OnKilled(UnitTickableEntity* self) {
    exe::UnitTickableEntity_SetSceneNodesVisible(self, 0);
    exe::UnitInstance_OnKilledLua(self);
}

// 879590
// to polish: 6 places without a name
void DamageableClass_LoadModelResource(DamageableClass* self, s32 arg1) {
    auto* string4 = &self->str5cData;
    if (self->str5cData.length != 0 && self->field_50 == 0) {
        struct { String part; u8 rest[24]; } string3_{};
        String& string3 = string3_.part;
        if (u8(arg1) != 0) {
            auto* characters = string4->characters.get();
            if (characters) {
                const s32 strstr = exe::strstr(characters, s32(game::exe::var::strings::dot));
                if (strstr != 0) {
                    const s32 value = strstr - s32(string4->characters.address);
                    if (value > -1) {
                        String string2{};
                        exe::NativeString_Assign(&string2, kText_enemy);
                        auto* substring = exe::NativeString_Substring(string4, advance(&string3, 24), value, 0x7fffffff);
                        String string{};
                        exe::NativeString_Concat(exe::NativeString_Concat(exe::NativeString_Substring(string4, advance(&string3, 16), 0, value), advance(&string3, 8), &string2), &string, substring);
                        advance(&string3, 8)->destroy();
                        advance(&string3, 16)->destroy();
                        advance(&string3, 24)->destroy();
                        string2.destroy();
                        if (exe::VFS_ResolveExistingName(g_109CEEC, &string)) exe::NativeString_AssignHeader(string4, &string);
                        string.destroy();
                    }
                }
            }
        }
        auto* characters2 = string4->characters.get();
        if (!characters2) characters2 = pointer<char>(game::exe::var::data::data_F878E0);
        exe::NativeString_Assign(&string3, characters2);
        self->field_50 = exe::Resource_LoadWithGameFactory(&string3);
        string3.destroy();
    }
}

// 879A70
LegacySboString* PointGroup_CopyCategoryString(PointGroup* self, LegacySboString* output) {
    output->field_18 = 15;
    output->field_14 = 0;
    output->field_4 = 0;
    exe::LegacySboString_AssignSubstring(output, &self->field_28, 0, -1);
    return output;
}

// 879AA0
void DamageableClass_ActivateModelResource(DamageableClass* self, s32 extra, s32 arg1) {
    exe::DamageableClass_LoadModelResource(self, extra, arg1);
    if (self->field_50 != 0) callVirtual(self, 8 /* BindModelPoints */);
    self->field_44 = 1;
}

// 87A410
void UnitTickableEntity_Destruct(UnitTickableEntity* self) {
    auto* unitTickElement = &self->field_310;
    self->table = kTable_UnitTickableEntity;
    self->nextSibling44 = kTable_UnitTickableEntity_;
    self->vptr170 = kTable_UnitTickableEntity__;
    self->field_170 = kTable_UnitTickableEntity___;
    self->field_1E4 = kTable_UnitTickableEntity____;
    unitTickElement->field_0 = kTable_UnitTickableEntity_____;
    const s32 value_380 = self->field_380;
    if (value_380 != 0) exe::free(value_380);
    self->field_380 = 0;
    self->field_384 = 0;
    self->field_388 = 0;
    const s32 value_348 = self->field_348;
    if (value_348 != 0) exe::free(value_348);
    self->field_348 = 0;
    self->field_34C = 0;
    self->field_350 = 0;
    exe::UnitTickElement_Destruct(unitTickElement);
    exe::UnitOwnerEntity_Destruct(self);
}

// 87B670
UnitTickableEntity* UnitTickableEntity_Construct(UnitTickableEntity* self, s32 flag) {
    exe::UnitOwnerEntity_Construct(self, flag);
    auto* unitTickElement = &self->field_310;
    exe::TickRegistration_Construct(unitTickElement, self, 0);
    self->table = kTable_UnitTickableEntity;
    self->nextSibling44 = kTable_UnitTickableEntity_;
    self->vptr170 = kTable_UnitTickableEntity__;
    self->field_170 = kTable_UnitTickableEntity___;
    self->field_1E4 = kTable_UnitTickableEntity____;
    unitTickElement->field_0 = kTable_UnitTickableEntity_____;
    self->field_348 = 0;
    self->field_34C = 0;
    self->field_350 = 0;
    self->field_35C = -1;
    self->field_364 = 99.9f;
    self->field_374 = 63;
    self->field_380 = 0;
    self->field_384 = 0;
    self->field_388 = 0;
    self->field_C4 = 4;
    return self;
}

// 87BF80
void UnitTickableEntity_SEntityInitSlotA4(UnitTickableEntity* self) {
    exe::NetEntity_ReadReplicationState(self);
    auto* child_C0 = self->field_C0.get();
    struct { Object_8 part; u8 rest[12]; } local2_{};
    Object_8& local2 = local2_.part;
    if (child_C0 && child_C0->field_4 == 3) {
        OnGameStack<Object_7, 20> local_;   // built in the argument slot (exe): the callee destroys it there; B66DE0 finds objects by address, a 5-word copy left this one listed (USN06)
        Object_7& local = *local_.get();
        exe::SEntity_GetSavedEntityLuaData(self, &local);
        exe::LuaReader_Construct_placed(&local2.field_10, &local);
        exe::LuaReader_EnterKey(&local2.field_10, 0, kText_fragile);
        exe::LuaReader_ReadFieldOrDefault(&local2.field_10, 0, kText_damagedGFXLevel, 1, &local2, 1, 0);
        auto* child_0 = local2.field_0.get();
        if (child_0) exe::UnitInstance_SetModelGroupState(self, child_0);
        exe::LuaReader_EnterKey(&local2.field_10, 0, kText_damage);
        u32 value = 0u;
        for (;;) {
            const s32 value_348 = self->field_348;
            if (value_348 == 0 || value >= u32(self->field_34C - value_348 >> 2)) break;
            if (exe::LuaReader_HasKey(&local2.field_10, 1, value)) {
                ::game::checked::checkIndex<4>(advance(self, 0x344), value);
                exe::LuaReader_EnterKey(&local2.field_10, 1, value);
                exe::LuaReader_ReadField(&local2.field_10, 0, kText_fire, 2, &local2.field_8);
                exe::LuaReader_LeaveKeyThunk(&local2.field_10);
            }
            ++value;
        }
        exe::LuaReader_LeaveKeyThunk(&local2.field_10);
        exe::LuaReader_LeaveKeyThunk(&local2.field_10);
        local2.field_10.vtable = kTable_LuaReader;
        exe::LuaObjectVector_Tidy(&local2.field_14);
    }
    if (self->field_354->field_68 != 0 && !callVirtual<bool>(self, 23 /* IsKindOf */, {8}) && (!self->damageStateInstance || !callVirtual<bool>(self->damageStateInstance.get(), 23, {8}))) {
        local2.field_4 = callVirtual<s32>(self, 6);
        auto* child_354 = self->field_354.get();
        auto* child_02 = child_354->field_64->field_0.get();
        void* child_8 = &child_354->field_60;
        local2.field_C.address = addressOf(child_02);
        local2.field_8.address = addressOf(child_8);
        for (;;) {
            auto* child_3542 = self->field_354.get();
            auto* child_64 = child_3542->field_64.get();
            ::game::checked::checkIteratorOwner(addressOf(child_8), addressOf(child_3542) + 0x60);
            if (child_02 == child_64) break;
            ::game::checked::checkIteratorNode(addressOf(child_8), addressOf(child_02));
            auto* result = callVirtual<Object_12*>(child_02->field_50->field_10.get(), 2, {0, 1.0f});
            local2.field_0.address = addressOf(result);
            exe::function_87B840(&self->field_37C, &local2);
            exe::Node_SetParent(result->node_C, local2.field_4);
            callVirtual(result->node_C.get(), 14 /* SetLocalMatrix */, {&child_02->field_10});
            exe::STL_DamageableFrameTree_Advance(&local2.field_8);
            child_02 = local2.field_C.get();
            child_8 = local2.field_8.get();
        }
    }
}

// 87C260
void DamageableClass_DestroyOwnerVector(DamageableClass* self) {
    auto* refCount = self->refCount.get();
    if (refCount) {
        exe::DamageableClass_ReleaseOwnerRows(refCount, self->ownerRows, self, self);
        exe::free(self->refCount);
    }
    self->refCount.address = 0;
    self->ownerRows = 0;
    self->field_C = 0;
}

// 87F9A0
void Landscape_OnHit(Landscape* self, s32 extra, s32 arg1, s32 arg2, s32 arg3) {
    exe::DecalList_AddDecal(extra, callVirtual<s32>(self->field_3D0.get(), 16), arg2, arg3, arg1);
}

// 87FA20
float Landscape_ForwardLocalHeight(Landscape* self, float x1, float x2) {
    return callVirtualFloat(self->field_3D0.get(), 9, {x1, x2});
}

// 87FA50
float Landscape_ForwardHeightAt(Landscape* self, float x1, float x2) {
    return callVirtualFloat(self->field_3D0.get(), 10, {x1, x2});
}

// 87FA90
// to polish: 2 places without a name
void Landscape_DilateMaskToBlocks(Object_17* rows2, s32 rowCount, s32 columnCount, s32 block) {
    if (block > 1) {
        const s32 value = rowCount - block;
        const s32 value2 = columnCount - block;
        auto* object = rows2;
        s32 value3{};
        s32 value4{};
        s32 value5{};
        s32 value6{};
        Object_17* object2{};
        u8* p{};
        s32 i{};
        s32 value7{};
        bool leave{};
        s32 value8{};
        s32 value9{};
        for (s32 j = 0; j <= value; j += block) {
            if (value2 >= 0) {
                s32 value10 = 0;
                do {
                    if (j < block + j) {
                        value6 = value10 + block;
                        value3 = j;
                        value5 = 1;
                        for (;;) {
                            if (value10 >= value6) {
                                ++value3;
                                value4 = block + j;
                                if (value3 >= value4) break;
                            }
                            else {
                                p = pointer<u8>(at<s32>(rows2, value3 * 4));
                                value9 = value10;
                                leave = false;
                                do {
                                    if (p[value9] != 0) {
                                        leave = true;
                                        break;
                                    }
                                    ++value9;
                                } while (value9 < value6);
                                if (!leave) {
                                    ++value3;
                                    value4 = block + j;
                                    if (value3 >= value4) break;
                                }
                                else {
                                    value5 = 0;
                                    ++value3;
                                    value4 = block + j;
                                    if (value3 >= value4) break;
                                }
                            }
                        }
                        if (u8(value5) == 0 && j < value4) {
                            value7 = block + j - j;
                            object2 = object;
                            for (;;) {
                                for (i = value10; i < value6; ++i) object2->items_0[0].get()[i] = 1;
                                object2 = advance(object2, 4);
                                value8 = value7 - 1;
                                if (value7 == 1) break;
                                value7 = value8;
                            }
                        }
                    }
                    value10 += block;
                } while (value10 <= value2);
            }
            object = advance(object, block * 4);
        }
    }
}

// ---- functions whose arguments come in registers
void enter_879AA0(Cpu& c) { enterPrivate(c, 1, [&] { return DamageableClass_ActivateModelResource(incoming<DamageableClass*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<s32>(c, 0)); }); }
void enter_87F9A0(Cpu& c) { enterPrivate(c, 3, [&] { return Landscape_OnHit(incoming<Landscape*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<s32>(c, 0), incomingArgument<s32>(c, 1), incomingArgument<s32>(c, 2)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::units::tickableDestroyed), "auto_scene", "UnitTickableEntity_OnKilled", GAME_MEMBER(UnitTickableEntity_OnKilled)},
    {EXE_ROW(fn::gunClass::loadModel), "auto_scene", "DamageableClass_LoadModelResource", GAME_MEMBER(DamageableClass_LoadModelResource)},
    {EXE_ROW(fn::other::BSP_PointGroup_CopyCategoryString), "auto_scene", "PointGroup_CopyCategoryString", GAME_MEMBER(PointGroup_CopyCategoryString)},
    {s32(game::exe::fn::models::BSP_DamageableClass_ActivateModelResource), "auto_scene", "DamageableClass_ActivateModelResource", enter_879AA0},
    {EXE_ROW(fn::other::BSP_UnitTickableEntity_Destruct), "auto_scene", "UnitTickableEntity_Destruct", GAME_MEMBER(UnitTickableEntity_Destruct)},
    {EXE_ROW(fn::weaponPart::construct), "auto_scene", "UnitTickableEntity_Construct", GAME_MEMBER(UnitTickableEntity_Construct)},
    {EXE_ROW(fn::app::BSP_UnitTickableEntity_SEntityInitSlotA4), "auto_scene", "UnitTickableEntity_SEntityInitSlotA4", GAME_MEMBER(UnitTickableEntity_SEntityInitSlotA4)},
    {EXE_ROW(fn::scene::DamageableClass_DestroyOwnerVector), "auto_scene", "DamageableClass_DestroyOwnerVector", GAME_MEMBER(DamageableClass_DestroyOwnerVector)},
    {s32(game::exe::fn::ocean::BSP_Landscape_OnHit), "auto_scene", "Landscape_OnHit", enter_87F9A0},
    {EXE_ROW(fn::ocean::BSP_Landscape_ForwardLocalHeight), "auto_scene", "Landscape_ForwardLocalHeight", GAME_MEMBER(Landscape_ForwardLocalHeight)},
    {EXE_ROW(fn::entity::groundHeight), "auto_scene", "Landscape_ForwardHeightAt", GAME_MEMBER(Landscape_ForwardHeightAt)},
    {EXE_ROW(fn::scene::Landscape_DilateMaskToBlocks), "auto_scene", "Landscape_DilateMaskToBlocks", GAME_STDCALL(Landscape_DilateMaskToBlocks)},
};
extern "C" const x32::Fn k3a_0087BF80 = GAME_MEMBER(UnitTickableEntity_SEntityInitSlotA4); extern "C" void k3_0087BF80(x32::Cpu& c) { k3a_0087BF80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00878990 = GAME_MEMBER(UnitTickableEntity_OnKilled); extern "C" void k3_00878990(x32::Cpu& c) { k3a_00878990(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00879A70 = GAME_MEMBER(PointGroup_CopyCategoryString); extern "C" void k3_00879A70(x32::Cpu& c) { k3a_00879A70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0087A410 = GAME_MEMBER(UnitTickableEntity_Destruct); extern "C" void k3_0087A410(x32::Cpu& c) { k3a_0087A410(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0087B670 = GAME_MEMBER(UnitTickableEntity_Construct); extern "C" void k3_0087B670(x32::Cpu& c) { k3a_0087B670(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0087FA20 = GAME_MEMBER(Landscape_ForwardLocalHeight); extern "C" void k3_0087FA20(x32::Cpu& c) { k3a_0087FA20(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00879AA0 = &::game::xscene878990e::enter_879AA0; extern "C" void k3_00879AA0(x32::Cpu& c) { k3a_00879AA0(c); }   // K3 direct target (batch 6: adapter of this module)
