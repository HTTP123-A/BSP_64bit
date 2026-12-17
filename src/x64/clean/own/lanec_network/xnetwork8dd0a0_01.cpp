// xnetwork8dd0a0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork8dd0a0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xnetwork8dd0a0 {
namespace {
// 8DD0A0
void SessionMessage62_Write(SessionMessage62* self, BitCursor* bitCursor) {
    exe::BitCursor_WriteByteBits(bitCursor, self->field_10, 8);
    exe::BitCursor_WriteOwnedString(bitCursor, &self->field_18);
    exe::BitCursor_WriteOwnedString(bitCursor, &self->field_20);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_28);
}

// 8DD0E0
void SessionMessage62_Read(SessionMessage62* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadUnsignedByte(bitCursor, &self->field_10, 8);
    exe::BitCursor_ReadOwnedString(bitCursor, &self->field_18);
    exe::BitCursor_ReadOwnedString(bitCursor, &self->field_20);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_28);
}

// 8DDBE0
s32 ObjectiveSync_DescribeObjectives(ObjectiveSync* self, Object_5* object) {
    callVirtual(object, 1, {0, kText_objectiveEntities});
    void* child_0 = &self->field_18;
    auto* child_02 = self->field_1C->field_0.get();
    Object_6 local{};
    local.field_4.address = addressOf(child_02);
    local.field_0.address = addressOf(child_0);
    s32 value = 0;
    for (;;) {
        local.field_C.address = self->field_1C.address;
        if (child_02 == local.field_C.get()) break;
        callVirtual(object, 3, {1, value, 4, child_02->field_C});
        exe::function_8DA530(&local);
        child_02 = local.field_4.get();
        child_0 = local.field_0.get();
        ++value;
    }
    callVirtual(object, 2);
    callVirtual(object, 1, {0, kText_objectiveList});
    auto* child_03 = self->field_24.field_4->field_0.get();
    auto* object2 = &self->field_24;
    s32 value2 = 0;
    for (;;) {
        auto* child_4 = object2->field_4.get();
        if (child_03 == child_4) return callVirtual<s32>(object, 2);
        auto* mapPingEntry_8 = child_03->mapPingEntry_8.get();
        callVirtual(object, 1, {1, value2});
        exe::MapPingEntry_DescribeProperties(mapPingEntry_8, object);
        callVirtual(object, 2);
        child_03 = child_03->field_0.get();
        ++value2;
    }
}

// 8DE660
void STL_Receive28Range_Destroy(String* self, String* string, u32, u32) {
    for (; self != string; self = advance(self, 28)) self->destroy();
}

// 8DF000
s32 ObjectiveSync_ReadObjectives(ObjectiveSync* self, Observer* observer) {
    Ref<Observer> local3{};
    local3.address = addressOf(observer);
    auto* local32 = local3.get();
    Object_12 local{};
    local.objectiveSync_4.address = addressOf(self);
    callVirtual(local32, 1, {0, kText_objectiveEntities});
    struct { Observer part; u8 rest[4]; } observer2_{};
    Observer& observer2 = observer2_.part;
    u32 local2[3]{};
    for (s32 i = 0; callVirtual<bool>(local32, 5, {1, i}); ++i) {
        local.observer_0.address = addressOf(&observer2);
        callVirtual(local32, 4, {1, i, 4, &local3});
        auto* local33 = local3.get();
        local.observer_0.address = addressOf(local33);
        exe::STL_SetPtr_Insert(&self->field_18, local2, &local);
        if (!exe::Observer_IsPairRegistered(local33, self)) exe::Observer_RegisterPair(local33, self);
    }
    callVirtual(local32, 2);
    callVirtual(local32, 1, {0, kText_objectiveList});
    local3.address = 0;
    Observer* local34 = nullptr;
    for (;;) {
        if (!callVirtual<bool>(local32, 5, {1, local34})) return callVirtual<s32>(local32, 2);
        callVirtual(local32, 1, {1, local34});
        auto* allocate2 = as<Observer>(allocate(44u));
        local.observer_0.address = addressOf(allocate2);
        Observer* properties{};
        if (!allocate2) {
            properties = nullptr;
        }
        else {
            properties = exe::SessionMessage55Entry_ReadProperties(allocate2, local32);
        }
        auto* child_4 = self->field_24.field_4.get();
        auto* child_42 = child_4->field_4.get();
        local.observer_0.address = addressOf(properties);
        auto* buyNode4 = exe::STL_List_BuyNode4(child_4, child_42, &local);
        exe::STL_List_CheckedSizeAdd(&self->field_24, 1);
        child_4->field_4.address = addressOf(buyNode4);
        (*buyNode4->field_4.get()).address = addressOf(buyNode4);
        callVirtual(local32, 2);
        local3.address = addressOf(advance(local3.get(), 1));
        self = local.objectiveSync_4.get();
        local34 = local3.get();
    }
}

