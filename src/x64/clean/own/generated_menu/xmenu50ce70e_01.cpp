// xmenu50ce70e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu50ce70e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu50ce70e {
namespace {
// 50D900
// to polish: block left with break
void TacticalLibraryScreen_ClearList(TacticalLibraryScreen* self, void* to, Object_4* object) {
    const s32 value_8 = object->field_8;
    const s32 value_4 = object->field_4;
    u32 local[2]{};
    exe::function_505DE0(object, local, object, value_4, object, value_8);
    Object_13* at2{};
    Object_14* at3{};
    Object_15* at4{};
    for (u32 i = 0u; i < exe::function_4F92E0(to); ++i) {
        do {
            at4 = exe::STL_LibraryEntryVector_At(to, object, self, i);
            if (at4->field_40 != self->field_3C0) {
                at2 = as<Object_13>(exe::STL_LibraryEntryVector_At(to, object, self, i));
                if (at2->field_40 <= 89) break;
            }
            at3 = as<Object_14>(exe::STL_LibraryEntryVector_At(to, object, self, i));
            if (at3->field_44 != 0) exe::function_50AD00(object, exe::STL_LibraryEntryVector_At(to, object, self, i));
        } while (false);
    }
    s32 view = self->view;
    switch (view) {
    case 4: {
        auto* guiMovie_51C = self->guiMovie_51C.get();
        if (guiMovie_51C) view = exe::GuiMovie_Stop(guiMovie_51C, view);
        auto* guiMovie_520 = self->guiMovie_520.get();
        if (guiMovie_520) view = exe::GuiMovie_Stop(guiMovie_520, view);
        auto* guiMovie_524 = self->guiMovie_524.get();
        if (guiMovie_524) exe::GuiMovie_Stop(guiMovie_524, view);
        self->field_558 = -1;
        self->field_55C = -1;
        return;
    }
    case 5: {
        exe::TacticalLibraryScreen_ShowSelectedGroup(self);
        return;
    }
    case 6: {
        exe::TacticalLibraryScreen_RebuildEntryList(self);
        return;
    }
    default: {
        return;
    }
    }
}

// 50DA40
void TMPL_Rec2CVector_InsertN(Object_17* self, u32, s32 arg2, u32 arg3, s32 arg4) {
    struct { Object_18 part; u8 rest[4]; } local_{};
    Object_18& local = local_.part;
    local.field_30.address = addressOf(self);
    exe::TMPL_Rec2C_CopyConstruct(&local, arg4);
    const s32 value_4 = self->field_4;
    u32 value{};
    if (value_4 == 0) {
        value = 0u;
    }
    else {
        const u32 value2 = (self->field_C - value_4) / 44;
        value = value2;
    }
    if (arg3 != 0u) {
        s32 value3{};
        if (value_4 == 0) {
            value3 = 0;
        }
        else {
            const s32 value4 = (self->field_8 - value_4) / 44;
            value3 = value4;
        }
        if (u32(s32(maxItems(44)) - value3) < arg3) exe::function_504FF0();
        s32 value5{};
        if (value_4 == 0) {
            value5 = 0;
        }
        else {
            const s32 value6 = (self->field_8 - value_4) / 44;
            value5 = value6;
        }
        if (value >= u32(value5 + s32(arg3))) {
            const s32 value_8 = self->field_8;
            const u32 value7 = (value_8 - arg2) / 44;
            if (value7 >= arg3) {
                const s32 value8 = arg3 * 44;
                const s32 value9 = value_8 - value8;
                self->field_8 = exe::function_50D810(self, value9, value_8, value_8);
                exe::function_50A1B0(arg2, value9, value_8);
                exe::function_5096B0(arg2, value8 + arg2, &local);
            }
            else {
                const s32 value10 = arg3 * 44;
                exe::function_50D810(self, arg2, value_8, value10 + arg2);
                const s32 value_82 = self->field_8;
                const s32 value11 = (value_82 - arg2) / 44;
                exe::function_50ADF0(self, value_82, s32(arg3) - value11, &local);
                self->field_8 += value10;
                exe::function_5096B0(arg2, self->field_8 - value10, &local);
            }
        }
        else {
            const s32 value12 = value >> 1;
            auto* bad_alloc_std = u32(s32(maxItems(44)) - value12) >= value ? pointer<Bad_alloc_std>(s32(value) + value12) : nullptr;
            s32 value13{};
            if (value_4 == 0) {
                value13 = 0;
            }
            else {
                const s32 value14 = (self->field_8 - value_4) / 44;
                value13 = value14;
            }
            if (addressOf(bad_alloc_std) < u32(value13 + s32(arg3))) {
                bad_alloc_std = pointer<Bad_alloc_std>(exe::function_4F9340(self) + s32(arg3));
            }
            const s32 result = exe::function_4F9C10(bad_alloc_std);
            const s32 value_42 = self->field_4;
            local.field_2C = 0;
            local.field_34 = result;
            const s32 result2 = exe::function_50ADF0(self, exe::function_507020(value_42, arg2, result, self, arg3, at<s32>(&local, 44)), arg3, &local);
            const u32 value15 = arg3 & 0xFFFFFF00u;
            exe::function_507020(arg2, self->field_8, result2, self, value15, value15);
            const s32 value_43 = self->field_4;
            s32 value16{};
            if (value_43 == 0) {
                value16 = 0;
            }
            else {
                const s32 value17 = (self->field_8 - value_43) / 44;
                value16 = value17;
            }
            const s32 value18 = s32(arg3) + value16;
            if (value_43 != 0) {
                exe::TMPL_Rec2C_DestroyRange(value_43, self->field_8, self, value15);
                exe::free(self->field_4);
            }
            const s32 value_34 = local.field_34;
            self->field_C = s32(addressOf(bad_alloc_std)) * 44 + value_34;
            self->field_8 = value18 * 44 + value_34;
            self->field_4 = value_34;
        }
    }
    const s32 value_1C = local.field_1C;
    if (value_1C != 0) exe::free(value_1C);
    auto* sizedStoragePool_14 = local.sizedStoragePool_14.get();
    local.field_1C = 0;
    local.field_20 = 0;
    local.field_24 = 0;
    if (sizedStoragePool_14) {
        SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(local.field_10 + 1);
        auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool_14);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, sizedStoragePool_14, sizedStoragePool, 1);
    }
}

