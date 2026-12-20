// xscene419990_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene419990_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene419990 {
namespace {
// 419990
Object_19* STL_Pod12Range_UninitializedCopy(Object_18* self, Object_18* object, Object_19* object2, u32, u32, u32) {
    for (; self != object; ++self) {
        if (object2) {
            object2->field_0 = self->field_0;
            object2->field_4 = self->field_4;
            object2->field_8 = self->field_8;
        }
        object2 = advance(object2, 12);
    }
    return object2;
}

// 41C6E0
Object_20* STL_Pod12Range_Fill(Object_20* object, Object_20* object2, Object_21* object3) {
    for (; object != object2; ++object) {
        object->field_0 = object3->field_0;
        object->field_4 = object3->field_4;
        object->field_8 = object3->field_8;
    }
    return object;
}

// 41C970
void STL_Pod12Range_UninitializedFillN(Object_22* self, s32 i, Object_23* object, u32, u32, u32) {
    for (; i != 0; --i) {
        if (self) {
            self->field_0 = object->field_0;
            self->field_4 = object->field_4;
            self->field_8 = object->field_8;
        }
        self = advance(self, 12);
    }
}

// 4F5AD0
void function_4F5AD0(Object_33* self, s32 i, Object_34* object, u32, u32, u32) {
    for (; i != 0; --i) {
        if (self) {
            self->field_0 = object->field_0;
            self->field_4 = object->field_4;
        }
        self = advance(self, 8);
    }
}

// 4F7CC0
// to polish: 3 places without a name
void function_4F7CC0(Object_28* object, Object_28* object2, s32 arg3) {
    if (object != object2) {
        Object_29* object3 = pointer<Object_29>(arg3 - s32(addressOf(object2)));
        for (;;) {
            auto* object4 = advance(object2, -4);
            at<s32>(object3, s32(addressOf(object4))) = at<s32>(object2, -4);
            if (object4 == object) break;
            object2 = object4;
        }
    }
}

// 545BD0
// to polish: 2 places without a name
void HudWeaponGroupScreen_SetAllGroupRoles(HudWeaponGroupScreen* self, s32 arg1) {
    const s32 value = 0;
    for (s32 i = 0; i < self->field_24; ++i) {
        auto* entries = self->entries.get();
        auto* p = as<s32>(advance(entries, i * 24 + 20));
        if (at<s32>(entries, i * 24 + 20) != 0) exe::HudWeaponGroupScreen_SetUnitGroupRoles(self, *p, arg1);
    }
}

// 574850
Object_36* STL_Tree_Buynode_TreeValue(s32 arg1, s32 arg2, s32 arg3, Object_35* object, s32 arg5) {
    auto* allocate2 = as<Object_36>(allocate(32u));
    if (!allocate2) return allocate2;
    allocate2->field_0 = arg1;
    allocate2->field_4 = arg2;
    allocate2->field_8 = arg3;
    allocate2->field_C = object->field_0;
    exe::function_573340(&allocate2->field_10, &object->field_4);
    allocate2->field_1C = u8(arg5);
    allocate2->field_1D = 0;
    return allocate2;
}

// 6E4060
Object_26* MBombPlatform_LoadedOrdnance(MBombPlatform* self, s32 arg1) {
    auto* child_48 = self->field_48.get();
    while (child_48) {
        if (callVirtual<bool>(child_48, 23, {42})) return child_48->field_314.get();
        child_48 = child_48->field_44.get();
    }
    if (u8(arg1) != 0 && callVirtual<bool>(self->field_3F0.get(), 121)) {
        auto* child_3F8 = self->field_3F8.get();
        if (child_3F8 && child_3F8->field_34 && callVirtual<bool>(child_3F8->field_34.get(), 2, {42})) {
            return self->field_3F8->field_34.get();
        }
    }
    return nullptr;
}

// 7B9EF0
s32 function_7B9EF0(Bad_alloc_std* self) {
    if (!self) {
        self = nullptr;
    }
    else if (0xFFFFFFFFu / addressOf(self) < 16u) {
        s32 local{};
        local = 0;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, s32(game::exe::var::rdata::rdata_E03CC0));
        return {};
    }
    return addressOf(allocate(u32(s32(addressOf(self)) * 16)));
}