// 8E0EC0
void STL_PointerList_Resize(Object_14* self, u32 arg1, s32 arg2) {
    s32 local{};
    local = arg2;
    const u32 value_8 = self->field_8;
    if (arg1 > value_8) {
        exe::function_8E0DA0(self, self, self->field_4, arg1 - value_8, &local);
        return;
    }
    if (arg1 < value_8) {
        do {
            auto* child_4 = self->field_4.get();
            auto* child_42 = child_4->field_4.get();
            if (child_42 != self->field_4.get() || child_42 != self->field_4.get()) {
                child_42->field_4->field_0.address = child_42->field_0.address;
                child_42->field_0->field_4.address = child_42->field_4.address;
                exe::free(child_42);
                --self->field_8;
            }
        } while (arg1 < self->field_8);
    }
}

// 8E1060
void STL_Receive28Vector_InsertCopies(Object_17* self, u32, s32 arg2, u32 arg3, s32 arg4) {
    SessionMessage55Receive sessionMessage55Receive{};
    sessionMessage55Receive.field_20.address = addressOf(self);
    exe::SessionMessage55Receive_CopyConstruct(&sessionMessage55Receive, arg4);
    const s32 value_4 = self->field_4;
    u32 value{};
    if (value_4 == 0) {
        value = 0u;
    }
    else {
        const s32 value2 = self->field_C - value_4;
        const u32 value3 = value2 / 28;
        value = value3;
    }
    if (arg3 != 0u) {
        s32 value_42 = self->field_4;
        if (value_42 != 0) {
            const s32 value4 = self->field_8 - value_42;
            const s32 value5 = value4 / 28;
            value_42 = value5;
        }
        if (u32(s32(maxItems(28)) - value_42) < arg3) exe::function_8DE5F0();
        s32 value_43 = self->field_4;
        if (value_43 != 0) {
            const s32 value6 = self->field_8 - value_43;
            const s32 value7 = value6 / 28;
            value_43 = value7;
        }
        if (value >= u32(value_43 + s32(arg3))) {
            const s32 value_8 = self->field_8;
            const s32 value8 = value_8 - arg2;
            sessionMessage55Receive.field_1C = value_8;
            const u32 value9 = value8 / 28;
            const s32 value10 = arg3 * 8;
            if (value9 >= arg3) {
                const s32 value11 = (value10 - s32(arg3)) * 4;
                const s32 value12 = value_8 - value11;
                self->field_8 = exe::function_8E1030(self, value12, value_8, value_8);
                exe::function_8E0CA0(arg2, value12, sessionMessage55Receive.field_1C);
                exe::function_8E0A20(arg2, value11 + arg2, &sessionMessage55Receive);
            }
            else {
                const s32 value13 = (value10 - s32(arg3)) * 4;
                exe::function_8E1030(self, arg2, value_8, value13 + arg2);
                const s32 value14 = self->field_8 - arg2;
                const s32 value15 = value14 / 28;
                exe::function_8E0F40(self, self->field_8, s32(arg3) - value15, &sessionMessage55Receive);
                self->field_8 += value13;
                exe::function_8E0A20(arg2, self->field_8 - value13, &sessionMessage55Receive);
            }
        }
        else {
            const s32 value16 = value >> 1;
            auto* bad_alloc_std = u32(s32(maxItems(28)) - value16) >= value ? pointer<Bad_alloc_std>(s32(value) + value16) : nullptr;
            s32 value_44 = self->field_4;
            if (value_44 != 0) {
                const s32 value17 = self->field_8 - value_44;
                const s32 value18 = value17 / 28;
                value_44 = value18;
            }
            if (addressOf(bad_alloc_std) < u32(value_44 + s32(arg3))) {
                bad_alloc_std = pointer<Bad_alloc_std>(exe::function_8DA1A0(self) + s32(arg3));
            }
            const s32 result = exe::function_8DA7B0(bad_alloc_std);
            const s32 value_45 = self->field_4;
            part<u8>(sessionMessage55Receive.field_1C, 0) = 0;
            const s32 result2 = exe::function_8E0F40(self, exe::function_8E0C00(value_45, arg2, result, self, result, sessionMessage55Receive.field_1C), arg3, &sessionMessage55Receive);
            const s32 value_82 = self->field_8;
            part<u8>(sessionMessage55Receive.field_1C, 0) = 0;
            exe::function_8E0C00(arg2, value_82, result2, self, result2, sessionMessage55Receive.field_1C);
            s32 value_46 = self->field_4;
            if (value_46 != 0) {
                const s32 value19 = self->field_8 - value_46;
                const s32 value20 = value19 / 28;
                value_46 = value20;
            }
            const s32 value21 = s32(arg3) + value_46;
            if (self->field_4 != 0) {
                exe::STL_Receive28Range_Destroy(self->field_4, self->field_8, self, result2);
                exe::free(self->field_4);
            }
            self->field_C = result + s32(addressOf(bad_alloc_std)) * 28;
            self->field_8 = result + value21 * 28;
            self->field_4 = result;
        }
    }
    as<String>(&sessionMessage55Receive)->destroy();
}