// 50DF40
Object_20* function_50DF40(Object_17* self, Object_20* object, s32 arg2, s32 arg3, s32 arg4) {
    const s32 value_4 = self->field_4;
    s32 value{};
    s32 value2{};
    s32 value_42{};
    if (value_4 != 0) {
        const s32 value_8 = self->field_8;
        const s32 value3 = (value_8 - value_4) / 44;
        if (value3 != 0) {
            const s32 value4 = (arg3 - value_4) / 44;
            value = value4;
            exe::TMPL_Rec2CVector_InsertN(self, arg2, arg3, 1, arg4);
            value_42 = self->field_4;
            value2 = value * 44 + value_42;
            object->field_0.address = addressOf(self);
            object->field_4 = value2;
            return object;
        }
    }
    value = 0;
    exe::TMPL_Rec2CVector_InsertN(self, arg2, arg3, 1, arg4);
    value_42 = self->field_4;
    value2 = value * 44 + value_42;
    object->field_0.address = addressOf(self);
    object->field_4 = value2;
    return object;
}

// 50FC30
s32 AwardTable_FindRecord(AwardTable* self, s32 arg1) {
    s32 result = exe::function_4FBAD0(self, arg1);
    u32 local[2]{};
    struct { AwardRecord part; u8 rest[84]; } awardRecord_{};
    AwardRecord& awardRecord = awardRecord_.part;
    if (result == self->field_4 || exe::NativeString_LessCaseInsensitive(arg1, result + 12)) {
        auto* result2 = exe::function_50E1C0(self, local, self, result, exe::AwardTable_ConstructStringRecordPair(&awardRecord.field_54, arg1, exe::AwardRecord_Construct(&awardRecord)));
        self = result2->awardTable_0.get();
        result = result2->field_4;
        exe::AwardRecord_Destroy(&awardRecord.field_54);
        exe::AwardRecord_DestroyActualStorage(&awardRecord);
    }
    return result + 20;
}

