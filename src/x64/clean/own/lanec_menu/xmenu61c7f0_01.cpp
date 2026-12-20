// xmenu61c7f0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu61c7f0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu61c7f0 {
namespace {
// 61C7F0
void function_61C7F0(u32, u32) {

}

// 61D2D0
s32 function_61D2D0(Bad_alloc_std* self) {
    if (!self) {
        self = nullptr;
    }
    else if (0xFFFFFFFFu / addressOf(self) < 96u) {
        s32 local{};
        local = 0;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, s32(game::exe::var::rdata::rdata_E03CC0));
        return {};
    }
    return addressOf(allocate(u32(s32(addressOf(self)) * 96)));
}

// 61D330
s32 function_61D330(Bad_alloc_std* self) {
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

// 61D6A0
s32 function_61D6A0(Object_3* self) {
    const s32 value_4 = self->field_4;
    if (value_4 == 0) return value_4;
    const s32 value = self->field_8 - value_4;
    const s32 value2 = value / 28;
    return value2;
}

// 61E220
Object_4* function_61E220(s32* self, s32* to, Object_4* object, u32, u32, u32) {
    for (; self != to; ++self) {
        if (object) object->field_0 = *self;
        object = advance(object, 4);
    }
    return object;
}

// 61E880
void function_61E880(Object_5* self, s32 i, s32* to, u32, u32, u32) {
    for (; i != 0; --i) {
        if (self) self->field_0 = *to;
        self = advance(self, 4);
    }
}

// 61EBC0
Object_6* function_61EBC0(Object_6* self, s32 arg1, s32 arg2) {
    self->field_0 = 0;
    checked::checkIterator(arg2 && at<u32>(u32(arg2), 4) <= u32(arg1) && u32(arg1) <= at<u32>(u32(arg2), 8));
    self->field_0 = arg2;
    self->field_4 = arg1;
    return self;
}

// 61EC70
Object_8* function_61EC70(Object_7* self, Object_8* object, s32 arg2) {
    const s32 lowerBound = exe::STL_CaseInsensitiveStringIntMap_LowerBound(self, arg2);
    Object_9 local{};
    local.field_4 = lowerBound;
    checked::checkIterator(self != nullptr);
    const s32 value_4 = self->field_4;
    local.field_0.address = addressOf(self);
    Object_9 local2{};
    Object_9* object2{};
    if (lowerBound != value_4 && !exe::NativeString_LessCaseInsensitive(arg2, lowerBound + 12)) {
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

// 61EF40
// to polish: 3 places without a name
void function_61EF40(Object_10* object, Object_10* object2, s32 arg3) {
    if (object != object2) {
        Object_11* object3 = pointer<Object_11>(arg3 - s32(addressOf(object2)));
        for (;;) {
            auto* object4 = advance(object2, -4);
            at<s32>(object3, s32(addressOf(object4))) = at<s32>(object2, -4);
            if (object4 == object) break;
            object2 = object4;
        }
    }
}

// 61F340
Object_13* function_61F340(Object_12* self, Object_13* object, s32 arg2) {
    const s32 result = exe::function_61E650(self, arg2);
    Object_14 local{};
    local.field_4 = result;
    checked::checkIterator(self != nullptr);
    const s32 value_4 = self->field_4;
    local.field_0.address = addressOf(self);
    Object_14 local2{};
    Object_14* object2{};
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

// 61F6D0
// to polish: 3 places without a name
Object_15* STL_Copy_RewardsRecord10(u8* to, u8* to2, Object_15* object) {
    auto* string = as<String>(advance(object, 8));
    auto* string2 = as<String>(to + 8);
    for (; to != to2; to += 16) {
        object->field_0 = *to;
        at<s32>(string, -4) = at<s32>(string2, -4);
        string->assign(*string2);
        object = advance(object, 16);
        string += 2;
        string2 += 2;
    }
    return object;
}

// 61F8A0
// to polish: 5 places without a name
u8* STL_CopyBackward_RewardsRecord10(Object_17* object, Object_17* object2, u8* to) {
    if (object != object2) {
        auto* string = as<String>(to + 8);
        auto* string2 = as<String>(advance(object2, 8));
        for (;;) {
            auto* object3 = advance(object2, -16);
            to += -16;
            string2 += -2;
            string += -2;
            *to = at<u8>(object2, -16);
            at<s32>(string, -4) = at<s32>(string2, -4);
            string->assign(*string2);
            if (object3 == object) break;
            object2 = object3;
        }
    }
    return to;
}

// 61F920
void STL_PushHeap_RewardsScoreRow(Object_18* self, s32 extra, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, s32 arg12, s32 arg13, s32 arg14, s32 arg15, s32 arg16, s32 arg17, s32 arg18, s32 arg19, s32 arg20, s32 arg21, s32 arg22, s32 arg23, s32 arg24, s32 arg25) {
    RewardsScoreRow& rewardsScoreRow = argumentObject<RewardsScoreRow>(2);
    const s32 value = extra - 1;
    s32 value2 = value - (value >> 31) >> 1;
    if (arg1 < extra) {
        for (;;) {
            const s32 value3 = value2 * 96;
            auto* rewardsScoreRow2 = as<RewardsScoreRow>(&self->items_0[value3]);
            if (at<s32>(self, value3 + 80) <= rewardsScoreRow.score) break;
            exe::RewardsScoreRow_Assign(self + extra, rewardsScoreRow2);
            const s32 value4 = value2 - 1;
            const s32 value5 = value4 - (value4 >> 31) >> 1;
            if (arg1 >= value2) {
                exe::RewardsScoreRow_Assign(self + value2, &rewardsScoreRow);
                exe::RewardsScoreRow_DestroyStrings(&rewardsScoreRow);
                return;
            }
            extra = value2;
            value2 = value5;
        }
    }
    value2 = extra;
    exe::RewardsScoreRow_Assign(self + value2, &rewardsScoreRow);
    exe::RewardsScoreRow_DestroyStrings(&rewardsScoreRow);
}

// 622990
s32 STL_Copy_RewardsScoreRow(RewardsScoreRow* rewardsScoreRow, RewardsScoreRow* rewardsScoreRow2, s32 arg3) {
    const s32 value = s32(addressOf(rewardsScoreRow2) - addressOf(rewardsScoreRow)) / 96;
    const s32 value2 = value * 96 + arg3;
    const s32 value3 = arg3 - s32(addressOf(rewardsScoreRow));
    for (; rewardsScoreRow != rewardsScoreRow2; rewardsScoreRow = advance(rewardsScoreRow, 96)) {
        exe::RewardsScoreRow_Assign(advance(rewardsScoreRow, value3), rewardsScoreRow);
    }
    return value2;
}

// 622A10
// to polish: 2 places without a name
void STL_Fill_RewardsRecord10(u8* to, u8* to2, Object_20* object) {
    auto* string = as<String>(advance(object, 8));
    auto* string2 = as<String>(to + 8);
    for (; to != to2; to += 16) {
        *to = object->field_0;
        at<s32>(string2, -4) = object->field_4;
        string2->assign(*string);
        string2 += 2;
    }
}

// 622AA0
s32 STL_CopyBackward_RewardsScoreRow(RewardsScoreRow* rewardsScoreRow, RewardsScoreRow* rewardsScoreRow2, s32 arg3) {
    const s32 value = s32(addressOf(rewardsScoreRow2) - addressOf(rewardsScoreRow)) / 96;
    const s32 value2 = arg3 - value * 96;
    if (rewardsScoreRow != rewardsScoreRow2) {
        const s32 value3 = arg3 - s32(addressOf(rewardsScoreRow2));
        do {
            rewardsScoreRow2 = advance(rewardsScoreRow2, -96);
            exe::RewardsScoreRow_Assign(advance(rewardsScoreRow2, value3), rewardsScoreRow2);
        } while (rewardsScoreRow2 != rewardsScoreRow);
    }
    return value2;
}

// 622BF0
void STL_PopHeapStep_RewardsScoreRow(RewardsScoreRow* self, RewardsScoreRow* rewardsScoreRow) {
    RewardsScoreRow rewardsScoreRow2{};
    exe::RewardsScoreRow_CopyConstruct(&rewardsScoreRow2, self);
    exe::RewardsScoreRow_Assign(self, rewardsScoreRow);
    exe::RewardsScoreRow_Assign(rewardsScoreRow, &rewardsScoreRow2);
    exe::RewardsScoreRow_DestroyStrings(&rewardsScoreRow2);
}

// 622C60
// to polish: 3 places without a name
void STL_AdjustHeap_RewardsScoreRow(Object_21* self, s32 extra, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, s32 arg12, s32 arg13, s32 arg14, s32 arg15, s32 arg16, s32 arg17, s32 arg18, s32 arg19, s32 arg20, s32 arg21, s32 arg22, s32 arg23, s32 arg24, s32 arg25) {
    RewardsScoreRow& rewardsScoreRow2 = argumentObject<RewardsScoreRow>(2);
    s32 value = extra * 2 + 2;
    bool yes = value != arg1;
    s32 value2{};
    if (value >= arg1) {
        value2 = extra;
    }
    else {
        s32 value3 = extra;
        for (;;) {
            const s32 value4 = value * 96;
            if (at<s32>(self, value4 + 80) <= at<s32>(self, value4 + -16)) {
                value2 = value;
            }
            else {
                value2 = value - 1;
            }
            exe::RewardsScoreRow_Assign(self + value3, self + value2);
            value = value2 * 2 + 2;
            yes = value != arg1;
            if (value >= arg1) break;
            value3 = value2;
        }
    }
    if (!yes) {
        exe::RewardsScoreRow_Assign(self + value2, advance(self, arg1 * 96 + -96));
        value2 = arg1 - 1;
    }
    OnGameStack<RewardsScoreRow, 96> rewardsScoreRow_;
    RewardsScoreRow& rewardsScoreRow = *rewardsScoreRow_.get();
    exe::RewardsScoreRow_CopyConstruct(&rewardsScoreRow, &rewardsScoreRow2);
    exe::STL_PushHeap_RewardsScoreRow_placed(self, value2, extra, &rewardsScoreRow);
    exe::RewardsScoreRow_DestroyStrings(&rewardsScoreRow2);
}

// 622D70
void STL_PopHeap_RewardsScoreRow(RewardsScoreRow* self, s32 extra, RewardsScoreRow* rewardsScoreRow, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, s32 arg12, s32 arg13, s32 arg14, s32 arg15, s32 arg16, s32 arg17, s32 arg18, s32 arg19, s32 arg20, s32 arg21, s32 arg22, s32 arg23, s32 arg24, s32 arg25, s32 arg26) {
    RewardsScoreRow& rewardsScoreRow3 = argumentObject<RewardsScoreRow>(2);
    exe::RewardsScoreRow_Assign(rewardsScoreRow, self);
    OnGameStack<RewardsScoreRow, 96> rewardsScoreRow2_;
    RewardsScoreRow& rewardsScoreRow2 = *rewardsScoreRow2_.get();
    exe::RewardsScoreRow_CopyConstruct(&rewardsScoreRow2, &rewardsScoreRow3);
    const s32 value = (extra - s32(addressOf(self))) / 96;
    const s32 value2 = value;
    exe::STL_AdjustHeap_RewardsScoreRow_placed(self, 0, value2, &rewardsScoreRow2);
    exe::RewardsScoreRow_DestroyStrings(&rewardsScoreRow3);
}

// 622F50
void function_622F50(Object_22* self) {
    const s32 value_8 = self->field_8;
    checked::checkIteratorRange(self->field_4, value_8);
    const s32 value_4 = self->field_4;
    checked::checkIteratorRange(value_4, self->field_8);
    u32 local[2]{};
    exe::function_6226F0(self, local, self, value_4, self, value_8);
}

// 623050
s32 STL_Copy_Record1C(s32 i, s32 arg2, s32 arg3) {
    const s32 value = arg2 - i;
    const s32 value2 = value / 28;
    const s32 value3 = arg3 + value2 * 28;
    const s32 value4 = arg3 - i;
    for (; i != arg2; i += 28) exe::ProfileBonusRecord_Assign(value4 + i, i);
    return value3;
}

// 6233B0
void STL_MakeHeap_RewardsScoreRow(s32 value, s32 extra, u32, u32) {
    const s32 value2 = (extra - value) / 96;
    const s32 value3 = value2;
    s32 value4 = value3 - (value3 >> 31) >> 1;
    RewardsScoreRow* rewardsScoreRow2 = pointer<RewardsScoreRow>(value4 * 96 + value);
    OnGameStack<RewardsScoreRow, 96> rewardsScoreRow_;
    RewardsScoreRow& rewardsScoreRow = *rewardsScoreRow_.get();
    while (value4 > 0) {
        rewardsScoreRow2 = advance(rewardsScoreRow2, -96);
        --value4;
        exe::RewardsScoreRow_CopyConstruct(&rewardsScoreRow, rewardsScoreRow2);
        exe::STL_AdjustHeap_RewardsScoreRow_placed(value, value4, value3, &rewardsScoreRow);
    }
}

// 623410
// to polish: 3 places without a name
void STL_InsertionSort_RewardsScoreRow(RewardsScoreRow* self, RewardsScoreRow* rewardsScoreRow, u32) {
    if (self != rewardsScoreRow) {
        RewardsScoreRow rewardsScoreRow2{};
        RewardsScoreRow* rewardsScoreRow3{};
        for (auto* rewardsScoreRow4 = as<RewardsScoreRow>(&self->field_60); rewardsScoreRow4 != rewardsScoreRow; rewardsScoreRow4 = advance(rewardsScoreRow4, 96)) {
            exe::RewardsScoreRow_CopyConstruct(&rewardsScoreRow2, rewardsScoreRow4);
            const s32 score = rewardsScoreRow2.score;
            if (score <= self->score) {
                auto* rewardsScoreRow5 = advance(rewardsScoreRow4, -96);
                if (score <= at<s32>(rewardsScoreRow4, -16)) {
                    rewardsScoreRow5 = rewardsScoreRow4;
                }
                else {
                    auto* rewardsScoreRow6 = rewardsScoreRow4;
                    for (;;) {
                        exe::RewardsScoreRow_Assign(rewardsScoreRow6, rewardsScoreRow5);
                        rewardsScoreRow3 = advance(rewardsScoreRow5, -96);
                        if (rewardsScoreRow2.score <= rewardsScoreRow3->score) break;
                        rewardsScoreRow6 = rewardsScoreRow5;
                        rewardsScoreRow5 = rewardsScoreRow3;
                    }
                }
                exe::RewardsScoreRow_Assign(rewardsScoreRow5, &rewardsScoreRow2);
            }
            else {
                exe::STL_CopyBackward_RewardsScoreRow(self, rewardsScoreRow4, &rewardsScoreRow4->field_60);
                exe::RewardsScoreRow_Assign(self, &rewardsScoreRow2);
            }
            exe::RewardsScoreRow_DestroyStrings(&rewardsScoreRow2);
        }
    }
}

// 6235D0
Object_24* STL_UninitCopy_RewardsRecord10(Object_23* self, Object_23* object, Object_24* object2, u32, u32, u32) {
    for (;;) {
        if (self == object) return object2;
        if (object2) {
            object2->field_0 = self->field_0;
            auto* string = &object2->field_8;
            auto* string2 = &self->field_8;
            object2->field_4 = self->field_4;
            string->length = 0;
            string->characters.address = 0;
            string->assign(*string2);
        }
        object2 = advance(object2, 16);
        self = advance(self, 16);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::function_61C7F0), "lanec_menu", "function_61C7F0", GAME_STDCALL(function_61C7F0)},
    {EXE_ROW(fn::menu::fn_61D2D0), "lanec_menu", "function_61D2D0", GAME_MEMBER(function_61D2D0)},
    {EXE_ROW(fn::menu::fn_61D330), "lanec_menu", "function_61D330", GAME_MEMBER(function_61D330)},
    {EXE_ROW(fn::save::fn_61D6A0), "lanec_menu", "function_61D6A0", GAME_MEMBER(function_61D6A0)},
    {EXE_ROW(fn::mission::fn_61E220), "lanec_menu", "function_61E220", GAME_REGISTERS(function_61E220)},
    {EXE_ROW(fn::menu::function_61E880), "lanec_menu", "function_61E880", GAME_REGISTERS(function_61E880)},
    {EXE_ROW(fn::menu::fn_61EBC0), "lanec_menu", "function_61EBC0", GAME_MEMBER(function_61EBC0)},
    {EXE_ROW(fn::menu::fn_61EC70), "lanec_menu", "function_61EC70", GAME_MEMBER(function_61EC70)},
    {EXE_ROW(fn::mission::fn_61EF40), "lanec_menu", "function_61EF40", GAME_CDECL(function_61EF40)},
    {EXE_ROW(fn::menu::fn_61F340), "lanec_menu", "function_61F340", GAME_MEMBER(function_61F340)},
    {EXE_ROW(fn::other::STL_Copy_RewardsRecord10_0061F6D0), "lanec_menu", "STL_Copy_RewardsRecord10", GAME_CDECL(STL_Copy_RewardsRecord10)},
    {EXE_ROW(fn::other::STL_CopyBackward_RewardsRecord10_0061F8A0), "lanec_menu", "STL_CopyBackward_RewardsRecord10", GAME_CDECL(STL_CopyBackward_RewardsRecord10)},
    {EXE_ROW(fn::other::STL_PushHeap_RewardsScoreRow_0061F920), "lanec_menu", "STL_PushHeap_RewardsScoreRow", GAME_REGISTERS(STL_PushHeap_RewardsScoreRow)},
    {EXE_ROW(fn::other::STL_Copy_RewardsScoreRow_00622990), "lanec_menu", "STL_Copy_RewardsScoreRow", GAME_CDECL(STL_Copy_RewardsScoreRow)},
    {EXE_ROW(fn::other::STL_Fill_RewardsRecord10_00622A10), "lanec_menu", "STL_Fill_RewardsRecord10", GAME_CDECL(STL_Fill_RewardsRecord10)},
    {EXE_ROW(fn::other::STL_CopyBackward_RewardsScoreRow_00622AA0), "lanec_menu", "STL_CopyBackward_RewardsScoreRow", GAME_CDECL(STL_CopyBackward_RewardsScoreRow)},
    {EXE_ROW(fn::other::STL_PopHeapStep_RewardsScoreRow_00622BF0), "lanec_menu", "STL_PopHeapStep_RewardsScoreRow", GAME_REGISTERS(STL_PopHeapStep_RewardsScoreRow)},
    {EXE_ROW(fn::other::STL_AdjustHeap_RewardsScoreRow_00622C60), "lanec_menu", "STL_AdjustHeap_RewardsScoreRow", GAME_REGISTERS(STL_AdjustHeap_RewardsScoreRow)},
    {EXE_ROW(fn::other::STL_PopHeap_RewardsScoreRow_00622D70), "lanec_menu", "STL_PopHeap_RewardsScoreRow", GAME_REGISTERS(STL_PopHeap_RewardsScoreRow)},
    {EXE_ROW(fn::mission::fn_622F50), "lanec_menu", "function_622F50", GAME_MEMBER(function_622F50)},
    {EXE_ROW(fn::other::STL_Copy_Record1C_00623050), "lanec_menu", "STL_Copy_Record1C", GAME_CDECL(STL_Copy_Record1C)},
    {EXE_ROW(fn::other::STL_MakeHeap_RewardsScoreRow_006233B0), "lanec_menu", "STL_MakeHeap_RewardsScoreRow", GAME_REGISTERS(STL_MakeHeap_RewardsScoreRow)},
    {EXE_ROW(fn::other::STL_InsertionSort_RewardsScoreRow_00623410), "lanec_menu", "STL_InsertionSort_RewardsScoreRow", GAME_REGISTERS(STL_InsertionSort_RewardsScoreRow)},
    {EXE_ROW(fn::app::STL_UninitCopy_RewardsRecord10_006235D0), "lanec_menu", "STL_UninitCopy_RewardsRecord10", GAME_REGISTERS(STL_UninitCopy_RewardsRecord10)},
};
extern "C" const x32::Fn k3a_0061D2D0 = GAME_MEMBER(function_61D2D0); extern "C" void k3_0061D2D0(x32::Cpu& c) { k3a_0061D2D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0061D330 = GAME_MEMBER(function_61D330); extern "C" void k3_0061D330(x32::Cpu& c) { k3a_0061D330(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0061D6A0 = GAME_MEMBER(function_61D6A0); extern "C" void k3_0061D6A0(x32::Cpu& c) { k3a_0061D6A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0061E220 = GAME_REGISTERS(function_61E220); extern "C" void k3_0061E220(x32::Cpu& c) { k3a_0061E220(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0061EBC0 = GAME_MEMBER(function_61EBC0); extern "C" void k3_0061EBC0(x32::Cpu& c) { k3a_0061EBC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0061EC70 = GAME_MEMBER(function_61EC70); extern "C" void k3_0061EC70(x32::Cpu& c) { k3a_0061EC70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0061EF40 = GAME_CDECL(function_61EF40); extern "C" void k3_0061EF40(x32::Cpu& c) { k3a_0061EF40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0061F340 = GAME_MEMBER(function_61F340); extern "C" void k3_0061F340(x32::Cpu& c) { k3a_0061F340(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0061F6D0 = GAME_CDECL(STL_Copy_RewardsRecord10); extern "C" void k3_0061F6D0(x32::Cpu& c) { k3a_0061F6D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0061F8A0 = GAME_CDECL(STL_CopyBackward_RewardsRecord10); extern "C" void k3_0061F8A0(x32::Cpu& c) { k3a_0061F8A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00622990 = GAME_CDECL(STL_Copy_RewardsScoreRow); extern "C" void k3_00622990(x32::Cpu& c) { k3a_00622990(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00622A10 = GAME_CDECL(STL_Fill_RewardsRecord10); extern "C" void k3_00622A10(x32::Cpu& c) { k3a_00622A10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00622AA0 = GAME_CDECL(STL_CopyBackward_RewardsScoreRow); extern "C" void k3_00622AA0(x32::Cpu& c) { k3a_00622AA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00622BF0 = GAME_REGISTERS(STL_PopHeapStep_RewardsScoreRow); extern "C" void k3_00622BF0(x32::Cpu& c) { k3a_00622BF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00622F50 = GAME_MEMBER(function_622F50); extern "C" void k3_00622F50(x32::Cpu& c) { k3a_00622F50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00623050 = GAME_CDECL(STL_Copy_Record1C); extern "C" void k3_00623050(x32::Cpu& c) { k3a_00623050(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006233B0 = GAME_REGISTERS(STL_MakeHeap_RewardsScoreRow); extern "C" void k3_006233B0(x32::Cpu& c) { k3a_006233B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00623410 = GAME_REGISTERS(STL_InsertionSort_RewardsScoreRow); extern "C" void k3_00623410(x32::Cpu& c) { k3a_00623410(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
