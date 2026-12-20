// xmenu4cfe20_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu4cfe20_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu4cfe20 {
namespace {
// 4CFE20
void STL_xlen_throw() {
    CharacterString characterString{};
    characterString.field_18 = 15;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_deque_T_too_long, 17);
    struct { Logic_error_std part; u8 rest[36]; } logic_error_std_{};
    Logic_error_std& logic_error_std = logic_error_std_.part;
    exe::NativeLegacyLogicError_Construct(&logic_error_std, &characterString);
    logic_error_std.field_0 = kTable_length_error_std;
    exe::throwException(&logic_error_std, s32(game::exe::var::rdata::rdata_D83F98));
    return;
}

// 69CB40
s32 function_69CB40(Object_1* self) {
    checked::checkIterator(at<u32>(self, 0) != 0);
    checked::checkIterator(at<u32>(self, 4) != at<u32>(at<u32>(self, 0), 4));
    return self->field_4 + 12;
}

// 69DF70
Object_3* STL_Tree_Find_StrKeyCI_N24(Object_2* self, Object_3* object, s32 arg2) {
    const s32 n24 = exe::STL_Tree_Lbound_StrKeyCI_N24(self, arg2);
    Object_4 local{};
    local.field_4 = n24;
    checked::checkIterator(self != nullptr);
    const s32 value_4 = self->field_4;
    local.field_0.address = addressOf(self);
    Object_4 local2{};
    Object_4* object2{};
    if (n24 != value_4 && !exe::NativeString_LessCaseInsensitive(arg2, n24 + 12)) {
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

// 69DFE0
Object_6* STL_Tree_Find_IntKey_N1C(Object_5* self, Object_6* object, s32* to) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_19 == 0) {
        const s32 to2 = *to;
        do {
            if (child_42->field_C >= to2) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_19 == 0);
    }
    auto* child_43 = self->field_4.get();
    Object_7 local{};
    local.field_4.address = addressOf(child_4);
    local.field_0.address = addressOf(self);
    Object_7 local2{};
    Object_7* object2{};
    if (child_4 != child_43 && *to >= child_4->field_C) {
        object2 = &local;
    }
    else {
        local2.field_0.address = addressOf(self);
        local2.field_4.address = addressOf(child_43);
        object2 = &local2;
    }
    auto* child_44 = object2->field_4.get();
    object->field_0.address = object2->field_0.address;
    object->field_4.address = addressOf(child_44);
    return object;
}

// 6F7D40
s32 CommandList_Append(CommandList* self, s32 arg1) {
    auto* allocate2 = as<Object_10>(allocate(12u));
    if (!allocate2) {
        allocate2 = nullptr;
    }
    else {
        allocate2->field_0.address = 0;
        allocate2->field_4.address = 0;
        allocate2->field_8 = 0;
    }
    allocate2->field_8 = arg1;
    allocate2->field_0.address = self->field_8.address;
    if (self->field_0 == 0) {
        self->field_4.address = addressOf(allocate2);
        self->field_8.address = addressOf(allocate2);
        allocate2->field_4.address = 0;
        ++self->field_0;
        return arg1;
    }
    self->field_8->field_4.address = addressOf(allocate2);
    self->field_8.address = addressOf(allocate2);
    allocate2->field_4.address = 0;
    ++self->field_0;
    return arg1;
}

