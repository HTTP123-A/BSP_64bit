// xeffects48cf20_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xeffects48cf20_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xeffects48cf20 {
namespace {
// 48CF20
Object_14* STL_Tree_Find(Object_13* self, Object_14* out, u32* key) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_21 == 0) {
        const u32 key2 = *key;
        do {
            if (child_42->field_C >= key2) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_21 == 0);
    }
    auto* child_43 = self->field_4.get();
    Object_15 local{};
    local.field_4.address = addressOf(child_4);
    local.field_0.address = addressOf(self);
    Object_15 local2{};
    Object_15* object{};
    if (child_4 != child_43 && *key >= child_4->field_C) {
        object = &local;
    }
    else {
        local2.field_0.address = addressOf(self);
        local2.field_4.address = addressOf(child_43);
        object = &local2;
    }
    auto* child_44 = object->field_4.get();
    out->field_0.address = object->field_0.address;
    out->field_4.address = addressOf(child_44);
    return out;
}

// 4B29B0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_4B29B0(Cpu& c) {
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
    if (zero) goto at4B2A07;
    eax = memory<u32>(ebp);
    word10 = 1;
    word14 = eax;
    ecx = edi;
    enter(c, entry - 0x14, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_4B29B0 + 0x3E);  // NativeString_Resize
    if (memory<u32>(ebp) == 0) goto at4B2A07;
    ecx = memory<u32>(edi);
    edx = memory<u32>(ebp + 4);
    eax = memory<u32>(edi + 4);
    word10 = ecx;
    word14 = edx;
    word18 = eax;
    enter(c, entry - 0x18, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_4B29B0 + 0x54);  // _memcpy
at4B2A07:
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