// 50FD10
bool TacticalLibrary_IsMapUnlocked(TacticalLibrary* self, s32 arg1, s32 arg2) {
    exe::TacticalLibraryScreen_OpenEntryAsUnlocks(self, arg1, arg2, 1);
    auto* child_470 = self->field_470.get();
    if (child_470) {
        const s32 value = (self->field_474 - s32(addressOf(child_470))) / 44;
        if (value != 0) {
            auto* child_4702 = self->field_470.get();
            auto* child_4703 = self->field_470.get();
            const s32 value_4 = child_4703->field_18.field_4;
            auto* object = &child_4703->field_18;
            if (value_4 != 0 && u32(object->field_8 - value_4 >> 2) > 1u) return true;
        }
    }
    return false;
}

// 511B40
void TacticalLibraryScreen_ToggleView(TacticalLibraryScreen* self) {
    const s32 viewMode = self->viewMode;
    if (viewMode == 0) {
        self->viewMode = 1;
        callVirtual(self->guiWidget_508.get(), 13 /* SetVisible */, {0});
        callVirtual(self->guiWidget_50C.get(), 13 /* SetVisible */, {0});
        callVirtual(self->guiWidget_510.get(), 13 /* SetVisible */, {0});
        callVirtual(self->field_518.get(), 13, {0});
        return;
    }
    if (viewMode != 1) return;
    self->viewMode = 0;
    callVirtual(self->guiWidget_508.get(), 13 /* SetVisible */, {1});
    callVirtual(self->guiWidget_50C.get(), 13 /* SetVisible */, {1});
    callVirtual(self->guiWidget_510.get(), 13 /* SetVisible */, {1});
    callVirtual(self->field_518.get(), 13, {1});
    exe::TacticalLibraryScreen_RefreshEntryDetail(self);
}

