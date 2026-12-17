// xnetwork5789c0f_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork5789c0f_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork5789c0f {
namespace {
// 5789C0
// to polish: 61 places without a name, block left with break, long
void MultiSessionBrowserScreen_BuildRows(MultiSessionBrowserScreen* self, Object_4* object) {
    if (self->field_2C->field_85 == 0) {
        if (object != pointer<Object_4>(0x6)) {
            auto* child_2B0 = self->field_2B0.get();
            if (child_2B0 == object) {
                child_2B0->field_E1947C = child_2B0->field_E1947C == 0;
            }
            else {
                self->field_2B0.address = addressOf(object);
            }
        }
        do {
            callVirtual(self->field_2B4.get(), 34, {0, 0, 1.0f});
            callVirtual(self->field_2B8.get(), 34, {0, 0, 1.0f});
            callVirtual(self->field_2BC.get(), 34, {0, 0, 1.0f});
            callVirtual(self->field_2C0.get(), 34, {0, 0, 1.0f});
            auto* child_2B02 = self->field_2B0.get();
            s32 value{};
            Object_10* child_2B4{};
            s32 value2{};
            if (!child_2B02) {
                child_2B4 = self->field_2B4.get();
                value2 = at<s32>(pointer<u8>(child_2B4->table), 136);
                if (g_E1947C == 0) {
                    value = 2;
                    call(u32(value2), child_2B4, {value, 0, 1.0f});
                    break;
                }
            }
            else if (child_2B02 == pointer<Object_4>(0x1)) {
                child_2B4 = self->field_2B8.get();
                value2 = at<s32>(pointer<u8>(child_2B4->table), 136);
                if (g_E1947D == 0) {
                    value = 2;
                    call(u32(value2), child_2B4, {value, 0, 1.0f});
                    break;
                }
            }
            else if (child_2B02 == pointer<Object_4>(0x5)) {
                child_2B4 = self->field_2BC.get();
                value2 = at<s32>(pointer<u8>(child_2B4->table), 136);
                if (g_E19481 == 0) {
                    value = 2;
                    call(u32(value2), child_2B4, {value, 0, 1.0f});
                    break;
                }
            }
            else {
                if (child_2B02 != pointer<Object_4>(0x4)) break;
                child_2B4 = self->field_2C0.get();
                value2 = at<s32>(pointer<u8>(child_2B4->table), 136);
                if (g_E19480 == 0) {
                    value = 2;
                    call(u32(value2), child_2B4, {value, 0, 1.0f});
                    break;
                }
            }
            value = 3;
            call(u32(value2), child_2B4, {value, 0, 1.0f});
        } while (false);
        exe::GuiListbox_GetSelectedIndex(self->sessionTab);
        String string3{};
        exe::NativeString_Assign(&string3, s32(game::exe::var::strings::empty));
        String string2{};
        exe::NativeString_Assign(&string2, s32(game::exe::var::strings::empty));
        struct { String part; u8 rest[4]; } string_{};
        String& string = string_.part;
        if (self->guiWidget_26C) {
            exe::NativeString_Assign(&string, kText_server_Text);
            auto* string15 = as<String>(advance(exe::GuiWidget_FindChildByName(self->guiWidget_26C, &string, 1), 244));
            string2.assign(*string15);
            string.destroy();
        }
        if (exe::STL_inst(self->sessionTab) != 0) {
            exe::NativeString_Assign(&string, kText_server_Text);
            auto* string16 = as<String>(advance(exe::GuiWidget_FindChildByName(exe::STL_inst(self->sessionTab), &string, 1), 244));
            string3.assign(*string16);
            string.destroy();
        }
        exe::GuiListbox_SetListener(self->sessionTab, 0);
        exe::GuiListbox_ClearRows(self->sessionTab);
        String string11{};
        Object_8 local3{};
        if (object == pointer<Object_4>(0x6)) {
            auto* result = callVirtual<Object_13*>(g_F8A2FC.get(), 37);
            auto* object2 = &self->field_290;
            exe::function_573C90(object2);
            s32 value_4 = result->field_4;
            for (;;) {
                const s32 value_8 = result->field_8;
                if (value_4 == value_8) break;
                at<s32>(&local3.field_30, 32) = 7;
                at<s32>(&local3.field_30, 28) = 0;
                at<u16>(&local3.field_30, 12) = 0;
                exe::SessionRecord_Reset(&local3.field_30);
                exe::function_575150(object2, &local3.field_30);
                if (u32(at<s32>(&local3.field_30, 32)) >= 8u) exe::free(at<s32>(&local3.field_30, 12));
                auto* sessionRecord_8 = object2->sessionRecord_8.get();
                string11.characters.address = addressOf(sessionRecord_8);
                const s32 value3 = addressOf(sessionRecord_8 - 160);
                exe::SessionBrowserRow_Create(value3, value_4);
                value_4 += 160;
            }
        }
        auto* sessionRecord_82 = self->field_2A0.sessionRecord_8.get();
        auto* object3 = &self->field_2A0;
        auto* sessionRecord_4 = object3->sessionRecord_4.get();
        exe::function_573490(object3, &string11, object3, sessionRecord_4, object3, sessionRecord_82);
        auto* sessionRecord_42 = self->field_290.sessionRecord_4.get();
        auto* object4 = &self->field_290;
        for (;;) {
            auto* sessionRecord_83 = object4->sessionRecord_8.get();
            if (sessionRecord_42 == sessionRecord_83) break;
            if (exe::MultiSessionBrowserScreen_RecordPassesFilters(self, sessionRecord_42)) exe::function_575150(object3, sessionRecord_42);
            sessionRecord_42 += 160;
        }
        auto* sessionRecord_84 = object3->sessionRecord_8.get();
        auto* child_2B03 = self->field_2B0.get();
        auto* sessionRecord_43 = object3->sessionRecord_4.get();
        const s32 value4 = s32(addressOf(sessionRecord_84) - addressOf(sessionRecord_43)) / 160;
        exe::TMPL_SessionRecord_IntroSortLoop(sessionRecord_43, sessionRecord_84, value4, child_2B03);
        if (self->field_2B0->field_E1947C != 0) {
            u32 value5 = 0u;
            s32 value6 = 0;
            for (;;) {
                auto* sessionRecord_44 = object3->sessionRecord_4.get();
                if (sessionRecord_44) {
                    char* p = pointer<char>(s32(object3->sessionRecord_8.address - addressOf(sessionRecord_44)) / 160);
                    sessionRecord_44 = p;
                }
                if (value5 >= addressOf(sessionRecord_44) >> 1) break;
                auto* sessionRecord_45 = object3->sessionRecord_4.get();
                if (sessionRecord_45) {
                    char* p2 = pointer<char>(s32(object3->sessionRecord_8.address - addressOf(sessionRecord_45)) / 160);
                    sessionRecord_45 = p2;
                }
                const s32 value7 = s32(addressOf(sessionRecord_45)) - s32(value5) - 1;
                auto* sessionRecord_46 = object3->sessionRecord_4.get();
                auto* sessionRecord_47 = object3->sessionRecord_4.get();
                const s32 value8 = addressOf(advance(object3->sessionRecord_4.get(), value7 * 160));
                exe::SessionRecord_Swap(object3->sessionRecord_4.get() + value6, value8);
                ++value5;
                value6 += 160;
            }
        }
        self->guiWidget_26C.address = 0;
        struct { String part; u8 rest[4]; } string7_{};
        String& string7 = string7_.part;
        at<s32>(&string7, 8) = 0;
        GuiText* guiText = nullptr;
        String string4{};
        String string5{};
        struct { String part; u8 rest[12]; } string6_{};
        String& string6 = string6_.part;
        String string8{};
        String string9{};
        String string10{};
        String string12{};
        Object_6 local{};
        Object_7 local2{};
        String string13{};
        String string14{};
        s32 value9{};
        Object_14* object6{};
        Object_14* object7{};
        Object_14* object8{};
        s32 value10{};
        s32 value11{};
        for (;;) {
            auto* sessionRecord_48 = object3->sessionRecord_4.get();
            at<s32>(&string, 8) = addressOf(guiText);
            if (!sessionRecord_48) break;
            const u32 value12 = s32(object3->sessionRecord_8.address - addressOf(sessionRecord_48)) / 160;
            if (addressOf(guiText) >= value12) break;
            auto* sessionRecord_49 = object3->sessionRecord_4.get();
            auto* object11 = as<Object_15>(object3->sessionRecord_4.get() + at<s32>(&string7, 8));
            auto* guiWidget_E8 = self->guiWidget_E8.get();
            local2.field_4.address = addressOf(object11);
            auto* cloneSubtree = exe::GuiWidget_CloneSubtree(guiWidget_E8, 0);
            cloneSubtree->hitOffset = -0.008333334f;
            local2.guiWidget_8.address = addressOf(cloneSubtree);
            cloneSubtree->field_34 = 0.0f;
            string4.construct(pointer<char>(kText_server_Text));
            at<s32>(&string6, 8) = addressOf(exe::GuiWidget_FindChildByName(cloneSubtree, &string4, 1));
            string4.destroy();
            string6.construct(pointer<char>(kText_mode_Text));
            at<s32>(&string6, 12) = addressOf(exe::GuiWidget_FindChildByName(cloneSubtree, &string6, 1));
            string6.destroy();
            string7.construct(pointer<char>(kText_players_Text));
            at<s32>(&string6, 16) = addressOf(exe::GuiWidget_FindChildByName(cloneSubtree, &string7, 1));
            string7.destroy();
            string8.construct(pointer<char>(kText_Connection_Group));
            local.guiText_4.address = addressOf(exe::GuiWidget_FindChildByName(cloneSubtree, &string8, 1));
            string8.destroy();
            auto* object5 = object11->field_20 < 8u ? &object11->field_C : object11->field_C.field_0.get();
            string9.length = 0;
            string9.characters.address = 0;
            auto* object12 = advance(object5, 2);
            auto* object13 = object5;
            for (;;) {
                object8 = advance(object13, 2);
                if (part<u16>(object13->field_0, 0) == 0) break;
                object13 = object8;
            }
            exe::NativeString_Resize(&string9, s32(addressOf(object8) - addressOf(object12)) >> 1, 1);
            auto* characters = string9.characters.get();
            if (characters) {
                do {
                    value9 = part<u8>(object5->field_0, 0);
                    *characters = u8(value9);
                    ++characters;
                    object5 = advance(object5, 2);
                } while (u8(value9) != 0);
            }
            exe::GuiText_SetLocalisedSource(at<s32>(&string6, 8), object11, &string9, 0);
            string9.destroy();
            auto* multiLobbyOptionRegistry_54 = object11->multiLobbyOptionRegistry_54.get();
            local2.multiLobbyOptionRegistry_0.address = addressOf(multiLobbyOptionRegistry_54);
            local.field_0 = 2;
            auto* result2 = exe::function_5732C0(exe::function_575E80(exe::MultiLobbyOptionRegistry_GetSingleton(multiLobbyOptionRegistry_54) + 16, &local), &local2);
            const s32 result22 = *result2;
            string5.construct(pointer<char>(result22));
            exe::GuiText_SetEllipsizedSource(at<s32>(&string6, 12), object11, &string5, -1.0f, 1);
            string5.destroy();
            string10.length = 0;
            string10.characters.address = 0;
            exe::NativeString_Resize(&string10, 1, 1);
            auto* characters2 = string10.characters.get();
            const s32 length2 = string10.length;
            if (characters2) std::memcpy(characters2, pointer<void>(game::exe::var::rdata::rdata_CE7898), u32(length2 + 1));
            auto* concat = exe::NativeString_Concat(exe::NativeString_FromInt(&string11, object11->field_28), &string13, &string10);
            auto* concatInt = exe::NativeString_ConcatInt(concat, &string14, object11->field_2C);
            exe::GuiText_SetLocalisedSource(at<s32>(&string6, 16), object11, concatInt, 0);
            string14.destroy();
            string13.destroy();
            string11.destroy();
            if (characters2) {
                auto* singleton = exe::SizedStoragePool_GetSingleton(0);
                exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters2, length2 + 1, 1);
            }
            exe::SessionBrowserRow_SetConnectionIcons(local.guiText_4, object11->field_38);
            auto* object_18 = g_E188A8.get();
            const u32 value_88 = object11->field_88;
            const u32 value_8C = object11->field_8C;
            const u32 value13 = object_18->field_72C & value_8C;
            s32 value14{};
            GuiText* guiText2{};
            float* p3{};
            if ((object_18->field_728 & value_88) == value_88 && value13 == value_8C) {
                local3.field_20 = 0.976471f;
                local3.field_24 = 0.858824f;
                local3.field_28 = 0.6f;
                local3.field_2C = 1.0f;
                callVirtual(pointer<void>(at<s32>(&string6, 8)), 20, {&local3.field_20});
                local3.field_0 = 0.976471f;
                local3.field_4 = 0.858824f;
                local3.field_8 = 0.6f;
                local3.field_C = 1.0f;
                callVirtual(pointer<void>(at<s32>(&string6, 12)), 20, {&local3});
                guiText2 = pointer<GuiText>(at<s32>(&string6, 16));
                value14 = at<s32>(pointer<u8>(guiText2->table), 80);
                local3.field_10 = 0.976471f;
                local3.field_14 = 0.858824f;
                local3.field_18 = 0.6f;
                local3.field_1C = 1.0f;
                p3 = &local3.field_10;
            }
            else {
                if (!(g_E194A8 & 1)) {
                    global<u32>(game::exe::var::data::data_E194A8) |= 1;
                    g_E19498 = 1.0f;
                    g_E1949C = 0.0f;
                    g_E194A0 = 0.0f;
                    g_E194A4 = 1.0f;
                }
                callVirtual(pointer<void>(at<s32>(&string6, 8)), 20, {game::exe::var::data::data_E19498});
                if (!(g_E194A8 & 1)) {
                    global<u32>(game::exe::var::data::data_E194A8) |= 1;
                    g_E19498 = 1.0f;
                    g_E1949C = 0.0f;
                    g_E194A0 = 0.0f;
                    g_E194A4 = 1.0f;
                }
                callVirtual(pointer<void>(at<s32>(&string6, 12)), 20, {game::exe::var::data::data_E19498});
                if (!(g_E194A8 & 1)) {
                    global<u32>(game::exe::var::data::data_E194A8) |= 1;
                    g_E19498 = 1.0f;
                    g_E1949C = 0.0f;
                    g_E194A0 = 0.0f;
                    g_E194A4 = 1.0f;
                }
                guiText2 = pointer<GuiText>(at<s32>(&string6, 16));
                value14 = at<s32>(pointer<u8>(guiText2->table), 80);
                p3 = pointer<float>(game::exe::var::data::data_E19498);
            }
            call(u32(value14), guiText2, {p3});
            exe::GuiListbox_InsertRow(self->sessionTab, cloneSubtree, 0, 0);
            cloneSubtree->field_77 = 0;
            auto* object10 = object11->field_20 < 8u ? &object11->field_C : object11->field_C.field_0.get();
            string12.length = 0;
            string12.characters.address = 0;
            auto* object14 = advance(object10, 2);
            auto* object15 = object10;
            for (;;) {
                object7 = advance(object15, 2);
                if (part<u16>(object15->field_0, 0) == 0) break;
                object15 = object7;
            }
            exe::NativeString_Resize(&string12, s32(addressOf(object7) - addressOf(object14)) >> 1, 1);
            auto* characters3 = string12.characters.get();
            if (characters3) {
                auto* p4 = characters3;
                do {
                    value11 = part<u8>(object10->field_0, 0);
                    *p4 = u8(value11);
                    ++p4;
                    object10 = advance(object10, 2);
                } while (u8(value11) != 0);
            }
            const s32 length3 = string12.length;
            const s32 length4 = string2.length;
            bool yes{};
            if (length4 == length3) {
                s32 stricmp{};
                if (length4 == 0) {
                    stricmp = length3 != 0 ? -1 : 0;
                }
                else if (length3 == 0) {
                    stricmp = length3 + 1;
                }
                else {
                    stricmp = exe::stricmp(string2.characters, characters3);
                }
                yes = stricmp == 0;
            }
            else {
                yes = false;
            }
            if (characters3) {
                auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
                exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters3, length3 + 1, 1);
            }
            if (yes) self->guiWidget_26C.address = local2.guiWidget_8.address;
            auto* child_4 = local2.field_4.get();
            auto* object9 = child_4->field_20 < 8u ? &child_4->field_C : child_4->field_C.field_0.get();
            string.length = 0;
            string.characters.address = 0;
            auto* object16 = advance(object9, 2);
            auto* object17 = object9;
            for (;;) {
                object6 = advance(object17, 2);
                if (part<u16>(object17->field_0, 0) == 0) break;
                object17 = object6;
            }
            exe::NativeString_Resize(&string, s32(addressOf(object6) - addressOf(object16)) >> 1, 1);
            auto* characters4 = string.characters.get();
            if (characters4) {
                auto* p5 = characters4;
                do {
                    value10 = part<u8>(object9->field_0, 0);
                    *p5 = u8(value10);
                    ++p5;
                    object9 = advance(object9, 2);
                } while (u8(value10) != 0);
            }
            const s32 length5 = string.length;
            const s32 length6 = string3.length;
            if (length6 == length5 && length6 != 0 && length5 != 0) exe::stricmp(string3.characters, characters4);
            if (characters4) {
                auto* singleton3 = exe::SizedStoragePool_GetSingleton(0);
                exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, characters4, length5 + 1, 1);
            }
            at<s32>(&string7, 8) += 160;
            guiText = pointer<GuiText>(at<s32>(&string, 8) + 1);
        }
        callVirtual(self->sessionTab.get(), 32 /* RefreshSelection */, {1});
        exe::GuiListbox_SetListener(self->sessionTab, &self->field_8);
        auto* sessionTab = self->sessionTab.get();
        callVirtual(sessionTab, 24 /* SetActive */, {(addressOf(object3) & 0xFFFFFF00u) | sessionTab->field_85});
        exe::MultiSessionBrowserScreen_RefreshRowDetails(self);
        auto* sessionTab2 = self->sessionTab.get();
        float x_4{};
        if (sessionTab2->rowCount == 0) {
            x_4 = 0.0f;
        }
        else {
            auto* size = exe::GuiWidget_GetSize(exe::STL_inst_A9BE00(sessionTab2, 0));
            x_4 = size->field_4;
        }
        auto* guiScroller = &self->field_1E4;
        at<float>(&string, 8) = x_4;
        exe::GuiScroller_AttachContent(guiScroller, 0);
        const float x = float(self->sessionTab->rowCount) * at<float>(&string, 8) - self->field_8C;
        exe::GuiScroller_SetScrollRange(guiScroller, x);
        string2.destroy();
        string3.destroy();
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_MultiSessionBrowserScreen_BuildRows), "auto_network", "MultiSessionBrowserScreen_BuildRows", GAME_MEMBER(MultiSessionBrowserScreen_BuildRows)},
};
extern "C" const x32::Fn k3a_005789C0 = GAME_MEMBER(MultiSessionBrowserScreen_BuildRows); extern "C" void k3_005789C0(x32::Cpu& c) { k3a_005789C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