// 5823B0
Object_19* STL_ObjectiveWidgetList_AllocateNode(s32 arg1, s32 arg2, s32* to) {
    auto* allocate2 = as<Object_19>(allocate(12u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    auto* p2 = &allocate2->field_8;
    if (p2) *p2 = *to;
    return allocate2;
}

// 659BE0
Object_25* function_659BE0(s32 arg1, s32 arg2, s32* to) {
    auto* allocate2 = as<Object_25>(allocate(12u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    auto* p2 = &allocate2->field_8;
    if (p2) *p2 = *to;
    return allocate2;
}

// 659C90
Object_22* function_659C90(s32 arg1, s32 arg2, s32* to) {
    auto* allocate2 = as<Object_22>(allocate(12u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    auto* p2 = &allocate2->field_8;
    if (p2) *p2 = *to;
    return allocate2;
}

// 659CF0
Object_34* function_659CF0(s32 arg1, s32 arg2, s32* to) {
    auto* allocate2 = as<Object_34>(allocate(12u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    auto* p2 = &allocate2->field_8;
    if (p2) *p2 = *to;
    return allocate2;
}

// 669EE0
Object_35* STL_List_Assign(Object_35* self, Object_35* src) {
    if (self != src) {
        auto* child_4 = src->field_4.get();
        exe::function_6682F0(self, src, *child_4, src, child_4, src);
    }
    return self;
}

// 687BD0
Object_42* function_687BD0(s32* self, s32* to, Object_42* object, u32, u32, u32) {
    for (; self != to; ++self) {
        if (object) object->field_0 = *self;
        object = advance(object, 4);
    }
    return object;
}

// 687DB0
void function_687DB0(Object_17* self, s32 i, s32* to, u32, u32, u32) {
    for (; i != 0; --i) {
        if (self) self->field_0 = *to;
        self = advance(self, 4);
    }
}

// 79D2D0
void STL_EntityObserverVector_Tidy(Object_23* self) {
    auto* child_4 = self->field_4.get();
    if (child_4) {
        auto* child_8 = self->field_8.get();
        for (; child_4 != child_8; child_4 += 6) callVirtual(child_4, 0, {0});
        exe::free(self->field_4);
    }
    self->field_4.address = 0;
    self->field_8.address = 0;
    self->field_C = 0;
}

// 7B7CC0
// to polish: 9 places without a name
LegacySboString* STL_String_AppendPtrCount(LegacySboString* self, u32 arg1, u32 arg2) {
    const u32 value_18 = self->field_18;
    auto* object = &self->field_4;
    auto* object2 = value_18 < 16u ? object : pointer<Object_21>(at<s32>(object, 0));
    if (arg1 >= addressOf(object2)) {
        auto* object3 = value_18 < 16u ? object : pointer<Object_21>(at<s32>(object, 0));
        if (addressOf(&object3->items_0[self->field_14]) > arg1) {
            if (value_18 >= 16u) object = pointer<Object_21>(at<s32>(object, 0));
            return exe::STL_String_AppendSubstr(self, self, s32(arg1) - s32(addressOf(object)), arg2);
        }
    }
    const s32 value_14 = self->field_14;
    if (u32(-1 - value_14) <= arg2 || u32(value_14 + s32(arg2)) < u32(value_14)) exe::function_BF5695(arg2);
    if (arg2 != 0u) {
        const s32 value = self->field_14 + s32(arg2);
        if (u32(value) > u32(-2)) exe::function_BF5695(arg2);
        const u32 value_182 = self->field_18;
        if (value_182 >= u32(value)) {
            if (value == 0) {
                self->field_14 = value;
                if (value_182 >= 16u) object = pointer<Object_21>(at<s32>(object, 0));
                object->items_0[0] = 0;
                return self;
            }
        }
        else {
            exe::LegacySboString_GrowAllocation(self, value, self->field_14);
        }
        if (value != 0) {
            const u32 value_183 = self->field_18;
            auto* object4 = value_183 < 16u ? object : pointer<Object_21>(at<s32>(object, 0));
            const s32 value_142 = self->field_14;
            exe::function_BF672C(&object4->items_0[value_142], s32(value_183) - value_142, arg1, arg2);
            self->field_14 = value;
            if (self->field_18 >= 16u) object = pointer<Object_21>(at<s32>(object, 0));
            object->items_0[value] = 0;
        }
    }
    return self;
}

// 7EFFB0
bool PlaneSquadron_PromoteArmedLeader(PlaneSquadron* self) {
    if (exe::PlaneSquadron_AnyCanDropOrdnance(self, 0) && !exe::Unit_CanDropOrdnance(self->carrier[0], 0) && self->field_3CC > 1) {
        auto* object = &self->field_3D4;
        s32 value = 1;
        do {
            auto* unit_0 = object->unit_0.get();
            if (unit_0->field_C25 == 0 && unit_0->field_C20 <= 0 && exe::Unit_CanDropOrdnance(unit_0, 0)) {
                exe::PlaneSquadron_RequestLeaderPromotionMessage(self, at<s32>(self, value * 4 + 976));
                return true;
            }
            ++value;
            object = advance(object, 4);
        } while (value < self->field_3CC);
    }
    return false;
}

// 7FD510
void STL_MissionScoreMapNode_EraseSubtree(s32 value, Object_26* object) {
    if (object->field_29D == 0) {
        for (;;) {
            exe::STL_MissionScoreMapNode_EraseSubtree(value, object->field_8);
            auto* child_0 = object->field_0.get();
            auto* string = &object->field_C;
            exe::MissionScoreRecord_Destruct(advance(string, 8));
            string->destroy();
            exe::free(object);
            if (child_0->field_29D != 0) break;
            object = child_0;
        }
    }
}

// 81AA60
void STL_FillRefPtrPair(Object_1* object, Object_1* object2, Object_2* object3) {
    while (object != object2) {
        auto* child_0 = object3->field_0.get();
        auto* child_02 = object->field_0.get();
        if (child_02 != child_0) {
            object->field_0.address = addressOf(child_0);
            hold(child_0);
            if (child_02 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_02->field_4}) == 0) callVirtual(child_02, 0);
        }
        object = advance(object, 8);
        at<float>(object, -4) = object3->field_4;
    }
}

// 81C380
void STL_UncheckedCopyBackwardRefPtrPair(s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_CopyBackwardRefPtrPair(arg1, arg2, arg3);
}

// 81C4D0
Object_5* STL_UninitializedCopyRefPtrPair(Object_4* self, Object_4* object, Object_5* object2, u32, u32, u32) {
    const s32 global_CE221C = g_CE221C;
    for (;;) {
        if (self == object) return object2;
        if (object2) {
            object2->field_0 = 0;
            const s32 value_0 = self->field_0;
            if (value_0 != 0) {
                object2->field_0 = value_0;
                call(u32(global_CE221C), 0, {value_0 + 4});
            }
            object2->field_4 = self->field_4;
        }
        object2 = advance(object2, 8);
        self = advance(self, 8);
    }
}

// 81CA30
void STL_UninitializedFillNRefPtr(Object_6* self, s32 extra, Object_7* object, u32, u32, u32) {
    const s32 global_CE221C = g_CE221C;
    for (;;) {
        if (extra == 0) return;
        if (self) {
            self->field_0 = 0;
            const s32 value_0 = object->field_0;
            if (value_0 != 0) {
                self->field_0 = value_0;
                call(u32(global_CE221C), 0, {value_0 + 4});
            }
            self->field_4 = object->field_4;
        }
        --extra;
        self = advance(self, 8);
    }
}

// 81E8C0
void STL_Vector_InsertN(Object_8* self, u32, u32 arg2, u32 arg3, Object_9* object) {
    auto* child_0 = object->field_0.get();
    Object_10 local{};
    local.field_10.address = addressOf(self);
    local.field_0.address = 0;
    if (child_0) {
        local.field_0.address = addressOf(child_0);
        hold(child_0);
    }
    local.field_4 = object->field_4;
    const s32 value_4 = self->field_4;
    const u32 value = value_4 != 0 ? u32(self->field_C - value_4 >> 3) : 0u;
    if (arg3 != 0u) {
        const s32 value2 = value_4 != 0 ? self->field_8 - value_4 >> 3 : 0;
        if (u32(s32(maxItems(8)) - value2) < arg3) exe::function_81CBF0();
        const s32 value3 = value_4 != 0 ? self->field_8 - value_4 >> 3 : 0;
        if (value >= u32(value3 + s32(arg3))) {
            const s32 value_8 = self->field_8;
            if (u32(value_8 - s32(arg2) >> 3) >= arg3) {
                const s32 value4 = arg3 * 8;
                const u32 value5 = value_8 - value4;
                self->field_8 = exe::function_81DC80(self, value5, value_8, value_8);
                exe::STL_UncheckedCopyBackwardRefPtrPair(arg2, value5, value_8);
                exe::STL_FillRefPtrPair(arg2, value4 + s32(arg2), &local);
            }
            else {
                const s32 value6 = arg3 * 8;
                exe::function_81DC80(self, arg2, value_8, value6 + s32(arg2));
                const s32 value_82 = self->field_8;
                exe::function_81D820(self, value_82, s32(arg3) - (value_82 - s32(arg2) >> 3), &local);
                self->field_8 += value6;
                exe::STL_FillRefPtrPair(arg2, self->field_8 - value6, &local);
            }
        }
        else {
            const s32 value7 = value >> 1;
            auto* bad_alloc_std = u32(s32(maxItems(8)) - value7) >= value ? pointer<Bad_alloc_std>(s32(value) + value7) : nullptr;
            const s32 value8 = value_4 != 0 ? self->field_8 - value_4 >> 3 : 0;
            if (addressOf(bad_alloc_std) < u32(value8 + s32(arg3))) {
                const s32 value9 = value_4 != 0 ? self->field_8 - value_4 >> 3 : 0;
                bad_alloc_std = pointer<Bad_alloc_std>(value9 + s32(arg3));
            }
            const s32 result = exe::function_80F1D0(bad_alloc_std);
            const s32 value_42 = self->field_4;
            local.field_C = 0;
            local.field_8 = result;
            local.field_14 = result;
            const s32 result2 = exe::STL_UninitializedCopyRefPtrPair(value_42, arg2, result, self, arg3, at<s32>(&local, 12));
            local.field_14 = result2;
            const s32 result3 = exe::function_81D820(self, result2, arg3, &local);
            const s32 value_83 = self->field_8;
            local.field_14 = result3;
            exe::STL_UninitializedCopyRefPtrPair(arg2, value_83, result3, self, arg3, arg2 & 0xFFFFFF00u);
            const s32 value_43 = self->field_4;
            const s32 value10 = value_43 != 0 ? self->field_8 - value_43 >> 3 : 0;
            const s32 value11 = s32(arg3) + value10;
            if (value_43 != 0) {
                exe::STL_DestroyRangeRefPtrPair(value_43, self->field_8, self, arg3);
                exe::free(self->field_4);
            }
            self->field_C = result + s32(addressOf(bad_alloc_std)) * 8;
            self->field_8 = result + value11 * 8;
            self->field_4 = result;
        }
    }
    auto* child_02 = local.field_0.get();
    if (child_02 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_02->field_4}) == 0) callVirtual(child_02, 0);
}

// 93A1C0
s32 function_93A1C0(Bad_alloc_std* self) {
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

// BC3010
float Raw_LoadF32_2C(Raw* self) {
    return self->field_2C;
}

// BC3030
s32 NativeTaggedBCBD_ReadDword14(Object_32* self) {
    return self->field_14;
}

// BC3080
s32 NativeTaggedBCBD_ReadDword68(Object_33* self) {
    return self->field_68;
}

// BD3770
Object_37* STL_Pod8Range_UninitializedCopy(Object_36* self, Object_36* object, Object_37* object2, u32, u32, u32) {
    for (; self != object; ++self) {
        if (object2) {
            object2->field_0 = self->field_0;
            object2->field_4 = self->field_4;
        }
        object2 = advance(object2, 8);
    }
    return object2;
}

// BD3A60
void STL_Pod8Range_UninitializedFillN(Object_38* self, s32 i, Object_39* object, u32, u32, u32) {
    for (; i != 0; --i) {
        if (self) {
            self->field_0 = object->field_0;
            self->field_4 = object->field_4;
        }
        self = advance(self, 8);
    }
}

// BD3BB0
// to polish: 4 places without a name
void STL_Pod8Range_CopyBackward(Object_40* object, Object_40* object2, s32 arg3) {
    if (object != object2) {
        Object_41* object3 = pointer<Object_41>(arg3 - s32(addressOf(object2)));
        for (;;) {
            auto* object4 = advance(object2, -8);
            at<s32>(object3, s32(addressOf(object4))) = at<s32>(object2, -8);
            at<s32>(object3, s32(addressOf(object4)) + 4) = object4->field_4;
            if (object4 == object) break;
            object2 = object4;
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::STL_Tree_Find_0048cf20), "lanec_effects", "STL_Tree_Find", GAME_MEMBER(STL_Tree_Find)},
    {s32(game::exe::fn::shared::fn_4B29B0), "lanec_effects", "sub_4B29B0", enter_4B29B0},
    {EXE_ROW(fn::script::STL_ObjectiveWidgetList_AllocateNode_005823b0), "lanec_effects", "STL_ObjectiveWidgetList_AllocateNode", GAME_STDCALL(STL_ObjectiveWidgetList_AllocateNode)},
    {EXE_ROW(fn::menu::fn_659BE0), "lanec_effects", "function_659BE0", GAME_STDCALL(function_659BE0)},
    {EXE_ROW(fn::effects::function_659C90), "lanec_effects", "function_659C90", GAME_STDCALL(function_659C90)},
    {EXE_ROW(fn::effects::function_659CF0), "lanec_effects", "function_659CF0", GAME_STDCALL(function_659CF0)},
    {EXE_ROW(fn::effects::STL_List_Assign), "lanec_effects", "STL_List_Assign", GAME_MEMBER(STL_List_Assign)},
    {EXE_ROW(fn::network::fn_687BD0), "lanec_effects", "function_687BD0", GAME_REGISTERS(function_687BD0)},
    {EXE_ROW(fn::effects::function_687DB0), "lanec_effects", "function_687DB0", GAME_REGISTERS(function_687DB0)},
    {EXE_ROW(fn::other::STL_EntityObserverVector_Tidy_0079d2d0), "lanec_effects", "STL_EntityObserverVector_Tidy", GAME_MEMBER(STL_EntityObserverVector_Tidy)},
    {EXE_ROW(fn::other::STL_String_AppendPtrCount_007b7cc0), "lanec_effects", "STL_String_AppendPtrCount", GAME_MEMBER(STL_String_AppendPtrCount)},
    {EXE_ROW(fn::effects::PlaneSquadron_PromoteArmedLeader), "lanec_effects", "PlaneSquadron_PromoteArmedLeader", GAME_MEMBER(PlaneSquadron_PromoteArmedLeader)},
    {EXE_ROW(fn::stl::missionScoreMapNodeEraseSubtree), "lanec_effects", "STL_MissionScoreMapNode_EraseSubtree", GAME_MEMBER(STL_MissionScoreMapNode_EraseSubtree)},
    {EXE_ROW(fn::other::STL_FillRefPtrPair_0081AA60), "lanec_effects", "STL_FillRefPtrPair", GAME_CDECL(STL_FillRefPtrPair)},
    {EXE_ROW(fn::other::STL_UncheckedCopyBackwardRefPtrPair_0081C380), "lanec_effects", "STL_UncheckedCopyBackwardRefPtrPair", GAME_CDECL(STL_UncheckedCopyBackwardRefPtrPair)},
    {EXE_ROW(fn::app::STL_UninitializedCopyRefPtrPair_0081C4D0), "lanec_effects", "STL_UninitializedCopyRefPtrPair", GAME_REGISTERS(STL_UninitializedCopyRefPtrPair)},
    {EXE_ROW(fn::effects::STL_UninitializedFillNRefPtr), "lanec_effects", "STL_UninitializedFillNRefPtr", GAME_REGISTERS(STL_UninitializedFillNRefPtr)},
    {EXE_ROW(fn::other::STL_Vector_InsertN_0081E8C0), "lanec_effects", "STL_Vector_InsertN", GAME_MEMBER(STL_Vector_InsertN)},
    {EXE_ROW(fn::ships::fn_93A1C0), "lanec_effects", "function_93A1C0", GAME_MEMBER(function_93A1C0)},
    {EXE_ROW(fn::other::BSP_Raw_LoadF32_2C_00bc3010), "lanec_effects", "Raw_LoadF32_2C", GAME_MEMBER(Raw_LoadF32_2C)},
    {EXE_ROW(fn::effects::NativeTaggedBCBD_ReadDword14), "lanec_effects", "NativeTaggedBCBD_ReadDword14", GAME_MEMBER(NativeTaggedBCBD_ReadDword14)},
    {EXE_ROW(fn::other::BSP_NativeTaggedBCBD_ReadDword68_00bc3080), "lanec_effects", "NativeTaggedBCBD_ReadDword68", GAME_MEMBER(NativeTaggedBCBD_ReadDword68)},
    {EXE_ROW(fn::effects::STL_Pod8Range_UninitializedCopy), "lanec_effects", "STL_Pod8Range_UninitializedCopy", GAME_REGISTERS(STL_Pod8Range_UninitializedCopy)},
    {EXE_ROW(fn::effects::STL_Pod8Range_UninitializedFillN), "lanec_effects", "STL_Pod8Range_UninitializedFillN", GAME_REGISTERS(STL_Pod8Range_UninitializedFillN)},
    {EXE_ROW(fn::effects::STL_Pod8Range_CopyBackward), "lanec_effects", "STL_Pod8Range_CopyBackward", GAME_CDECL(STL_Pod8Range_CopyBackward)},
};
extern "C" const x32::Fn k3a_007FD510 = GAME_MEMBER(STL_MissionScoreMapNode_EraseSubtree); extern "C" void k3_007FD510(x32::Cpu& c) { k3a_007FD510(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0048CF20 = GAME_MEMBER(STL_Tree_Find); extern "C" void k3_0048CF20(x32::Cpu& c) { k3a_0048CF20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00659BE0 = GAME_STDCALL(function_659BE0); extern "C" void k3_00659BE0(x32::Cpu& c) { k3a_00659BE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00687BD0 = GAME_REGISTERS(function_687BD0); extern "C" void k3_00687BD0(x32::Cpu& c) { k3a_00687BD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0079D2D0 = GAME_MEMBER(STL_EntityObserverVector_Tidy); extern "C" void k3_0079D2D0(x32::Cpu& c) { k3a_0079D2D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007B7CC0 = GAME_MEMBER(STL_String_AppendPtrCount); extern "C" void k3_007B7CC0(x32::Cpu& c) { k3a_007B7CC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0081AA60 = GAME_CDECL(STL_FillRefPtrPair); extern "C" void k3_0081AA60(x32::Cpu& c) { k3a_0081AA60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0081C380 = GAME_CDECL(STL_UncheckedCopyBackwardRefPtrPair); extern "C" void k3_0081C380(x32::Cpu& c) { k3a_0081C380(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0081C4D0 = GAME_REGISTERS(STL_UninitializedCopyRefPtrPair); extern "C" void k3_0081C4D0(x32::Cpu& c) { k3a_0081C4D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0081E8C0 = GAME_MEMBER(STL_Vector_InsertN); extern "C" void k3_0081E8C0(x32::Cpu& c) { k3a_0081E8C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0093A1C0 = GAME_MEMBER(function_93A1C0); extern "C" void k3_0093A1C0(x32::Cpu& c) { k3a_0093A1C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BC3010 = GAME_MEMBER(Raw_LoadF32_2C); extern "C" void k3_00BC3010(x32::Cpu& c) { k3a_00BC3010(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BC3080 = GAME_MEMBER(NativeTaggedBCBD_ReadDword68); extern "C" void k3_00BC3080(x32::Cpu& c) { k3a_00BC3080(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_004B29B0 = &::game::xeffects48cf20::enter_4B29B0; extern "C" void k3_004B29B0(x32::Cpu& c) { k3a_004B29B0(c); }   // K3 direct target (batch 6: adapter of this module)