// 515050
// to polish: block left with break, long
void TacticalLibraryScreen_UpdateTutorialMovie(TacticalLibraryScreen* self, float x1) {
    const s32 value_448 = self->field_448;
    if (value_448 != 0) {
        const s32 value = (self->field_44C - value_448) / 108;
        if (value != 0) {
            const float x = float(self->field_434.field_0);
            const float x_438 = self->field_438;
            if (x != x_438) {
                float x2 = x - x_438;
                if (!(x2 > 0.0f)) x2 = -0.0f - x2;
                if (!(0.002f > x2)) {
                    struct { Object_32 part; u8 rest[8]; } local_{};
                    Object_32& local = local_.part;
                    s32 value2{};
                    do {
                        const float x3 = (x - x_438) * x1;
                        const float x4 = x_438 + x3 + x3;
                        self->field_438 = x4;
                        value2 = bitsOf(x4 - float(s32(x4)));
                        exe::TacticalLibraryScreen_RefreshEntryDetail(self);
                        const float x_43C = self->field_43C;
                        const float x5 = self->field_440 - x_43C * floatOf(value2);
                        exe::GuiWidget_SetLocalX(self->guiWidget_508, x5 - x_43C);
                        exe::GuiWidget_SetLocalX(self->guiWidget_50C, x5);
                        exe::GuiWidget_SetLocalX(self->guiWidget_510, x5 + self->field_43C);
                        const float x6 = floatOf(value2);
                        if (x6 > 0.5f) {
                            auto* guiWidget_508 = self->guiWidget_508.get();
                            local.field_0 = bitsOf(0.5f);
                            local.field_4 = 0.5f;
                            callVirtual(guiWidget_508, 18 /* SetScale */, {&local});
                            auto* guiWidget_50C = self->guiWidget_50C.get();
                            local.field_0 = bitsOf(0.5f);
                            local.field_4 = 0.5f;
                            callVirtual(guiWidget_50C, 18 /* SetScale */, {&local});
                            auto* guiWidget_510 = self->guiWidget_510.get();
                            const float x7 = floatOf(value2);
                            local.field_0 = bitsOf(x7);
                            local.field_4 = x7;
                            callVirtual(guiWidget_510, 18 /* SetScale */, {&local});
                        }
                        else {
                            float x8{};
                            if (0.5f > x6 && x6 > 0.0f) {
                                exe::GuiWidget_SetUniformScale(self->guiWidget_508, 0.5f);
                                x8 = 1.0f - floatOf(value2);
                            }
                            else {
                                if (x6 > -0.5f && 0.0f > x6) break;
                                exe::GuiWidget_SetUniformScale(self->guiWidget_508, 0.5f);
                                x8 = 1.0f;
                            }
                            exe::GuiWidget_SetUniformScale(self->guiWidget_50C, x8);
                            exe::GuiWidget_SetUniformScale(self->guiWidget_510, 0.5f);
                        }
                    } while (false);
                    callVirtual(self->guiText_A8.get(), 13 /* SetVisible */, {1});
                    Vec3 place{};
                    Vec3 place2{};
                    Vec3 place3{};
                    if (self->guiWidget_508 && self->guiWidget_50C && self->guiWidget_510 && self->view == 8) {
                        exe::NativeString_Assign(&local.field_10, kText_keret_Framebox);
                        const s32 childByName = exe::GuiWidget_FindChildByName(self->guiWidget_508, &local.field_10, 1);
                        exe::NativeString_DestroyStorage(&local.field_10);
                        exe::NativeString_Assign(&local.field_18, kText_keret_Framebox);
                        const s32 childByName2 = exe::GuiWidget_FindChildByName(self->guiWidget_50C, &local.field_18, 1);
                        exe::NativeString_DestroyStorage(&local.field_18);
                        exe::NativeString_Assign(&local.field_20, kText_keret_Framebox);
                        local.field_0 = exe::GuiWidget_FindChildByName(self->guiWidget_510, &local.field_20, 1);
                        exe::NativeString_DestroyStorage(&local.field_20);
                        exe::NativeString_Assign(&local.field_28, kText_icon_big_BG_Icon);
                        const s32 childByName3 = exe::GuiWidget_FindChildByName(self->guiWidget_508, &local.field_28, 0);
                        exe::NativeString_DestroyStorage(&local.field_28);
                        exe::NativeString_Assign(&local.field_30, kText_icon_big_BG_Icon);
                        const s32 childByName4 = exe::GuiWidget_FindChildByName(self->guiWidget_50C, &local.field_30, 0);
                        exe::NativeString_DestroyStorage(&local.field_30);
                        exe::NativeString_Assign(&local.field_38, kText_icon_big_BG_Icon);
                        const s32 childByName5 = exe::GuiWidget_FindChildByName(self->guiWidget_510, &local.field_38, 0);
                        exe::NativeString_DestroyStorage(&local.field_38);
                        exe::GuiWidget_GetResolvedPosition(childByName3, &place);
                        exe::GuiWidget_GetResolvedPosition(childByName4, &place2);
                        exe::GuiWidget_GetResolvedPosition(childByName5, &place3);
                        local.field_38.length = bitsOf(place.x + 0.0f);
                        local.field_38.characters.address = bitsOf(0.0f + place.y);
                        local.field_40 = place.z + 3.0f;
                        exe::GuiWidget_SetResolvedPosition(childByName, &local.field_38);
                        local.field_38.length = bitsOf(place2.x + 0.0f);
                        local.field_38.characters.address = bitsOf(0.0f + place2.y);
                        local.field_40 = place2.z + 3.0f;
                        exe::GuiWidget_SetResolvedPosition(childByName2, &local.field_38);
                        value2 = bitsOf(place3.z + 3.0f);
                        local.field_38.length = bitsOf(place3.x + 0.0f);
                        local.field_38.characters.address = bitsOf(0.0f + place3.y);
                        local.field_40 = floatOf(value2);
                        exe::GuiWidget_SetResolvedPosition(local.field_0, &local.field_38);
                    }
                    const s32 view = self->view;
                    if (view == 0) {
                        if (s32(self->field_438) - 1 > -1) {
                            auto* previousEntry = exe::TacticalLibraryView_PreviousEntry(&self->field_434);
                            auto* child_540 = self->field_540.get();
                            const bool yes = previousEntry->field_45 != 0;
                            callVirtual(child_540, 13, {yes});
                        }
                        auto* tacticalLibraryView = &self->field_434;
                        auto* result = exe::function_4FA960(tacticalLibraryView);
                        auto* child_544 = self->field_544.get();
                        const bool yes2 = result->field_45 != 0;
                        callVirtual(child_544, 13, {yes2});
                        const u32 result2 = exe::function_4F92E0(&self->field_444);
                        const float x_4382 = self->field_438;
                        local.field_0 = u16(value2) | 0xC00u;
                        local.field_38.length = s32(s64(x_4382));
                        if (u32(local.field_38.length + 1) <= result2) {
                            auto* nextEntry = exe::TacticalLibraryView_NextEntry(tacticalLibraryView);
                            auto* child_548 = self->field_548.get();
                            const bool yes3 = nextEntry->field_45 != 0;
                            callVirtual(child_548, 13, {yes3});
                        }
                        auto* result3 = exe::function_4FA960(tacticalLibraryView);
                        if (result3->field_40 == 5) {
                            auto* result4 = exe::function_4FA9C0(tacticalLibraryView);
                            if (result4->field_45 != 0) {
                                exe::GuiText_SetLocalisedCString(self->guiText_A8, tacticalLibraryView, kText_FE_achievement_secret_desc, 1);
                            }
                        }
                    }
                    else if (view == 4) {
                        local.field_8.length = 0;
                        local.field_8.characters.address = 0;
                        const s32 value_0 = self->field_434.field_0;
                        const s32 value3 = s32(self->field_438);
                        Object_41* table{};
                        GuiMovie* guiMovie_530{};
                        s32 value4{};
                        if (value3 == value_0) {
                            exe::NativeString_AssignCString(&local.field_8, kText_movies_Tutorials);
                            const float x_4383 = self->field_438;
                            local.field_0 = u16(value2) | 0xC00u;
                            local.field_38.length = s32(s64(x_4383));
                            exe::NativeString_Append(&local.field_8, exe::function_4F9300(&self->field_444, local.field_38.length) + 48);
                            exe::NativeString_Assign(&local.field_38, kText_bik);
                            exe::NativeString_Append(&local.field_8, &local.field_38);
                            s32 destroyStorage = exe::NativeString_DestroyStorage(&local.field_38);
                            if (self->field_558 == s32(self->field_438)) {
                                destroyStorage = exe::GuiMovie_IsPlaying(self->guiMovie_520);
                                if (u8(destroyStorage) != 0) {
                                    exe::NativeString_DestroyStorage(&local.field_8);
                                    return;
                                }
                            }
                            exe::GuiMovie_Stop(self->guiMovie_520, destroyStorage);
                            exe::GuiMovie_SetSource(self->guiMovie_520, &local.field_8, 1);
                            exe::GuiMovie_Start(self->guiMovie_520);
                            callVirtual(self->guiMovie_520.get(), 13 /* SetVisible */, {1});
                            callVirtual(self->guiMovie_52C.get(), 13 /* SetVisible */, {0});
                            self->field_558 = s32(self->field_438);
                            callVirtual(self->guiMovie_520.get(), 31 /* SetCompletion */, {kFunction_TacticalLibraryScreen_StopTutorialMovieCallback});
                            exe::GuiMovie_ForwardPlayerSlot10_Provisional(self->guiMovie_51C);
                            callVirtual(self->guiMovie_51C.get(), 13 /* SetVisible */, {0});
                            callVirtual(self->field_528.get(), 13, {1});
                            exe::GuiMovie_ForwardPlayerSlot10_Provisional(self->guiMovie_524);
                            callVirtual(self->guiMovie_524.get(), 13 /* SetVisible */, {0});
                            guiMovie_530 = self->guiMovie_530.get();
                            table = pointer<Object_41>(guiMovie_530->table);
                            value4 = 1;
                        }
                        else if (value3 + 1 == value_0) {
                            exe::NativeString_AssignCString(&local.field_8, kText_movies_Tutorials);
                            const float x_4384 = self->field_438;
                            local.field_0 = u16(value2) | 0xC00u;
                            local.field_38.length = s32(s64(x_4384));
                            exe::NativeString_Append(&local.field_8, exe::function_4F9300(&self->field_444, local.field_38.length + 1) + 48);
                            exe::NativeString_Assign(&local.field_38, kText_bik);
                            exe::NativeString_Append(&local.field_8, &local.field_38);
                            exe::NativeString_DestroyStorage(&local.field_38);
                            s32 isPlaying = s32(self->field_438) + 1;
                            if (self->field_55C == isPlaying) {
                                isPlaying = exe::GuiMovie_IsPlaying(self->guiMovie_524);
                                if (u8(isPlaying) != 0) {
                                    exe::NativeString_DestroyStorage(&local.field_8);
                                    return;
                                }
                            }
                            exe::GuiMovie_Stop(self->guiMovie_524, isPlaying);
                            exe::GuiMovie_SetSource(self->guiMovie_524, &local.field_8, 1);
                            exe::GuiMovie_Start(self->guiMovie_524);
                            callVirtual(self->guiMovie_524.get(), 13 /* SetVisible */, {1});
                            callVirtual(self->guiMovie_530.get(), 13 /* SetVisible */, {0});
                            self->field_55C = s32(self->field_438) + 1;
                            callVirtual(self->guiMovie_524.get(), 31 /* SetCompletion */, {kFunction_TacticalLibraryScreen_StopTutorialMovieCallback});
                            exe::GuiMovie_ForwardPlayerSlot10_Provisional(self->guiMovie_51C);
                            callVirtual(self->guiMovie_51C.get(), 13 /* SetVisible */, {0});
                            callVirtual(self->field_528.get(), 13, {1});
                            exe::GuiMovie_ForwardPlayerSlot10_Provisional(self->guiMovie_520);
                            callVirtual(self->guiMovie_520.get(), 13 /* SetVisible */, {0});
                            guiMovie_530 = self->guiMovie_52C.get();
                            table = pointer<Object_41>(guiMovie_530->table);
                            value4 = 1;
                        }
                        else {
                            exe::GuiMovie_ForwardPlayerSlot10_Provisional(self->guiMovie_51C);
                            callVirtual(self->field_528.get(), 13, {1});
                            callVirtual(self->guiMovie_51C.get(), 13 /* SetVisible */, {0});
                            exe::GuiMovie_ForwardPlayerSlot10_Provisional(self->guiMovie_520);
                            callVirtual(self->guiMovie_52C.get(), 13 /* SetVisible */, {1});
                            callVirtual(self->guiMovie_520.get(), 13 /* SetVisible */, {0});
                            exe::GuiMovie_ForwardPlayerSlot10_Provisional(self->guiMovie_524);
                            callVirtual(self->guiMovie_530.get(), 13 /* SetVisible */, {1});
                            guiMovie_530 = self->guiMovie_524.get();
                            table = pointer<Object_41>(guiMovie_530->table);
                            value4 = 0;
                        }
                        call(u32(table->field_34), guiMovie_530, {value4});
                        exe::NativeString_DestroyStorage(&local.field_8);
                    }
                    else if (view == 3) {
                        if (s32(self->field_438) - 1 > -1) {
                            auto* previousEntry2 = exe::TacticalLibraryView_PreviousEntry(&self->field_434);
                            auto* child_54C = self->field_54C.get();
                            const bool yes4 = previousEntry2->field_45 != 0;
                            callVirtual(child_54C, 13, {yes4});
                        }
                        auto* tacticalLibraryView2 = &self->field_434;
                        auto* result5 = exe::function_4FA960(tacticalLibraryView2);
                        auto* child_550 = self->field_550.get();
                        const bool yes5 = result5->field_45 != 0;
                        callVirtual(child_550, 13, {yes5});
                        const u32 result6 = exe::function_4F92E0(&self->field_444);
                        const float x_4385 = self->field_438;
                        local.field_0 = u16(value2) | 0xC00u;
                        local.field_38.length = s32(s64(x_4385));
                        if (u32(local.field_38.length + 1) <= result6) {
                            auto* nextEntry2 = exe::TacticalLibraryView_NextEntry(tacticalLibraryView2);
                            auto* child_554 = self->field_554.get();
                            if (nextEntry2->field_45 == 0) {
                                callVirtual(child_554, 13, {0});
                            }
                            else {
                                callVirtual(child_554, 13, {1});
                            }
                        }
                    }
                }
            }
        }
    }
}

