// xmenu601200f_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu601200f_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu601200f {
namespace {
// 601200
// to polish: 37 places without a name, block left with break, long
void HudPauseScreen_BuildHintList(HudPauseScreen* self) {
    auto* cheatList = self->cheatList.get();
    struct { PooledStringList part; u8 rest[232]; } pooledStringList_{};
    PooledStringList& pooledStringList = pooledStringList_.part;
    pooledStringList.hudPauseScreen_C.address = addressOf(self);
    exe::GuiListbox_ClearItems(cheatList);
    auto* object = &self->rowNames;
    exe::function_5FE9E0(object, self->rowNames.field_4->field_4);
    auto* child_4 = object->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = object->field_4.get();
    object->field_8 = 0;
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    s32 local2{};
    local2 = 0;
    auto* singleton = exe::AwardTracker_GetSingleton(0);
    auto* vtable = singleton->field_94.blocks->vtable.get();
    auto* awardTracker_0 = &singleton->field_94;
    Object_5 local{};
    local.awardTracker_0.address = addressOf(awardTracker_0);
    local.awardTracker_4.address = addressOf(vtable);
    struct { String part; u8 rest[16]; } string_{};
    String& string = string_.part;
    String string2{};
    AwardTracker* blocks{};
    String* string3{};
    bool leave{};
    Object_14* child_44{};
    HintDefinition* hintDefinition{};
    GuiWidget* childByName{};
    Object_16* object3{};
    Object_12* singleton2{};
    Object_18* size{};
    s32 value_8{};
    AwardTracker* awardTracker_02{};
    float x_4{};
    AwardTracker* blocks2{};
    s32 value_82{};
    Object_18* size2{};
    s32 title{};
    s32 length2{};
    AwardTracker* awardTracker2{};
    AwardTracker* vtable2{};
    char* characters{};
    GuiWidget* cloneSubtree{};
    Object_18* size3{};
    s32 stricmp{};
    s32 value{};
    float x_42{};
    char* singleton3{};
    AwardTracker* awardTracker3{};
    Object_8* object4{};
    AwardTracker* awardTracker{};
    AwardTracker* awardTracker_58{};
    AwardTracker* result{};
    s32 stricmp2{};
    Object_19* child_0{};
    s32 stricmp3{};
    Object_17* object_17{};
    HintDefinition* hintDefinition2{};
    for (;;) {
        auto* singleton4 = exe::AwardTracker_GetSingleton(0);
        auto* blocks3 = singleton4->field_94.blocks.get();
        checked::checkIteratorOwner(local.awardTracker_0.address, addressOf(&singleton4->field_94));
        if (local.awardTracker_4.get() == blocks3) break;
        auto* cloneSubtree2 = exe::GuiWidget_CloneSubtree(self->guiWidget_38, 0);
        pooledStringList.guiWidget_38.address = addressOf(cloneSubtree2);
        pooledStringList.field_4C.construct(pointer<char>(kText_hint_Text));
        auto* childByName2 = exe::GuiWidget_FindChildByName(cloneSubtree2, &pooledStringList.field_4C, 1);
        pooledStringList.field_4C.destroy();
        pooledStringList.field_3C.construct(pointer<char>(kText_felkialtojel_Text));
        callVirtual(exe::GuiWidget_FindChildByName(cloneSubtree2, &pooledStringList.field_3C, 1), 13 /* SetVisible */, {0});
        pooledStringList.field_3C.destroy();
        checked::checkIteratorNode(local.awardTracker_0.address, local.awardTracker_4.address);
        auto* string4 = as<String>(&local.awardTracker_4->blockCount.field_4);
        at<s32>(&string, 12) = addressOf(string4);
        string.length = 0;
        string.characters.address = 0;
        string.assign(*string4);
        checked::checkIterator(u32(local.awardTracker_4.address) != at<u32>(local.awardTracker_0.get(), 4));
        auto* characters2 = string4->characters.get();
        if (characters2) {
            const s32 strstr = exe::strstr(characters2, kText_AAAAAA);
            if (strstr != 0 && strstr - s32(string4->characters.address) != -1) {
                auto* substring = exe::NativeString_Substring(&string, &pooledStringList.field_70, 6, string.length - 6);
                string.assign(*substring);
                pooledStringList.field_70.destroy();
            }
        }
        auto* size4 = exe::GuiWidget_GetSize(childByName2);
        at<float>(&string, 8) = size4->field_0 - 0.0208333333f;
        auto* size5 = exe::GuiWidget_GetSize(childByName2);
        const float x_43 = size5->field_4;
        pooledStringList.field_68 = at<float>(&string, 8);
        pooledStringList.field_6C = x_43;
        callVirtual(childByName2, 22 /* SetSize */, {&pooledStringList.field_68});
        exe::GuiText_SetEllipsizedSource(childByName2, string4, &string, -1.0f, 1);
        childByName2->hitOffset = -0.030208332f;
        childByName2->field_34 = 0.0f;
        childByName2->field_1F0 = 0;
        auto* size6 = exe::GuiWidget_GetSize(childByName2);
        const float x_44 = size6->field_4;
        pooledStringList.field_90 = 0.19791667f;
        pooledStringList.field_94 = x_44;
        callVirtual(childByName2, 22 /* SetSize */, {&pooledStringList.field_90});
        exe::GuiListbox_InsertRow(self->cheatList, pooledStringList.guiWidget_38, 0, 0);
        checked::checkIterator(u32(local.awardTracker_4.address) != at<u32>(local.awardTracker_0.get(), 4));
        auto* result2 = exe::function_5FF5D0(&self->rowNames, &local2);
        result2->assign(*string4);
        do {
            ++local2;
            pooledStringList.field_4.address = addressOf(exe::PooledStringList_AllocateSentinel());
            pooledStringList.field_8 = 0;
            singleton2 = exe::AwardTracker_GetSingleton(0);
            awardTracker_02 = local.awardTracker_0.get();
            blocks2 = singleton2->field_7C.blocks.get();
            checked::checkIterator(u32(local.awardTracker_4.address) != at<u32>(local.awardTracker_0.get(), 4));
            awardTracker = &exe::AwardTracker_GetSingleton(awardTracker_02)->field_7C;
            result = exe::function_5FD120(awardTracker, at<s32>(&string, 12));
            pooledStringList.field_78.awardTracker_4.address = addressOf(result);
            checked::checkIterator(addressOf(awardTracker) != 0);
            blocks = awardTracker->blocks.get();
            pooledStringList.field_78.awardTracker_0.address = addressOf(awardTracker);
            if (result != blocks) {
                string3 = pointer<String>(at<s32>(&string, 12));
                if (string3->length == 0) {
                    stricmp = result->blockCount.field_4 != 0 ? -1 : 0;
                }
                else {
                    if (result->blockCount.field_4 == 0) {
                        object4 = &pooledStringList.field_78;
                        break;
                    }
                    stricmp = exe::stricmp(string3->characters, at<s32>(result, 16));
                }
                if (stricmp >= 0) {
                    object4 = &pooledStringList.field_78;
                    break;
                }
            }
            pooledStringList.field_80.awardTracker_4.address = awardTracker->blocks.address;
            pooledStringList.field_80.awardTracker_0.address = addressOf(awardTracker);
            object4 = &pooledStringList.field_80;
        } while (false);
        auto* awardTracker_03 = object4->awardTracker_0.get();
        auto* awardTracker_4 = object4->awardTracker_4.get();
        checked::checkIteratorOwner(addressOf(awardTracker_03), addressOf(&singleton2->field_7C));
        if (awardTracker_4 != blocks2) {
            checked::checkIterator(u32(local.awardTracker_4.address) != at<u32>(local.awardTracker_0.get(), 4));
            auto* singleton5 = exe::AwardTracker_GetSingleton(awardTracker_03);
            String* string5 = pointer<String>(at<s32>(&string, 12));
            auto* subscript = exe::STL_StringMapCI_Subscript(&singleton5->field_7C, string5);
            if (subscript->field_8 != 0) {
                pooledStringList.field_28.construct(pointer<char>(kText_felkialtojel_Text));
                callVirtual(exe::GuiWidget_FindChildByName(pooledStringList.guiWidget_38, &pooledStringList.field_28, 1), 13 /* SetVisible */, {1});
                pooledStringList.field_28.destroy();
                auto* awardTracker_42 = local.awardTracker_4.get();
                checked::checkIterator(u32(local.awardTracker_4.address) != at<u32>(local.awardTracker_0.get(), 4));
                auto* result3 = exe::function_5FD4B0(&exe::AwardTracker_GetSingleton(awardTracker_42)->field_7C, &pooledStringList.field_98, string5);
                checked::checkIteratorNode(at<u32>(result3, 0), result3->field_4);
                PooledStringList* pooledStringList2 = pointer<PooledStringList>(result3->field_4 + 20);
                if (&pooledStringList != pooledStringList2) {
                    auto* child_45 = pooledStringList2->field_4.get();
                    auto* child_03 = child_45->field_0.get();
                    exe::PooledStringList_ClearStorage(&pooledStringList);
                    exe::RenderAliasList_InsertRange(&pooledStringList, &pooledStringList, pooledStringList.field_4->field_0, pooledStringList2, child_03, pooledStringList2, child_45, at<s32>(&string, 8));
                }
            }
        }
        checked::checkIterator(u32(local.awardTracker_4.address) != at<u32>(local.awardTracker_0.get(), 4));
        String* string6 = pointer<String>(at<s32>(&string, 12));
        string2.length = 0;
        string2.characters.address = 0;
        string2.assign(*string6);
        pooledStringList.field_44.construct(pointer<char>(kText_button_Icon));
        auto* guiWidget_38 = pooledStringList.guiWidget_38.get();
        callVirtual(exe::GuiWidget_FindChildByName(guiWidget_38, &pooledStringList.field_44, 1), 34, {0, 0, 1.0f});
        pooledStringList.field_44.destroy();
        auto* hudPauseScreen_C = pooledStringList.hudPauseScreen_C.get();
        auto* child_02 = hudPauseScreen_C->stringList.field_4->field_0.get();
        auto* object2 = &hudPauseScreen_C->stringList;
        bool leave2 = false;
        for (;;) {
            child_44 = object2->field_4.get();
            checked::checkIterator(addressOf(object2) == addressOf(object2));
            if (child_02 == child_44) {
                leave2 = true;
                break;
            }
            checked::checkIterator(u32(addressOf(child_02)) != at<u32>(object2, 4));
            value_82 = child_02->field_8;
            length2 = string2.length;
            if (value_82 == length2) {
                if (value_82 == 0) {
                    stricmp3 = length2 != 0 ? -1 : 0;
                }
                else if (length2 == 0) {
                    stricmp3 = length2 + 1;
                }
                else {
                    stricmp3 = exe::stricmp(child_02->field_C, string2.characters);
                }
                if (stricmp3 == 0) break;
            }
            checked::checkIterator(u32(addressOf(child_02)) != at<u32>(object2, 4));
            child_02 = child_02->field_0.get();
        }
        do {
            if (!leave2) {
                pooledStringList.field_10.construct(pointer<char>(kText_button_Icon));
                callVirtual(exe::GuiWidget_FindChildByName(guiWidget_38, &pooledStringList.field_10, 1), 34, {1, 0, 1.0f});
                pooledStringList.field_10.destroy();
                checked::checkIterator(u32(local.awardTracker_4.address) != at<u32>(local.awardTracker_0.get(), 4));
                exe::PooledStringList_CopyConstruct(advance(&pooledStringList, 84), at<s32>(&string, 12) + 8);
                vtable2 = pooledStringList.awardTracker_58->vtable.get();
                at<s32>(&string, 16) = addressOf(advance(&pooledStringList, 84));
                at<s32>(&string, 20) = addressOf(vtable2);
                for (;;) {
                    awardTracker_58 = pooledStringList.awardTracker_58.get();
                    checked::checkIteratorOwner(at<u32>(&string, 16), addressOf(advance(&pooledStringList, 84)));
                    if (at<s32>(&string, 20) == s32(addressOf(awardTracker_58))) break;
                    cloneSubtree = exe::GuiWidget_CloneSubtree(pooledStringList.hudPauseScreen_C->guiWidget_3C, 0);
                    pooledStringList.field_18.construct(pointer<char>(kText_hint_Text));
                    childByName = exe::GuiWidget_FindChildByName(cloneSubtree, &pooledStringList.field_18, 1);
                    pooledStringList.field_18.destroy();
                    pooledStringList.field_20.construct(pointer<char>(kText_felkialtojel_Text));
                    callVirtual(exe::GuiWidget_FindChildByName(cloneSubtree, &pooledStringList.field_20, 1), 13 /* SetVisible */, {0});
                    pooledStringList.field_20.destroy();
                    checked::checkIteratorNode(at<u32>(&string, 16), at<u32>(&string, 20));
                    awardTracker3 = pointer<AwardTracker>(at<s32>(&string, 20));
                    hintDefinition2 = pointer<HintDefinition>(at<s32>(&string, 20) + 8);
                    exe::HintDefinition_CopyConstruct(&pooledStringList.field_A0, exe::function_5FFB20(&exe::AwardTracker_GetSingleton(awardTracker3)->field_30, hintDefinition2));
                    size2 = exe::GuiWidget_GetSize(childByName);
                    at<float>(&string, 8) = size2->field_0 - 0.016666667f;
                    size3 = exe::GuiWidget_GetSize(childByName);
                    x_42 = size3->field_4;
                    pooledStringList.field_88 = at<float>(&string, 8);
                    pooledStringList.field_8C = x_42;
                    callVirtual(childByName, 22 /* SetSize */, {&pooledStringList.field_88});
                    childByName->field_FC = 0;
                    object_17 = g_E188A8.get();
                    object3 = pointer<Object_16>(at<s32>(object_17, object_17->field_18EC * 4 + 6348));
                    if (object3->field_28 == 0 && pooledStringList.field_C0.title != 0) {
                        hintDefinition = &pooledStringList.field_C0;
                    }
                    else if (object3->field_28 == 1 && pooledStringList.field_D8.title != 0) {
                        hintDefinition = &pooledStringList.field_D8;
                    }
                    else {
                        if (pooledStringList.field_A0.title == 0) checked::checkIterator(u32(at<u32>(&string, 20)) != at<u32>(pointer<u8>(at<u32>(&string, 16)), 4));
                        hintDefinition = pooledStringList.field_A0.title == 0 ? hintDefinition2 : &pooledStringList.field_A0;
                    }
                    exe::GuiText_SetEllipsizedSource(childByName, cloneSubtree, hintDefinition, -1.0f, 1);
                    childByName->hitOffset = -0.009375f;
                    childByName->field_34 = 0.0f;
                    childByName->field_1F0 = 0;
                    size = exe::GuiWidget_GetSize(childByName);
                    x_4 = size->field_4;
                    pooledStringList.field_60 = 0.18541667f;
                    pooledStringList.field_64 = x_4;
                    callVirtual(childByName, 22 /* SetSize */, {&pooledStringList.field_60});
                    exe::GuiListbox_InsertRow(pooledStringList.hudPauseScreen_C->cheatList, cloneSubtree, 0, 0);
                    child_0 = pooledStringList.field_4->field_0.get();
                    leave = false;
                    for (;;) {
                        if (child_0 == pooledStringList.field_4.get()) {
                            leave = true;
                            break;
                        }
                        checked::checkIterator(u32(at<u32>(&string, 20)) != at<u32>(pointer<u8>(at<u32>(&string, 16)), 4));
                        checked::checkIterator(u32(addressOf(child_0)) != at<u32>(&pooledStringList, 4));
                        value_8 = child_0->field_8;
                        title = hintDefinition2->title;
                        if (value_8 == title) {
                            if (value_8 == 0) {
                                stricmp2 = title != 0 ? -1 : 0;
                            }
                            else if (title == 0) {
                                stricmp2 = 1;
                            }
                            else {
                                stricmp2 = exe::stricmp(child_0->field_C, hintDefinition2->field_4);
                            }
                            if (stricmp2 == 0) break;
                        }
                        checked::checkIterator(u32(addressOf(child_0)) != at<u32>(&pooledStringList, 4));
                        child_0 = child_0->field_0.get();
                    }
                    if (!leave) {
                        pooledStringList.field_30.construct(pointer<char>(kText_felkialtojel_Text));
                        callVirtual(exe::GuiWidget_FindChildByName(cloneSubtree, &pooledStringList.field_30, 1), 13 /* SetVisible */, {1});
                        pooledStringList.field_30.destroy();
                    }
                    ++local2;
                    exe::HintDefinition_Destruct(&pooledStringList.field_A0);
                    awardTracker2 = pointer<AwardTracker>(at<s32>(&string, 20));
                    checked::checkIterator(u32(at<u32>(&string, 20)) != at<u32>(pointer<u8>(at<u32>(&string, 16)), 4));
                    at<s32>(&string, 20) = awardTracker2->vtable.address;
                }
                exe::PooledStringList_ClearStorage(advance(&pooledStringList, 84));
                exe::free(pooledStringList.awardTracker_58);
                pooledStringList.awardTracker_58.address = 0;
                if (!string2.characters) break;
            }
            else if (!string2.characters) break;
            characters = string2.characters.get();
            value = string2.length + 1;
            singleton3 = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, characters, value, 1);
        } while (false);
        exe::PooledStringList_ClearStorage(&pooledStringList);
        exe::free(pooledStringList.field_4);
        auto* characters3 = string.characters.get();
        pooledStringList.field_4.address = 0;
        if (characters3) {
            const s32 value2 = string.length + 1;
            auto* singleton6 = exe::SizedStoragePool_GetSingleton(characters3);
            exe::SizedStoragePool_ReturnBlock(singleton6, singleton6, characters3, value2, 1);
        }
        exe::function_4B7DE0(&local);
        self = pooledStringList.hudPauseScreen_C.get();
        awardTracker_0 = local.awardTracker_0.get();
    }
    exe::GuiListbox_EnablePaging(self->cheatList, awardTracker_0, 16);
    const s32 itemCount = self->cheatList->itemCount;
    auto* scrollThumb = self->scrollThumb.get();
    Object_2* object5{};
    float x_0{};
    if (itemCount > 16) {
        at<s32>(&string, 8) = itemCount;
        auto* size7 = exe::GuiWidget_GetSize(scrollThumb);
        x_0 = size7->field_0;
        object5 = &self->thumbSize;
        pooledStringList.field_64 = 16.0f / float(at<s32>(&string, 8)) * self->fullThumbHeight;
        object5->field_4 = pooledStringList.field_64;
    }
    else {
        auto* size8 = exe::GuiWidget_GetSize(scrollThumb);
        x_0 = size8->field_0;
        object5 = &self->thumbSize;
        object5->field_4 = self->fullThumbHeight;
    }
    object5->field_0 = x_0;
    callVirtual(self->scrollThumb.get(), 22 /* SetSize */, {object5});
}

x32::Rep rows[] = {
    {EXE_ROW(fn::hud::BSP_HudPauseScreen_BuildHintList), "auto_menu", "HudPauseScreen_BuildHintList", GAME_MEMBER(HudPauseScreen_BuildHintList)},
};
extern "C" const x32::Fn k3a_00601200 = GAME_MEMBER(HudPauseScreen_BuildHintList); extern "C" void k3_00601200(x32::Cpu& c) { k3a_00601200(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