// 787850
void NetworkPacketStatistics_AccumulatePacket(NetworkPacketStatistics* self, s32 arg1, s32 arg2, u32, s32 arg4) {
    Object_18 local{};
    auto* result = callVirtual<Object_21*>(g_1090AB0.get(), 8, {&local.field_8});
    const s32 value = bitsOf(float(double(std::int64_t(result->field_0)) / double(std::int64_t(result->field_8))));
    const float x = floatOf(value);
    float x2 = float(self->field_762968);
    if (self->field_762968 < 0) x2 += 4.2949673e+09f;
    const u32 value_76295C = self->field_76295C;
    const u32 value_762958 = self->field_762958;
    const float x3 = (x - x2) / self->field_762964;
    local.field_8 = u16(value) | 0xC00u;
    local.field_8 = u32(s64(x3));
    const u32 value_8 = local.field_8;
    self->field_762960 = value_8 % (value_76295C - value_762958);
    if (value_8 >= self->field_764998) self->field_7649A8 = 1;
    if (value_8 < value_76295C) {
        if (value_8 < value_762958) return;
    }
    else {
        self->field_762958 = value_762958 + 1000;
        self->field_76295C = value_76295C + 1000;
    }
    local.field_1C.field_0 = arg1;
    local.field_20 = arg2;
    local.field_28 = 0;
    local.field_24 = arg1;
    local.field_18.vtable = kTable_Session;
    exe::BitCursor_ReadUnsignedWord(&local.field_1C, &local, 16);
    exe::BitCursor_ReadUnsignedWord(&local.field_1C, advance(&local, 4), 3);
    const s32 value2 = arg2 * 8;
    s32 value3 = local.field_28 + (local.field_24 - local.field_1C.field_0) * 8 + 7;
    const bool yes = u8(arg4) == 0;
    while (value3 < value2) {
        auto* fromBitStream = exe::SessionMessage_CreateFromBitStream(&local.field_18);
        const u32 value4 = (local.field_24 - local.field_1C.field_0) * 8 - value3 + local.field_28 + 7;
        const s32 value_0 = local.field_0;
        const s32 value5 = (yes + self->field_762960 * 2) * 3828;
        auto* object = as<Object_16>(advance(self, value5 + 4));
        const s32 value6 = u16(value_0);
        if (at<u16>(self, value5 + 3828) > u16(value_0)) object->field_EF0 = u16(value_0);
        if (object->field_EF2 < u16(value6)) object->field_EF2 = u16(value6);
        if (fromBitStream) {
            const s32 value7 = fromBitStream->field_10 * 16;
            ++at<s32>(object, value7);
            at<s32>(object, value7 + 4) += s32(value4);
            auto* object2 = as<Object_17>(advance(object, value7));
            if (u32(s16(at<u16>(object, value7 + 12))) > value4) object2->field_C = u16(value4);
            if (u32(s16(object2->field_E)) < value4) object2->field_E = u16(value4);
        }
        value3 = local.field_28 + (local.field_24 - local.field_1C.field_0) * 8 + 7;
    }
    const s32 value8 = ((u8(arg4) == 0) + self->field_762960 * 2) * 3828;
    at<s32>(self, value8 + 3756) += 8;
    local.field_18.vtable = kTable_Session;
}

// 787B00
void NetworkPacketStatistics_RecordSent(NetworkPacketStatistics* self, u32, s32 arg2, s32 arg3) {
    if (self->field_762900 == 0 || arg2 == 0) return;
    auto* child_7628FC = self->field_7628FC.get();
    call(imported(kImport_EnterCriticalSection), 0, {child_7628FC});
    ++child_7628FC->field_18;
    exe::NetworkPacketStatistics_AccumulatePacket(self, arg2 + 8, arg3 - 8, 0, 1);
    auto* child_7628FC2 = self->field_7628FC.get();
    --child_7628FC2->field_18;
    call(imported(kImport_LeaveCriticalSection), 0, {child_7628FC2});
}

// 839960
s32 STL_UncheckedCopySettingsRecords30(s32 i, s32 arg2, s32 arg3) {
    const s32 value = (arg2 - i) / 48;
    const s32 value2 = value * 48 + arg3;
    const s32 value3 = arg3 - i;
    for (; i != arg2; i += 48) exe::SettingsRecord30_Assign(i + value3, i);
    return value2;
}

// 8F8F30
Object_25* STL_RefPtrRange_Copy_8F8F30(Ref<Object_24>* to, Ref<Object_24>* to2, Object_25* object) {
    for (; to != to2; ++to) {
        auto* to3 = (*to).get();
        auto* child_0 = object->field_0.get();
        if (child_0 != to3) {
            object->field_0.address = addressOf(to3);
            hold(to3);
            if (child_0 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_0->field_4}) == 0) callVirtual(child_0, 0);
        }
        object = advance(object, 4);
    }
    return object;
}