// 515B40
// to polish: 2 places without a name
void TacticalLibraryScreen_OnListboxSelectionChanged(TacticalLibraryScreen* self, Object_45* object, s32 arg2) {
    if (object && self->field_30 != 7) {
        if (arg2 == self->field_54) {
            auto* result = callVirtual<Object_46*>(object, 10);
            s32 value_4 = result->field_4;
            if (value_4 == 0) value_4 = game::exe::var::data::emptyText;
            if (exe::function_BF8417(value_4) == 99999) return;
            auto* result2 = callVirtual<Object_47*>(object, 10);
            s32 value_42 = result2->field_4;
            if (value_42 == 0) value_42 = game::exe::var::data::emptyText;
            exe::TacticalLibraryScreen_SelectOrderOfBattleSide(advance(self, -100), exe::function_BF8417(value_42));
        }
        if (self->field_4A4 == 0) return;
        exe::TacticalLibraryScreen_RefreshEntryDetail(advance(self, -100));
    }
}

// 515BC0
// to polish: 12 places without a name
void TacticalLibraryScreen_Leave(TacticalLibraryScreen* self, s32 extra) {
    if (g_E188A8->sessionMode != 0 && g_E198AC) {
        auto* menuManager = g_E198B4.get();
        if (menuManager && !exe::MenuManager_HasScreen(menuManager, 11, 0)) return;
    }
    if (self->viewMode == 1) {
        exe::TacticalLibraryScreen_ToggleView(self);
        if (self->view == 5) exe::TacticalLibraryScreen_ShowOrderOfBattlePage(self, extra);
        if (self->view == 6) exe::TacticalLibraryScreen_ShowUnlocksPage(self, extra);
        if (self->view == 2) {
            struct { String part; u8 rest[32]; } string_{};
            String& string = string_.part;
            exe::NativeString_Assign(advance(&string, 32), kText_globals_back);
            exe::NativeString_Assign(advance(&string, 24), kText_globals_scroll_menu);
            exe::NativeString_Assign(advance(&string, 16), kText_globals_navigate);
            exe::NativeString_Assign(advance(&string, 8), kText_globals_3dview);
            exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
            auto* mainMenuCommandBar = g_E1930C.get();
            exe::MainMenuCommandBar_Rebuild(mainMenuCommandBar, 0, &string, 0, -89, advance(&string, 8), 1, -77, advance(&string, 16), 1, -78, advance(&string, 24), 1, -93, advance(&string, 32), 2);
            string.destroy();
            advance(&string, 8)->destroy();
            advance(&string, 16)->destroy();
            advance(&string, 24)->destroy();
            advance(&string, 32)->destroy();
        }
    }
    if (g_E188A8->sessionMode != 0) {
        exe::MultiMenu_PopRequestInterface(g_E198B4);
        return;
    }
    g_E08874 = (self->field_9C != 0) + 11;
    exe::FrontEndManager_PushInterfaceRequest(g_E198AC, 1, 0);
}

