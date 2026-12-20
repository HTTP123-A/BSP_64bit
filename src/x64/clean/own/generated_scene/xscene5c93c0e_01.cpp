// xscene5c93c0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscene5c93c0e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene5c93c0e {
namespace {
// 5C93C0
Object_1* function_5C93C0(Object_1* self, Object_1* src) {
    const u32 value_4 = src->field_4;
    Bad_alloc_std* bad_alloc_std{};
    if (value_4 == 0u) {
        bad_alloc_std = nullptr;
    }
    else {
        Bad_alloc_std* bad_alloc_std2 = pointer<Bad_alloc_std>(s32(src->field_8 - value_4) / 1076);
        bad_alloc_std = bad_alloc_std2;
    }
    self->field_4 = 0u;
    self->field_8 = 0u;
    self->field_C = 0;
    if (!bad_alloc_std) return self;
    if (bad_alloc_std > pointer<Bad_alloc_std>(0x3CE835)) exe::function_5C4390();
    const u32 result = exe::function_5C2DB0(bad_alloc_std);
    self->field_4 = result;
    self->field_8 = result;
    self->field_C = s32(addressOf(bad_alloc_std)) * 1076 + s32(result);
    const u32 value_8 = src->field_8;
    ::game::checked::checkIteratorRange(at<u32>(src, 4), value_8);
    const u32 value_42 = src->field_4;
    ::game::checked::checkIteratorRange(value_42, at<u32>(src, 8));
    const s32 value = value_42 & 0xFFFFFF00u;
    self->field_8 = exe::function_5C8EF0(value_42, value_8, self->field_4, self, value, value);
    return self;
}

// 5C94F0
void function_5C94F0(Object_1* self) {
    const u32 value_8 = self->field_8;
    ::game::checked::checkIteratorRange(at<u32>(self, 4), value_8);
    const u32 value_4 = self->field_4;
    ::game::checked::checkIteratorRange(value_4, at<u32>(self, 8));
    u32 local[2]{};
    exe::function_5C92F0(self, local, self, value_4, self, value_8);
}

// 5C9530
void function_5C9530(Object_1* self, u32, u32 arg2, u32 arg3, s32 arg4) {
    struct { MissionRecord part; u8 rest[4]; } missionRecord_{};
    MissionRecord& missionRecord = missionRecord_.part;
    missionRecord.field_434.address = addressOf(self);
    exe::MissionRecord_CopyConstruct_Provisional(&missionRecord, arg4);
    const u32 value_4 = self->field_4;
    u32 value{};
    if (value_4 == 0u) {
        value = 0u;
    }
    else {
        const u32 value2 = (self->field_C - s32(value_4)) / 1076;
        value = value2;
    }
    if (arg3 != 0u) {
        s32 value3{};
        if (value_4 == 0u) {
            value3 = 0;
        }
        else {
            const s32 value4 = s32(self->field_8 - value_4) / 1076;
            value3 = value4;
        }
        if (u32(s32(maxItems(1076)) - value3) < arg3) exe::function_5C4390();
        s32 value5{};
        if (value_4 == 0u) {
            value5 = 0;
        }
        else {
            const s32 value6 = s32(self->field_8 - value_4) / 1076;
            value5 = value6;
        }
        if (value >= u32(value5 + s32(arg3))) {
            const u32 value_8 = self->field_8;
            const u32 value7 = s32(value_8 - arg2) / 1076;
            if (value7 >= arg3) {
                const s32 value8 = arg3 * 1076;
                const u32 value9 = s32(value_8) - value8;
                self->field_8 = exe::function_5C94B0(self, value9, value_8, value_8);
                exe::function_5C8EA0(arg2, value9, value_8);
                exe::function_5C8DE0(arg2, value8 + s32(arg2), &missionRecord);
            }
            else {
                const s32 value10 = arg3 * 1076;
                exe::function_5C94B0(self, arg2, value_8, value10 + s32(arg2));
                const u32 value_82 = self->field_8;
                const s32 value11 = s32(value_82 - arg2) / 1076;
                exe::function_5C9250(self, value_82, s32(arg3) - value11, &missionRecord);
                self->field_8 = s32(self->field_8) + value10;
                exe::function_5C8DE0(arg2, s32(self->field_8) - value10, &missionRecord);
            }
        }
        else {
            const s32 value12 = value >> 1;
            auto* bad_alloc_std = u32(s32(maxItems(1076)) - value12) >= value ? pointer<Bad_alloc_std>(s32(value) + value12) : nullptr;
            s32 value13{};
            if (value_4 == 0u) {
                value13 = 0;
            }
            else {
                const s32 value14 = s32(self->field_8 - value_4) / 1076;
                value13 = value14;
            }
            if (addressOf(bad_alloc_std) < u32(value13 + s32(arg3))) {
                bad_alloc_std = pointer<Bad_alloc_std>(exe::function_4B4E40(self) + s32(arg3));
            }
            const u32 result = exe::function_5C2DB0(bad_alloc_std);
            const u32 value_42 = self->field_4;
            missionRecord.field_438 = 0;
            const u32 result2 = exe::function_5C9250(self, exe::function_5C8F90(value_42, arg2, result, self, result, at<s32>(&missionRecord, 1080)), arg3, &missionRecord);
            const u32 value_83 = self->field_8;
            missionRecord.field_438 = 0;
            exe::function_5C8F90(arg2, value_83, result2, self, result2, at<s32>(&missionRecord, 1080));
            const u32 value_43 = self->field_4;
            s32 value15{};
            if (value_43 == 0u) {
                value15 = 0;
            }
            else {
                const s32 value16 = s32(self->field_8 - value_43) / 1076;
                value15 = value16;
            }
            const s32 value17 = s32(arg3) + value15;
            if (value_43 != 0u) {
                exe::function_5C9290(value_43, self->field_8);
                exe::free(self->field_4);
            }
            self->field_C = s32(addressOf(bad_alloc_std)) * 1076 + s32(result);
            self->field_8 = value17 * 1076 + s32(result);
            self->field_4 = result;
        }
    }
    exe::MissionRecord_Destroy_Provisional(&missionRecord);
}

// 5C9830
// to polish: 6 places without a name
MissionGroup* MissionGroup_CopyConstruct(MissionGroup* self, String* string) {
    self->name = 0;
    self->field_4 = 0;
    as<String>(self)->assign(*string);
    auto* string2 = &self->field_8;
    auto* string3 = advance(string, 8);
    string2->length = 0;
    string2->characters.address = 0;
    string2->assign(*string3);
    auto* string4 = &self->field_10;
    auto* string5 = advance(string, 16);
    string4->length = 0;
    string4->characters.address = 0;
    string4->assign(*string5);
    self->field_18 = at<s32>(string, 24);
    self->field_1C = at<s32>(string, 28);
    self->field_20 = at<s32>(string, 32);
    exe::function_5C93C0(&self->missions, advance(string, 36));
    return self;
}

// 5C9940
Object_1* function_5C9940(Object_1* self, Object_1* src) {
    if (self != src) {
        const u32 value_4 = src->field_4;
        if (value_4 != 0u) {
            const u32 value_8 = src->field_8;
            const u32 value = s32(value_8 - value_4) / 1076;
            const u32 value2 = value;
            if (value2 != 0u) {
                const u32 value_42 = self->field_4;
                u32 value3{};
                if (value_42 == 0u) {
                    value3 = 0u;
                }
                else {
                    const u32 value4 = s32(self->field_8 - value_42) / 1076;
                    value3 = value4;
                }
                if (value2 <= value3) {
                    const u32 result = exe::function_5C8880(src->field_4, value_8, value_42);
                    exe::function_5C9290(result, self->field_8);
                    const u32 value_43 = src->field_4;
                    if (value_43 == 0u) {
                        self->field_8 = value_43 * 1076 + self->field_4;
                        return self;
                    }
                    const s32 value5 = s32(src->field_8 - value_43) / 1076;
                    self->field_8 = value5 * 1076 + s32(self->field_4);
                    return self;
                }
                u32 value6{};
                if (value_42 == 0u) {
                    value6 = 0u;
                }
                else {
                    const u32 value7 = (self->field_C - s32(value_42)) / 1076;
                    value6 = value7;
                }
                if (value2 <= value6) {
                    const s32 result2 = exe::function_4B4E40(self);
                    const u32 value_44 = src->field_4;
                    const u32 value8 = result2 * 1076 + s32(value_44);
                    exe::function_5C8DB0(value_44, value8, value_42);
                    self->field_8 = exe::function_5C9220(self, value8, src->field_8, self->field_8);
                    return self;
                }
                if (value_42 != 0u) {
                    exe::function_5C9290(value_42, self->field_8);
                    exe::free(self->field_4);
                }
                if (exe::function_5C4660(self, exe::function_4B4E40(src))) {
                    self->field_8 = exe::function_5C9220(self, src->field_4, src->field_8, self->field_4);
                }
                return self;
            }
        }
        exe::function_5C94F0(self);
    }
    return self;
}

// 5C9C10
Object_6* function_5C9C10(Object_1* self, Object_6* object, s32 arg2, u32 arg3, s32 arg4) {
    const u32 value_4 = self->field_4;
    s32 value{};
    s32 value2{};
    u32 value_42{};
    if (value_4 != 0u) {
        const u32 value_8 = self->field_8;
        const s32 value3 = s32(value_8 - value_4) / 1076;
        if (value3 != 0) {
            ::game::checked::checkIteratorRange(value_4, value_8);
            ::game::checked::checkIteratorOwner(arg2, addressOf(self));
            const s32 value4 = s32(arg3 - value_4) / 1076;
            value2 = value4;
            exe::function_5C9530(self, arg2, arg3, 1, arg4);
            value_42 = self->field_4;
            ::game::checked::checkIteratorRange(value_42, self->field_8);
            value = s32(u32(value_42) + u32(value2) * 1076u);
            ::game::checked::checkIteratorPoint(self, value);
            object->field_0.address = addressOf(self);
            object->field_4 = value;
            return object;
        }
    }
    value2 = 0;
    exe::function_5C9530(self, arg2, arg3, 1, arg4);
    value_42 = self->field_4;
    ::game::checked::checkIteratorRange(value_42, self->field_8);
    value = s32(u32(value_42) + u32(value2) * 1076u);
    ::game::checked::checkIteratorPoint(self, value);
    object->field_0.address = addressOf(self);
    object->field_4 = value;
    return object;
}

// 5C9CC0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_5C9CC0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    word4 = ebx;
    word8 = ebp;
    wordC = esi;
    word10 = edi;
    edi = arg1;
    esi = ecx;
    if (esi == edi) goto at5C9CF0;
    eax = memory<u32>(edi);
    word14 = 1;
    word18 = eax;
    enter(c, entry - 0x18, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionGroup_Assign + 0x18);  // NativeString_Resize
    if (memory<u32>(edi) == 0) goto at5C9CF0;
    ecx = memory<u32>(esi);
    edx = memory<u32>(edi + 4);
    eax = memory<u32>(esi + 4);
    word14 = ecx;
    word18 = edx;
    word1C = eax;
    enter(c, entry - 0x1C, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionGroup_Assign + 0x2D);  // _memcpy
at5C9CF0:
    ebx = edi + 8;
    ebp = esi + 8;
    if (ebp == ebx) goto at5C9D1F;
    ecx = memory<u32>(ebx);
    word14 = 1;
    word18 = ecx;
    ecx = ebp;
    enter(c, entry - 0x18, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionGroup_Assign + 0x46);  // NativeString_Resize
    if (memory<u32>(ebx) == 0) goto at5C9D1F;
    edx = memory<u32>(ebp);
    eax = memory<u32>(ebx + 4);
    ecx = memory<u32>(ebp + 4);
    word14 = edx;
    word18 = eax;
    word1C = ecx;
    enter(c, entry - 0x1C, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionGroup_Assign + 0x5C);  // _memcpy
at5C9D1F:
    ebx = edi + 0x10;
    ebp = esi + 0x10;
    if (ebp == ebx) goto at5C9D4E;
    edx = memory<u32>(ebx);
    word14 = 1;
    word18 = edx;
    ecx = ebp;
    enter(c, entry - 0x18, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionGroup_Assign + 0x75);  // NativeString_Resize
    if (memory<u32>(ebx) == 0) goto at5C9D4E;
    eax = memory<u32>(ebp);
    ecx = memory<u32>(ebx + 4);
    edx = memory<u32>(ebp + 4);
    word14 = eax;
    word18 = ecx;
    word1C = edx;
    enter(c, entry - 0x1C, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionGroup_Assign + 0x8B);  // _memcpy
at5C9D4E:
    eax = memory<u32>(edi + 0x18);
    memory<u32>(esi + 0x18) = eax;
    ecx = memory<u32>(edi + 0x1C);
    memory<u32>(esi + 0x1C) = ecx;
    edx = memory<u32>(edi + 0x20);
    edi += 0x24u;
    word14 = edi;
    ecx = esi + 0x24;
    memory<u32>(esi + 0x20) = edx;
    enter(c, entry - 0x14, game::exe::fn::scene::fn_5C9940, game::exe::fn::script::BSP_MissionGroup_Assign + 0xAC);
    edi = word10;
    eax = esi;
    esi = wordC;
    ebp = word8;
    ebx = word4;
    c.esp = entry + 8; return;
}