// 8F8F90
Object_27* STL_RefPtrRange_Copy_8F8F90(Ref<Object_26>* to, Ref<Object_26>* to2, Object_27* object) {
    for (; to != to2; ++to) {
        auto* to3 = (*to).get();
        auto* child_0 = object->field_0.get();
        if (child_0 != to3) {
            object->field_0.address = addressOf(to3);
            hold(to3);
            if (child_0 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_0->field_4}) == 0) callVirtual(child_0, 0);
        }
        object = advance(object, 4);
    }
    return object;
}

// 8F8FF0
// to polish: 6 places without a name
Object_29* STL_RefPtrRange_CopyBackward_8F8FF0(Object_28* object, Object_28* object2, Object_29* object3) {
    if (object != object2) {
        const s32 global_CE221C = g_CE221C;
        do {
            Object_30* object4 = pointer<Object_30>(at<s32>(object2, -4));
            Object_30* object5 = pointer<Object_30>(at<s32>(object3, -4));
            --object2;
            --object3;
            if (object5 != object4) {
                object3->field_0.address = addressOf(object4);
                if (object4) call(u32(global_CE221C), 0, {advance(object4, 4)});
                if (object5 && call<s32>(imported(kImport_InterlockedDecrement), 0, {advance(object5, 4)}) == 0) callVirtual(object5, 0);
            }
        } while (object2 != object);
    }
    return object3;
}

// 8F9060
// to polish: 6 places without a name
Object_32* STL_RefPtrRange_CopyBackward_8F9060(Object_31* object, Object_31* object2, Object_32* object3) {
    if (object != object2) {
        const s32 global_CE221C = g_CE221C;
        do {
            Object_33* object4 = pointer<Object_33>(at<s32>(object2, -4));
            Object_33* object5 = pointer<Object_33>(at<s32>(object3, -4));
            --object2;
            --object3;
            if (object5 != object4) {
                object3->field_0.address = addressOf(object4);
                if (object4) call(u32(global_CE221C), 0, {advance(object4, 4)});
                if (object5 && call<s32>(imported(kImport_InterlockedDecrement), 0, {advance(object5, 4)}) == 0) callVirtual(object5, 0);
            }
        } while (object2 != object);
    }
    return object3;
}

// 8F9300
void STL_RefPtrRange_Fill_8F9300(Ref<Object_34>* to, Ref<Object_34>* to2, Ref<Object_34>* to3) {
    for (; to != to2; ++to) {
        auto* to32 = (*to3).get();
        auto* to4 = (*to).get();
        if (to4 != to32) {
            (*to).address = addressOf(to32);
            hold(to32);
            if (to4 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&to4->field_4}) == 0) callVirtual(to4, 0);
        }
    }
}

// 8F9360
void STL_RefPtrRange_Fill_8F9360(Ref<Object_35>* to, Ref<Object_35>* to2, Ref<Object_35>* to3) {
    for (; to != to2; ++to) {
        auto* to32 = (*to3).get();
        auto* to4 = (*to).get();
        if (to4 != to32) {
            (*to).address = addressOf(to32);
            hold(to32);
            if (to4 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&to4->field_4}) == 0) callVirtual(to4, 0);
        }
    }
}

// 8F93C0
void STL_RefPtrRange_Fill_8F93C0(Ref<Object_36>* to, Ref<Object_36>* to2, Ref<Object_36>* to3) {
    for (; to != to2; ++to) {
        auto* to32 = (*to3).get();
        auto* to4 = (*to).get();
        if (to4 != to32) {
            (*to).address = addressOf(to32);
            hold(to32);
            if (to4 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&to4->field_4}) == 0) callVirtual(to4, 0);
        }
    }
}