// 8E17C0
void STL_Receive28Vector_Resize(Object_20* self, u32 arg1, s32 arg2, char* to, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8) {
    String& string = argumentObject<String>(2);
    const s32 value_4 = self->field_4;
    u32 value{};
    if (value_4 == 0) {
        value = 0u;
    }
    else {
        const s32 value2 = self->field_8 - value_4;
        const u32 value3 = value2 / 28;
        value = value3;
    }
    if (value >= arg1) {
        if (value_4 != 0) {
            const s32 value_8 = self->field_8;
            const s32 value4 = value_8 - value_4;
            const u32 value5 = value4 / 28;
            if (arg1 < value5) {
                const s32 value_42 = self->field_4;
                Object_21 local{};
                local.field_4 = value_42;
                const s32 value6 = value_42 + s32(arg1 * 28);
                exe::function_8E0FC0(self, &local, self, value6, self, value_8);
            }
        }
    }
    else {
        s32 value7{};
        if (value_4 == 0) {
            value7 = 0;
        }
        else {
            const s32 value8 = self->field_8 - value_4;
            const s32 value9 = value8 / 28;
            value7 = value9;
        }
        const s32 value_82 = self->field_8;
        exe::STL_Receive28Vector_InsertCopies(self, self, value_82, s32(arg1) - value7, &string);
    }
    string.destroy();
}

// 8E2543
// to be polished: plain form, because: stack pointer: mov esp, dword ptr [ebp - 0x18]
void enter_8E2543(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    esp = memory<u32>(ebp - 0x18);
    memory<u32>(ebp - 4) = 0xFFFFFFFFu;
    ecx = memory<u32>(ebp - 0x10);
    memory<u32>(x32::g_fs) = ecx;
    edi = pop(c);
    esi = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
}