// 5C9CC0 typed name kept for callers in this unit
MissionGroup* MissionGroup_Assign(MissionGroup* self, String* string) { return callVia<MissionGroup*>(enter_5C9CC0, ::game::exe::fn::script::BSP_MissionGroup_Assign, self, {string}); }   // lane F 17.12: forwards to the plain form at 5C9CC0 (direct), one path; typed text in tools/_retired/laneF_gen

// 5C9F10
s32 function_5C9F10(String* string, String* string2, s32 arg3) {
    const s32 value = s32(addressOf(string2) - addressOf(string)) / 52;
    const s32 value2 = arg3 - value * 52;
    if (string != string2) {
        const s32 value3 = arg3 - s32(addressOf(string2));
        do {
            string2 = advance(string2, -52);
            exe::MissionGroup_Assign(advance(string2, value3), string2);
        } while (string2 != string);
    }
    return value2;
}

// 5CA1E0
void function_5CA1E0(MissionGroup* missionGroup, MissionGroup* missionGroup2, String* string) {
    for (; missionGroup != missionGroup2; missionGroup = advance(missionGroup, 52)) exe::MissionGroup_Assign(missionGroup, string);
}

// 5CA480
MissionGroup* function_5CA480(Object_7* self, MissionTree* missionTree, u32 arg2, MissionGroup* missionGroup) {
    exe::MissionTree_CopyGroupRange(missionTree, arg2, missionGroup, self, missionGroup, addressOf(self) & 0xFFFFFF00u);
    return as<MissionGroup>(missionTree + s32(arg2));
}