// 8F9420
Object_38* STL_RefPtrRange_Copy_8F9420(Ref<Object_37>* to, Ref<Object_37>* to2, Object_38* object) {
    for (; to != to2; ++to) {
        auto* to3 = (*to).get();
        auto* child_0 = object->field_0.get();
        if (child_0 != to3) {
            object->field_0.address = addressOf(to3);
            hold(to3);
            if (child_0 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_0->field_4}) == 0) callVirtual(child_0, 0);
        }
        object = advance(object, 4);
    }
    return object;
}

// 8F9610
// to polish: 6 places without a name
Object_40* STL_RefPtrRange_CopyBackward_8F9610(Object_39* object, Object_39* object2, Object_40* object3) {
    if (object != object2) {
        const s32 global_CE221C = g_CE221C;
        do {
            Object_41* object4 = pointer<Object_41>(at<s32>(object2, -4));
            Object_41* object5 = pointer<Object_41>(at<s32>(object3, -4));
            --object2;
            --object3;
            if (object5 != object4) {
                object3->field_0.address = addressOf(object4);
                if (object4) call(u32(global_CE221C), 0, {advance(object4, 4)});
                if (object5 && call<s32>(imported(kImport_InterlockedDecrement), 0, {advance(object5, 4)}) == 0) callVirtual(object5, 0);
            }
        } while (object2 != object);
    }
    return object3;
}

// 8F99D0
void function_8F99D0(s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_RefPtrRange_CopyBackward(arg1, arg2, arg3);
}

// 8F9A20
void function_8F9A20(s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_RefPtrRange_CopyBackward_8F9060(arg1, arg2, arg3);
}

// 8F9B30
void function_8F9B30(s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_RefPtrRange_CopyBackward_8F9610(arg1, arg2, arg3);
}

// 8F9FD0
Object_43* function_8F9FD0(Object_42* self, Object_43* object, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    checked::checkIteratorOwner(arg2, arg4);
    if (arg3 != arg5) {
        const s32 value_8 = self->field_8;
        exe::STL_RefPtrRange_Copy(arg5, value_8, arg3);
        const s32 value = arg3 + (value_8 - arg5 >> 2) * 4;
        exe::TMPL_RefPtrRange_Release(value, self->field_8, self, object);
        self->field_8 = value;
    }
    object->field_0 = arg2;
    object->field_4 = arg3;
    return object;
}

// 8FA1A0
Object_45* function_8FA1A0(Object_44* self, Object_45* object, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    checked::checkIteratorOwner(arg2, arg4);
    if (arg3 != arg5) {
        const s32 value_8 = self->field_8;
        exe::STL_RefPtrRange_Copy_8F9420(arg5, value_8, arg3);
        const s32 value = arg3 + (value_8 - arg5 >> 2) * 4;
        exe::TMPL_RefPtrRange_Release_4CE5C0(value, self->field_8, self, object);
        self->field_8 = value;
    }
    object->field_0 = arg2;
    object->field_4 = arg3;
    return object;
}

// 8FA220
Object_47* function_8FA220(Object_46* self, Object_47* object, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    checked::checkIteratorOwner(arg2, arg4);
    if (arg3 != arg5) {
        const s32 value_8 = self->field_8;
        exe::STL_RefPtrRange_Copy_8F8F90(arg5, value_8, arg3);
        const s32 value = arg3 + (value_8 - arg5 >> 2) * 4;
        exe::TMPL_RefPtrRange_Release_4CE600(value, self->field_8, self, object);
        self->field_8 = value;
    }
    object->field_0 = arg2;
    object->field_4 = arg3;
    return object;
}