// 8E5610
Object_23* function_8E5610(Object_22* self, Object_23* object, s32 arg2, Object_24* object2) {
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

// 8E57C0
s32 function_8E57C0(Object_26* self) {
    return self->field_4 + 8;
}

// 8E57F0
s32 function_8E57F0(Object_27* self) {
    return self->field_4 + 8;
}

// 8E5AA0
Object_28* STL_List_BuyNode_8E5AA0(s32 arg1, s32 arg2, s32* to) {
    auto* allocate2 = as<Object_28>(allocate(12u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    auto* p2 = &allocate2->field_8;
    if (p2) *p2 = *to;
    return allocate2;
}

// 8E8480
Object_29* STL_List_BuyNode_8E8480(s32 arg1, s32 arg2, s32 arg3) {
    auto* allocate2 = as<Object_29>(allocate(48u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    auto* powerupModifier = &allocate2->field_8;
    if (powerupModifier) exe::PowerupModifier_CopyConstruct(powerupModifier, arg3);
    return allocate2;
}

// 8E9680
void STL_List_PushBack(Length_error_std* self, s32 arg1) {
    auto* child_4 = self->field_4.get();
    auto* buyNode = exe::STL_List_BuyNode(child_4, child_4->field_4, arg1);
    exe::function_8E7F10(self, 1);
    child_4->field_4.address = addressOf(buyNode);
    (*buyNode->field_4.get()).address = addressOf(buyNode);
}

// 8EB670
void STL_Construct_PowerupItem(Object_34* self, Object_35* object) {
    if (!self) return;
    self->field_0 = object->field_0;
    self->field_4 = object->field_4;
    self->field_8 = object->field_8;
    self->field_C = object->field_C;
    exe::function_8E99F0(&self->field_10, &object->field_10);
}

// 8F7C60
void function_8F7C60() {

}

// 8FB770
void RobotConfig_ReadParametersBase(u32, u32) {

}

// 8FB780
bool entity_predicate_true() {
    return true;
}

// 8FB8D0
s32 Math_SolveInterceptTime(Math* self, Vec3* to, float x1, Vec3* to2, float* to3, float* to4) {
    const float y = to2->y;
    const float x = to2->x;
    const float z = to2->z;
    const float x2 = y * y + x * x + z * z - x1 * x1;
    const float x3 = self->field_0 - to->x;
    const float x4 = self->field_4 - to->y;
    const float x5 = self->field_8 - to->z;
    const float x6 = z * x5 + y * x4 + x * x3;
    const float x7 = x5 * x5 + x3 * x3 + x4 * x4;
    if (0.0001f > x2 && x2 > -0.0001f) {
        if (0.0001f > x6 && x6 > -0.0001f) return 0;
        const float x8 = x7 / x6;
        if (!(0.0f > x8)) {
            *to3 = x8;
            return 1;
        }
        *to3 = 0.0f;
        return 1;
    }
    const float x9 = x6 * x6 - x2 * 4.0f * x7;
    if (0.0f > x9) return 0;
    const float x10 = std::sqrt(x9);
    const float x11 = x2 + x2;
    float x12{};
    if (x2 > 0.0f) {
        const float x13 = (x10 + x6) / x11;
        *to3 = x13;
        if (0.0f > x13) return 0;
        x12 = (x6 - x10) / x11;
        *to4 = x12;
    }
    else {
        const float x14 = (x6 - x10) / x11;
        *to3 = x14;
        if (0.0f > x14) return 0;
        x12 = (x6 + x10) / x11;
        *to4 = x12;
    }
    if (0.0f > x12) return 1;
    return 2;
}

// 8FBFC0
u8 AAFlakBot_AcceptsTarget(GunBot* self, s32 arg1) {
    s32 local3{};
    local3 = arg1;
    const s32 local32 = local3;
    u32 local{};
    u32 local2[3]{};
    if (local32 != 0 && exe::Gun_TargetInFireWindow(self->gun_68, local32, local2, &local, &local3)) {
        return u8(callVirtual<s32>(self->gun_68.get(), 117 /* TargetShotDecisionThunk */, {local32}));
    }
    return 0;
}

// 8FC010
u8 TorpedoBot_AcceptsTarget(GunBot* self, Object_38* lineOfFire) {
    if (lineOfFire && callVirtual<bool>(lineOfFire, 23, {6})) {
        const bool result = exe::VehicleClass_IsTorpedoProofSmallCraft(lineOfFire->vehicleClass_538);
        if (!result && lineOfFire->field_5D == result) return u8(callVirtual<s32>(self->field_58.get(), 117, {lineOfFire}));
    }
    return 0;
}

// 8FC4D0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_8FC4D0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    eax = ecx;
    edx = memory<u32>(eax + 8);
    if (memory<u8>(edx + 0x19) != 0) goto at8FC4EB;
    goto at8FC4E0;
at8FC4E0:
    eax = edx;
    edx = memory<u32>(eax + 8);
    if (memory<u8>(edx + 0x19) == 0) goto at8FC4E0;
at8FC4EB:
    c.esp = entry + 4; return;
}

// 8FC4F0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_8FC4F0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx;
    const u32 entry = c.esp;
    eax = ecx;
    edx = memory<u32>(eax);
    if (memory<u8>(edx + 0x19) != 0) goto at8FC50A;
    ebx = ebx;
at8FC500:
    eax = edx;
    edx = memory<u32>(eax);
    if (memory<u8>(edx + 0x19) == 0) goto at8FC500;
at8FC50A:
    c.esp = entry + 4; return;
}

// 8FD370
s32 read_ArtilleryGunnerBot_parameters(RobotConfig* self, LuaObject* luaObject, s32 arg2) {
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    auto* byName = exe::LuaObject_GetByName(luaObject, &luaObject2, kText_MaxAngleError);
    auto* object = as<Object_40>(self + arg2);
    object->field_C = exe::LuaObject_GetNumber(byName);
    exe::LuaObject_Destruct(&luaObject2, 0);
    object->field_10 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_Power));
    exe::LuaObject_Destruct(&luaObject2, 0);
    object->field_14 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_TargetPointRefreshTime));
    exe::LuaObject_Destruct(&luaObject2, 0);
    object->field_18 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_SectionTargetChance));
    exe::LuaObject_Destruct(&luaObject2, 0);
    object->field_1C = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_EngineRoomWeight));
    exe::LuaObject_Destruct(&luaObject2, 0);
    object->field_20 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject, &luaObject2, kText_MagazineWeight));
    exe::LuaObject_Destruct(&luaObject2, 0);
    struct { LuaObject part; u8 rest[16]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    object->field_24 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject, &luaObject3, kText_FueltankWeight));
    return exe::LuaObject_Destruct(&luaObject3, 0);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::SessionMessage62_Write), "lanec_network", "SessionMessage62_Write", GAME_MEMBER(SessionMessage62_Write)},
    {EXE_ROW(fn::network::SessionMessage62_Read), "lanec_network", "SessionMessage62_Read", GAME_MEMBER(SessionMessage62_Read)},
    {EXE_ROW(fn::network::ObjectiveSync_DescribeObjectives), "lanec_network", "ObjectiveSync_DescribeObjectives", GAME_MEMBER(ObjectiveSync_DescribeObjectives)},
    {EXE_ROW(fn::other::STL_Receive28Range_Destroy_008de660), "lanec_network", "STL_Receive28Range_Destroy", GAME_REGISTERS(STL_Receive28Range_Destroy)},
    {EXE_ROW(fn::network::ObjectiveSync_ReadObjectives), "lanec_network", "ObjectiveSync_ReadObjectives", GAME_MEMBER(ObjectiveSync_ReadObjectives)},
    {EXE_ROW(fn::other::STL_PointerList_Resize_008e0ec0), "lanec_network", "STL_PointerList_Resize", GAME_MEMBER(STL_PointerList_Resize)},
    {EXE_ROW(fn::other::STL_Receive28Vector_InsertCopies_008e1060), "lanec_network", "STL_Receive28Vector_InsertCopies", GAME_MEMBER(STL_Receive28Vector_InsertCopies)},
    {EXE_ROW(fn::other::STL_Receive28Vector_Resize_008e17c0), "lanec_network", "STL_Receive28Vector_Resize", GAME_MEMBER(STL_Receive28Vector_Resize)},
    {s32(game::exe::fn::shared::fn_8E2543), "lanec_network", "sub_8E2543", enter_8E2543},
    {EXE_ROW(fn::network::function_8E5610), "lanec_network", "function_8E5610", GAME_MEMBER(function_8E5610)},
    {EXE_ROW(fn::mission::fn_8E57C0), "lanec_network", "function_8E57C0", GAME_MEMBER(function_8E57C0)},
    {EXE_ROW(fn::mission::fn_8E57F0), "lanec_network", "function_8E57F0", GAME_MEMBER(function_8E57F0)},
    {EXE_ROW(fn::network::STL_List_BuyNode_8E5AA0), "lanec_network", "STL_List_BuyNode_8E5AA0", GAME_STDCALL(STL_List_BuyNode_8E5AA0)},
    {EXE_ROW(fn::other::STL_List_BuyNode_008E8480), "lanec_network", "STL_List_BuyNode_8E8480", GAME_STDCALL(STL_List_BuyNode_8E8480)},
    {EXE_ROW(fn::other::STL_List_PushBack_008E9680), "lanec_network", "STL_List_PushBack", GAME_MEMBER(STL_List_PushBack)},
    {EXE_ROW(fn::other::STL_Construct_PowerupItem_008EB670), "lanec_network", "STL_Construct_PowerupItem", GAME_REGISTERS(STL_Construct_PowerupItem)},
    {EXE_ROW(fn::network::function_8F7C60), "lanec_network", "function_8F7C60", GAME_STDCALL(function_8F7C60)},
    {EXE_ROW(fn::network::RobotConfig_ReadParametersBase), "lanec_network", "RobotConfig_ReadParametersBase", GAME_STDCALL(RobotConfig_ReadParametersBase)},
    {EXE_ROW(fn::network::entity_predicate_true), "lanec_network", "entity_predicate_true", GAME_STDCALL(entity_predicate_true)},
    {EXE_ROW(fn::network::Math_SolveInterceptTime), "lanec_network", "Math_SolveInterceptTime", GAME_REGISTERS(Math_SolveInterceptTime)},
    {EXE_ROW(fn::network::AAFlakBot_AcceptsTarget), "lanec_network", "AAFlakBot_AcceptsTarget", GAME_MEMBER(AAFlakBot_AcceptsTarget)},
    {EXE_ROW(fn::network::TorpedoBot_AcceptsTarget), "lanec_network", "TorpedoBot_AcceptsTarget", GAME_MEMBER(TorpedoBot_AcceptsTarget)},
    {s32(game::exe::fn::shared::fn_8FC4D0), "lanec_network", "sub_8FC4D0", enter_8FC4D0},
    {s32(game::exe::fn::shared::fn_8FC4F0), "lanec_network", "sub_8FC4F0", enter_8FC4F0},
    {EXE_ROW(fn::network::read_ArtilleryGunnerBot_parameters), "lanec_network", "read_ArtilleryGunnerBot_parameters", GAME_MEMBER(read_ArtilleryGunnerBot_parameters)},
};
extern "C" const x32::Fn k3a_008DE660 = GAME_REGISTERS(STL_Receive28Range_Destroy); extern "C" void k3_008DE660(x32::Cpu& c) { k3a_008DE660(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008E1060 = GAME_MEMBER(STL_Receive28Vector_InsertCopies); extern "C" void k3_008E1060(x32::Cpu& c) { k3a_008E1060(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008E57C0 = GAME_MEMBER(function_8E57C0); extern "C" void k3_008E57C0(x32::Cpu& c) { k3a_008E57C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008E57F0 = GAME_MEMBER(function_8E57F0); extern "C" void k3_008E57F0(x32::Cpu& c) { k3a_008E57F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008E8480 = GAME_STDCALL(STL_List_BuyNode_8E8480); extern "C" void k3_008E8480(x32::Cpu& c) { k3a_008E8480(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008E9680 = GAME_MEMBER(STL_List_PushBack); extern "C" void k3_008E9680(x32::Cpu& c) { k3a_008E9680(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008EB670 = GAME_REGISTERS(STL_Construct_PowerupItem); extern "C" void k3_008EB670(x32::Cpu& c) { k3a_008EB670(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_008FC4D0 = &::game::xnetwork8dd0a0::enter_8FC4D0; extern "C" void k3_008FC4D0(x32::Cpu& c) { k3a_008FC4D0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_008FC4F0 = &::game::xnetwork8dd0a0::enter_8FC4F0; extern "C" void k3_008FC4F0(x32::Cpu& c) { k3a_008FC4F0(c); }   // K3 direct target (batch 6: adapter of this module)
