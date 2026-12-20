// xmenu6003a0f_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu6003a0f_calls.h"

namespace game::xmenu6003a0f {
namespace {
// 6003A0
// to polish: block left with break, long
void HudPauseListboxListener_Current08(HudPauseScreen* self, u32, u32) {
    if (self->widgetListenerVtable == 0) return;
    auto* guiListbox_24 = self->guiListbox_24.get();
    const s32 firstOfPage = guiListbox_24->firstOfPage;
    const s32 selectedIndex = exe::GuiListbox_GetSelectedIndex(guiListbox_24);
    const s32 characters = self->field_114.characters.address;
    String string3{};
    string3.length = selectedIndex + firstOfPage;
    const s32 value = addressOf(&self->field_114);
    struct { String part; u8 rest[12]; } string7_{};
    String& string7 = string7_.part;
    auto* result = exe::function_5FD220(value, &string7, &string3);
    checked::checkIteratorOwner(at<u32>(result, 0), value);
    auto* guiScroller = &self->thumbSize;
    String string2{};
    String string4{};
    String string5{};
    struct { String part; u8 rest[4]; } string6_{};
    String& string6 = string6_.part;
    struct { PooledStringList part; u8 rest[216]; } pooledStringList_{};
    PooledStringList& pooledStringList = pooledStringList_.part;
    if (result->field_4 == characters) {
        exe::GuiScroller_AttachContent(guiScroller, 0);
        if (self->rowNames == 0) return;
        auto* guiListbox_242 = self->guiListbox_24.get();
        const s32 firstOfPage2 = guiListbox_242->firstOfPage;
        string3.length = exe::GuiListbox_GetSelectedIndex(guiListbox_242) + firstOfPage2;
        s32 characters2 = at<s32>(pointer<String>(value)->characters.get(), 0);
        string5.length = 0;
        string6.length = value;
        string6.characters.address = characters2;
        s32 length2 = value;
        s32 characters3{};
        for (;;) {
            characters3 = pointer<String>(value)->characters.address;
            string7.characters.address = characters3;
            checked::checkIteratorOwner(length2, value);
            if (characters2 == s32(string7.characters.address)) break;
            checked::checkIteratorNode(length2, characters2);
            s32 length3 = string3.length;
            if (at<s32>(pointer<char>(characters2), 12) < length3) {
                checked::checkIterator(u32(characters2) != at<u32>(pointer<u8>(length2), 4));
                if (length3 - string5.length > length3 - at<s32>(pointer<char>(characters2), 12)) {
                    checked::checkIterator(u32(characters2) != at<u32>(pointer<u8>(length2), 4));
                    string5.length = at<s32>(pointer<char>(characters2), 12);
                }
            }
            exe::function_5FCE00(&string6);
            characters2 = string6.characters.address;
            length2 = string6.length;
        }
        const s32 singleton = exe::AwardTracker_GetSingleton(characters3);
        exe::PooledStringList_CopyConstruct(&pooledStringList, exe::STL_StringMapCI_Subscript(singleton + 148, exe::function_5FF5D0(value, &string5)));
        exe::function_5FD650(&pooledStringList.field_24);
        s32 value2 = at<s32>(pointer<u8>(bitsOf(pooledStringList.field_4)), 0);
        s32 value3 = 1;
        bool leave = false;
        for (;;) {
            string7.characters.address = bitsOf(pooledStringList.field_4);
            checked::checkIteratorOwner(addressOf(&pooledStringList), addressOf(&pooledStringList));
            if (value2 == s32(string7.characters.address)) {
                leave = true;
                break;
            }
            if (string3.length - string5.length == value3) break;
            ++value3;
            checked::checkIteratorNode(addressOf(&pooledStringList), value2);
            value2 = at<s32>(pointer<char>(value2), 0);
        }
        if (!leave) {
            checked::checkIteratorNode(addressOf(&pooledStringList), value2);
            exe::HintDefinition_AssignFull(&pooledStringList.field_24, exe::function_5FFB20(exe::AwardTracker_GetSingleton(0) + 48, value2 + 8));
        }
        string6.construct(pointer<char>(game::exe::var::strings::empty));
        string4.construct(pointer<char>(kText_Nincs_description_a_hintben));
        bool leave2{};
        do {
            auto* object_8 = g_E188A8.get();
            Object_9* object = pointer<Object_9>(at<s32>(object_8, object_8->field_18EC * 4 + 6348));
            leave2 = false;
            if (object->field_28 == 0 && pooledStringList.field_54 != 0) {
                exe::GuiText_SetLocalisedSource(self->guiText_40, value3, &pooledStringList.field_44, 1);
                exe::NativeString_Resize(&string6, pooledStringList.field_4C, 1);
                if (pooledStringList.field_4C != 0) {
                    std::memcpy(string6.characters.get(), pointer<void>(pooledStringList.field_50), u32(string6.length));
                }
                exe::NativeString_Resize(&string4, pooledStringList.field_54, 1);
                if (pooledStringList.field_54 != 0) {
                    std::memcpy(string4.characters.get(), pointer<void>(pooledStringList.field_58), u32(string4.length));
                }
                if (g_F88A30 == 0) {
                    exe::NativeString_Concat(&string4, &string2, exe::NativeString_Assign(&string5, kText_pc));
                    string5.destroy();
                    string3.length = 0;
                    string3.characters.address = 0;
                    exe::Localization_ResolveKeyList(g_F8BC4C, &string3, &string2);
                    auto* characters4 = as<SizedStoragePool>(string3.characters.get());
                    if (!characters4) characters4 = pointer<SizedStoragePool>(game::exe::var::data::emptyWideRowText);
                    const s32 value4 = exe::NativeString_NotEqualCaseInsensitive(exe::NativeString_ConstructFromWideLowBytes(&string7, characters4), &string2);
                    string7.destroy();
                    if (u8(value4) != 0) {
                        exe::NativeString_Resize(&string4, string2.length, 1);
                        if (string2.length != 0) std::memcpy(string4.characters.get(), string2.characters.get(), u32(string4.length));
                    }
                }
                else {
                    leave2 = true;
                }
            }
            else {
                if (object->field_28 == 1) {
                    const s32 value_6C = pooledStringList.field_6C;
                    if (value_6C != 0) {
                        exe::NativeString_Resize(&string4, value_6C, 1);
                        if (pooledStringList.field_6C != 0) {
                            std::memcpy(string4.characters.get(), pointer<void>(pooledStringList.field_70), u32(string4.length));
                        }
                        exe::GuiText_SetLocalisedSource(self->guiText_40, value3, &pooledStringList.field_5C, 1);
                        exe::NativeString_Resize(&string6, pooledStringList.field_64, 1);
                        if (pooledStringList.field_64 != 0) {
                            std::memcpy(string6.characters.get(), pointer<void>(pooledStringList.field_68), u32(string6.length));
                        }
                        exe::NativeString_Resize(&string4, pooledStringList.field_6C, 1);
                        if (pooledStringList.field_6C != 0) {
                            std::memcpy(string4.characters.get(), pointer<void>(pooledStringList.field_70), u32(string4.length));
                        }
                        if (g_F88A30 != 0) {
                            leave2 = true;
                            break;
                        }
                        exe::NativeString_Concat(&string4, &string2, exe::NativeString_Assign(&string7, kText_pc));
                        string7.destroy();
                        string3.length = 0;
                        string3.characters.address = 0;
                        exe::Localization_ResolveKeyList(g_F8BC4C, &string3, &string2);
                        auto* characters5 = as<SizedStoragePool>(string3.characters.get());
                        if (!characters5) characters5 = pointer<SizedStoragePool>(game::exe::var::data::emptyWideRowText);
                        const s32 value5 = exe::NativeString_NotEqualCaseInsensitive(exe::NativeString_ConstructFromWideLowBytes(&string5, characters5), &string2);
                        string5.destroy();
                        if (u8(value5) == 0) break;
                        exe::NativeString_Resize(&string4, string2.length, 1);
                        if (string2.length == 0) break;
                        std::memcpy(string4.characters.get(), string2.characters.get(), u32(string4.length));
                        break;
                    }
                }
                if (pooledStringList.field_34 == 0) {
                    leave2 = true;
                }
                else {
                    exe::GuiText_SetLocalisedSource(self->guiText_40, value3, &pooledStringList.field_24, 1);
                    exe::NativeString_Resize(&string6, pooledStringList.field_3C, 1);
                    if (pooledStringList.field_3C != 0) {
                        std::memcpy(string6.characters.get(), pointer<void>(pooledStringList.field_40), u32(string6.length));
                    }
                    exe::NativeString_Resize(&string4, pooledStringList.field_34, 1);
                    if (pooledStringList.field_34 != 0) {
                        std::memcpy(string4.characters.get(), pointer<void>(pooledStringList.field_38), u32(string4.length));
                    }
                    if (g_F88A30 == 0) {
                        exe::NativeString_Concat(&string4, &string2, exe::NativeString_Assign(&string7, kText_pc));
                        string7.destroy();
                        string3.length = 0;
                        string3.characters.address = 0;
                        exe::Localization_ResolveKeyList(g_F8BC4C, &string3, &string2);
                        auto* characters6 = as<SizedStoragePool>(string3.characters.get());
                        if (!characters6) characters6 = pointer<SizedStoragePool>(game::exe::var::data::emptyWideRowText);
                        const s32 value6 = exe::NativeString_NotEqualCaseInsensitive(exe::NativeString_ConstructFromWideLowBytes(&string5, characters6), &string2);
                        string5.destroy();
                        if (u8(value6) != 0) {
                            exe::NativeString_Resize(&string4, string2.length, 1);
                            if (string2.length != 0) std::memcpy(string4.characters.get(), string2.characters.get(), u32(string4.length));
                        }
                    }
                    else {
                        leave2 = true;
                    }
                }
            }
        } while (false);
        if (!leave2) {
            auto* characters7 = as<SizedStoragePool>(string3.characters.get());
            if (characters7) {
                void* p = pointer<void>(string3.length * 2 + 2);
                auto* singleton2 = exe::SizedStoragePool_GetSingleton(characters7);
                exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters7, p, 1);
            }
            string2.destroy();
        }
        const s32 length4 = string6.length;
        String string{};
        string2.length = addressOf(&string);
        string.length = 0;
        string.characters.address = 0;
        if (&string != &string6) {
            exe::NativeString_Resize(&string, length4, 1);
            if (length4 != 0) std::memcpy(string.characters.get(), string6.characters.get(), u32(string.length));
        }
        exe::HudPauseScreen_RunLuaCommand(string.length, string.characters);
        exe::GuiText_SetLocalisedCString(self->guiText_38, length4, s32(game::exe::var::strings::empty), 1);
        exe::GuiText_SetLocalisedSource(self->guiText_38, length4, &string4, 1);
        callVirtual(self->guiText_38.get(), 13 /* SetVisible */, {1});
        const double value_108 = self->field_108;
        string3.length = bitsOf(self->field_10C);
        auto* guiText_40 = self->guiText_40.get();
        at<double>(&string2, 0) = floatOf(string3.length);
        string5.length = bitsOf(float(value_108));
        const double normalizedTextHeight = exe::TextContext_GetNormalizedTextHeight(guiText_40);
        auto* guiText_38 = self->guiText_38.get();
        string7.length = string5.length;
        string3.length = bitsOf(float(at<double>(&string2, 0) - (normalizedTextHeight + 0.01)));
        string7.characters.address = string3.length;
        callVirtual(guiText_38, 22 /* SetSizeAndRebuild */, {&string7});
        const double value_104 = self->field_104;
        string3.length = bitsOf(self->field_100);
        auto* guiText_402 = self->guiText_40.get();
        string2.length = bitsOf(float(value_104));
        string5.length = bitsOf(self->field_FC);
        const double normalizedTextHeight2 = exe::TextContext_GetNormalizedTextHeight(guiText_402);
        auto* guiText_382 = self->guiText_38.get();
        string7.length = string5.length;
        string3.length = bitsOf(float(normalizedTextHeight2 + 0.01 + floatOf(string3.length)));
        at<float>(&string7, 8) = floatOf(string2.length);
        string7.characters.address = string3.length;
        exe::GuiWidget_SetResolvedPosition(guiText_382, &string7);
        exe::GuiWidget_GetResolvedPosition(self->guiWidget_F0, &pooledStringList.field_C);
        auto* guiText_383 = self->guiText_38.get();
        string3.length = bitsOf(pooledStringList.field_14);
        auto* resolvedPosition = exe::GuiWidget_GetResolvedPosition(guiText_383, &pooledStringList.field_18);
        string2.length = bitsOf(resolvedPosition->field_4);
        auto* guiWidget_F0 = self->guiWidget_F0.get();
        string7.length = pooledStringList.field_C.length;
        string7.characters.address = bitsOf(float(floatOf(string2.length) - 0.001));
        at<float>(&string7, 8) = floatOf(string3.length);
        exe::GuiWidget_SetResolvedPosition(guiWidget_F0, &string7);
        auto* size = exe::GuiWidget_GetSize(self->guiWidget_20);
        auto* guiText_403 = self->guiText_40.get();
        string2.length = bitsOf(size->field_4);
        at<double>(&string7, 0) = exe::TextContext_GetNormalizedTextHeight(guiText_403);
        const double normalizedTextHeight3 = exe::TextContext_GetNormalizedTextHeight(self->guiText_38);
        string2.length = bitsOf(float(normalizedTextHeight3 + at<double>(&string7, 0) + 0.03 - floatOf(string2.length)));
        exe::GuiScroller_SetScrollRange(&self->thumbSize, string2.length);
        string4.destroy();
        const s32 characters8 = string6.characters.address;
        if (characters8 != 0) {
            auto* singleton3 = exe::SizedStoragePool_GetSingleton(characters8);
            exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, characters8, length4 + 1, 1);
        }
        exe::HintDefinition_Destruct(&pooledStringList.field_24);
        exe::PooledStringList_ClearStorage(&pooledStringList);
        exe::free(pooledStringList.field_4);
    }
    else {
        exe::GuiScroller_AttachContent(guiScroller, 0);
        auto* guiListbox_243 = self->guiListbox_24.get();
        const s32 firstOfPage3 = guiListbox_243->firstOfPage;
        string3.length = exe::GuiListbox_GetSelectedIndex(guiListbox_243) + firstOfPage3;
        auto* result2 = exe::function_5FD220(value, &string7, &string3);
        checked::checkIteratorNode(at<u32>(result2, 0), result2->field_4);
        exe::NativeString_CopyConstruct(&string6, result2->field_4 + 16);
        auto* guiListbox_244 = self->guiListbox_24.get();
        const s32 firstOfPage4 = guiListbox_244->firstOfPage;
        string3.length = exe::GuiListbox_GetSelectedIndex(guiListbox_244) + firstOfPage4;
        auto* result3 = exe::function_5FD220(value, &string4, &string3);
        checked::checkIteratorNode(at<u32>(result3, 0), result3->field_4);
        const s32 value_4 = result3->field_4;
        const s32 value7 = at<s32>(pointer<char>(value_4), 20);
        Object_15* object2 = pointer<Object_15>(value_4 + 12);
        if (value7 != 0) {
            const s32 strstr = exe::strstr(value7, kText_AAAAAA);
            if (strstr != 0 && strstr - object2->field_8 != -1) {
                exe::NativeString_AssignHeader(&string6, exe::NativeString_Substring(&string6, &string4, 6, string6.length - 6));
                string4.destroy();
            }
        }
        exe::GuiText_SetLocalisedSource(self->guiText_40, value, &string6, 1);
        callVirtual(self->guiText_38.get(), 13 /* SetVisible */, {0});
        string6.destroy();
    }
    for (s32 i = 0; i < self->guiListbox_24->rowCount; ++i) {
        const s32 characters9 = self->field_114.characters.address;
        string2.length = self->guiListbox_24->firstOfPage + i;
        auto* result4 = exe::function_5FD220(&self->field_114, &string7, &string2);
        checked::checkIteratorOwner(at<u32>(result4, 0), value);
        if (result4->field_4 == characters9) {
            auto* inst = exe::STL_inst(self->guiListbox_24, i);
            exe::GuiWidget_GetResolvedPosition(inst, &pooledStringList.field_C);
            auto* guiWidget_3C = self->guiWidget_3C.get();
            string5.length = bitsOf(pooledStringList.field_14);
            string3.length = pooledStringList.field_C.characters.address;
            auto* resolvedPosition2 = exe::GuiWidget_GetResolvedPosition(guiWidget_3C, &string6);
            const double value8 = resolvedPosition2->field_0 + 0.017999999225139618;
            pooledStringList.field_4 = floatOf(string3.length);
            pooledStringList.field_0 = float(value8);
            pooledStringList.field_8 = floatOf(string5.length);
            exe::GuiWidget_SetResolvedPosition(inst, &pooledStringList);
        }
    }
    auto* guiListbox_245 = self->guiListbox_24.get();
    const s32 value9 = guiListbox_245->isPaged == 0 ? 0 : guiListbox_245->firstOfPage;
    const s32 selectedIndex2 = exe::GuiListbox_GetSelectedIndex(guiListbox_245);
    auto* guiListbox_246 = self->guiListbox_24.get();
    string5.length = bitsOf(float(double(selectedIndex2 + value9)));
    string2.length = exe::GuiListbox_GetSelectedIndex(guiListbox_246);
    string3.length = bitsOf(float(double(string2.length)));
    if (floatOf(string3.length) != 15.0) {
        if (floatOf(string3.length) == 0.0 && self->field_F8 != 15.0) {
            auto* guiListbox_247 = self->guiListbox_24.get();
            if (guiListbox_247->itemCount != 16) {
                auto* guiWidget_78 = self->guiWidget_78.get();
                const double value10 = (double(self->scrollButton) - self->field_90) * floatOf(string5.length);
                const double value11 = double(guiListbox_247->itemCount);
                pooledStringList.field_0 = self->scrollThumb;
                pooledStringList.field_8 = self->field_88;
                string2.length = bitsOf(float(value10 / (value11 - 16.0) + self->fullThumbHeight));
                pooledStringList.field_4 = floatOf(string2.length);
                exe::GuiWidget_SetResolvedPosition(guiWidget_78, &pooledStringList);
            }
        }
    }
    else {
        auto* guiWidget_782 = self->guiWidget_78.get();
        const double value12 = (floatOf(string5.length) - 15.0) * (double(self->scrollButton) - self->field_90);
        const double value13 = double(self->guiListbox_24->itemCount);
        pooledStringList.field_0 = self->scrollThumb;
        pooledStringList.field_8 = self->field_88;
        string2.length = bitsOf(float(value12 / (value13 - 16.0) + self->fullThumbHeight));
        pooledStringList.field_4 = floatOf(string2.length);
        exe::GuiWidget_SetResolvedPosition(guiWidget_782, &pooledStringList);
    }
    auto* resolvedPosition3 = exe::GuiWidget_GetResolvedPosition(self->guiWidget_78, &pooledStringList.field_C);
    auto* guiWidget_783 = self->guiWidget_78.get();
    string2.length = bitsOf(resolvedPosition3->field_4);
    auto* size2 = exe::GuiWidget_GetSize(guiWidget_783);
    string5.length = bitsOf(self->fullThumbHeight);
    const double length5 = floatOf(string5.length);
    if (size2->field_4 + floatOf(string2.length) >= self->scrollButton + length5) {
        const double value_88 = self->field_88;
        string2.length = bitsOf(float(length5));
        auto* guiWidget_784 = self->guiWidget_78.get();
        string5.length = bitsOf(float(value_88));
        auto* size3 = exe::GuiWidget_GetSize(guiWidget_784);
        auto* guiWidget_785 = self->guiWidget_78.get();
        const double value14 = floatOf(string2.length) + self->scrollButton - size3->field_4;
        pooledStringList.field_18.length = bitsOf(self->scrollThumb);
        string2.length = bitsOf(float(value14));
        pooledStringList.field_20 = floatOf(string5.length);
        pooledStringList.field_18.characters.address = string2.length;
        exe::GuiWidget_SetResolvedPosition(guiWidget_785, &pooledStringList.field_18);
    }
    self->field_F8 = floatOf(string3.length);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::HudPauseListboxListener_Current08), "auto_menu", "HudPauseListboxListener_Current08", GAME_MEMBER(HudPauseListboxListener_Current08)},
};
const bool installed = install(rows);
}  // namespace
}
