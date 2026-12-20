// by hand: fix_network, 15.12.2026; the judge: weak
#include "own/auto/checked_iterators.h"
#include "h690fd0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h690fd0 {
namespace {
// 690FD0
// to polish: block left with break, long
void AwardTracker_TriggerHint(AwardTracker* self, String* name, s32 forced) {
    const s32 blocks = self->blocks;
    struct { WideString part; u8 rest[12]; } wideString_{};
    WideString& wideString = wideString_.part;
    wideString.awardTracker_28.address = addressOf(self);
    if (blocks == 0) {
        const s32 global_F8898C = g_F8898C;
        if (global_F8898C == 0 || (u8(forced) == 0 && global_F8898C == 1)) return;
    }
    else {
        self->blocks = 0;
    }
    auto* awardTracker = advance(self, 48);
    wideString.field_20.characters.address = self->sizedStoragePool_34.address;
    auto* hintDefinition = exe::AwardTracker_FindHintDefinition(awardTracker, &wideString.field_2C, name);
    checked::checkIteratorOwner(at<u32>(hintDefinition, 0), addressOf(awardTracker));
    if (hintDefinition->sizedStoragePool_4.get() == wideString.field_20.characters.get()) return;
    do {
        exe::HintDefinition_CopyConstruct(&wideString.field_5C, exe::function_5FFB20(awardTracker, name));
        const s32 length2 = self->activeHint.length;
        auto* string2 = &self->activeHint;
        wideString.field_58.address = addressOf(string2);
        if (length2 != 0) {
            exe::HintDefinition_CopyConstruct(&wideString.field_184, exe::function_5FFB20(awardTracker, string2));
            if (wideString.field_298 != 0 || part<u8>(wideString.field_170, 0) == 0) {
                const s32 value_AC = wideString.field_AC;
                const s32 value_1D4 = wideString.field_1D4;
                if ((u8(forced) == 0 || u8(value_AC) == 0 || u8(value_1D4) == 0) && g_E198C4->field_E4->field_4 == 0) {
                    if (u8(value_AC) != 0 || u8(value_1D4) == 0) {
                        exe::HintDefinition_Destruct(&wideString.field_184);
                        break;
                    }
                }
                else {
                    exe::STL_Deque_NativeString_PushBack(&self->hints, name);
                }
                exe::HintDefinition_Destruct(&wideString.field_184);
                exe::HintDefinition_Destruct(&wideString.field_5C);
                return;
            }
            exe::HintDefinition_Destruct(&wideString.field_184);
        }
    } while (false);
    if (exe::NativeString_EqualsCStringInsensitive(&wideString.field_174, kText_unique) && exe::AwardTracker_StoredHintListContains(&g_E188A8->field_650, name)) {
        exe::HintDefinition_Destruct(&wideString.field_5C);
        return;
    }
    if (exe::NativeString_EqualsCStringInsensitive(&wideString.field_174, kText_missionunique)) {
        auto* child_0 = wideString.awardTracker_28->field_4C->field_0.get();
        for (;;) {
            auto* awardTracker_28 = wideString.awardTracker_28.get();
            auto* child_4C = awardTracker_28->field_4C.get();
            checked::checkIterator(addressOf(advance(awardTracker_28, 72)) == addressOf(advance(awardTracker_28, 72)));
            if (child_0 == child_4C) break;
            checked::checkIterator(child_0 != awardTracker_28->field_4C.get());
            auto* string3 = &child_0->field_8;
            wideString.field_10.length = 0;
            wideString.field_10.characters.address = 0;
            char* characters{};
            if (&wideString.field_10 == string3) {
                characters = nullptr;
            }
            else {
                exe::NativeString_Resize(&wideString.field_10, string3->length, 1);
                characters = wideString.field_10.characters.get();
                if (string3->length != 0) std::memcpy(characters, string3->characters.get(), u32(wideString.field_10.length));
            }
            wideString.field_3F = exe::NativeString_EqualsInsensitive(&wideString.field_10, name);
            if (characters) {
                const s32 value = wideString.field_10.length + 1;
                exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(0), characters, value, 1);
            }
            if (wideString.field_3F != 0) {
                exe::HintDefinition_Destruct(&wideString.field_5C);
                return;
            }
            checked::checkIterator(child_0 != wideString.awardTracker_28->field_4C.get());
            child_0 = child_0->field_0.get();
        }
    }
    auto* characters2 = wideString.field_174.characters.get();
    if (characters2 && exe::stricmp(characters2, kText_cooldown) == 0 && wideString.field_17C != 0) {
        auto* awardTracker_282 = wideString.awardTracker_28.get();
        auto* awardTracker2 = advance(awardTracker_282, 60);
        wideString.field_20.characters.address = awardTracker_282->sizedStoragePool_40.address;
        auto* cooldown = exe::AwardTracker_FindCooldown(awardTracker2, &wideString.field_10, name);
        checked::checkIteratorOwner(at<u32>(cooldown, 0), addressOf(awardTracker2));
        if (cooldown->sizedStoragePool_4.get() != wideString.field_20.characters.get()) {
            exe::HintDefinition_Destruct(&wideString.field_5C);
            return;
        }
        wideString.field_34.length = bitsOf(float(wideString.field_17C));
        auto* orInsert = exe::WeatherFloatMap_LookupOrInsert(awardTracker2, name);
        *orInsert = floatOf(wideString.field_34.length);
    }
    String string{};
    do {
        bool leave = false;
        wideString.field_2C.length = 0;
        wideString.field_2C.characters.address = 0;
        wideString.field_18.length = 0;
        wideString.field_18.characters.address = 0;
        exe::NativeString_Assign(&wideString.field_10, s32(game::exe::var::strings::empty));
        char* characters3{};
        if (wideString.field_6C == 0) {
            bool leave2 = false;
            bool yes{};
            do {
                auto* object_10 = g_E188A8.get();
                const s32 value_18EC = object_10->field_18EC;
                Object_13* object = pointer<Object_13>(at<s32>(object_10, value_18EC * 4 + 6348));
                String* string4{};
                if (object->field_28 == 0) {
                    if (wideString.field_8C.length != 0) {
                        exe::NativeString_AssignHeader(&wideString.field_2C, &wideString.field_7C);
                        exe::NativeString_AssignHeader(&wideString.field_18, &wideString.field_8C);
                        if (g_F88A30 == 0) {
                            exe::NativeString_Concat(&wideString.field_18, &wideString.field_8, exe::NativeString_Assign(&wideString.field_20, kText_pc));
                            exe::NativeString_DestroyStorage(&wideString.field_20);
                            wideString.length = 0;
                            wideString.text.address = 0;
                            exe::Localization_ResolveKeyList(g_F8BC4C, &wideString, &wideString.field_8);
                            auto* text2 = wideString.text.get();
                            if (!text2) text2 = pointer<char>(game::exe::var::data::data_E198D8);
                            const bool notEqualCaseInsensitive = exe::NativeString_NotEqualCaseInsensitive(exe::NativeString_ConstructFromWideLowBytes(&wideString.field_34, text2), &wideString.field_8);
                            exe::NativeString_DestroyStorage(&wideString.field_34);
                            if (notEqualCaseInsensitive) exe::NativeString_AssignHeader(&wideString.field_18, &wideString.field_8);
                            exe::WideString_Destruct(&wideString);
                            exe::NativeString_DestroyStorage(&wideString.field_8);
                        }
                        string4 = &wideString.field_84;
                        exe::NativeString_AssignHeader(&wideString.field_10, string4);
                        characters3 = wideString.field_10.characters.get();
                        leave2 = true;
                        break;
                    }
                    if (at<s32>(&wideString, value_18EC * 24 + 184) == 0) {
                        yes = wideString.field_A4.length == 0;
                        break;
                    }
                    exe::NativeString_AssignHeader(&wideString.field_2C, advance(&wideString, value_18EC * 24 + 176));
                    exe::NativeString_AssignHeader(&wideString.field_18, advance(&wideString, g_E188A8->field_18EC * 24 + 184));
                    if (g_F88A30 == 0) {
                        exe::NativeString_Concat(&wideString.field_18, &wideString.field_8, exe::NativeString_Assign(&wideString.field_20, kText_pc));
                        exe::NativeString_DestroyStorage(&wideString.field_20);
                        wideString.length = 0;
                        wideString.text.address = 0;
                        exe::Localization_ResolveKeyList(g_F8BC4C, &wideString, &wideString.field_8);
                        auto* text3 = wideString.text.get();
                        if (!text3) text3 = pointer<char>(game::exe::var::data::data_E198D8);
                        const bool notEqualCaseInsensitive2 = exe::NativeString_NotEqualCaseInsensitive(exe::NativeString_ConstructFromWideLowBytes(&wideString.field_34, text3), &wideString.field_8);
                        exe::NativeString_DestroyStorage(&wideString.field_34);
                        if (notEqualCaseInsensitive2) exe::NativeString_AssignHeader(&wideString.field_18, &wideString.field_8);
                        exe::WideString_Destruct(&wideString);
                        exe::NativeString_DestroyStorage(&wideString.field_8);
                    }
                }
                else {
                    if (object->field_28 != 1) {
                        characters3 = wideString.field_10.characters.get();
                        leave2 = true;
                        break;
                    }
                    if (wideString.field_A4.length != 0) {
                        exe::NativeString_AssignHeader(&wideString.field_2C, &wideString.field_94);
                        exe::NativeString_AssignHeader(&wideString.field_18, &wideString.field_A4);
                        if (g_F88A30 == 0) {
                            exe::NativeString_Concat(&wideString.field_18, &wideString.field_8, exe::NativeString_Assign(&wideString.field_20, kText_pc));
                            exe::NativeString_DestroyStorage(&wideString.field_20);
                            wideString.length = 0;
                            wideString.text.address = 0;
                            exe::Localization_ResolveKeyList(g_F8BC4C, &wideString, &wideString.field_8);
                            auto* text4 = wideString.text.get();
                            if (!text4) text4 = pointer<char>(game::exe::var::data::data_E198D8);
                            const bool notEqualCaseInsensitive3 = exe::NativeString_NotEqualCaseInsensitive(exe::NativeString_ConstructFromWideLowBytes(&wideString.field_34, text4), &wideString.field_8);
                            exe::NativeString_DestroyStorage(&wideString.field_34);
                            if (notEqualCaseInsensitive3) exe::NativeString_AssignHeader(&wideString.field_18, &wideString.field_8);
                            exe::WideString_Destruct(&wideString);
                            exe::NativeString_DestroyStorage(&wideString.field_8);
                        }
                        string4 = &wideString.field_9C;
                        exe::NativeString_AssignHeader(&wideString.field_10, string4);
                        characters3 = wideString.field_10.characters.get();
                        leave2 = true;
                        break;
                    }
                    if (at<s32>(&wideString, value_18EC * 24 + 184) == 0) {
                        yes = wideString.field_8C.length == 0;
                        break;
                    }
                    exe::NativeString_AssignHeader(&wideString.field_2C, advance(&wideString, value_18EC * 24 + 176));
                    exe::NativeString_AssignHeader(&wideString.field_18, advance(&wideString, g_E188A8->field_18EC * 24 + 184));
                    if (g_F88A30 == 0) {
                        exe::NativeString_Concat(&wideString.field_18, &wideString.field_8, exe::NativeString_Assign(&wideString.field_20, kText_pc));
                        exe::NativeString_DestroyStorage(&wideString.field_20);
                        wideString.length = 0;
                        wideString.text.address = 0;
                        exe::Localization_ResolveKeyList(g_F8BC4C, &wideString, &wideString.field_8);
                        auto* text5 = wideString.text.get();
                        if (!text5) text5 = pointer<char>(game::exe::var::data::data_E198D8);
                        const bool notEqualCaseInsensitive4 = exe::NativeString_NotEqualCaseInsensitive(exe::NativeString_ConstructFromWideLowBytes(&wideString.field_34, text5), &wideString.field_8);
                        exe::NativeString_DestroyStorage(&wideString.field_34);
                        if (notEqualCaseInsensitive4) exe::NativeString_AssignHeader(&wideString.field_18, &wideString.field_8);
                        exe::WideString_Destruct(&wideString);
                        exe::NativeString_DestroyStorage(&wideString.field_8);
                    }
                }
                string4 = as<String>(advance(&wideString, g_E188A8->field_18EC * 24 + 192));
                exe::NativeString_AssignHeader(&wideString.field_10, string4);
                characters3 = wideString.field_10.characters.get();
                leave2 = true;
                break;
            } while (false);
            if (!leave2) {
                if (yes) {
                    characters3 = wideString.field_10.characters.get();
                }
                else {
                    leave = true;
                }
            }
        }
        else {
            exe::NativeString_Resize(&wideString.field_2C, wideString.field_5C.title, 1);
            if (wideString.field_5C.title != 0) {
                std::memcpy(wideString.field_2C.characters.get(), pointer<void>(wideString.field_60), u32(wideString.field_2C.length));
            }
            exe::NativeString_Resize(&wideString.field_18, wideString.field_6C, 1);
            if (wideString.field_6C != 0) {
                std::memcpy(wideString.field_18.characters.get(), pointer<void>(wideString.field_70), u32(wideString.field_18.length));
            }
            if (g_F88A30 == 0) {
                exe::NativeString_Concat(&wideString.field_18, &wideString.field_8, exe::NativeString_Assign(&wideString.field_34, kText_pc));
                wideString.field_34.destroy();
                wideString.length = 0;
                wideString.text.address = 0;
                exe::Localization_ResolveKeyList(g_F8BC4C, &wideString, &wideString.field_8);
                auto* text6 = wideString.text.get();
                if (!text6) text6 = pointer<char>(game::exe::var::data::data_E198D8);
                const s32 value2 = exe::NativeString_NotEqualCaseInsensitive(exe::NativeString_ConstructFromWideLowBytes(&wideString.field_20, text6), &wideString.field_8);
                wideString.field_20.destroy();
                if (u8(value2) != 0) exe::NativeString_AssignHeader(&wideString.field_18, &wideString.field_8);
                auto* text7 = wideString.text.get();
                if (text7) {
                    const s32 value3 = wideString.length * 2 + 2;
                    exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(text7), text7, value3, 1);
                }
                wideString.field_8.destroy();
            }
            exe::NativeString_Resize(&wideString.field_10, wideString.field_74, 1);
            if (wideString.field_74 == 0) {
                characters3 = wideString.field_10.characters.get();
            }
            else {
                characters3 = wideString.field_10.characters.get();
                std::memcpy(characters3, pointer<void>(wideString.field_78), u32(wideString.field_10.length));
            }
        }
        if (leave) break;
        auto* awardTracker_283 = wideString.awardTracker_28.get();
        const s32 length3 = awardTracker_283->field_1C.length;
        auto* string5 = &awardTracker_283->field_1C;
        wideString.field_34.length = wideString.field_180;
        if (length3 != 0) {
            exe::HintDefinition_CopyConstruct(&wideString.field_184, exe::function_5FFB20(advance(awardTracker_283, 48), string5));
            wideString.field_8.length = exe::function_54D3C0(g_E198C4->hudHintsScreen_A8);
            if (awardTracker_283->field_24 * 0.25f > float(wideString.field_8.length)) {
                if (!exe::NativeString_EqualsCStringInsensitive(&wideString.field_29C, kText_unique)) {
                    if (exe::NativeString_EqualsCStringInsensitive(&wideString.field_29C, kText_missionunique)) {
                        exe::RenderAliasList_AppendCopiedString(&awardTracker_283->field_48, string5);
                        if (exe::NativeString_EqualsInsensitive(string5, name) != 0) {
                            exe::HintDefinition_Destruct(&wideString.field_184);
                            break;
                        }
                    }
                }
                else {
                    exe::AwardTracker_StoredHintList_PushBack(&g_E188A8->field_650, string5);
                    if (exe::NativeString_EqualsInsensitive(string5, name) != 0) {
                        exe::HintDefinition_Destruct(&wideString.field_184);
                        break;
                    }
                }
            }
            exe::HintDefinition_Destruct(&wideString.field_184);
        }
        exe::HudHintsScreen_Dismiss(g_E198C4->hudHintsScreen_A8);
        if (wideString.field_10.length != 0) {
            auto* p = characters3 ? characters3 : pointer<char>(game::exe::var::data::data_E198D4);
            s32 value4{};
            if (exe::LuaMachine_RunString(g_E188A8->field_1A08->luaMachine_4, p, 0, 0, 2) == 0) {
                if (!characters3) characters3 = pointer<char>(game::exe::var::data::data_E198D4);
                value4 = kText_s_lua_parancs_vegrehajtva_a_HintSystembe;
            }
            else {
                if (!characters3) characters3 = pointer<char>(game::exe::var::data::data_E198D4);
                value4 = kText_Nem_sikerult_vegrehajtani_a_s_lua_paranc;
            }
            exe::function_4254B0(value4, characters3);
        }
        const u32 value_170 = wideString.field_170;
        if (u8(value_170 >> 8) == 0) {
            exe::HudHintsScreen_ShowHint(g_E198C4->hudHintsScreen_A8, value_170, &wideString.field_18, &wideString.field_2C, wideString.field_34.length);
        }
        auto* awardTracker3 = advance(awardTracker_283, 48);
        String* string6 = pointer<String>(exe::function_5FFB20(awardTracker3, name) + 8);
        wideString.length = 0;
        wideString.text.address = 0;
        as<String>(&wideString)->assign(*string6);
        if (exe::NativeString_EqualsCStringInsensitive(exe::function_5FFB20(awardTracker3, name) + 8, kText_hints_missionhint)) {
            auto* constructPrefixedHeader = exe::NativeString_ConstructPrefixedHeader(&wideString.field_20, kText_AAAAAA, 0, &wideString);
            as<String>(&wideString)->assign(*constructPrefixedHeader);
            wideString.field_20.destroy();
        }
        auto* awardTracker_284 = wideString.awardTracker_28.get();
        const s32 value_98 = awardTracker_284->field_98;
        void* p2 = &awardTracker_284->field_94;
        auto* result = exe::function_5FD4B0(p2, &wideString.field_20, &wideString);
        checked::checkIteratorOwner(at<u32>(result, 0), addressOf(p2));
        if (result->field_4 == value_98) {
            wideString.field_4C.field_4.address = addressOf(exe::PooledStringList_AllocateSentinel());
            wideString.field_54 = 0;
            wideString.field_40.field_4.address = addressOf(exe::PooledStringList_AllocateSentinel());
            wideString.field_48 = 0;
            auto* p3 = (*wideString.field_4C.field_4.get()).get();
            const s32 allocateCopy = exe::NativeRenderResourceAliasNode_AllocateCopy(p3, at<s32>(p3, 4), name);
            exe::NativeAliasList_GrowCount(&wideString.field_4C, 1);
            at<s32>(p3, 4) = allocateCopy;
            *pointer<Object_16>(allocateCopy)->field_4.get() = allocateCopy;
            auto* p4 = (*wideString.field_40.field_4.get()).get();
            const s32 allocateCopy2 = exe::NativeRenderResourceAliasNode_AllocateCopy(p4, at<s32>(p4, 4), name);
            exe::NativeAliasList_GrowCount(&wideString.field_40, 1);
            at<s32>(p4, 4) = allocateCopy2;
            *pointer<Object_16>(allocateCopy2)->field_4.get() = allocateCopy2;
            auto* subscript = exe::STL_StringMapCI_Subscript(p2, &wideString);
            if (subscript != &wideString.field_4C) {
                auto* child_4 = wideString.field_4C.field_4.get();
                wideString.field_20.characters.address = (*child_4).address;
                exe::PooledStringList_ClearStorage(subscript);
                exe::RenderAliasList_InsertRange(subscript, subscript, *subscript->field_4.get(), &wideString.field_4C, wideString.field_20.characters, &wideString.field_4C, child_4, wideString.field_58);
            }
            auto* subscript2 = exe::STL_StringMapCI_Subscript(&wideString.awardTracker_28->field_7C, &wideString);
            if (subscript2 != &wideString.field_40) {
                auto* child_42 = wideString.field_40.field_4.get();
                wideString.field_20.characters.address = (*child_42).address;
                exe::PooledStringList_ClearStorage(subscript2);
                exe::RenderAliasList_InsertRange(subscript2, subscript2, *subscript2->field_4.get(), &wideString.field_40, wideString.field_20.characters, &wideString.field_40, child_42, wideString.field_58);
            }
            exe::PooledStringList_ClearStorage(&wideString.field_40);
            exe::free(wideString.field_40.field_4);
            wideString.field_40.field_4.address = 0;
            exe::PooledStringList_ClearStorage(&wideString.field_4C);
            exe::free(wideString.field_4C.field_4);
            wideString.field_4C.field_4.address = 0;
        }
        else {
            auto* subscript3 = as<Object_17>(exe::STL_StringMapCI_Subscript(p2, &wideString));
            auto* p5 = (*subscript3->field_4.get()).get();
            bool leave3 = false;
            for (;;) {
                auto* subscript4 = as<Object_18>(exe::STL_StringMapCI_Subscript(p2, &wideString));
                wideString.field_20.characters.address = subscript4->sizedStoragePool_4.address;
                checked::checkIterator(addressOf(subscript3) == addressOf(subscript4));
                if (p5 == wideString.field_20.characters.get()) break;
                checked::checkIterator(addressOf(p5) != subscript3->field_4.address);
                if (exe::NativeString_EqualsInsensitive(p5 + 8, name) != 0) {
                    exe::RenderAliasList_EraseNode(exe::STL_StringMapCI_Subscript(p2, &wideString), &wideString.field_20, subscript3, p5);
                    leave3 = true;
                    break;
                }
                checked::checkIterator(addressOf(p5) != subscript3->field_4.address);
                p5 = pointer<char>(at<s32>(p5, 0));
            }
            if (!leave3) {
                auto* subscript5 = exe::STL_StringMapCI_Subscript(&wideString.awardTracker_28->field_7C, &wideString);
                auto* p6 = (*subscript5->field_4.get()).get();
                wideString.field_8.length = exe::NativeRenderResourceAliasNode_AllocateCopy(p6, at<s32>(p6, 4), name);
                exe::NativeAliasList_GrowCount(subscript5, 1);
                const s32 length4 = wideString.field_8.length;
                at<s32>(p6, 4) = length4;
                *pointer<Object_16>(length4)->field_4.get() = length4;
            }
            auto* subscript6 = exe::STL_StringMapCI_Subscript(p2, &wideString);
            auto* p7 = (*subscript6->field_4.get()).get();
            const s32 allocateCopy3 = exe::NativeRenderResourceAliasNode_AllocateCopy(p7, at<s32>(p7, 4), name);
            exe::NativeAliasList_GrowCount(subscript6, 1);
            at<s32>(p7, 4) = allocateCopy3;
            *pointer<Object_16>(allocateCopy3)->field_4.get() = allocateCopy3;
        }
        bool leave4 = false;
        AwardTracker* awardTracker_285{};
        do {
            const u32 value5 = u16(wideString.field_170);
            awardTracker_285 = wideString.awardTracker_28.get();
            if (u8(value5) != 0 || wideString.field_34.length != 0 || u8(value5 >> 8) != 0) {
                if (part<u8>(wideString.field_170, 2) == 0) {
                    exe::AwardTracker_StoredHintList_PushBack(&g_E188A8->field_650, name);
                }
                else {
                    string.length = 0;
                    string.characters.address = 0;
                    string.assign(*name);
                    exe::AwardTracker_TouchRecentHint(awardTracker_285, string.length, string.characters);
                }
                const u32 value6 = u16(wideString.field_170);
                float x{};
                if (u8(value6) == 0 && u8(value6 >> 8) == 0) {
                    if (wideString.field_34.length == 0) break;
                    auto* string7 = &awardTracker_285->field_1C;
                    string7->assign(*name);
                    x = float(exe::function_54D3C0(g_E198C4->hudHintsScreen_A8));
                }
                else {
                    auto* characters4 = wideString.field_174.characters.get();
                    if (characters4) {
                        if (exe::stricmp(characters4, kText_unique) == 0) {
                            exe::AwardTracker_StoredHintList_PushBack(&g_E188A8->field_650, name);
                        }
                        else {
                            auto* characters5 = wideString.field_174.characters.get();
                            if (characters5 && exe::stricmp(characters5, kText_missionunique) == 0) {
                                auto* awardTracker_286 = wideString.awardTracker_28.get();
                                auto* child_4C2 = awardTracker_286->field_4C.get();
                                wideString.field_8.length = exe::NativeRenderResourceAliasNode_AllocateCopy(child_4C2, child_4C2->field_4, name);
                                exe::NativeAliasList_GrowCount(&awardTracker_286->field_48, 1);
                                const s32 length5 = wideString.field_8.length;
                                child_4C2->field_4 = length5;
                                awardTracker_285 = wideString.awardTracker_28.get();
                                *pointer<Object_16>(length5)->field_4.get() = length5;
                            }
                        }
                    }
                    auto* string8 = &awardTracker_285->field_1C;
                    exe::NativeString_Resize(string8, 0, 0);
                    auto* characters6 = string8->characters.get();
                    if (characters6) std::memcpy(characters6, pointer<void>(game::exe::var::strings::empty), u32(string8->length));
                    x = 0.0f;
                }
                awardTracker_285->field_24 = x;
                leave4 = true;
                break;
            }
        } while (false);
        if (!leave4) {
            exe::NativeString_AssignCString(&awardTracker_285->field_1C, s32(game::exe::var::strings::empty));
            auto* string9 = &awardTracker_285->field_28;
            awardTracker_285->field_24 = 0.0f;
            string9->assign(*name);
        }
        auto* child_58 = wideString.field_58.get();
        child_58->assign(*name);
        as<String>(&wideString)->destroy();
        wideString.field_10.destroy();
        wideString.field_18.destroy();
        auto* characters7 = wideString.field_2C.characters.get();
        if (!characters7) {
            exe::HintDefinition_Destruct(&wideString.field_5C);
            return;
        }
        const s32 value7 = wideString.field_2C.length + 1;
        exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(characters7), characters7, value7, 1);
        exe::HintDefinition_Destruct(&wideString.field_5C);
        return;
    } while (false);
    exe::NativeString_DestroyStorage(&wideString.field_10);
    exe::NativeString_DestroyStorage(&wideString.field_18);
    exe::NativeString_DestroyStorage(&wideString.field_2C);
    exe::HintDefinition_Destruct(&wideString.field_5C);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::awardTracker::triggerHint), "auto_script", "AwardTracker_TriggerHint", GAME_MEMBER(AwardTracker_TriggerHint)},
};
extern "C" const x32::Fn k3a_00690FD0 = GAME_MEMBER(AwardTracker_TriggerHint); extern "C" void k3_00690FD0(x32::Cpu& c) { k3a_00690FD0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