// 516010
void TacticalLibraryScreen_StepCarousel(TacticalLibraryScreen* self, s32 arg1) {
    const s32 view = self->view;
    if (view == 7 || (view == 4 && self->field_8C > 0.0f)) return;
    self->field_8C = 0.5f;
    auto* tacticalLibraryView = &self->field_434;
    if (u8(arg1) == 0) {
        exe::TacticalLibraryCarousel_StepForward(tacticalLibraryView);
        exe::TacticalLibraryScreen_RefreshEntryDetail(self);
        const s32 view2 = self->view;
        if (view2 == 5) {
            exe::TacticalLibraryScreen_ShowCurrentEntryDetail(self);
        }
        else if (view2 == 6) exe::TacticalLibraryScreen_ShowCurrentEntry(self);
        exe::TacticalLibraryScreen_UpdateTutorialMovie(self, s32(floatBits(0.001f)));
        const float x = self->view != 4 ? 0.0f : 0.013888889f;
        auto* guiScroller = &self->scroller;
        exe::GuiScroller_AttachContent(guiScroller, 0);
        const float normalizedTextHeight = exe::TextContext_GetNormalizedTextHeight(self->guiText_A8);
        auto* size = exe::GuiWidget_GetSize(self->guiWidget_5AC);
        exe::GuiScroller_SetScrollRange(guiScroller, normalizedTextHeight + x - size->field_4);
        return;
    }
    exe::TacticalLibraryCarousel_StepBack(tacticalLibraryView);
    exe::TacticalLibraryScreen_RefreshEntryDetail(self);
    const s32 view3 = self->view;
    if (view3 == 5) {
        exe::TacticalLibraryScreen_ShowCurrentEntryDetail(self);
    }
    else if (view3 == 6) exe::TacticalLibraryScreen_ShowCurrentEntry(self);
    exe::TacticalLibraryScreen_UpdateTutorialMovie(self, s32(floatBits(0.001f)));
    const float x2 = self->view != 4 ? 0.0f : 0.013888889f;
    auto* guiScroller2 = &self->scroller;
    exe::GuiScroller_AttachContent(guiScroller2, 0);
    const float normalizedTextHeight2 = exe::TextContext_GetNormalizedTextHeight(self->guiText_A8);
    auto* size2 = exe::GuiWidget_GetSize(self->guiWidget_5AC);
    exe::GuiScroller_SetScrollRange(guiScroller2, normalizedTextHeight2 + x2 - size2->field_4);
}