// 7C41B0
// to polish: 4 places without a name
void STL_UninitCopy_7C41B0(Object_45* object, Object_45* object2, Object_46* object3) {
    auto* object4 = as<Object_47>(advance(object, 12));
    while (object != object2) {
        auto* child_0 = object3->field_0.get();
        auto* child_02 = object->field_0.get();
        if (child_02 != child_0) {
            object->field_0.address = addressOf(child_0);
            hold(child_0);
            if (child_02 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_02->field_4}) == 0) callVirtual(child_02, 0);
        }
        object = advance(object, 16);
        at<float>(object4, -8) = object3->field_4;
        object4 = advance(object4, 16);
        at<float>(object4, -20) = object3->field_8;
        at<float>(object4, -16) = object3->field_C;
    }
}

// 7CCE80
// to polish: 6 places without a name
Object_50* STL_UninitCopy_7CCE80(Object_49* self, Object_49* object, Object_50* object2, u32, u32, u32) {
    auto* object3 = as<Object_51>(advance(object2, 12));
    auto* object4 = as<Object_52>(advance(self, 12));
    for (;;) {
        if (self == object) return object2;
        if (object2) {
            object2->field_0.address = 0;
            auto* child_0 = self->field_0.get();
            if (child_0) {
                object2->field_0.address = addressOf(child_0);
                hold(child_0);
            }
            at<float>(object3, -8) = at<float>(object4, -8);
            at<float>(object3, -4) = at<float>(object4, -4);
            object3->field_0 = object4->field_0;
        }
        object2 = advance(object2, 16);
        object3 = advance(object3, 16);
        self = advance(self, 16);
        object4 = advance(object4, 16);
    }
}

// 828750
s32 function_828750(Bad_alloc_std* self) {
    if (!self) {
        self = nullptr;
    }
    else if (0xFFFFFFFFu / addressOf(self) < 16u) {
        s32 local{};
        local = 0;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, s32(game::exe::var::rdata::rdata_E03CC0));
        return {};
    }
    return addressOf(allocate(u32(s32(addressOf(self)) * 16)));
}

// 82B5A0
void STL_DestroyRangeRefPtr(Object_11* self, Object_11* object, u32, u32) {
    if (self != object) {
        const s32 global_CE2220 = g_CE2220;
        do {
            auto* child_0 = self->field_0.get();
            if (child_0) {
                if (call<s32>(u32(global_CE2220), 0, {advance(child_0, 4)}) == 0) callVirtual(child_0, 0);
                self->field_0.address = 0;
            }
            self = advance(self, 4);
        } while (self != object);
    }
}

// 82CF10
Object_39* STL_UninitializedCopyVector(Object_38* self, Object_38* object, Object_39* object2, u32, u32, u32) {
    Object_41 local{};
    local.field_1C.address = addressOf(object);
    local.field_18.address = addressOf(object2);
    local.field_4 = 0;
    local.field_8 = 0;
    local.field_C = 0;
    for (; self != local.field_1C.get(); ++self) {
        local.field_14.address = addressOf(object2);
        local.field_10.address = addressOf(object2);
        if (object2) exe::function_7B23C0(object2, &local);
        const s32 value_4 = object2->field_4;
        object2->field_4 = self->field_4;
        self->field_4 = value_4;
        const s32 value_8 = object2->field_8;
        object2->field_8 = self->field_8;
        self->field_8 = value_8;
        const s32 value_C = object2->field_C;
        object2->field_C = self->field_C;
        object2 = advance(object2, 16);
        self->field_C = value_C;
    }
    const s32 value_42 = local.field_4;
    if (value_42 != 0) exe::free(value_42);
    return object2;
}

