// by hand: fix_menu, 15.12.2026; the judge: weak
#include "h51fa50_calls.h"

namespace game::h51fa50 {
namespace {
// 51FA50
// to polish: block left with break, long
s32 CheatMenuScreen_BuildLines(CheatMenuScreen* self) {
    Object_4 local{};
    local.field_0 = 0;
    local.field_4 = 0;
    local.field_8 = 0;
    const s32 value_10 = self->field_10;
    String string{};
    String string2{};
    String string3{};
    String string4{};
    String string5{};
    String string6{};
    s32 length2{};
    char* characters{};
    if (value_10 == 0) {
        exe::NativeStringVector_Append(&local, exe::NativeString_Assign(&string, kText_Dump_Memory));
        string.destroy();
        auto* singleton = exe::DebugRenderFlags_GetSingleton(0);
        const s32 value = singleton->field_6 != 0 ? kText_On : kText_Off;
        auto* assign = exe::NativeString_Assign(&string3, value);
        exe::NativeStringVector_Append(&local, exe::NativeString_Concat(exe::NativeString_Assign(&string2, kText_Log_rendernodes), &string, assign));
        string.destroy();
        string2.destroy();
        string3.destroy();
        auto* object_6 = g_E188A8.get();
        const s32 value_18EC = object_6->field_18EC;
        s32 result{};
        if (value_18EC >= 0 && value_18EC <= 7) {
            result = exe::function_923080(at<s32>(pointer<u8>(at<s32>(object_6, value_18EC * 4 + 6348)), 40));
        }
        else {
            result = kText_NONE;
        }
        auto* assign2 = exe::NativeString_Assign(&string4, s32(game::exe::var::rdata::rdata_CE584C));
        exe::NativeStringVector_Append(&local, exe::NativeString_Concat(exe::NativeString_ConstructPrefixedHeader(&string2, kText_Change_Party, 7, exe::NativeString_Assign(&string, result)), &string3, assign2));
        string3.destroy();
        string2.destroy();
        string.destroy();
        string4.destroy();
        do {
            s32 length3{};
            char* characters2{};
            if (exe::DebugFeatureOwner_GetProfileCount(exe::DebugFeatureOwner_GetSingleton(0)) <= 0) {
                exe::NativeStringVector_Append(&local, exe::NativeString_Assign(&string6, kText_No_DebugFeatures));
                characters2 = string6.characters.get();
                if (!characters2) break;
                length3 = string6.length;
            }
            else {
                exe::NativeString_Assign(&string, s32(game::exe::var::rdata::rdata_CE584C));
                auto* copySelectedProfileName = exe::DebugFeatureOwner_CopySelectedProfileName(exe::DebugFeatureOwner_GetSingleton(0), &string6);
                s32 value_4 = copySelectedProfileName->field_4;
                if (value_4 == 0) value_4 = game::exe::var::data::data_E18DB4;
                auto* assign3 = exe::NativeString_Assign(&string5, value_4);
                exe::NativeStringVector_Append(&local, exe::NativeString_Concat(exe::NativeString_Concat(exe::NativeString_Assign(&string2, kText_DebugFeature), &string3, assign3), &string4, &string));
                string4.destroy();
                string3.destroy();
                string2.destroy();
                string5.destroy();
                string6.destroy();
                characters2 = string.characters.get();
                if (!characters2) break;
                length3 = string.length;
            }
            exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(characters2), characters2, length3 + 1, 1);
        } while (false);
        auto* singleton2 = exe::DebugFeatureOwner_GetSingleton(0);
        const s32 value2 = singleton2->field_2C != 0 ? kText_On : kText_Off;
        exe::NativeString_Assign(&string, value2);
        exe::NativeStringVector_Append(&local, exe::NativeString_Concat(exe::NativeString_Assign(&string5, kText_AI_Debug_Render), &string6, &string));
        string6.destroy();
        string5.destroy();
        string.destroy();
        s32 value3{};
        if (!exe::function_B0CF20()) {
            value3 = kText_Off;
        }
        else {
            value3 = kText_On;
        }
        auto* assign4 = exe::NativeString_Assign(&string4, value3);
        exe::NativeStringVector_Append(&local, exe::NativeString_Concat(exe::NativeString_Assign(&string5, kText_PostEffect), &string6, assign4));
        string6.destroy();
        string5.destroy();
        string4.destroy();
        auto* object_9 = g_E188D8.get();
        const s32 value4 = object_9 ? (object_9->field_150 > 0.0f ? kText_yes : kText_no) : kText_NA;
        auto* assign5 = exe::NativeString_Assign(&string4, value4);
        exe::NativeStringVector_Append(&local, exe::NativeString_Concat(exe::NativeString_Assign(&string5, kText_Invincible), &string6, assign5));
        string6.destroy();
        string5.destroy();
        string4.destroy();
        auto* orCreate = exe::Singleton00E19AAC_GetOrCreate(0);
        const s32 value5 = orCreate->field_18 != 0 ? kText_On : kText_Off;
        auto* assign6 = exe::NativeString_Assign(&string4, value5);
        exe::NativeStringVector_Append(&local, exe::NativeString_Concat(exe::NativeString_Assign(&string5, kText_DamageDebug), &string6, assign6));
        string6.destroy();
        string5.destroy();
        string4.destroy();
        auto* singleton3 = exe::DebugRenderFlags_GetSingleton(0);
        const s32 value6 = singleton3->field_4 != 0 ? kText_On : kText_Off;
        auto* assign7 = exe::NativeString_Assign(&string4, value6);
        exe::NativeStringVector_Append(&local, exe::NativeString_Concat(exe::NativeString_Assign(&string5, kText_ShowBoundings), &string6, assign7));
        string6.destroy();
        string5.destroy();
        string4.destroy();
        auto* singleton4 = exe::DebugRenderFlags_GetSingleton(0);
        const s32 value7 = singleton4->field_5 != 0 ? kText_On : kText_Off;
        auto* assign8 = exe::NativeString_Assign(&string4, value7);
        exe::NativeStringVector_Append(&local, exe::NativeString_Concat(exe::NativeString_Assign(&string5, kText_Shadow), &string6, assign8));
        string6.destroy();
        string5.destroy();
        string4.destroy();
        auto* assign9 = exe::NativeString_Assign(&string4, kText_On);
        exe::NativeStringVector_Append(&local, exe::NativeString_Concat(exe::NativeString_Assign(&string5, kText_ShowOcean), &string6, assign9));
        string6.destroy();
        string5.destroy();
        string4.destroy();
        const s32 value8 = g_E130B4 != 0 ? kText_On : kText_Off;
        auto* assign10 = exe::NativeString_Assign(&string4, value8);
        exe::NativeStringVector_Append(&local, exe::NativeString_Concat(exe::NativeString_Assign(&string5, kText_OceanUpdate), &string6, assign10));
        string6.destroy();
        string5.destroy();
        string4.destroy();
        const s32 value9 = g_E08658 != 0 ? kText_On : kText_Off;
        auto* assign11 = exe::NativeString_Assign(&string4, value9);
        exe::NativeStringVector_Append(&local, exe::NativeString_Concat(exe::NativeString_Assign(&string5, kText_ShowFoliage), &string6, assign11));
        string6.destroy();
        string5.destroy();
        string4.destroy();
        auto* singleton5 = exe::ModelEffectOptions_GetSingleton(0);
        const s32 value10 = singleton5->field_5 != 0 ? kText_On : kText_Off;
        auto* assign12 = exe::NativeString_Assign(&string4, value10);
        exe::NativeStringVector_Append(&local, exe::NativeString_Concat(exe::NativeString_Assign(&string5, kText_Hide_particles), &string6, assign12));
        string6.destroy();
        string5.destroy();
        string4.destroy();
        auto* singleton6 = exe::ModelEffectOptions_GetSingleton(0);
        const s32 value11 = singleton6->field_4 != 0 ? kText_On : kText_Off;
        auto* assign13 = exe::NativeString_Assign(&string4, value11);
        exe::NativeStringVector_Append(&local, exe::NativeString_Concat(exe::NativeString_Assign(&string5, kText_Don_t_update_particles), &string6, assign13));
        string6.destroy();
        string5.destroy();
        string4.destroy();
        const s32 value12 = g_E188A8->field_2193 != 0 ? kText_On : kText_Off;
        auto* assign14 = exe::NativeString_Assign(&string4, value12);
        exe::NativeStringVector_Append(&local, exe::NativeString_Concat(exe::NativeString_Assign(&string5, kText_Console), &string6, assign14));
        string6.destroy();
        string5.destroy();
        string4.destroy();
        const s32 value13 = g_E188A8->field_2190 != 0 ? kText_On : kText_Off;
        auto* assign15 = exe::NativeString_Assign(&string4, value13);
        exe::NativeStringVector_Append(&local, exe::NativeString_Concat(exe::NativeString_Assign(&string5, kText_PerfAnalyzer), &string6, assign15));
        string6.destroy();
        string5.destroy();
        string4.destroy();
        const s32 value14 = g_E188A8->field_2191 != 0 ? kText_On : kText_Off;
        auto* assign16 = exe::NativeString_Assign(&string4, value14);
        exe::NativeStringVector_Append(&local, exe::NativeString_Concat(exe::NativeString_Assign(&string5, kText_PerfMeter), &string6, assign16));
        string6.destroy();
        string5.destroy();
        string4.destroy();
        const s32 value15 = g_E188A8->field_2192 != 0 ? kText_On : kText_Off;
        auto* assign17 = exe::NativeString_Assign(&string4, value15);
        exe::NativeStringVector_Append(&local, exe::NativeString_Concat(exe::NativeString_Assign(&string5, kText_NewPerfMeter), &string6, assign17));
        string6.destroy();
        string5.destroy();
        string4.destroy();
        exe::NativeStringVector_Append(&local, exe::NativeString_Assign(&string6, kText_ScriptWatchRefresh));
        string6.destroy();
        exe::NativeStringVector_Append(&local, exe::NativeString_Assign(&string6, kText_Next_Mission_Phase));
        string6.destroy();
        exe::NativeStringVector_Append(&local, exe::NativeString_Assign(&string6, kText_ScriptCheats));
        string6.destroy();
        exe::NativeStringVector_Append(&local, exe::NativeString_Assign(&string6, kText_DebugRecon));
        string6.destroy();
        exe::NativeStringVector_Append(&local, exe::NativeString_Assign(&string6, kText_Save));
        string6.destroy();
        exe::NativeStringVector_Append(&local, exe::NativeString_Assign(&string6, kText_QuitScene));
        string6.destroy();
        exe::NativeStringVector_Append(&local, exe::NativeString_Assign(&string6, kText_Quit));
        string6.destroy();
        exe::NativeStringVector_Append(&local, exe::NativeString_Assign(&string6, kText_Back));
        characters = string6.characters.get();
        if (!characters) {
            exe::DebugTextList_SetLines(&self->field_20, &local, 0);
            exe::NativeStringVector_Resize(&local, 0);
            return exe::free(local.field_0);
        }
        length2 = string6.length;
    }
    else {
        if (value_10 != 1) {
            exe::DebugTextList_SetLines(&self->field_20, &local, 0);
            exe::NativeStringVector_Resize(&local, 0);
            return exe::free(local.field_0);
        }
        exe::NativeString_Assign(&string, kText_Execute);
        exe::NativeStringVector_Append(&local, &string);
        string.destroy();
        auto* fromInt = exe::NativeString_FromInt(&string3, self->field_8);
        s32 value_42 = fromInt->field_4;
        if (value_42 == 0) value_42 = game::exe::var::data::data_E18DB4;
        auto* assign18 = exe::NativeString_Assign(&string4, value_42);
        exe::NativeStringVector_Append(&local, exe::NativeString_Concat(exe::NativeString_Assign(&string5, kText_Function), &string6, assign18));
        string6.destroy();
        string5.destroy();
        string4.destroy();
        string3.destroy();
        const s32 value16 = self->field_C != 0 ? kText_On_ : kText_Off_;
        auto* assign19 = exe::NativeString_Assign(&string4, value16);
        exe::NativeStringVector_Append(&local, exe::NativeString_Concat(exe::NativeString_Assign(&string5, kText_Shift), &string6, assign19));
        string6.destroy();
        string5.destroy();
        string4.destroy();
        const s32 value17 = self->field_D != 0 ? kText_On_ : kText_Off_;
        auto* assign20 = exe::NativeString_Assign(&string4, value17);
        exe::NativeStringVector_Append(&local, exe::NativeString_Concat(exe::NativeString_Assign(&string5, kText_Ctrl), &string6, assign20));
        string6.destroy();
        string5.destroy();
        string4.destroy();
        const s32 value18 = self->field_E != 0 ? kText_On_ : kText_Off_;
        auto* assign21 = exe::NativeString_Assign(&string4, value18);
        exe::NativeStringVector_Append(&local, exe::NativeString_Concat(exe::NativeString_Assign(&string5, kText_Alt), &string6, assign21));
        string6.destroy();
        string5.destroy();
        string4.destroy();
        exe::NativeString_Assign(&string, kText_Back);
        exe::NativeStringVector_Append(&local, &string);
        characters = string.characters.get();
        if (!characters) {
            exe::DebugTextList_SetLines(&self->field_20, &local, 0);
            exe::NativeStringVector_Resize(&local, 0);
            return exe::free(local.field_0);
        }
        length2 = string.length;
    }
    exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(characters), characters, length2 + 1, 1);
    exe::DebugTextList_SetLines(&self->field_20, &local, 0);
    exe::NativeStringVector_Resize(&local, 0);
    return exe::free(local.field_0);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::CheatMenuScreen_BuildLines), "auto_menu", "CheatMenuScreen_BuildLines", GAME_MEMBER(CheatMenuScreen_BuildLines)},
};
const bool installed = install(rows);
}  // namespace
}
