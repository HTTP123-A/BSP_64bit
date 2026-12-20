// xscene455710_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene455710_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscene455710 {
namespace {
// 455710
Object_15* function_455710(s32 arg1, s32 arg2, s32* to) {
    auto* allocate2 = as<Object_15>(allocate(12u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    auto* p2 = &allocate2->field_8;
    if (p2) *p2 = *to;
    return allocate2;
}

// 4A85E0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_4A85E0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg5 = memory<u32>(entry + 0x14), &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8);
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    eax = arg1;
    edx = arg3;
    word4 = ebp;
    ebp = arg4;
    word8 = esi;
    esi = ecx;
    ecx = arg2;
    wordC = edi;
    edi = esi + 0xC;
    { const u32 left = edi, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi) = eax;
    memory<u32>(esi + 4) = ecx;
    memory<u32>(esi + 8) = edx;
    memory<u32>(edi) = 0;
    memory<u32>(edi + 4) = 0;
    if (zero) goto at4A8637;
    eax = memory<u32>(ebp);
    word10 = 1;
    word14 = eax;
    ecx = edi;
    enter(c, entry - 0x14, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_4A85E0 + 0x3E);  // NativeString_Resize
    if (memory<u32>(ebp) == 0) goto at4A8637;
    ecx = memory<u32>(edi);
    edx = memory<u32>(ebp + 4);
    eax = memory<u32>(edi + 4);
    word10 = ecx;
    word14 = edx;
    word18 = eax;
    enter(c, entry - 0x18, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_4A85E0 + 0x54);  // _memcpy
at4A8637:
    ecx = memory<u32>(ebp + 8);
    setLow(edx, part<u8>(arg5, 0));
    memory<u32>(edi + 8) = ecx;
    edi = wordC;
    memory<u8>(esi + 0x18) = u8(u8(edx));
    memory<u8>(esi + 0x19) = u8(0);
    eax = esi;
    esi = word8;
    ebp = word4;
    c.esp = entry + 0x18; return;
}

// 4F2D50
s32 function_4F2D50(Bad_alloc_std* self) {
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

// 4F54D0
Object_10* function_4F54D0(Object_9* self, Object_9* object, Object_10* object2, u32, u32, u32) {
    for (; self != object; ++self) {
        if (object2) {
            object2->field_0 = self->field_0;
            object2->field_4 = self->field_4;
        }
        object2 = advance(object2, 8);
    }
    return object2;
}

// 4F5C00
// to polish: 4 places without a name
void function_4F5C00(Object_11* object, Object_11* object2, s32 arg3) {
    if (object != object2) {
        Object_12* object3 = pointer<Object_12>(arg3 - s32(addressOf(object2)));
        for (;;) {
            auto* object4 = advance(object2, -8);
            at<s32>(object3, s32(addressOf(object4))) = at<s32>(object2, -8);
            at<s32>(object3, s32(addressOf(object4)) + 4) = object4->field_4;
            if (object4 == object) break;
            object2 = object4;
        }
    }
}

// 558E60
void STL_StringDescriptorVectorTree_DestroySubtree_N28(s32 value, Object_1* object) {
    if (object->field_25 == 0) {
        for (;;) {
            exe::STL_StringDescriptorVectorTree_DestroySubtree_N28(value, object->field_8);
            const s32 value_18 = object->field_18;
            auto* child_0 = object->field_0.get();
            if (value_18 != 0) exe::free(value_18);
            object->field_18 = 0;
            object->field_1C = 0;
            object->field_20 = 0;
            object->field_C.destroy();
            exe::free(object);
            if (child_0->field_25 != 0) break;
            object = child_0;
        }
    }
}

// 558ED0
void STL_StringSensitivityTree_DestroySubtree_N2C(s32 value, Object_3* object) {
    if (object->field_29 == 0) {
        for (;;) {
            exe::STL_StringSensitivityTree_DestroySubtree_N2C(value, object->field_8);
            const s32 value_1C = object->field_1C;
            auto* child_0 = object->field_0.get();
            if (value_1C != 0) exe::free(value_1C);
            object->field_1C = 0;
            object->field_20 = 0;
            object->field_24 = 0;
            object->field_C.destroy();
            exe::free(object);
            if (child_0->field_29 != 0) break;
            object = child_0;
        }
    }
}

// 6977F0
Object_7* STL_Vector_EraseRange(Object_6* self, Object_7* object, s32 arg2, s32* to, s32 arg4, s32* to2) {
    if (!arg2 || arg2 != arg4) call(::game::exe::fn::crt::invalidParameter, 0);
    if (to != to2) {
        auto* child_8 = self->field_8.get();
        auto* p = advance(to, s32((addressOf(child_8) - addressOf(to2)) & ~3u));
        Object_8* object2 = pointer<Object_8>(s32(addressOf(to) - addressOf(to2)));
        for (; to2 != child_8; to2 = advance(to2, 4)) at<s32>(object2, s32(addressOf(to2))) = *to2;
        self->field_8.address = addressOf(p);
    }
    object->field_4.address = addressOf(to);
    object->field_0 = arg2;
    return object;
}

// 7BC8C0
float WeaponController_TotalBombRounds(WeaponController* self) {
    s32 value{};
    s32 value2{};
    if (self->field_994 <= 0) {
        value = 0;
    }
    else {
        auto* object = &self->field_974;
        value = 0;
        s32 value3 = 0;
        value2 = 0;
        do {
            value += exe::MBombPlatform_RoundCount(object->mBombPlatform_0);
            const s32 result = exe::function_6E3520(object->mBombPlatform_0);
            ++value3;
            value2 += result;
            object = advance(object, 4);
        } while (value3 < self->field_994);
        if (value2 > 1) return float(value) / float(value2);
    }
    value2 = 1;
    return float(value) / float(value2);
}

// 838C80
void STL_UninitializedFillN8(Object_35* self, s32 i, Object_36* object, u32, u32, u32) {
    for (; i != 0; --i) {
        if (self) {
            self->field_0 = object->field_0;
            self->field_4 = object->field_4;
        }
        self = advance(self, 8);
    }
}

// 84EFB0
Object_38* STL_UninitializedCopy8(Object_37* self, Object_37* object, Object_38* object2, u32, u32, u32) {
    for (; self != object; ++self) {
        if (object2) {
            object2->field_0 = self->field_0;
            object2->field_4 = self->field_4;
        }
        object2 = advance(object2, 8);
    }
    return object2;
}

// 84F5C0
// to polish: 4 places without a name
void STL_CopyBackward8(Object_39* object, Object_39* object2, s32 arg3) {
    if (object != object2) {
        Object_40* object3 = pointer<Object_40>(arg3 - s32(addressOf(object2)));
        for (;;) {
            auto* object4 = advance(object2, -8);
            at<s32>(object3, s32(addressOf(object4))) = at<s32>(object2, -8);
            at<s32>(object3, s32(addressOf(object4)) + 4) = object4->field_4;
            if (object4 == object) break;
            object2 = object4;
        }
    }
}

// 96D6F0
Object_42* function_96D6F0(Object_41* self, Object_42* object, s32 arg2) {
    const s32 result = exe::function_96B730(self, arg2);
    Object_43 local{};
    local.field_4 = result;
    if (addressOf(self) == 0) call(::game::exe::fn::crt::invalidParameter, 0);
    const s32 value_4 = self->field_4;
    local.field_0.address = addressOf(self);
    Object_43 local2{};
    Object_43* object2{};
    if (result != value_4 && !exe::NativeString_LessCaseInsensitive(arg2, result + 12)) {
        object2 = &local;
    }
    else {
        local2.field_4 = self->field_4;
        local2.field_0.address = addressOf(self);
        object2 = &local2;
    }
    const s32 value_42 = object2->field_4;
    object->field_0.address = object2->field_0.address;
    object->field_4 = value_42;
    return object;
}

// 96F0E0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_96F0E0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg5 = memory<u32>(entry + 0x14), &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8);
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    eax = arg1;
    edx = arg3;
    word4 = ebp;
    ebp = arg4;
    word8 = esi;
    esi = ecx;
    ecx = arg2;
    wordC = edi;
    edi = esi + 0xC;
    { const u32 left = edi, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi) = eax;
    memory<u32>(esi + 4) = ecx;
    memory<u32>(esi + 8) = edx;
    memory<u32>(edi) = 0;
    memory<u32>(edi + 4) = 0;
    if (zero) goto at96F137;
    eax = memory<u32>(ebp);
    word10 = 1;
    word14 = eax;
    ecx = edi;
    enter(c, entry - 0x14, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_96F0E0 + 0x3E);  // NativeString_Resize
    if (memory<u32>(ebp) == 0) goto at96F137;
    ecx = memory<u32>(edi);
    edx = memory<u32>(ebp + 4);
    eax = memory<u32>(edi + 4);
    word10 = ecx;
    word14 = edx;
    word18 = eax;
    enter(c, entry - 0x18, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_96F0E0 + 0x54);  // _memcpy
at96F137:
    ecx = memory<u32>(ebp + 8);
    setLow(edx, part<u8>(arg5, 0));
    memory<u32>(edi + 8) = ecx;
    edi = wordC;
    memory<u8>(esi + 0x18) = u8(u8(edx));
    memory<u8>(esi + 0x19) = u8(0);
    eax = esi;
    esi = word8;
    ebp = word4;
    c.esp = entry + 0x18; return;
}

// 97AEF0
AmmoTypeSubscription* AmmoTypeSubscription_Construct(AmmoTypeSubscription* self) {
    self->values = 0;
    self->field_8 = 0;
    auto* object = &self->field_10;
    self->vtable = kTable_AmmoTypeSubscription;
    self->entity = kTable_KillSubscription;
    auto* result = exe::function_96BA00();
    object->field_4.address = addressOf(result);
    result->field_F = 1;
    auto* child_4 = object->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = object->field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    object->field_8 = 0;
    auto* object2 = &self->field_20;
    self->ammoType = kTable_KillSubscription_;
    auto* result2 = exe::function_96BA50();
    object2->field_4.address = addressOf(result2);
    result2->field_11 = 1;
    auto* child_44 = object2->field_4.get();
    child_44->field_4.address = addressOf(child_44);
    auto* child_45 = object2->field_4.get();
    child_45->field_0.address = addressOf(child_45);
    auto* child_46 = object2->field_4.get();
    child_46->field_8.address = addressOf(child_46);
    object2->field_8 = 0;
    return self;
}

// A48F00
bool function_A48F00() {
    return true;
}

// AD2230
Object_13* STL_Vector_CopyConstruct(Object_13* self, Object_14* object) {
    const u32 value_4 = object->field_4;
    u32 value{};
    if (value_4 == 0u) {
        value = 0u;
    }
    else {
        const u32 value2 = (object->field_8 - s32(value_4)) / 44;
        value = value2;
    }
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    if (value == 0u) return self;
    if (value > 0x5D1745Du) exe::STL_xlen_throw();
    const s32 allocate2 = exe::STL_allocator_allocate(value);
    self->field_4 = allocate2;
    self->field_8 = allocate2;
    self->field_C = s32(value * 44) + allocate2;
    const s32 value_8 = object->field_8;
    if (at<u32>(object, 4) > u32(value_8)) call(::game::exe::fn::crt::invalidParameter, 0);
    const u32 value_42 = object->field_4;
    if (u32(value_42) > at<u32>(object, 8)) call(::game::exe::fn::crt::invalidParameter, 0);
    const s32 value3 = value_42 & 0xFFFFFF00u;
    self->field_8 = exe::STL_UninitCopy(value_42, value_8, self->field_4, self, value3, value3);
    return self;
}

// AD5CE0
s32 STL_Allocate18hElements(Bad_alloc_std* self) {
    if (!self) {
        self = nullptr;
    }
    else if (0xFFFFFFFFu / addressOf(self) < 24u) {
        s32 local{};
        local = 0;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, s32(game::exe::var::rdata::rdata_E03CC0));
        return {};
    }
    return addressOf(allocate(u32(s32(addressOf(self)) * 24)));
}

// B820B0
void SceneRegistry_CountIteratorRange(s32 arg1, Object_27* child_02, s32 arg3, Object_27* object, s32* to) {
    for (;;) {
        if (!arg1 || arg1 != arg3) call(::game::exe::fn::crt::invalidParameter, 0);
        if (child_02 == object) return;
        ++*to;
        if (!arg1) call(::game::exe::fn::crt::invalidParameter, 0);
        if (addressOf(child_02) == at<u32>(u32(arg1), 4)) call(::game::exe::fn::crt::invalidParameter, 0);
        child_02 = child_02->field_0.get();
    }
}

// B821C0
Object_24* SceneRegistry_CopyIteratorPairs(SceneRegistry* self, SceneRegistry* sceneRegistry, Object_24* object, u32, u32, u32) {
    for (; self != sceneRegistry; self = advance(self, 8)) {
        if (object) {
            object->field_0 = self->field_0;
            object->field_4 = self->field_4;
        }
        object = advance(object, 8);
    }
    return object;
}

// B823B0
Object_16* SceneRegistry_AllocateListNode(s32 arg1, s32 arg2, s32* to) {
    auto* allocate2 = as<Object_16>(allocate(12u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    auto* p2 = &allocate2->field_8;
    if (p2) *p2 = *to;
    return allocate2;
}

// B82570
void SceneRegistry_FillIteratorPairs(SceneRegistry* self, s32 i, Object_18* object, u32, u32, u32) {
    for (; i != 0; --i) {
        if (self) {
            self->field_0 = object->field_0;
            self->field_4 = object->field_4;
        }
        self = advance(self, 8);
    }
}

// B82A90
// to polish: 4 places without a name
void SceneRegistryVector_MovePairsBackward(Object_25* object, Object_25* object2, s32 arg3) {
    if (object != object2) {
        Object_26* object3 = pointer<Object_26>(arg3 - s32(addressOf(object2)));
        for (;;) {
            auto* object4 = advance(object2, -8);
            at<s32>(object3, s32(addressOf(object4))) = at<s32>(object2, -8);
            at<s32>(object3, s32(addressOf(object4)) + 4) = object4->field_4;
            if (object4 == object) break;
            object2 = object4;
        }
    }
}

// B82BF0
// to polish: 2 places without a name
Object_29* SceneRegistryVector_ErasePairRange(SceneRegistryVector* self, Object_29* object, s32 arg2, Object_30* object2, s32 arg4, Object_30* object3) {
    if (!arg2 || arg2 != arg4) call(::game::exe::fn::crt::invalidParameter, 0);
    if (object2 != object3) {
        auto* child_8 = self->field_8.get();
        auto* object4 = advance(object2, s32((addressOf(child_8) - addressOf(object3)) & ~7u));
        Object_31* object5 = pointer<Object_31>(s32(addressOf(object2) - addressOf(object3)));
        for (; object3 != child_8; object3 = advance(object3, 8)) {
            at<s32>(object5, s32(addressOf(object3))) = object3->field_0;
            at<s32>(object5, s32(addressOf(object3)) + 4) = object3->field_4;
        }
        self->field_8.address = addressOf(object4);
    }
    object->field_4.address = addressOf(object2);
    object->field_0 = arg2;
    return object;
}

// BC3100
s32 NativeTaggedBCBD_ReadDword20(Object_32* self) {
    return self->field_20;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::camera_and_input::fn_455710), "lanec_scene", "function_455710", GAME_STDCALL(function_455710)},
    {s32(game::exe::fn::shared::fn_4A85E0), "lanec_scene", "sub_4A85E0", enter_4A85E0},
    {EXE_ROW(fn::scene::fn_4F2D50), "lanec_scene", "function_4F2D50", GAME_MEMBER(function_4F2D50)},
    {EXE_ROW(fn::scene::function_4F54D0), "lanec_scene", "function_4F54D0", GAME_REGISTERS(function_4F54D0)},
    {EXE_ROW(fn::scene::function_4F5C00), "lanec_scene", "function_4F5C00", GAME_CDECL(function_4F5C00)},
    {EXE_ROW(fn::script::STL_StringDescriptorVectorTree_DestroySubtree_N2), "lanec_scene", "STL_StringDescriptorVectorTree_DestroySubtree_N28", GAME_MEMBER(STL_StringDescriptorVectorTree_DestroySubtree_N28)},
    {EXE_ROW(fn::other::STL_StringSensitivityTree_DestroySubtree_N2C_005), "lanec_scene", "STL_StringSensitivityTree_DestroySubtree_N2C", GAME_MEMBER(STL_StringSensitivityTree_DestroySubtree_N2C)},
    {EXE_ROW(fn::other::STL_Vector_EraseRange_006977f0), "lanec_scene", "STL_Vector_EraseRange", GAME_MEMBER(STL_Vector_EraseRange)},
    {EXE_ROW(fn::weapons::BSP_WeaponController_TotalBombRounds), "lanec_scene", "WeaponController_TotalBombRounds", GAME_MEMBER(WeaponController_TotalBombRounds)},
    {EXE_ROW(fn::scene::STL_UninitializedFillN8), "lanec_scene", "STL_UninitializedFillN8", GAME_REGISTERS(STL_UninitializedFillN8)},
    {EXE_ROW(fn::scene::STL_UninitializedCopy8_84EFB0), "lanec_scene", "STL_UninitializedCopy8", GAME_REGISTERS(STL_UninitializedCopy8)},
    {EXE_ROW(fn::scene::STL_CopyBackward8_84F5C0), "lanec_scene", "STL_CopyBackward8", GAME_CDECL(STL_CopyBackward8)},
    {EXE_ROW(fn::mission::fn_96D6F0), "lanec_scene", "function_96D6F0", GAME_MEMBER(function_96D6F0)},
    {s32(game::exe::fn::shared::fn_96F0E0), "lanec_scene", "sub_96F0E0", enter_96F0E0},
    {EXE_ROW(fn::scene::AmmoTypeSubscription_Construct), "lanec_scene", "AmmoTypeSubscription_Construct", GAME_MEMBER(AmmoTypeSubscription_Construct)},
    {EXE_ROW(fn::network::fn_A48F00), "lanec_scene", "function_A48F00", GAME_STDCALL(function_A48F00)},
    {EXE_ROW(fn::scene::STL_Vector_CopyConstruct), "lanec_scene", "STL_Vector_CopyConstruct", GAME_MEMBER(STL_Vector_CopyConstruct)},
    {EXE_ROW(fn::other::STL_Allocate18hElements_00ad5ce0), "lanec_scene", "STL_Allocate18hElements", GAME_MEMBER(STL_Allocate18hElements)},
    {EXE_ROW(fn::other::BSP_SceneRegistry_CountIteratorRange), "lanec_scene", "SceneRegistry_CountIteratorRange", GAME_CDECL(SceneRegistry_CountIteratorRange)},
    {EXE_ROW(fn::scene::SceneRegistry_CopyIteratorPairs), "lanec_scene", "SceneRegistry_CopyIteratorPairs", GAME_REGISTERS(SceneRegistry_CopyIteratorPairs)},
    {EXE_ROW(fn::other::BSP_SceneRegistry_AllocateListNode), "lanec_scene", "SceneRegistry_AllocateListNode", GAME_STDCALL(SceneRegistry_AllocateListNode)},
    {EXE_ROW(fn::other::BSP_SceneRegistry_FillIteratorPairs), "lanec_scene", "SceneRegistry_FillIteratorPairs", GAME_REGISTERS(SceneRegistry_FillIteratorPairs)},
    {EXE_ROW(fn::scene::SceneRegistryVector_MovePairsBackward), "lanec_scene", "SceneRegistryVector_MovePairsBackward", GAME_CDECL(SceneRegistryVector_MovePairsBackward)},
    {EXE_ROW(fn::other::BSP_SceneRegistryVector_ErasePairRange), "lanec_scene", "SceneRegistryVector_ErasePairRange", GAME_MEMBER(SceneRegistryVector_ErasePairRange)},
    {EXE_ROW(fn::other::BSP_NativeTaggedBCBD_ReadDword20_00bc3100), "lanec_scene", "NativeTaggedBCBD_ReadDword20", GAME_MEMBER(NativeTaggedBCBD_ReadDword20)},
};
extern "C" const x32::Fn k3a_004F2D50 = GAME_MEMBER(function_4F2D50); extern "C" void k3_004F2D50(x32::Cpu& c) { k3a_004F2D50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00558E60 = GAME_MEMBER(STL_StringDescriptorVectorTree_DestroySubtree_N28); extern "C" void k3_00558E60(x32::Cpu& c) { k3a_00558E60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00558ED0 = GAME_MEMBER(STL_StringSensitivityTree_DestroySubtree_N2C); extern "C" void k3_00558ED0(x32::Cpu& c) { k3a_00558ED0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006977F0 = GAME_MEMBER(STL_Vector_EraseRange); extern "C" void k3_006977F0(x32::Cpu& c) { k3a_006977F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0096D6F0 = GAME_MEMBER(function_96D6F0); extern "C" void k3_0096D6F0(x32::Cpu& c) { k3a_0096D6F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A48F00 = GAME_STDCALL(function_A48F00); extern "C" void k3_00A48F00(x32::Cpu& c) { k3a_00A48F00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AD5CE0 = GAME_MEMBER(STL_Allocate18hElements); extern "C" void k3_00AD5CE0(x32::Cpu& c) { k3a_00AD5CE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B820B0 = GAME_CDECL(SceneRegistry_CountIteratorRange); extern "C" void k3_00B820B0(x32::Cpu& c) { k3a_00B820B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B823B0 = GAME_STDCALL(SceneRegistry_AllocateListNode); extern "C" void k3_00B823B0(x32::Cpu& c) { k3a_00B823B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B82570 = GAME_REGISTERS(SceneRegistry_FillIteratorPairs); extern "C" void k3_00B82570(x32::Cpu& c) { k3a_00B82570(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B82BF0 = GAME_MEMBER(SceneRegistryVector_ErasePairRange); extern "C" void k3_00B82BF0(x32::Cpu& c) { k3a_00B82BF0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_004A85E0 = &::game::xscene455710::enter_4A85E0; extern "C" void k3_004A85E0(x32::Cpu& c) { k3a_004A85E0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_0096F0E0 = &::game::xscene455710::enter_96F0E0; extern "C" void k3_0096F0E0(x32::Cpu& c) { k3a_0096F0E0(c); }   // K3 direct target (batch 6: adapter of this module)