// 82CFF0
// to polish: 4 places without a name
void function_82CFF0(Object_42* object, Object_42* object2, Object_43* object3) {
    if (object != object2) {
        for (;;) {
            const s32 value = at<s32>(object3, -12);
            auto* object4 = advance(object2, -16);
            --object3;
            object3->field_4 = at<s32>(object2, -12);
            object4->field_4 = value;
            const s32 value_8 = object3->field_8;
            object3->field_8 = object4->field_8;
            object4->field_8 = value_8;
            const s32 value_C = object3->field_C;
            object3->field_C = object4->field_C;
            object4->field_C = value_C;
            if (object4 == object) break;
            object2 = object4;
        }
    }
}

// 82DE50
void STL_UncheckedCopyBackward10(Object_42* object, Object_42* object2, Object_43* object3) {
    exe::function_82CFF0(object, object2, object3);
}

// 82E320
void STL_Vector_InsertN(Object_44* self, u32, s32 arg2, u32 arg3, Object_41* object) {
    Object_39 local{};
    local.field_14.address = addressOf(self);
    exe::function_7B23C0(&local, object);
    const s32 value_4 = self->field_4;
    const u32 value = value_4 != 0 ? u32(self->field_C - value_4 >> 4) : 0u;
    if (arg3 != 0u) {
        const s32 value2 = value_4 == 0 ? 0 : self->field_8 - value_4 >> 4;
        if (u32(s32(maxItems(16)) - value2) < arg3) exe::function_82B820();
        const s32 value3 = value_4 != 0 ? self->field_8 - value_4 >> 4 : 0;
        if (value >= u32(value3 + s32(arg3))) {
            const s32 value_8 = self->field_8;
            local.field_10.field_0 = value_8;
            if (u32(value_8 - arg2 >> 4) >= arg3) {
                const s32 value4 = arg3 * 16;
                const s32 value5 = value_8 - value4;
                self->field_8 = exe::function_82DE20(self, value5, value_8, value_8);
                exe::STL_UncheckedCopyBackward10(arg2, value5, local.field_10.field_0);
                exe::function_82C790(arg2, value4 + arg2, &local);
            }
            else {
                const s32 value6 = arg3 * 16;
                exe::function_82DE20(self, arg2, value_8, value6 + arg2);
                const s32 value_82 = self->field_8;
                exe::function_82DDE0(self, value_82, s32(arg3) - (value_82 - arg2 >> 4), &local);
                self->field_8 += value6;
                exe::function_82C790(arg2, self->field_8 - value6, &local);
            }
        }
        else {
            const s32 value7 = value >> 1;
            auto* bad_alloc_std = u32(s32(maxItems(16)) - value7) >= value ? pointer<Bad_alloc_std>(s32(value) + value7) : nullptr;
            const s32 value8 = value_4 != 0 ? self->field_8 - value_4 >> 4 : 0;
            if (addressOf(bad_alloc_std) < u32(value8 + s32(arg3))) {
                const s32 value9 = value_4 != 0 ? self->field_8 - value_4 >> 4 : 0;
                bad_alloc_std = pointer<Bad_alloc_std>(value9 + s32(arg3));
            }
            const s32 result = exe::function_828750(bad_alloc_std);
            const s32 value_42 = self->field_4;
            part<u8>(local.field_10.field_0, 0) = 0;
            const s32 result2 = exe::function_82DDE0(self, exe::STL_UninitializedCopyVector(value_42, arg2, result, self, result, local.field_10.field_0), arg3, &local);
            const s32 value_83 = self->field_8;
            part<u8>(local.field_10.field_0, 0) = 0;
            exe::STL_UninitializedCopyVector(arg2, value_83, result2, self, result2, local.field_10.field_0);
            const s32 value_43 = self->field_4;
            const s32 value10 = value_43 != 0 ? self->field_8 - value_43 >> 4 : 0;
            const s32 value11 = s32(arg3) + value10;
            if (value_43 != 0) {
                exe::function_82C830(value_43, self->field_8, self, result2);
                exe::free(self->field_4);
            }
            self->field_C = s32(addressOf(bad_alloc_std)) * 16 + result;
            self->field_8 = value11 * 16 + result;
            self->field_4 = result;
        }
    }
    const s32 value_44 = local.field_4;
    if (value_44 != 0) exe::free(value_44);
}