// ---- functions whose arguments come in registers
void enter_515BC0(Cpu& c) { enterPrivate(c, 0, [&] { return TacticalLibraryScreen_Leave(incoming<TacticalLibraryScreen*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_TacticalLibraryScreen_ClearList), "auto_menu", "TacticalLibraryScreen_ClearList", GAME_MEMBER(TacticalLibraryScreen_ClearList)},
    {EXE_ROW(fn::other::TMPL_Rec2CVector_InsertN_0050da40), "auto_menu", "TMPL_Rec2CVector_InsertN", GAME_MEMBER(TMPL_Rec2CVector_InsertN)},
    {EXE_ROW(fn::menu::function_50DF40), "auto_menu", "function_50DF40", GAME_MEMBER(function_50DF40)},
    {EXE_ROW(fn::mission::findAward), "auto_menu", "AwardTable_FindRecord", GAME_MEMBER(AwardTable_FindRecord)},
    {EXE_ROW(fn::other::BSP_TacticalLibrary_IsMapUnlocked), "auto_menu", "TacticalLibrary_IsMapUnlocked", GAME_MEMBER(TacticalLibrary_IsMapUnlocked)},
    {EXE_ROW(fn::other::BSP_TacticalLibraryScreen_ToggleView), "auto_menu", "TacticalLibraryScreen_ToggleView", GAME_MEMBER(TacticalLibraryScreen_ToggleView)},
    {EXE_ROW(fn::other::BSP_TacticalLibraryScreen_UpdateTutorialMovie), "auto_menu", "TacticalLibraryScreen_UpdateTutorialMovie", GAME_MEMBER(TacticalLibraryScreen_UpdateTutorialMovie)},
    {EXE_ROW(fn::menu::TacticalLibraryScreen_OnListboxSelectionChanged), "auto_menu", "TacticalLibraryScreen_OnListboxSelectionChanged", GAME_MEMBER(TacticalLibraryScreen_OnListboxSelectionChanged)},
    {s32(game::exe::fn::other::BSP_TacticalLibraryScreen_Leave), "auto_menu", "TacticalLibraryScreen_Leave", enter_515BC0},
    {EXE_ROW(fn::other::BSP_TacticalLibraryScreen_StepCarousel), "auto_menu", "TacticalLibraryScreen_StepCarousel", GAME_MEMBER(TacticalLibraryScreen_StepCarousel)},
};
extern "C" const x32::Fn k3a_00515050 = GAME_MEMBER(TacticalLibraryScreen_UpdateTutorialMovie); extern "C" void k3_00515050(x32::Cpu& c) { k3a_00515050(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0050D900 = GAME_MEMBER(TacticalLibraryScreen_ClearList); extern "C" void k3_0050D900(x32::Cpu& c) { k3a_0050D900(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0050DA40 = GAME_MEMBER(TMPL_Rec2CVector_InsertN); extern "C" void k3_0050DA40(x32::Cpu& c) { k3a_0050DA40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0050FC30 = GAME_MEMBER(AwardTable_FindRecord); extern "C" void k3_0050FC30(x32::Cpu& c) { k3a_0050FC30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0050FD10 = GAME_MEMBER(TacticalLibrary_IsMapUnlocked); extern "C" void k3_0050FD10(x32::Cpu& c) { k3a_0050FD10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00511B40 = GAME_MEMBER(TacticalLibraryScreen_ToggleView); extern "C" void k3_00511B40(x32::Cpu& c) { k3a_00511B40(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