// 963F90
void SubmarineClass_Destruct(SubmarineClass* self) {
    auto* child_80C = self->field_80C.get();
    if (child_80C) {
        letGo(child_80C);
        self->field_80C.address = 0;
    }
    exe::ShipClass_DestructBase(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::STL_xlen_throw_004cfe20), "lanec_menu", "STL_xlen_throw", GAME_STDCALL(STL_xlen_throw)},
    {EXE_ROW(fn::menu::fn_69CB40), "lanec_menu", "function_69CB40", GAME_MEMBER(function_69CB40)},
    {EXE_ROW(fn::other::STL_Tree_Find_StrKeyCI_N24_0069df70), "lanec_menu", "STL_Tree_Find_StrKeyCI_N24", GAME_MEMBER(STL_Tree_Find_StrKeyCI_N24)},
    {EXE_ROW(fn::other::STL_Tree_Find_IntKey_N1C_0069dfe0), "lanec_menu", "STL_Tree_Find_IntKey_N1C", GAME_MEMBER(STL_Tree_Find_IntKey_N1C)},
    {EXE_ROW(fn::other::BSP_CommandList_Append), "lanec_menu", "CommandList_Append", GAME_MEMBER(CommandList_Append)},
    {EXE_ROW(fn::network::BSP_NetworkPacketStatistics_AccumulatePacket), "lanec_menu", "NetworkPacketStatistics_AccumulatePacket", GAME_MEMBER(NetworkPacketStatistics_AccumulatePacket)},
    {EXE_ROW(fn::network::BSP_NetworkPacketStatistics_RecordSent), "lanec_menu", "NetworkPacketStatistics_RecordSent", GAME_MEMBER(NetworkPacketStatistics_RecordSent)},
    {EXE_ROW(fn::other::STL_UncheckedCopySettingsRecords30_00839960), "lanec_menu", "STL_UncheckedCopySettingsRecords30", GAME_CDECL(STL_UncheckedCopySettingsRecords30)},
    {EXE_ROW(fn::other::STL_RefPtrRange_Copy_008F8F30), "lanec_menu", "STL_RefPtrRange_Copy_8F8F30", GAME_CDECL(STL_RefPtrRange_Copy_8F8F30)},
    {EXE_ROW(fn::other::STL_RefPtrRange_Copy_008F8F90), "lanec_menu", "STL_RefPtrRange_Copy_8F8F90", GAME_CDECL(STL_RefPtrRange_Copy_8F8F90)},
    {EXE_ROW(fn::other::STL_RefPtrRange_CopyBackward_008F8FF0), "lanec_menu", "STL_RefPtrRange_CopyBackward_8F8FF0", GAME_CDECL(STL_RefPtrRange_CopyBackward_8F8FF0)},
    {EXE_ROW(fn::other::STL_RefPtrRange_CopyBackward_008F9060), "lanec_menu", "STL_RefPtrRange_CopyBackward_8F9060", GAME_CDECL(STL_RefPtrRange_CopyBackward_8F9060)},
    {EXE_ROW(fn::other::STL_RefPtrRange_Fill_008F9300), "lanec_menu", "STL_RefPtrRange_Fill_8F9300", GAME_CDECL(STL_RefPtrRange_Fill_8F9300)},
    {EXE_ROW(fn::other::STL_RefPtrRange_Fill_008F9360), "lanec_menu", "STL_RefPtrRange_Fill_8F9360", GAME_CDECL(STL_RefPtrRange_Fill_8F9360)},
    {EXE_ROW(fn::other::STL_RefPtrRange_Fill_008F93C0), "lanec_menu", "STL_RefPtrRange_Fill_8F93C0", GAME_CDECL(STL_RefPtrRange_Fill_8F93C0)},
    {EXE_ROW(fn::other::STL_RefPtrRange_Copy_008F9420), "lanec_menu", "STL_RefPtrRange_Copy_8F9420", GAME_CDECL(STL_RefPtrRange_Copy_8F9420)},
    {EXE_ROW(fn::other::STL_RefPtrRange_CopyBackward_008F9610), "lanec_menu", "STL_RefPtrRange_CopyBackward_8F9610", GAME_CDECL(STL_RefPtrRange_CopyBackward_8F9610)},
    {EXE_ROW(fn::scene::fn_8F99D0), "lanec_menu", "function_8F99D0", GAME_CDECL(function_8F99D0)},
    {EXE_ROW(fn::scene::fn_8F9A20), "lanec_menu", "function_8F9A20", GAME_CDECL(function_8F9A20)},
    {EXE_ROW(fn::scene::fn_8F9B30), "lanec_menu", "function_8F9B30", GAME_CDECL(function_8F9B30)},
    {EXE_ROW(fn::scene::fn_8F9FD0), "lanec_menu", "function_8F9FD0", GAME_MEMBER(function_8F9FD0)},
    {EXE_ROW(fn::scene::fn_8FA1A0), "lanec_menu", "function_8FA1A0", GAME_MEMBER(function_8FA1A0)},
    {EXE_ROW(fn::scene::fn_8FA220), "lanec_menu", "function_8FA220", GAME_MEMBER(function_8FA220)},
    {EXE_ROW(fn::menu::SubmarineClass_Destruct), "lanec_menu", "SubmarineClass_Destruct", GAME_MEMBER(SubmarineClass_Destruct)},
};
extern "C" const x32::Fn k3a_00787B00 = GAME_MEMBER(NetworkPacketStatistics_RecordSent); extern "C" void k3_00787B00(x32::Cpu& c) { k3a_00787B00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004CFE20 = GAME_STDCALL(STL_xlen_throw); extern "C" void k3_004CFE20(x32::Cpu& c) { k3a_004CFE20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006F7D40 = GAME_MEMBER(CommandList_Append); extern "C" void k3_006F7D40(x32::Cpu& c) { k3a_006F7D40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00839960 = GAME_CDECL(STL_UncheckedCopySettingsRecords30); extern "C" void k3_00839960(x32::Cpu& c) { k3a_00839960(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008F8F30 = GAME_CDECL(STL_RefPtrRange_Copy_8F8F30); extern "C" void k3_008F8F30(x32::Cpu& c) { k3a_008F8F30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008F8F90 = GAME_CDECL(STL_RefPtrRange_Copy_8F8F90); extern "C" void k3_008F8F90(x32::Cpu& c) { k3a_008F8F90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008F8FF0 = GAME_CDECL(STL_RefPtrRange_CopyBackward_8F8FF0); extern "C" void k3_008F8FF0(x32::Cpu& c) { k3a_008F8FF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008F9060 = GAME_CDECL(STL_RefPtrRange_CopyBackward_8F9060); extern "C" void k3_008F9060(x32::Cpu& c) { k3a_008F9060(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008F9300 = GAME_CDECL(STL_RefPtrRange_Fill_8F9300); extern "C" void k3_008F9300(x32::Cpu& c) { k3a_008F9300(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008F9360 = GAME_CDECL(STL_RefPtrRange_Fill_8F9360); extern "C" void k3_008F9360(x32::Cpu& c) { k3a_008F9360(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008F93C0 = GAME_CDECL(STL_RefPtrRange_Fill_8F93C0); extern "C" void k3_008F93C0(x32::Cpu& c) { k3a_008F93C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008F9420 = GAME_CDECL(STL_RefPtrRange_Copy_8F9420); extern "C" void k3_008F9420(x32::Cpu& c) { k3a_008F9420(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008F9610 = GAME_CDECL(STL_RefPtrRange_CopyBackward_8F9610); extern "C" void k3_008F9610(x32::Cpu& c) { k3a_008F9610(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008F99D0 = GAME_CDECL(function_8F99D0); extern "C" void k3_008F99D0(x32::Cpu& c) { k3a_008F99D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008F9A20 = GAME_CDECL(function_8F9A20); extern "C" void k3_008F9A20(x32::Cpu& c) { k3a_008F9A20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008F9B30 = GAME_CDECL(function_8F9B30); extern "C" void k3_008F9B30(x32::Cpu& c) { k3a_008F9B30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008F9FD0 = GAME_MEMBER(function_8F9FD0); extern "C" void k3_008F9FD0(x32::Cpu& c) { k3a_008F9FD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008FA1A0 = GAME_MEMBER(function_8FA1A0); extern "C" void k3_008FA1A0(x32::Cpu& c) { k3a_008FA1A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008FA220 = GAME_MEMBER(function_8FA220); extern "C" void k3_008FA220(x32::Cpu& c) { k3a_008FA220(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