// 864220
// to polish: 2 places without a name
void STL_Vector_ConstructN(Object_5* self, Bad_alloc_std* bad_alloc_std, s32* to) {
    self->field_4.address = 0;
    self->field_8.address = 0;
    self->field_C = 0;
    if (!bad_alloc_std) return;
    if (bad_alloc_std > pointer<Bad_alloc_std>(0x3FFFFFFF)) exe::function_431FE0();
    auto* result = exe::function_42BFA0(bad_alloc_std);
    self->field_C = addressOf(advance(result, s32(addressOf(bad_alloc_std)) * 4));
    self->field_4.address = addressOf(result);
    self->field_8.address = addressOf(result);
    auto* object = result;
    for (auto* bad_alloc_std2 = bad_alloc_std; bad_alloc_std2; bad_alloc_std2 = advance(bad_alloc_std2, -1)) {
        object->field_0 = *to;
        object = advance(object, 4);
    }
    self->field_8.address = addressOf(advance(result, s32(addressOf(bad_alloc_std)) * 4));
}

// 88A240
s32 EntityList_PushBackEntity(EntityList* self, s32 entity) {
    auto* allocate2 = as<Object_14>(allocate(12u));
    if (!allocate2) {
        allocate2 = nullptr;
    }
    else {
        allocate2->field_0.address = 0;
        allocate2->field_4.address = 0;
        allocate2->field_8 = 0;
    }
    allocate2->field_8 = entity;
    allocate2->field_0.address = self->field_8.address;
    if (self->field_0 == 0) {
        self->field_4.address = addressOf(allocate2);
        self->field_8.address = addressOf(allocate2);
        allocate2->field_4.address = 0;
        ++self->field_0;
        return entity;
    }
    self->field_8->field_4.address = addressOf(allocate2);
    self->field_8.address = addressOf(allocate2);
    allocate2->field_4.address = 0;
    ++self->field_0;
    return entity;
}

// 9F77E0
Object_30* function_9F77E0(s32* self, s32* to, Object_30* object, u32, u32, u32) {
    for (; self != to; ++self) {
        if (object) object->field_0 = *self;
        object = advance(object, 4);
    }
    return object;
}

// 9F7DD0
// to polish: 3 places without a name
void function_9F7DD0(Object_31* object, Object_31* object2, s32 arg3) {
    if (object != object2) {
        Object_32* object3 = pointer<Object_32>(arg3 - s32(addressOf(object2)));
        for (;;) {
            auto* object4 = advance(object2, -4);
            at<s32>(object3, s32(addressOf(object4))) = at<s32>(object2, -4);
            if (object4 == object) break;
            object2 = object4;
        }
    }
}

// B65EB0
s32 LuaStateOwner_GetTop(LuaStateOwner* self) {
    auto* state = self->state.get();
    return state->field_8 - state->field_C >> 4;
}

// BBDDF0
s32 Atmosphere_GetCloudManager(Atmosphere* self) {
    return self->field_3C;
}

// BCF910
s32 PointerVector_Count(PointerVector* self) {
    const s32 value_4 = self->field_4;
    if (value_4 != 0) return self->field_8 - value_4 >> 2;
    return 0;
}