// 5CA4C0
void function_5CA4C0(MissionTree* missionTree, MissionTree* missionTree2) {
    for (; missionTree != missionTree2; ++missionTree) exe::MissionTree_DestroyGroup(missionTree);
}

// 5CA5B0
// to polish: 7 places without a name
void function_5CA5B0(Object_7* self, u32, MissionGroup* missionGroup, u32 arg3, String* string) {
    struct { MissionGroup part; u8 rest[4]; } missionGroup2_{};
    MissionGroup& missionGroup2 = missionGroup2_.part;
    missionGroup2.field_38.address = addressOf(self);
    exe::MissionGroup_CopyConstruct(&missionGroup2, string);
    auto* missionGroup_4 = self->missionGroup_4.get();
    u32 value{};
    if (!missionGroup_4) {
        value = 0u;
    }
    else {
        const u32 value2 = s32(self->missionGroup_C.address - addressOf(missionGroup_4)) / 52;
        value = value2;
    }
    if (arg3 != 0u) {
        s32 value3{};
        if (!missionGroup_4) {
            value3 = 0;
        }
        else {
            const s32 value4 = s32(self->missionGroup_8.address - addressOf(missionGroup_4)) / 52;
            value3 = value4;
        }
        if (u32(s32(maxItems(52)) - value3) < arg3) exe::function_5C4400();
        s32 value5{};
        if (!missionGroup_4) {
            value5 = 0;
        }
        else {
            const s32 value6 = s32(self->missionGroup_8.address - addressOf(missionGroup_4)) / 52;
            value5 = value6;
        }
        if (value >= u32(value5 + s32(arg3))) {
            auto* missionGroup_8 = self->missionGroup_8.get();
            const u32 value7 = s32(addressOf(missionGroup_8) - addressOf(missionGroup)) / 52;
            if (value7 >= arg3) {
                const s32 value8 = arg3 * 52;
                MissionGroup* missionGroup3 = pointer<MissionGroup>(s32(addressOf(missionGroup_8)) - value8);
                self->missionGroup_8.address = addressOf(exe::function_5CA570(self, missionGroup3, missionGroup_8, missionGroup_8));
                exe::function_5CA2D0(missionGroup, missionGroup3, missionGroup_8);
                exe::function_5CA1E0(missionGroup, advance(missionGroup, value8), &missionGroup2);
            }
            else {
                const s32 value9 = arg3 * 52;
                exe::function_5CA570(self, missionGroup, missionGroup_8, advance(missionGroup, value9));
                auto* missionGroup_82 = self->missionGroup_8.get();
                const s32 value10 = s32(addressOf(missionGroup_82) - addressOf(missionGroup)) / 52;
                exe::function_5CA480(self, missionGroup_82, s32(arg3) - value10, &missionGroup2);
                self->missionGroup_8.address = addressOf(advance(self->missionGroup_8.get(), value9));
                exe::function_5CA1E0(missionGroup, s32(self->missionGroup_8.address) - value9, &missionGroup2);
            }
        }
        else {
            const s32 value11 = value >> 1;
            auto* bad_alloc_std = u32(s32(maxItems(52)) - value11) >= value ? pointer<Bad_alloc_std>(s32(value) + value11) : nullptr;
            s32 value12{};
            if (!missionGroup_4) {
                value12 = 0;
            }
            else {
                const s32 value13 = s32(self->missionGroup_8.address - addressOf(missionGroup_4)) / 52;
                value12 = value13;
            }
            if (addressOf(bad_alloc_std) < u32(value12 + s32(arg3))) {
                bad_alloc_std = pointer<Bad_alloc_std>(exe::function_57D4E0(self) + s32(arg3));
            }
            auto* result = exe::function_5C2E10(bad_alloc_std);
            auto* missionGroup_42 = self->missionGroup_4.get();
            missionGroup2.field_34 = 0;
            auto* result2 = exe::function_5CA480(self, exe::function_5CA240(missionGroup_42, missionGroup, result, self, result, at<s32>(&missionGroup2, 52)), arg3, &missionGroup2);
            auto* missionGroup_83 = self->missionGroup_8.get();
            missionGroup2.field_34 = 0;
            exe::function_5CA240(missionGroup, missionGroup_83, result2, self, result2, at<s32>(&missionGroup2, 52));
            auto* missionGroup_43 = self->missionGroup_4.get();
            s32 value14{};
            if (!missionGroup_43) {
                value14 = 0;
            }
            else {
                const s32 value15 = s32(self->missionGroup_8.address - addressOf(missionGroup_43)) / 52;
                value14 = value15;
            }
            const s32 value16 = s32(arg3) + value14;
            if (missionGroup_43) {
                exe::function_5CA4C0(missionGroup_43, self->missionGroup_8);
                exe::free(self->missionGroup_4);
            }
            self->missionGroup_C.address = addressOf(advance(result, s32(addressOf(bad_alloc_std)) * 52));
            self->missionGroup_8.address = addressOf(advance(result, value16 * 52));
            self->missionGroup_4.address = addressOf(result);
        }
    }
    exe::MissionTree_DestroyGroup(&missionGroup2);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::fn_5C93C0), "auto_scene", "function_5C93C0", GAME_MEMBER(function_5C93C0)},
    {EXE_ROW(fn::scene::fn_5C94F0), "auto_scene", "function_5C94F0", GAME_MEMBER(function_5C94F0)},
    {EXE_ROW(fn::scene::fn_5C9530), "auto_scene", "function_5C9530", GAME_MEMBER(function_5C9530)},
    {EXE_ROW(fn::script::BSP_MissionGroup_CopyConstruct), "auto_scene", "MissionGroup_CopyConstruct", GAME_MEMBER(MissionGroup_CopyConstruct)},
    {EXE_ROW(fn::scene::fn_5C9940), "auto_scene", "function_5C9940", GAME_MEMBER(function_5C9940)},
    {EXE_ROW(fn::scene::function_5C9C10), "auto_scene", "function_5C9C10", GAME_MEMBER(function_5C9C10)},
    {EXE_ROW(fn::script::BSP_MissionGroup_Assign), "auto_scene", "MissionGroup_Assign", enter_5C9CC0},
    {EXE_ROW(fn::scene::function_5C9F10), "auto_scene", "function_5C9F10", GAME_CDECL(function_5C9F10)},
    {EXE_ROW(fn::scene::fn_5CA1E0), "auto_scene", "function_5CA1E0", GAME_CDECL(function_5CA1E0)},
    {EXE_ROW(fn::scene::fn_5CA480), "auto_scene", "function_5CA480", GAME_MEMBER(function_5CA480)},
    {EXE_ROW(fn::scene::fn_5CA4C0), "auto_scene", "function_5CA4C0", GAME_STDCALL(function_5CA4C0)},
    {EXE_ROW(fn::scene::fn_5CA5B0), "auto_scene", "function_5CA5B0", GAME_MEMBER(function_5CA5B0)},
};
extern "C" const x32::Fn k3a_005C93C0 = GAME_MEMBER(function_5C93C0); extern "C" void k3_005C93C0(x32::Cpu& c) { k3a_005C93C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005C94F0 = GAME_MEMBER(function_5C94F0); extern "C" void k3_005C94F0(x32::Cpu& c) { k3a_005C94F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005C9530 = GAME_MEMBER(function_5C9530); extern "C" void k3_005C9530(x32::Cpu& c) { k3a_005C9530(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005C9830 = GAME_MEMBER(MissionGroup_CopyConstruct); extern "C" void k3_005C9830(x32::Cpu& c) { k3a_005C9830(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005C9940 = GAME_MEMBER(function_5C9940); extern "C" void k3_005C9940(x32::Cpu& c) { k3a_005C9940(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005C9CC0 = enter_5C9CC0; extern "C" void k3_005C9CC0(x32::Cpu& c) { k3a_005C9CC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005CA1E0 = GAME_CDECL(function_5CA1E0); extern "C" void k3_005CA1E0(x32::Cpu& c) { k3a_005CA1E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005CA480 = GAME_MEMBER(function_5CA480); extern "C" void k3_005CA480(x32::Cpu& c) { k3a_005CA480(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005CA4C0 = GAME_STDCALL(function_5CA4C0); extern "C" void k3_005CA4C0(x32::Cpu& c) { k3a_005CA4C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005CA5B0 = GAME_MEMBER(function_5CA5B0); extern "C" void k3_005CA5B0(x32::Cpu& c) { k3a_005CA5B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
