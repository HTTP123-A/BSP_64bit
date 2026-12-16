// xmenu624550_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu624550_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmenu624550 {
namespace {
// 624550
// to polish: 5 places without a name
void STL_Median_RewardsScoreRow(Object_1* self, Object_3* object, Object_4* object2) {
    const s32 value = s32(addressOf(object2) - addressOf(self)) / 96;
    const s32 value2 = value;
    if (value2 <= 40) {
        if (object->field_50 > self->field_50) exe::STL_PopHeapStep_RewardsScoreRow(object, self);
        if (object2->field_50 > object->field_50) exe::STL_PopHeapStep_RewardsScoreRow(object2, object);
        if (object->field_50 > self->field_50) exe::STL_PopHeapStep_RewardsScoreRow(object, self);
    }
    else {
        const s32 value3 = value2 + 1;
        const s32 value4 = value3 + s32((value3 >> 31) & 7) >> 3;
        const s32 value5 = value4 * 96;
        auto* object3 = as<Object_2>(advance(self, value5));
        const s32 value6 = value4 * 192;
        if (object3->field_50 > self->field_50) exe::STL_PopHeapStep_RewardsScoreRow(object3, self);
        auto* object4 = as<Object_2>(advance(self, value6));
        if (at<s32>(self, value6 + 80) > object3->field_50) exe::STL_PopHeapStep_RewardsScoreRow(object4, object3);
        if (object3->field_50 > self->field_50) exe::STL_PopHeapStep_RewardsScoreRow(object3, self);
        Object_5* object5 = pointer<Object_5>(s32(addressOf(object)) - value5);
        if (object->field_50 > object5->field_50) exe::STL_PopHeapStep_RewardsScoreRow(object, object5);
        void* p = as<void>(advance(object, value5));
        if (at<s32>(object, value5 + 80) > object->field_50) exe::STL_PopHeapStep_RewardsScoreRow(p, object);
        if (object->field_50 > object5->field_50) exe::STL_PopHeapStep_RewardsScoreRow(object, object5);
        Object_6* object6 = pointer<Object_6>(s32(addressOf(object2)) - value5);
        Object_7* object7 = pointer<Object_7>(s32(addressOf(object2)) - value6);
        if (object6->field_50 > object7->field_50) exe::STL_PopHeapStep_RewardsScoreRow(object6, object7);
        if (object2->field_50 > object6->field_50) exe::STL_PopHeapStep_RewardsScoreRow(object2, object6);
        if (object6->field_50 > object7->field_50) exe::STL_PopHeapStep_RewardsScoreRow(object6, object7);
        if (object->field_50 > object3->field_50) exe::STL_PopHeapStep_RewardsScoreRow(object, object3);
        if (object6->field_50 > object->field_50) exe::STL_PopHeapStep_RewardsScoreRow(object6, object);
        if (object->field_50 > object3->field_50) exe::STL_PopHeapStep_RewardsScoreRow(object, object3);
    }
}

// 624870
void STL_Vector_InsertN_624870(Object_8* self, u32, s32 arg2, u32 arg3, Object_9* object) {
    Object_10 local{};
    local.field_0.address = addressOf(object);
    local.field_0.address = local.field_0->field_0.address;
    const s32 value_4 = self->field_4;
    const u32 value = value_4 != 0 ? u32(self->field_C - value_4 >> 2) : 0u;
    if (arg3 == 0u) return;
    const s32 value2 = value_4 != 0 ? self->field_8 - value_4 >> 2 : 0;
    if (u32(s32(maxItems(4)) - value2) < arg3) exe::function_623F30();
    const s32 value3 = value_4 != 0 ? self->field_8 - value_4 >> 2 : 0;
    if (value >= u32(value3 + s32(arg3))) {
        const s32 value_8 = self->field_8;
        if (u32(value_8 - arg2 >> 2) >= arg3) {
            const s32 value4 = arg3 * 4;
            const s32 value5 = value_8 - value4;
            self->field_8 = exe::function_6228D0(self, value5, value_8, value_8);
            exe::function_61EF40(arg2, value5, value_8);
            exe::function_61E840(arg2, value4 + arg2, &local);
            return;
        }
        const s32 value6 = arg3 * 4;
        exe::function_6228D0(self, arg2, value_8, value6 + arg2);
        const s32 value_82 = self->field_8;
        exe::function_61F3B0(self, value_82, s32(arg3) - (value_82 - arg2 >> 2), &local);
        self->field_8 += value6;
        exe::function_61E840(arg2, self->field_8 - value6, &local);
        return;
    }
    const s32 value7 = value >> 1;
    auto* bad_alloc_std = u32(s32(maxItems(4)) - value7) >= value ? pointer<Bad_alloc_std>(s32(value) + value7) : nullptr;
    const s32 value8 = value_4 != 0 ? self->field_8 - value_4 >> 2 : 0;
    if (addressOf(bad_alloc_std) < u32(value8 + s32(arg3))) {
        const s32 value9 = value_4 != 0 ? self->field_8 - value_4 >> 2 : 0;
        bad_alloc_std = pointer<Bad_alloc_std>(value9 + s32(arg3));
    }
    const s32 result = exe::function_61D270(bad_alloc_std);
    const s32 result2 = exe::function_61F3B0(self, exe::function_61E220(self->field_4, arg2, result, self, arg3, 0), arg3, &local);
    const s32 value_83 = self->field_8;
    part<u8>(local.field_0, 0) = 0;
    exe::function_61E220(arg2, value_83, result2, self, arg3, local.field_0);
    const s32 value_42 = self->field_4;
    const s32 value10 = value_42 != 0 ? self->field_8 - value_42 >> 2 : 0;
    const s32 value11 = s32(arg3) + value10;
    if (value_42 != 0) exe::free(value_42);
    self->field_C = result + s32(addressOf(bad_alloc_std)) * 4;
    self->field_8 = result + value11 * 4;
    self->field_4 = result;
}

// 624E40
// to polish: 4 places without a name
void STL_UnguardedPartition_RewardsScoreRow(Object_12* self, RewardsScoreRow* rewardsScoreRow, RewardsScoreRow* rewardsScoreRow2) {
    const s32 value = s32(addressOf(rewardsScoreRow2) - addressOf(rewardsScoreRow)) / 96;
    const s32 value2 = value;
    auto* rewardsScoreRow5 = advance(rewardsScoreRow, (value2 - (value2 >> 31) >> 1) * 96);
    exe::STL_Median_RewardsScoreRow(rewardsScoreRow, rewardsScoreRow5, advance(rewardsScoreRow2, -96));
    auto* rewardsScoreRow6 = as<RewardsScoreRow>(&rewardsScoreRow5->field_60);
    for (; rewardsScoreRow < rewardsScoreRow5; rewardsScoreRow5 = advance(rewardsScoreRow5, -96)) {
        const s32 score = rewardsScoreRow5->score;
        const s32 value3 = at<s32>(rewardsScoreRow5, -16);
        if (score < value3 || score > value3) break;
    }
    if (rewardsScoreRow6 < rewardsScoreRow2) {
        const s32 score2 = rewardsScoreRow5->score;
        do {
            const s32 score3 = rewardsScoreRow6->score;
            if (score2 < score3 || score2 > score3) break;
            rewardsScoreRow6 = advance(rewardsScoreRow6, 96);
        } while (rewardsScoreRow6 < rewardsScoreRow2);
    }
    auto* rewardsScoreRow7 = rewardsScoreRow6;
    auto* rewardsScoreRow8 = rewardsScoreRow5;
    RewardsScoreRow rewardsScoreRow3{};
    RewardsScoreRow rewardsScoreRow4{};
    s32 score4{};
    s32 score5{};
    RewardsScoreRow* rewardsScoreRow9{};
    s32 score6{};
    s32 score7{};
    for (;;) {
        for (; rewardsScoreRow6 < rewardsScoreRow2; rewardsScoreRow6 = advance(rewardsScoreRow6, 96)) {
            score6 = rewardsScoreRow6->score;
            score4 = rewardsScoreRow5->score;
            if (score6 >= score4) {
                if (score6 > score4) break;
                rewardsScoreRow9 = as<RewardsScoreRow>(&rewardsScoreRow7->field_60);
                exe::RewardsScoreRow_CopyConstruct(&rewardsScoreRow3, rewardsScoreRow7);
                exe::RewardsScoreRow_Assign(rewardsScoreRow7, rewardsScoreRow6);
                exe::RewardsScoreRow_Assign(rewardsScoreRow6, &rewardsScoreRow3);
                exe::RewardsScoreRow_DestroyStrings(&rewardsScoreRow3);
                rewardsScoreRow7 = rewardsScoreRow9;
            }
        }
        bool yes = rewardsScoreRow8 != rewardsScoreRow;
        if (rewardsScoreRow8 > rewardsScoreRow) {
            auto* rewardsScoreRow10 = advance(rewardsScoreRow8, -96);
            do {
                score5 = rewardsScoreRow5->score;
                score7 = rewardsScoreRow10->score;
                if (score5 >= score7) {
                    if (score5 > score7) break;
                    rewardsScoreRow5 = advance(rewardsScoreRow5, -96);
                    exe::RewardsScoreRow_CopyConstruct(&rewardsScoreRow3, rewardsScoreRow5);
                    exe::RewardsScoreRow_Assign(rewardsScoreRow5, rewardsScoreRow10);
                    exe::RewardsScoreRow_Assign(rewardsScoreRow10, &rewardsScoreRow3);
                    exe::RewardsScoreRow_DestroyStrings(&rewardsScoreRow3);
                }
                rewardsScoreRow8 = advance(rewardsScoreRow8, -96);
                rewardsScoreRow10 = advance(rewardsScoreRow10, -96);
            } while (rewardsScoreRow < rewardsScoreRow8);
            yes = rewardsScoreRow8 != rewardsScoreRow;
        }
        if (yes) {
            rewardsScoreRow8 = advance(rewardsScoreRow8, -96);
            if (rewardsScoreRow6 == rewardsScoreRow2) {
                rewardsScoreRow5 = advance(rewardsScoreRow5, -96);
                if (rewardsScoreRow8 != rewardsScoreRow5) {
                    exe::RewardsScoreRow_CopyConstruct(&rewardsScoreRow3, rewardsScoreRow8);
                    exe::RewardsScoreRow_Assign(rewardsScoreRow8, rewardsScoreRow5);
                    exe::RewardsScoreRow_Assign(rewardsScoreRow5, &rewardsScoreRow3);
                    exe::RewardsScoreRow_DestroyStrings(&rewardsScoreRow3);
                }
                rewardsScoreRow7 = advance(rewardsScoreRow7, -96);
                exe::RewardsScoreRow_CopyConstruct(&rewardsScoreRow3, rewardsScoreRow5);
                exe::RewardsScoreRow_Assign(rewardsScoreRow5, rewardsScoreRow7);
                exe::RewardsScoreRow_Assign(rewardsScoreRow7, &rewardsScoreRow3);
                exe::RewardsScoreRow_DestroyStrings(&rewardsScoreRow3);
            }
            else {
                exe::RewardsScoreRow_CopyConstruct(&rewardsScoreRow4, rewardsScoreRow6);
                exe::RewardsScoreRow_Assign(rewardsScoreRow6, rewardsScoreRow8);
                exe::RewardsScoreRow_Assign(rewardsScoreRow8, &rewardsScoreRow4);
                exe::RewardsScoreRow_DestroyStrings(&rewardsScoreRow4);
                rewardsScoreRow6 = advance(rewardsScoreRow6, 96);
            }
        }
        else {
            if (rewardsScoreRow6 == rewardsScoreRow2) {
                self->rewardsScoreRow_0.address = addressOf(rewardsScoreRow5);
                self->rewardsScoreRow_4.address = addressOf(rewardsScoreRow7);
                return;
            }
            if (rewardsScoreRow7 != rewardsScoreRow6) {
                exe::RewardsScoreRow_CopyConstruct(&rewardsScoreRow3, rewardsScoreRow5);
                exe::RewardsScoreRow_Assign(rewardsScoreRow5, rewardsScoreRow7);
                exe::RewardsScoreRow_Assign(rewardsScoreRow7, &rewardsScoreRow3);
                exe::RewardsScoreRow_DestroyStrings(&rewardsScoreRow3);
            }
            rewardsScoreRow7 = advance(rewardsScoreRow7, 96);
            auto* rewardsScoreRow11 = as<RewardsScoreRow>(&rewardsScoreRow5->field_60);
            auto* rewardsScoreRow12 = as<RewardsScoreRow>(&rewardsScoreRow6->field_60);
            exe::RewardsScoreRow_CopyConstruct(&rewardsScoreRow3, rewardsScoreRow5);
            exe::RewardsScoreRow_Assign(rewardsScoreRow5, rewardsScoreRow6);
            exe::RewardsScoreRow_Assign(rewardsScoreRow6, &rewardsScoreRow3);
            exe::RewardsScoreRow_DestroyStrings(&rewardsScoreRow3);
            rewardsScoreRow6 = rewardsScoreRow12;
            rewardsScoreRow5 = rewardsScoreRow11;
        }
    }
}

// 6251E0
void STL_SortHeap_RewardsScoreRow(s32 value, s32 extra) {
    const s32 value2 = (extra - value) / 96;
    if (value2 > 1) {
        RewardsScoreRow* rewardsScoreRow2 = pointer<RewardsScoreRow>(extra - 96);
        const s32 value3 = 96 - value;
        OnGameStack<RewardsScoreRow, 100> rewardsScoreRow_;
        RewardsScoreRow& rewardsScoreRow = *rewardsScoreRow_.get();
        s32 value4{};
        do {
            rewardsScoreRow.field_60 = 0;
            exe::RewardsScoreRow_CopyConstruct(&rewardsScoreRow, rewardsScoreRow2);
            exe::STL_PopHeap_RewardsScoreRow_placed(value, rewardsScoreRow2, rewardsScoreRow2, &rewardsScoreRow);
            rewardsScoreRow2 = advance(rewardsScoreRow2, -96);
            value4 = s32(addressOf(advance(rewardsScoreRow2, value3))) / 96;
        } while (value4 > 1);
    }
}

// 6257A0
void STL_DestroyRange_ProfileBonusRecord(ProfileBonusRecord* profileBonusRecord, ProfileBonusRecord* profileBonusRecord2) {
    for (; profileBonusRecord != profileBonusRecord2; profileBonusRecord += 7) {
        exe::ProfileBonusRecord_DestroyStrings(profileBonusRecord);
    }
}

// 6258A0
Object_16* STL_Vector_Erase(Object_15* self, Object_16* object, s32 arg2, s32 arg3) {
    exe::STL_Copy_RewardsRecord10(arg3 + 16, self->field_8, arg3);
    const s32 value_8 = self->field_8;
    exe::function_6243C0(value_8 - 16, value_8, self, object);
    self->field_8 -= 16;
    object->field_4 = arg3;
    object->field_0 = arg2;
    return object;
}

// 625D10
void STL_RewardsScoreRows_Sort(s32 value, s32 extra, s32 arg1) {
    const s32 value2 = (extra - value) / 96;
    s32 value3 = value2;
    Object_17 local{};
    if (value3 <= 32) {
        if (value3 <= 1) return;
    }
    else {
        bool leave = false;
        do {
            if (arg1 <= 0) {
                leave = true;
                break;
            }
            exe::STL_UnguardedPartition_RewardsScoreRow(&local, value, extra);
            const s32 value_4 = local.field_4;
            const s32 value4 = arg1 - (arg1 >> 31) >> 1;
            arg1 = value4 + (value4 - (value4 >> 31) >> 1);
            const s32 value5 = (extra - value_4) / 96;
            const s32 value6 = (local.field_0 - value) / 96;
            if (value6 >= value5) {
                exe::STL_RewardsScoreRows_Sort(value_4, extra, arg1);
                extra = local.field_0;
            }
            else {
                exe::STL_RewardsScoreRows_Sort(value, local.field_0, arg1);
                value = value_4;
            }
            const s32 value7 = (extra - value) / 96;
            value3 = value7;
        } while (value3 > 32);
        if (!leave) {
            if (value3 <= 1) return;
        }
        else {
            if (value3 > 32) {
                const s32 value8 = (extra - value) / 96;
                if (value8 > 1) exe::STL_MakeHeap_RewardsScoreRow(value, extra, 0, 0);
                exe::STL_SortHeap_RewardsScoreRow(value, extra);
                return;
            }
            if (value3 <= 1) return;
        }
    }
    exe::STL_InsertionSort_RewardsScoreRow(value, extra, 0);
}

// 626040
void STL_Vector_InsertN_626040(Object_18* self, u32, s32 arg2, u32 arg3, RewardsScoreRow* rewardsScoreRow) {
    struct { RewardsScoreRow part; u8 rest[4]; } rewardsScoreRow2_{};
    RewardsScoreRow& rewardsScoreRow2 = rewardsScoreRow2_.part;
    rewardsScoreRow2.field_64.address = addressOf(self);
    exe::RewardsScoreRow_CopyConstruct(&rewardsScoreRow2, rewardsScoreRow);
    const s32 value_4 = self->field_4;
    u32 value{};
    if (value_4 == 0) {
        value = 0u;
    }
    else {
        const u32 value2 = (self->field_C - value_4) / 96;
        value = value2;
    }
    if (arg3 != 0u) {
        s32 value3{};
        if (value_4 == 0) {
            value3 = 0;
        }
        else {
            const s32 value4 = (self->field_8 - value_4) / 96;
            value3 = value4;
        }
        if (u32(s32(maxItems(96)) - value3) < arg3) exe::function_623FA0();
        s32 value5{};
        if (value_4 == 0) {
            value5 = 0;
        }
        else {
            const s32 value6 = (self->field_8 - value_4) / 96;
            value5 = value6;
        }
        if (value >= u32(value5 + s32(arg3))) {
            const s32 value_8 = self->field_8;
            const u32 value7 = (value_8 - arg2) / 96;
            if (value7 >= arg3) {
                const s32 value8 = arg3 * 96;
                const s32 value9 = value_8 - value8;
                self->field_8 = exe::function_625CB0(self, value9, value_8, value_8);
                exe::function_6242A0(arg2, value9, value_8);
                exe::function_623130(arg2, value8 + arg2, &rewardsScoreRow2);
            }
            else {
                const s32 value10 = arg3 * 96;
                exe::function_625CB0(self, arg2, value_8, value10 + arg2);
                const s32 value_82 = self->field_8;
                const s32 value11 = (value_82 - arg2) / 96;
                exe::function_625340(self, value_82, s32(arg3) - value11, &rewardsScoreRow2);
                self->field_8 += value10;
                exe::function_623130(arg2, self->field_8 - value10, &rewardsScoreRow2);
            }
        }
        else {
            const s32 value12 = value >> 1;
            auto* bad_alloc_std = u32(s32(maxItems(96)) - value12) >= value ? pointer<Bad_alloc_std>(s32(value) + value12) : nullptr;
            s32 value13{};
            if (value_4 == 0) {
                value13 = 0;
            }
            else {
                const s32 value14 = (self->field_8 - value_4) / 96;
                value13 = value14;
            }
            if (addressOf(bad_alloc_std) < u32(value13 + s32(arg3))) {
                bad_alloc_std = pointer<Bad_alloc_std>(exe::function_61C8E0(self) + s32(arg3));
            }
            const s32 result = exe::function_61D2D0(bad_alloc_std);
            const s32 value_42 = self->field_4;
            part<u8>(rewardsScoreRow2.field_60, 0) = 0;
            const s32 result2 = exe::function_625340(self, exe::function_623540(value_42, arg2, result, self, result, rewardsScoreRow2.field_60), arg3, &rewardsScoreRow2);
            const s32 value_83 = self->field_8;
            part<u8>(rewardsScoreRow2.field_60, 0) = 0;
            exe::function_623540(arg2, value_83, result2, self, result2, rewardsScoreRow2.field_60);
            const s32 value_43 = self->field_4;
            s32 value15{};
            if (value_43 == 0) {
                value15 = 0;
            }
            else {
                const s32 value16 = (self->field_8 - value_43) / 96;
                value15 = value16;
            }
            const s32 value17 = s32(arg3) + value15;
            if (value_43 != 0) {
                exe::function_6255E0(value_43, self->field_8);
                exe::free(self->field_4);
            }
            self->field_C = s32(addressOf(bad_alloc_std)) * 96 + result;
            self->field_8 = value17 * 96 + result;
            self->field_4 = result;
        }
    }
    exe::RewardsScoreRow_DestroyStrings(&rewardsScoreRow2);
}

// 626320
void STL_Vector_InsertN_626320(Object_15* self, u32, s32 arg2, u32 arg3, s32 arg4) {
    struct { RewardsRecord10 part; u8 rest[4]; } rewardsRecord10_{};
    RewardsRecord10& rewardsRecord10 = rewardsRecord10_.part;
    rewardsRecord10.field_14.address = addressOf(self);
    exe::RewardsRecord10_CopyConstruct(&rewardsRecord10, arg4);
    const s32 value_4 = self->field_4;
    const u32 value = value_4 != 0 ? u32(self->field_C - value_4 >> 4) : 0u;
    if (arg3 != 0u) {
        const s32 value2 = value_4 == 0 ? 0 : self->field_8 - value_4 >> 4;
        if (u32(s32(maxItems(16)) - value2) < arg3) exe::function_624010();
        const s32 value3 = value_4 != 0 ? self->field_8 - value_4 >> 4 : 0;
        if (value >= u32(value3 + s32(arg3))) {
            const s32 value_8 = self->field_8;
            rewardsRecord10.field_10 = value_8;
            if (u32(value_8 - arg2 >> 4) >= arg3) {
                const s32 value4 = arg3 * 16;
                const s32 value5 = value_8 - value4;
                self->field_8 = exe::function_625CE0(self, value5, value_8, value_8);
                exe::function_6242D0(arg2, value5, rewardsRecord10.field_10);
                exe::STL_Fill_RewardsRecord10(arg2, value4 + arg2, &rewardsRecord10);
            }
            else {
                const s32 value6 = arg3 * 16;
                exe::function_625CE0(self, arg2, value_8, value6 + arg2);
                const s32 value_82 = self->field_8;
                exe::function_6253E0(self, value_82, s32(arg3) - (value_82 - arg2 >> 4), &rewardsRecord10);
                self->field_8 += value6;
                exe::STL_Fill_RewardsRecord10(arg2, self->field_8 - value6, &rewardsRecord10);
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
            const s32 result = exe::function_61D330(bad_alloc_std);
            const s32 value_42 = self->field_4;
            part<u8>(rewardsRecord10.field_10, 0) = 0;
            auto* result2 = exe::function_6253E0(self, exe::STL_UninitCopy_RewardsRecord10(value_42, arg2, result, self, result, rewardsRecord10.field_10), arg3, &rewardsRecord10);
            const s32 value_83 = self->field_8;
            part<u8>(rewardsRecord10.field_10, 0) = 0;
            exe::STL_UninitCopy_RewardsRecord10(arg2, value_83, result2, self, result2, rewardsRecord10.field_10);
            const s32 value_43 = self->field_4;
            const s32 value10 = value_43 != 0 ? self->field_8 - value_43 >> 4 : 0;
            const s32 value11 = s32(arg3) + value10;
            if (value_43 != 0) {
                exe::function_6243C0(value_43, self->field_8, self, result2);
                exe::free(self->field_4);
            }
            self->field_C = s32(addressOf(bad_alloc_std)) * 16 + result;
            self->field_8 = value11 * 16 + result;
            self->field_4 = result;
        }
    }
    rewardsRecord10.field_8.destroy();
}

// 626710
s32 RewardsScreen_GetScreenId() {
    return 4;
}

// 627800
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_627800(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::other::BSP_RewardsScreen_Destruct, game::exe::fn::shared::fn_627800 + 0x8);  // RewardsScreen_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at627818;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_627800 + 0x15);  // _free
at627818:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 636D80
Object_21* HudSceneInitScreen_Exit() {
    auto* object_21 = g_E19698.get();
    object_21->field_4 = 0;
    return object_21;
}

// 636DD0
bool HudSceneInitScreen_OccludesLowerLevels() {
    return true;
}

// 636DE0
bool HudSceneInitScreen_IsSelfManaged() {
    return true;
}

// 636F10
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_636F10(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::hud::BSP_HudSceneInitScreen_Destruct, game::exe::fn::shared::fn_636F10 + 0x8);  // HudSceneInitScreen_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at636F28;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_636F10 + 0x15);  // _free
at636F28:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 637470
s32 HudSceneInitScreen_CollectChildren(HudSceneInitScreen* self, s32 arg1) {
    return exe::function_4D6790(arg1, &self->page);
}

// 6375F0
void HudMarkersScreen_Listener04NoOp(u32) {

}

// 6377E0
s32 function_6377E0(Object_23* self) {
    const s32 value_4 = self->field_4;
    if (value_4 != 0) return self->field_8 - value_4 >> 2;
    return 0;
}

// 640D50
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_640D50(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::hud::BSP_HudMarkersScreen_Destruct, game::exe::fn::shared::fn_640D50 + 0x8);  // HudMarkersScreen_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at640D68;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_640D50 + 0x15);  // _free
at640D68:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 643DD0
bool HudSpectatorScreen_IsSelfManaged() {
    return true;
}

// 643DE0
void HudSpectatorScreen_Exit() {

}

// 643DF0
void HudSpectatorScreen_Update(u32) {

}

// 644060
s32 HudSpectatorScreen_CollectChildren(HudSpectatorScreen* self, s32 arg1) {
    return exe::function_4D6790(arg1, &self->root);
}

// 644680
s32 function_644680(Bad_alloc_std* self) {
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

// 6462A0
// to polish: 4 places without a name
String* STL_Copy_NativeStringPair(String* string, String* string2, String* string3) {
    auto* string4 = advance(string3, 8);
    auto* string5 = advance(string, 8);
    for (; string != string2; string += 2) {
        if (string3 != string) {
            exe::NativeString_Resize(string3, string->length, 1);
            if (string->length != 0) {
                std::memcpy(pointer<void>(at<s32>(string4, -4)), pointer<void>(at<s32>(string5, -4)), u32(string3->length));
            }
        }
        string4->assign(*string5);
        string3 += 2;
        string4 += 2;
        string5 += 2;
    }
    return string3;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::STL_Median_RewardsScoreRow_00624550), "lanec_menu", "STL_Median_RewardsScoreRow", GAME_REGISTERS(STL_Median_RewardsScoreRow)},
    {EXE_ROW(fn::menu::STL_Vector_InsertN_624870), "lanec_menu", "STL_Vector_InsertN_624870", GAME_MEMBER(STL_Vector_InsertN_624870)},
    {EXE_ROW(fn::other::STL_UnguardedPartition_RewardsScoreRow_00624E40), "lanec_menu", "STL_UnguardedPartition_RewardsScoreRow", GAME_REGISTERS(STL_UnguardedPartition_RewardsScoreRow)},
    {EXE_ROW(fn::other::STL_SortHeap_RewardsScoreRow_006251E0), "lanec_menu", "STL_SortHeap_RewardsScoreRow", GAME_REGISTERS(STL_SortHeap_RewardsScoreRow)},
    {EXE_ROW(fn::other::STL_DestroyRange_ProfileBonusRecord_006257A0), "lanec_menu", "STL_DestroyRange_ProfileBonusRecord", GAME_STDCALL(STL_DestroyRange_ProfileBonusRecord)},
    {EXE_ROW(fn::other::STL_Vector_Erase_006258A0), "lanec_menu", "STL_Vector_Erase", GAME_MEMBER(STL_Vector_Erase)},
    {EXE_ROW(fn::other::STL_RewardsScoreRows_Sort), "lanec_menu", "STL_RewardsScoreRows_Sort", GAME_REGISTERS(STL_RewardsScoreRows_Sort)},
    {EXE_ROW(fn::other::STL_Vector_InsertN_00626040), "lanec_menu", "STL_Vector_InsertN_626040", GAME_MEMBER(STL_Vector_InsertN_626040)},
    {EXE_ROW(fn::menu::STL_Vector_InsertN_626320), "lanec_menu", "STL_Vector_InsertN_626320", GAME_MEMBER(STL_Vector_InsertN_626320)},
    {EXE_ROW(fn::menu::RewardsScreen_GetScreenId), "lanec_menu", "RewardsScreen_GetScreenId", GAME_STDCALL(RewardsScreen_GetScreenId)},
    {s32(game::exe::fn::shared::fn_627800), "lanec_menu", "sub_627800", enter_627800},
    {EXE_ROW(fn::menu::HudSceneInitScreen_Exit), "lanec_menu", "HudSceneInitScreen_Exit", GAME_STDCALL(HudSceneInitScreen_Exit)},
    {EXE_ROW(fn::menu::HudSceneInitScreen_OccludesLowerLevels), "lanec_menu", "HudSceneInitScreen_OccludesLowerLevels", GAME_STDCALL(HudSceneInitScreen_OccludesLowerLevels)},
    {EXE_ROW(fn::menu::HudSceneInitScreen_IsSelfManaged), "lanec_menu", "HudSceneInitScreen_IsSelfManaged", GAME_STDCALL(HudSceneInitScreen_IsSelfManaged)},
    {s32(game::exe::fn::shared::fn_636F10), "lanec_menu", "sub_636F10", enter_636F10},
    {EXE_ROW(fn::menu::HudSceneInitScreen_CollectChildren), "lanec_menu", "HudSceneInitScreen_CollectChildren", GAME_MEMBER(HudSceneInitScreen_CollectChildren)},
    {EXE_ROW(fn::menu::HudMarkersScreen_Listener04NoOp), "lanec_menu", "HudMarkersScreen_Listener04NoOp", GAME_STDCALL(HudMarkersScreen_Listener04NoOp)},
    {EXE_ROW(fn::menu::function_6377E0), "lanec_menu", "function_6377E0", GAME_MEMBER(function_6377E0)},
    {s32(game::exe::fn::shared::fn_640D50), "lanec_menu", "sub_640D50", enter_640D50},
    {EXE_ROW(fn::menu::HudSpectatorScreen_IsSelfManaged), "lanec_menu", "HudSpectatorScreen_IsSelfManaged", GAME_STDCALL(HudSpectatorScreen_IsSelfManaged)},
    {EXE_ROW(fn::menu::HudSpectatorScreen_Exit), "lanec_menu", "HudSpectatorScreen_Exit", GAME_STDCALL(HudSpectatorScreen_Exit)},
    {EXE_ROW(fn::menu::HudSpectatorScreen_Update), "lanec_menu", "HudSpectatorScreen_Update", GAME_STDCALL(HudSpectatorScreen_Update)},
    {EXE_ROW(fn::menu::HudSpectatorScreen_CollectChildren), "lanec_menu", "HudSpectatorScreen_CollectChildren", GAME_MEMBER(HudSpectatorScreen_CollectChildren)},
    {EXE_ROW(fn::menu::fn_644680), "lanec_menu", "function_644680", GAME_MEMBER(function_644680)},
    {EXE_ROW(fn::other::STL_Copy_NativeStringPair_006462A0), "lanec_menu", "STL_Copy_NativeStringPair", GAME_CDECL(STL_Copy_NativeStringPair)},
};
extern "C" const x32::Fn k3a_00624550 = GAME_REGISTERS(STL_Median_RewardsScoreRow); extern "C" void k3_00624550(x32::Cpu& c) { k3a_00624550(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006251E0 = GAME_REGISTERS(STL_SortHeap_RewardsScoreRow); extern "C" void k3_006251E0(x32::Cpu& c) { k3a_006251E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006257A0 = GAME_STDCALL(STL_DestroyRange_ProfileBonusRecord); extern "C" void k3_006257A0(x32::Cpu& c) { k3a_006257A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006258A0 = GAME_MEMBER(STL_Vector_Erase); extern "C" void k3_006258A0(x32::Cpu& c) { k3a_006258A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00625D10 = GAME_REGISTERS(STL_RewardsScoreRows_Sort); extern "C" void k3_00625D10(x32::Cpu& c) { k3a_00625D10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00626040 = GAME_MEMBER(STL_Vector_InsertN_626040); extern "C" void k3_00626040(x32::Cpu& c) { k3a_00626040(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00644680 = GAME_MEMBER(function_644680); extern "C" void k3_00644680(x32::Cpu& c) { k3a_00644680(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006462A0 = GAME_CDECL(STL_Copy_NativeStringPair); extern "C" void k3_006462A0(x32::Cpu& c) { k3a_006462A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