// BDAF40
Object_2* STL_list_EraseNode(Object_1* self, Object_2* object, s32 arg2, Object_3* object2) {
    if (!arg2) call(::game::exe::fn::crt::invalidParameter, 0);
    if (addressOf(object2) == at<u32>(u32(arg2), 4)) call(::game::exe::fn::crt::invalidParameter, 0);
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

x32::Rep rows[] = {
    {EXE_ROW(fn::app::STL_Pod12Range_UninitializedCopy_00419990), "lanec_scene", "STL_Pod12Range_UninitializedCopy", GAME_REGISTERS(STL_Pod12Range_UninitializedCopy)},
    {EXE_ROW(fn::other::STL_Pod12Range_Fill_0041C6E0), "lanec_scene", "STL_Pod12Range_Fill", GAME_CDECL(STL_Pod12Range_Fill)},
    {EXE_ROW(fn::app::STL_Pod12Range_UninitializedFillN_0041C970), "lanec_scene", "STL_Pod12Range_UninitializedFillN", GAME_REGISTERS(STL_Pod12Range_UninitializedFillN)},
    {EXE_ROW(fn::scene::function_4F5AD0), "lanec_scene", "function_4F5AD0", GAME_REGISTERS(function_4F5AD0)},
    {EXE_ROW(fn::menu::fn_4F7CC0), "lanec_scene", "function_4F7CC0", GAME_CDECL(function_4F7CC0)},
    {EXE_ROW(fn::weaponGroups::setAllGroupRoles), "lanec_scene", "HudWeaponGroupScreen_SetAllGroupRoles", GAME_MEMBER(HudWeaponGroupScreen_SetAllGroupRoles)},
    {EXE_ROW(fn::scene::STL_Tree_Buynode_TreeValue), "lanec_scene", "STL_Tree_Buynode_TreeValue", GAME_STDCALL(STL_Tree_Buynode_TreeValue)},
    {EXE_ROW(fn::rack::loadedClass), "lanec_scene", "MBombPlatform_LoadedOrdnance", GAME_MEMBER(MBombPlatform_LoadedOrdnance)},
    {EXE_ROW(fn::ocean::fn_7B9EF0), "lanec_scene", "function_7B9EF0", GAME_MEMBER(function_7B9EF0)},
    {EXE_ROW(fn::app::STL_UninitCopy_007c41b0), "lanec_scene", "STL_UninitCopy_7C41B0", GAME_CDECL(STL_UninitCopy_7C41B0)},
    {EXE_ROW(fn::app::STL_UninitCopy_007cce80), "lanec_scene", "STL_UninitCopy_7CCE80", GAME_REGISTERS(STL_UninitCopy_7CCE80)},
    {EXE_ROW(fn::ships::fn_828750), "lanec_scene", "function_828750", GAME_MEMBER(function_828750)},
    {EXE_ROW(fn::other::STL_DestroyRangeRefPtr_0082B5A0), "lanec_scene", "STL_DestroyRangeRefPtr", GAME_REGISTERS(STL_DestroyRangeRefPtr)},
    {EXE_ROW(fn::app::STL_UninitializedCopyVector_0082CF10), "lanec_scene", "STL_UninitializedCopyVector", GAME_REGISTERS(STL_UninitializedCopyVector)},
    {EXE_ROW(fn::ships::fn_82CFF0), "lanec_scene", "function_82CFF0", GAME_CDECL(function_82CFF0)},
    {EXE_ROW(fn::other::STL_UncheckedCopyBackward10_0082DE50), "lanec_scene", "STL_UncheckedCopyBackward10", GAME_CDECL(STL_UncheckedCopyBackward10)},
    {EXE_ROW(fn::other::STL_Vector_InsertN_0082E320), "lanec_scene", "STL_Vector_InsertN", GAME_MEMBER(STL_Vector_InsertN)},
    {EXE_ROW(fn::other::STL_Vector_ConstructN_00864220), "lanec_scene", "STL_Vector_ConstructN", GAME_MEMBER(STL_Vector_ConstructN)},
    {EXE_ROW(fn::other::BSP_EntityList_PushBackEntity), "lanec_scene", "EntityList_PushBackEntity", GAME_MEMBER(EntityList_PushBackEntity)},
    {EXE_ROW(fn::planes::fn_9F77E0), "lanec_scene", "function_9F77E0", GAME_REGISTERS(function_9F77E0)},
    {EXE_ROW(fn::planes::fn_9F7DD0), "lanec_scene", "function_9F7DD0", GAME_CDECL(function_9F7DD0)},
    {EXE_ROW(fn::script::BSP_LuaStateOwner_GetTop), "lanec_scene", "LuaStateOwner_GetTop", GAME_MEMBER(LuaStateOwner_GetTop)},
    {EXE_ROW(fn::ocean::BSP_Atmosphere_GetCloudManager), "lanec_scene", "Atmosphere_GetCloudManager", GAME_MEMBER(Atmosphere_GetCloudManager)},
    {EXE_ROW(fn::other::BSP_PointerVector_Count), "lanec_scene", "PointerVector_Count", GAME_MEMBER(PointerVector_Count)},
    {EXE_ROW(fn::other::STL_list_EraseNode_00bdaf40), "lanec_scene", "STL_list_EraseNode", GAME_MEMBER(STL_list_EraseNode)},
};
extern "C" const x32::Fn k3a_0082CF10 = GAME_REGISTERS(STL_UninitializedCopyVector); extern "C" void k3_0082CF10(x32::Cpu& c) { k3a_0082CF10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00419990 = GAME_REGISTERS(STL_Pod12Range_UninitializedCopy); extern "C" void k3_00419990(x32::Cpu& c) { k3a_00419990(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0041C6E0 = GAME_CDECL(STL_Pod12Range_Fill); extern "C" void k3_0041C6E0(x32::Cpu& c) { k3a_0041C6E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0041C970 = GAME_REGISTERS(STL_Pod12Range_UninitializedFillN); extern "C" void k3_0041C970(x32::Cpu& c) { k3a_0041C970(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004F7CC0 = GAME_CDECL(function_4F7CC0); extern "C" void k3_004F7CC0(x32::Cpu& c) { k3a_004F7CC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B9EF0 = GAME_MEMBER(function_7B9EF0); extern "C" void k3_007B9EF0(x32::Cpu& c) { k3a_007B9EF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007C41B0 = GAME_CDECL(STL_UninitCopy_7C41B0); extern "C" void k3_007C41B0(x32::Cpu& c) { k3a_007C41B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007CCE80 = GAME_REGISTERS(STL_UninitCopy_7CCE80); extern "C" void k3_007CCE80(x32::Cpu& c) { k3a_007CCE80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00828750 = GAME_MEMBER(function_828750); extern "C" void k3_00828750(x32::Cpu& c) { k3a_00828750(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0082B5A0 = GAME_REGISTERS(STL_DestroyRangeRefPtr); extern "C" void k3_0082B5A0(x32::Cpu& c) { k3a_0082B5A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0082CFF0 = GAME_CDECL(function_82CFF0); extern "C" void k3_0082CFF0(x32::Cpu& c) { k3a_0082CFF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0082DE50 = GAME_CDECL(STL_UncheckedCopyBackward10); extern "C" void k3_0082DE50(x32::Cpu& c) { k3a_0082DE50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0082E320 = GAME_MEMBER(STL_Vector_InsertN); extern "C" void k3_0082E320(x32::Cpu& c) { k3a_0082E320(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0088A240 = GAME_MEMBER(EntityList_PushBackEntity); extern "C" void k3_0088A240(x32::Cpu& c) { k3a_0088A240(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009F77E0 = GAME_REGISTERS(function_9F77E0); extern "C" void k3_009F77E0(x32::Cpu& c) { k3a_009F77E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_009F7DD0 = GAME_CDECL(function_9F7DD0); extern "C" void k3_009F7DD0(x32::Cpu& c) { k3a_009F7DD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B65EB0 = GAME_MEMBER(LuaStateOwner_GetTop); extern "C" void k3_00B65EB0(x32::Cpu& c) { k3a_00B65EB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BBDDF0 = GAME_MEMBER(Atmosphere_GetCloudManager); extern "C" void k3_00BBDDF0(x32::Cpu& c) { k3a_00BBDDF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BCF910 = GAME_MEMBER(PointerVector_Count); extern "C" void k3_00BCF910(x32::Cpu& c) { k3a_00BCF910(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BDAF40 = GAME_MEMBER(STL_list_EraseNode); extern "C" void k3_00BDAF40(x32::Cpu& c) { k3a_00BDAF40(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
