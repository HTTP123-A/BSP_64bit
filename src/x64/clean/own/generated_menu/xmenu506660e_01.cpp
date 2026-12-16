// xmenu506660e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu506660e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu506660e {
namespace {
// 506660
void TacticalLibraryScreen_BuildOrderOfBattleList(TacticalLibraryScreen* self) {
    exe::GuiListbox_ClearRows(self->listbox);
    callVirtual(self->listbox.get(), 13 /* SetVisible */, {1});
    Object_4 local{};
    local.field_40.address = 0;
    local.field_44 = 0;
    local.field_48 = 0;
    local.field_30.address = 0;
    local.field_34 = 0;
    local.field_38 = 0;
    local.field_50.address = 0;
    local.field_54 = 0;
    local.field_58 = 0;
    u32 value = 0u;
    for (;;) {
        auto* child_460 = self->field_460.get();
        local.field_0 = floatOf(value);
        if (!child_460) break;
        const u32 value2 = (self->field_464 - s32(addressOf(child_460))) / 44;
        if (value >= value2) break;
        auto* child_4602 = self->field_460.get();
        const s32 value3 = at<s32>(self->field_460, s32(value) * 44 + 40);
        const s32 value4 = value3 - 1;
        if (value3 == 1) {
            exe::function_442190(&local.field_4C, &local);
        }
        else {
            const s32 value5 = value4 - 1;
            if (value4 == 1) {
                exe::function_442190(&local.field_3C, &local);
                ++value;
                continue;
            }
            if (value5 == 1) {
                exe::function_442190(&local.field_2C, &local);
                ++value;
                continue;
            }
        }
        ++value;
    }
    u32 value6 = 0u;
    for (;;) {
        auto* child_40 = local.field_40.get();
        if (!child_40 || value6 >= u32(local.field_44 - s32(addressOf(child_40)) >> 2)) break;
        exe::TacticalLibraryScreen_FillOrderOfBattleRow(self, child_40[s32(value6)]);
        ++value6;
    }
    u32 value_0 = 0u;
    for (;;) {
        auto* child_30 = local.field_30.get();
        if (!child_30 || value_0 >= u32(local.field_34 - s32(addressOf(child_30)) >> 2)) break;
        exe::TacticalLibraryScreen_FillOrderOfBattleRow(self, child_30[s32(value_0)]);
        ++value_0;
    }
    local.field_0 = floatOf(value_0);
    u32 value7 = 0u;
    for (;;) {
        auto* child_50 = local.field_50.get();
        if (!child_50 || value7 >= u32(local.field_54 - s32(addressOf(child_50)) >> 2)) break;
        exe::TacticalLibraryScreen_FillOrderOfBattleRow(self, child_50[s32(value7)]);
        ++value7;
    }
    auto* child_402 = local.field_40.get();
    s32 value_44 = local.field_44;
    if (child_402 && value_44 - s32(addressOf(child_402)) >> 2 != 0) {
        exe::GuiListbox_ScrollToItem(self->listbox, value6, s32(floatBits(0.023f)), 0);
        value_44 = local.field_44;
        child_402 = local.field_40.get();
    }
    auto* child_302 = local.field_30.get();
    s32 value_34 = local.field_34;
    if (child_302) {
        value_0 = bitsOf(local.field_0);
        if (value_34 - s32(addressOf(child_302)) >> 2 != 0) {
            exe::GuiListbox_ScrollToItem(self->listbox, value_0 + value6, s32(floatBits(0.023f)), 0);
            value_44 = local.field_44;
            child_402 = local.field_40.get();
            value_34 = local.field_34;
            child_302 = local.field_30.get();
        }
    }
    if (child_402 && value_44 - s32(addressOf(child_402)) >> 2 != 0) {
        local.field_C.construct(pointer<char>(kText_MenuItem_Text));
        auto* resolvedPosition = exe::GuiWidget_GetResolvedPosition(exe::GuiWidget_FindChildByName(exe::STL_inst(self->listbox, 0), &local.field_C, 1), &local.field_20);
        auto* guiWidget_128 = self->guiWidget_128.get();
        local.field_0 = resolvedPosition->x - 0.03f;
        local.field_4 = resolvedPosition->y - 0.055f;
        local.field_8 = resolvedPosition->z - 0.0f;
        local.field_14 = local.field_0;
        local.field_18 = local.field_4;
        local.field_1C = local.field_8;
        exe::GuiWidget_SetResolvedPosition(guiWidget_128, &local.field_14);
        local.field_C.destroy();
        callVirtual(self->guiWidget_128.get(), 13 /* SetVisible */, {1});
        value_34 = local.field_34;
        child_302 = local.field_30.get();
    }
    if (child_302 && value_34 - s32(addressOf(child_302)) >> 2 != 0) {
        local.field_C.construct(pointer<char>(kText_MenuItem_Text));
        auto* resolvedPosition2 = exe::GuiWidget_GetResolvedPosition(exe::GuiWidget_FindChildByName(exe::STL_inst(self->listbox, value6), &local.field_C, 1), &local.field_20);
        auto* guiWidget_12C = self->guiWidget_12C.get();
        local.field_8 = resolvedPosition2->x - 0.03f;
        local.field_4 = resolvedPosition2->y - 0.055f;
        local.field_0 = resolvedPosition2->z - 0.0f;
        local.field_14 = local.field_8;
        local.field_18 = local.field_4;
        local.field_1C = local.field_0;
        exe::GuiWidget_SetResolvedPosition(guiWidget_12C, &local.field_14);
        local.field_C.destroy();
        callVirtual(self->guiWidget_12C.get(), 13 /* SetVisible */, {1});
    }
    auto* child_502 = local.field_50.get();
    if (child_502 && local.field_54 - s32(addressOf(child_502)) >> 2 != 0) {
        local.field_C.construct(pointer<char>(kText_MenuItem_Text));
        auto* resolvedPosition3 = exe::GuiWidget_GetResolvedPosition(exe::GuiWidget_FindChildByName(exe::STL_inst(self->listbox, value_0 + value6), &local.field_C, 1), &local.field_20);
        auto* guiWidget_130 = self->guiWidget_130.get();
        local.field_8 = resolvedPosition3->x - 0.03f;
        local.field_4 = resolvedPosition3->y - 0.055f;
        local.field_0 = resolvedPosition3->z - 0.0f;
        local.field_14 = local.field_8;
        local.field_18 = local.field_4;
        local.field_1C = local.field_0;
        exe::GuiWidget_SetResolvedPosition(guiWidget_130, &local.field_14);
        local.field_C.destroy();
        callVirtual(self->guiWidget_130.get(), 13 /* SetVisible */, {1});
    }
    exe::GuiListbox_ResetHighlight(self->listbox, 1, 1);
    auto* child_503 = local.field_50.get();
    if (child_503) exe::free(child_503);
    auto* child_303 = local.field_30.get();
    local.field_50.address = 0;
    local.field_54 = 0;
    local.field_58 = 0;
    if (child_303) exe::free(child_303);
    auto* child_403 = local.field_40.get();
    local.field_30.address = 0;
    local.field_34 = 0;
    local.field_38 = 0;
    if (child_403) exe::free(child_403);
}

// 506F00
s32 TMPL_Copy_N2C(s32 i, s32 arg2, s32 arg3) {
    const s32 value = (arg2 - i) / 44;
    const s32 value2 = value * 44 + arg3;
    const s32 value3 = arg3 - i;
    for (; i != arg2; i += 44) exe::TMPL_Rec2C_Assign(i + value3, i);
    return value2;
}

// 506FD0
s32 TMPL_CopyBackward_N2C(s32 arg1, s32 arg2, s32 arg3) {
    const s32 value = (arg2 - arg1) / 44;
    const s32 value2 = arg3 - value * 44;
    if (arg1 != arg2) {
        const s32 value3 = arg3 - arg2;
        do {
            arg2 -= 44;
            exe::TMPL_Rec2C_Assign(arg2 + value3, arg2);
        } while (arg2 != arg1);
    }
    return value2;
}

// 5071B0
Object_8* function_5071B0(Object_8* self, Object_9* object) {
    auto* result = exe::function_4870F0();
    self->field_4.address = addressOf(result);
    self->field_8 = 0;
    auto* child_4 = object->field_4.get();
    exe::function_505FC0(self, self, *result, object, *child_4, object, child_4, object);
    return self;
}

// 509390
void TMPL_Rec6CVector_InsertN(Object_10* self, u32, s32 arg2, u32 arg3, s32 arg4) {
    struct { TacticalLibraryEntry part; u8 rest[4]; } tacticalLibraryEntry_{};
    TacticalLibraryEntry& tacticalLibraryEntry = tacticalLibraryEntry_.part;
    tacticalLibraryEntry.field_70.address = addressOf(self);
    exe::TMPL_Rec6C_CopyConstruct(&tacticalLibraryEntry, arg4);
    const s32 value_4 = self->field_4;
    u32 value{};
    if (value_4 == 0) {
        value = 0u;
    }
    else {
        const u32 value2 = (self->field_C - value_4) / 108;
        value = value2;
    }
    if (arg3 != 0u) {
        s32 value3{};
        if (value_4 == 0) {
            value3 = 0;
        }
        else {
            const s32 value4 = (self->field_8 - value_4) / 108;
            value3 = value4;
        }
        if (u32(s32(maxItems(108)) - value3) < arg3) exe::function_504F80();
        s32 value5{};
        if (value_4 == 0) {
            value5 = 0;
        }
        else {
            const s32 value6 = (self->field_8 - value_4) / 108;
            value5 = value6;
        }
        if (value >= u32(value5 + s32(arg3))) {
            const s32 value_8 = self->field_8;
            const u32 value7 = (value_8 - arg2) / 108;
            if (value7 >= arg3) {
                const s32 value8 = arg3 * 108;
                const s32 value9 = value_8 - value8;
                self->field_8 = exe::function_506ED0(self, value9, value_8, value_8);
                exe::function_505170(arg2, value9, value_8);
                exe::function_504A20(arg2, value8 + arg2, &tacticalLibraryEntry);
            }
            else {
                const s32 value10 = arg3 * 108;
                exe::function_506ED0(self, arg2, value_8, value10 + arg2);
                const s32 value_82 = self->field_8;
                const s32 value11 = (value_82 - arg2) / 108;
                exe::function_505EB0(self, value_82, s32(arg3) - value11, &tacticalLibraryEntry);
                self->field_8 += value10;
                exe::function_504A20(arg2, self->field_8 - value10, &tacticalLibraryEntry);
            }
        }
        else {
            const s32 value12 = value >> 1;
            auto* bad_alloc_std = u32(s32(maxItems(108)) - value12) >= value ? pointer<Bad_alloc_std>(s32(value) + value12) : nullptr;
            s32 value13{};
            if (value_4 == 0) {
                value13 = 0;
            }
            else {
                const s32 value14 = (self->field_8 - value_4) / 108;
                value13 = value14;
            }
            if (addressOf(bad_alloc_std) < u32(value13 + s32(arg3))) {
                bad_alloc_std = pointer<Bad_alloc_std>(exe::function_4F92E0(self) + s32(arg3));
            }
            const s32 result = exe::function_4F9BB0(bad_alloc_std);
            const s32 value_42 = self->field_4;
            tacticalLibraryEntry.field_6C = 0;
            const s32 result2 = exe::function_505EB0(self, exe::function_504B40(value_42, arg2, result, self, result, at<s32>(&tacticalLibraryEntry, 108)), arg3, &tacticalLibraryEntry);
            const s32 value_83 = self->field_8;
            tacticalLibraryEntry.field_6C = 0;
            exe::function_504B40(arg2, value_83, result2, self, result2, at<s32>(&tacticalLibraryEntry, 108));
            const s32 value_43 = self->field_4;
            s32 value15{};
            if (value_43 == 0) {
                value15 = 0;
            }
            else {
                const s32 value16 = (self->field_8 - value_43) / 108;
                value15 = value16;
            }
            const s32 value17 = s32(arg3) + value15;
            if (value_43 != 0) {
                exe::function_505AA0(value_43, self->field_8);
                exe::free(self->field_4);
            }
            self->field_C = s32(addressOf(bad_alloc_std)) * 108 + result;
            self->field_8 = value17 * 108 + result;
            self->field_4 = result;
        }
    }
    exe::TacticalLibraryEntry_Destruct(&tacticalLibraryEntry);
}

// 5096B0
void function_5096B0(s32 i, s32 arg2, s32 arg3) {
    for (; i != arg2; i += 44) exe::TMPL_Rec2C_Assign(i, arg3);
}

// 509830
AwardRecord* AwardRecord_CopyStringVectorPair(AwardRecord* self, String* from) {
    self->text00 = 0;
    self->field_4 = 0;
    as<String>(self)->assign(*from);
    exe::function_5071B0(&self->field_8, advance(from, 8));
    return self;
}

// 5098B0
TacticalLibraryScreen* TacticalLibraryScreen_Construct(TacticalLibraryScreen* self) {
    exe::FrontEndScreen_Construct(self);
    auto* simple3dScene = &self->handle;
    exe::Simple3dScene_Construct(simple3dScene);
    self->field_64 = kTable_BriefingScreen;
    self->widgetHandler = kTable_BriefingScreen_;
    self->w = kTable_TacticalLibraryScreen;
    simple3dScene->field_0 = kTable_TacticalLibraryScreen_;
    self->field_64 = kTable_TacticalLibraryScreen__;
    self->widgetHandler = kTable_TacticalLibraryScreen___;
    exe::GuiScroller_Construct(&self->scroller);
    exe::function_BF7CD1(&self->field_318, 8, 5, kFunction_NativeStringHeader_InitializeEmpty, kFunction_NativeString_DestroyStorage);
    exe::function_BF7CD1(&self->field_340, 8, 3, kFunction_NativeStringHeader_InitializeEmpty, kFunction_NativeString_DestroyStorage);
    exe::function_BF7CD1(&self->field_358, 8, 13, kFunction_NativeStringHeader_InitializeEmpty, kFunction_NativeString_DestroyStorage);
    self->field_3C8 = 0;
    self->field_3CC = 0;
    self->field_3D0 = 0;
    self->field_3D8.address = 0;
    self->field_3DC = 0;
    self->field_3E0 = 0;
    self->field_3E8 = 0;
    self->field_3EC = 0;
    self->field_3F0 = 0;
    self->field_3F8 = 0;
    self->field_3FC = 0;
    self->field_400 = 0;
    self->field_408 = 0;
    self->field_40C = 0;
    self->field_410 = 0;
    self->field_418 = 0;
    self->field_41C = 0;
    self->field_420 = 0;
    self->field_428 = 0;
    self->field_42C = 0;
    self->field_430 = 0;
    self->field_448 = 0;
    self->field_44C = 0;
    self->field_450 = 0;
    self->field_438 = 0.0f;
    self->field_434 = 0;
    self->field_460.address = 0;
    self->field_464 = 0;
    self->field_468 = 0;
    self->field_470 = 0;
    self->field_474 = 0;
    self->field_478 = 0;
    self->field_480 = 0;
    self->field_484 = 0;
    self->field_488 = 0;
    self->field_494 = 0;
    self->field_498 = 0;
    self->field_49C = 0;
    self->field_4A4 = 0;
    self->field_4A8 = 0;
    self->field_4AC = 0;
    self->field_5C4 = 0;
    self->field_5C8 = 0;
    self->field_5CC = 0;
    self->field_4BC = 0;
    self->field_4CC = 0;
    self->field_508 = 0;
    self->field_50C = 0;
    self->field_510 = 0;
    self->field_5A0 = 0;
    self->field_5A4 = 0;
    self->field_5A8 = 0;
    self->field_51C = 0;
    self->field_520 = 0;
    self->field_524 = 0;
    self->field_3C0 = 0;
    self->viewMode = 0;
    self->field_4B8 = 0;
    self->field_8C = 0.0f;
    self->field_4B4 = -1;
    self->field_70 = 0;
    self->field_74 = 0;
    self->field_78 = 0;
    self->models = 0;
    String string{};
    string.construct(pointer<char>(kText_white_tga));
    exe::LuaGlobals_SetFieldsNamedByStringEntries(g_F8D434, &string);
    string.destroy();
    self->field_C4 = 0;
    self->field_88 = 1e+02f;
    self->field_84 = 1e+02f;
    self->field_80 = 1e+02f;
    self->field_7C = 1e+02f;
    string.construct(pointer<char>(kText_ColourRemap_tga));
    exe::RenderResources_SetRemapTexture0(g_F8D39C, &string);
    string.destroy();
    string.construct(pointer<char>(kText_ColourRemap_tga));
    exe::RenderResources_SetRemapTexture1(g_F8D39C, &string);
    string.destroy();
    string.construct(pointer<char>(kText_ColourRemap_tga));
    exe::RenderResources_SetRemapTexture2(g_F8D39C, &string);
    string.destroy();
    string.construct(pointer<char>(kText_ColourRemap_tga));
    exe::RenderResources_SetRemapTexture3(g_F8D39C, &string);
    string.destroy();
    return self;
}

// 509DE0
// to polish: block left with break
void TacticalLibraryScreen_BuildMapEntries(TacticalLibraryScreen* self) {
    u32 value = 0u;
    s32 value2 = 0;
    Object_14 local{};
    Object_14 local2{};
    Object_15* object_15{};
    Object_16* object{};
    Object_17* child_4{};
    Object_14* object3{};
    Object_18* object2{};
    Object_17* lowerBound{};
    s32 stricmp{};
    for (;;) {
        auto* child_3D8 = self->field_3D8.get();
        if (!child_3D8) break;
        const u32 value3 = (self->field_3DC - s32(addressOf(child_3D8))) / 108;
        if (value >= value3) break;
        auto* child_3D82 = self->field_3D8.get();
        do {
            object_15 = g_E188A8.get();
            object = as<Object_16>(advance(self->field_3D8.get(), value2 + 40));
            object2 = as<Object_18>(advance(object_15, 1776));
            local2.field_C.address = object_15->field_6F4.address;
            lowerBound = exe::STL_CaseInsensitiveStringIntMap_LowerBound(object2, object);
            local.field_4.address = addressOf(lowerBound);
            child_4 = object2->field_4.get();
            local.field_0.address = addressOf(object2);
            if (lowerBound != child_4) {
                if (object->field_0 == 0) {
                    stricmp = lowerBound->field_C != 0 ? -1 : 0;
                }
                else {
                    if (lowerBound->field_C == 0) {
                        object3 = &local;
                        break;
                    }
                    stricmp = exe::stricmp(object->field_4, lowerBound->field_10);
                }
                if (stricmp >= 0) {
                    object3 = &local;
                    break;
                }
            }
            local2.field_4.address = object2->field_4.address;
            local2.field_0.address = addressOf(object2);
            object3 = &local2;
        } while (false);
        auto* child_42 = object3->field_4.get();
        if (child_42 != local2.field_C.get()) {
            auto* index = exe::STL_CaseInsensitiveStringIntMap_Index(object2, object);
            if (*index > 0) {
                auto* child_3D83 = self->field_3D8.get();
                ++value;
                const s32 value4 = value2 + 108;
                self->field_3D8->items_45[value2] = 0;
                value2 = value4;
                continue;
            }
        }
        auto* child_3D84 = self->field_3D8.get();
        ++value;
        const s32 value5 = value2 + 108;
        self->field_3D8->items_45[value2] = 1;
        value2 = value5;
    }
}

// 50A060
Object_20* function_50A060(Object_10* self, Object_20* object, s32 arg2, s32 arg3, s32 arg4) {
    const s32 value_4 = self->field_4;
    s32 value_42{};
    s32 value{};
    s32 value2{};
    if (value_4 != 0) {
        const s32 value_8 = self->field_8;
        const s32 value3 = (value_8 - value_4) / 108;
        if (value3 != 0) {
            const s32 value4 = (arg3 - value_4) / 108;
            value2 = value4;
            exe::TMPL_Rec6CVector_InsertN(self, arg2, arg3, 1, arg4);
            value_42 = self->field_4;
            value = value2 * 108 + value_42;
            object->field_0.address = addressOf(self);
            object->field_4 = value;
            return object;
        }
    }
    value2 = 0;
    exe::TMPL_Rec6CVector_InsertN(self, arg2, arg3, 1, arg4);
    value_42 = self->field_4;
    value = value2 * 108 + value_42;
    object->field_0.address = addressOf(self);
    object->field_4 = value;
    return object;
}

// 50A110
Object_22* function_50A110(Object_21* self, Object_22* object, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    if (arg3 != arg5) {
        const s32 n2C = exe::TMPL_Copy_N2C(arg5, self->field_8, arg3);
        exe::TMPL_Rec2C_DestroyRange(n2C, self->field_8, self, object);
        self->field_8 = n2C;
    }
    object->field_0 = arg2;
    object->field_4 = arg3;
    return object;
}

// 50A210
// to polish: 10 places without a name
AwardRecord* AwardRecord_CopyConstruct(AwardRecord* self, String* source) {
    self->text00 = 0;
    self->field_4 = 0;
    as<String>(self)->assign(*source);
    auto* string = as<String>(&self->field_8.field_4);
    auto* string2 = advance(source, 12);
    self->field_8.field_0 = at<s32>(source, 8);
    string->length = 0;
    string->characters.address = 0;
    string->assign(*string2);
    auto* string3 = &self->field_14;
    auto* string4 = advance(source, 20);
    string3->length = 0;
    string3->characters.address = 0;
    string3->assign(*string4);
    auto* string5 = &self->field_1C;
    auto* string6 = advance(source, 28);
    string5->length = 0;
    string5->characters.address = 0;
    string5->assign(*string6);
    self->field_24 = at<u8>(source, 36);
    exe::AwardRecord_CopyStringVectorPair(advance(self, 40), advance(source, 40));
    self->field_3C = at<s32>(source, 60);
    self->field_40 = at<s32>(source, 64);
    exe::STL_CheckedDwordVector_CopyConstruct(&self->values, advance(source, 68));
    return self;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_TacticalLibraryScreen_BuildOrderOfBattleList), "auto_menu", "TacticalLibraryScreen_BuildOrderOfBattleList", GAME_MEMBER(TacticalLibraryScreen_BuildOrderOfBattleList)},
    {EXE_ROW(fn::other::TMPL_Copy_N2C_00506f00), "auto_menu", "TMPL_Copy_N2C", GAME_CDECL(TMPL_Copy_N2C)},
    {EXE_ROW(fn::menu::TMPL_CopyBackward_N2C), "auto_menu", "TMPL_CopyBackward_N2C", GAME_CDECL(TMPL_CopyBackward_N2C)},
    {EXE_ROW(fn::menu::fn_5071B0), "auto_menu", "function_5071B0", GAME_MEMBER(function_5071B0)},
    {EXE_ROW(fn::other::TMPL_Rec6CVector_InsertN_00509390), "auto_menu", "TMPL_Rec6CVector_InsertN", GAME_MEMBER(TMPL_Rec6CVector_InsertN)},
    {EXE_ROW(fn::menu::fn_5096B0), "auto_menu", "function_5096B0", GAME_CDECL(function_5096B0)},
    {EXE_ROW(fn::other::BSP_AwardRecord_CopyStringVectorPair), "auto_menu", "AwardRecord_CopyStringVectorPair", GAME_MEMBER(AwardRecord_CopyStringVectorPair)},
    {EXE_ROW(fn::other::BSP_TacticalLibraryScreen_Construct), "auto_menu", "TacticalLibraryScreen_Construct", GAME_MEMBER(TacticalLibraryScreen_Construct)},
    {EXE_ROW(fn::other::BSP_TacticalLibraryScreen_BuildMapEntries), "auto_menu", "TacticalLibraryScreen_BuildMapEntries", GAME_MEMBER(TacticalLibraryScreen_BuildMapEntries)},
    {EXE_ROW(fn::menu::function_50A060), "auto_menu", "function_50A060", GAME_MEMBER(function_50A060)},
    {EXE_ROW(fn::menu::fn_50A110), "auto_menu", "function_50A110", GAME_MEMBER(function_50A110)},
    {EXE_ROW(fn::other::BSP_AwardRecord_CopyConstruct), "auto_menu", "AwardRecord_CopyConstruct", GAME_MEMBER(AwardRecord_CopyConstruct)},
};
extern "C" const x32::Fn k3a_00506660 = GAME_MEMBER(TacticalLibraryScreen_BuildOrderOfBattleList); extern "C" void k3_00506660(x32::Cpu& c) { k3a_00506660(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00506F00 = GAME_CDECL(TMPL_Copy_N2C); extern "C" void k3_00506F00(x32::Cpu& c) { k3a_00506F00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005071B0 = GAME_MEMBER(function_5071B0); extern "C" void k3_005071B0(x32::Cpu& c) { k3a_005071B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00509390 = GAME_MEMBER(TMPL_Rec6CVector_InsertN); extern "C" void k3_00509390(x32::Cpu& c) { k3a_00509390(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005096B0 = GAME_CDECL(function_5096B0); extern "C" void k3_005096B0(x32::Cpu& c) { k3a_005096B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00509830 = GAME_MEMBER(AwardRecord_CopyStringVectorPair); extern "C" void k3_00509830(x32::Cpu& c) { k3a_00509830(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005098B0 = GAME_MEMBER(TacticalLibraryScreen_Construct); extern "C" void k3_005098B0(x32::Cpu& c) { k3a_005098B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00509DE0 = GAME_MEMBER(TacticalLibraryScreen_BuildMapEntries); extern "C" void k3_00509DE0(x32::Cpu& c) { k3a_00509DE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0050A110 = GAME_MEMBER(function_50A110); extern "C" void k3_0050A110(x32::Cpu& c) { k3a_0050A110(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0050A210 = GAME_MEMBER(AwardRecord_CopyConstruct); extern "C" void k3_0050A210(x32::Cpu& c) { k3a_0050A210(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
