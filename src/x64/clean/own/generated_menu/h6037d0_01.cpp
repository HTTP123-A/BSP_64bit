// by hand: fix_menu, 15.12.2026; the judge: weak
#include "h6037d0_calls.h"
#include "own/auto/checked_iterators.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h6037d0 {
namespace {
// 6037D0
// to polish: 14 places without a name
void HudPauseScreen_UpdateHints(HudPauseScreen* self) {
    if (self->cheatList->itemCount != 0) {
        struct { String part; u8 rest[4]; } string_{};
        String& string = string_.part;
        exe::NativeString_Assign(&string, kText_felkialtojel_Text);
        const bool result = callVirtual<bool>(exe::GuiWidget_FindChildByName(exe::STL_inst(self->cheatList), &string, 1), 14);
        auto* characters = string.characters.get();
        at<u8>(&string, 11) = !result;
        if (characters) {
            SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(string.length + 1);
            exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(sizedStoragePool), characters, sizedStoragePool, 1);
        }
        if (at<u8>(&string, 11) == 0) {
            auto* cheatList = self->cheatList.get();
            self->field_134 = cheatList->firstOfPage;
            const s32 selectedIndex = exe::GuiListbox_GetSelectedIndex(cheatList);
            self->field_138 = selectedIndex;
            char* p = pointer<char>(part<s32>(self->rowNames.items_1, 3));
            auto* object = &self->rowNames;
            string.length = self->field_134 + selectedIndex;
            PooledStringList pooledStringList{};
            auto* result2 = exe::function_5FD220(object, &pooledStringList.field_C, &string);
            checked::checkIteratorOwner(at<u32>(result2, 0), addressOf(object));
            if (result2->awardTracker_4.get() == p) {
                string.length = self->field_138 + self->field_134;
                Ref<char> local{};
                local.address = 0;
                String string4{};
                exe::NativeString_Assign(&string4, s32(game::exe::var::strings::empty));
                char* characters2 = pointer<char>(at<s32>(pointer<u8>(part<s32>(object->items_1, 3)), 0));
                String string2{};
                string2.length = addressOf(object);
                string2.characters.address = addressOf(characters2);
                auto* length2 = object;
                char* p2{};
                for (;;) {
                    p2 = pointer<char>(part<s32>(object->items_1, 3));
                    pooledStringList.awardTracker_10.address = addressOf(p2);
                    checked::checkIteratorOwner(addressOf(length2), addressOf(object));
                    if (characters2 == pooledStringList.awardTracker_10.get()) break;
                    checked::checkIteratorNode(addressOf(length2), addressOf(characters2));
                    Object_2* length3 = pointer<Object_2>(string.length);
                    if (at<s32>(characters2, 12) < s32(addressOf(length3))) {
                        checked::checkIterator(addressOf(characters2) != u32(part<s32>(length2->items_1, 3)));
                        if (s32(addressOf(length3) - local.address) >= s32(addressOf(length3)) - at<s32>(characters2, 12)) {
                            checked::checkIterator(addressOf(characters2) != u32(part<s32>(length2->items_1, 3)));
                            local.address = at<s32>(characters2, 12);
                            checked::checkIterator(addressOf(characters2) != u32(part<s32>(length2->items_1, 3)));
                            exe::NativeString_AssignHeader(&string4, characters2 + 16);
                        }
                    }
                    exe::function_5FCE00(&string2);
                    characters2 = string2.characters.get();
                    length2 = pointer<Object_2>(string2.length);
                }
                auto* singleton = exe::AwardTracker_GetSingleton(p2);
                exe::PooledStringList_CopyConstruct(&pooledStringList, exe::STL_StringMapCI_Subscript(advance(singleton, 148), exe::function_5FF5D0(object, &local)));
                String string3{};
                exe::NativeString_Assign(&string3, s32(game::exe::var::strings::empty));
                struct { HintDefinition part; u8 rest[296]; } hintDefinition_{};
                HintDefinition& hintDefinition = hintDefinition_.part;
                exe::function_5FD650(&hintDefinition);
                char* p3 = pointer<char>(at<s32>(pooledStringList.awardTracker_4.get(), 0));
                const u32 listOwner = addressOf(&pooledStringList);
                s32 value = 1;
                bool leave = false;
                for (;;) {
                    pooledStringList.awardTracker_10.address = pooledStringList.awardTracker_4.address;
                    checked::checkIteratorOwner(listOwner, addressOf(&pooledStringList));
                    if (p3 == pooledStringList.awardTracker_10.get()) {
                        leave = true;
                        break;
                    }
                    if (string.length - s32(local.address) == value) break;
                    ++value;
                    checked::checkIteratorNode(listOwner, addressOf(p3));
                    p3 = pointer<char>(at<s32>(p3, 0));
                }
                if (!leave) {
                    checked::checkIteratorNode(listOwner, addressOf(p3));
                    auto* string5 = as<String>(p3 + 8);
                    string3.assign(*string5);
                }
                exe::HudPauseScreen_HintMapPair(exe::AwardTracker_GetSingleton(&string3), &string4, &string3);
                auto* inst = exe::STL_inst_A9BE00(self->cheatList, self->field_138);
                string.construct(pointer<char>(kText_felkialtojel_Text));
                callVirtual(exe::GuiWidget_FindChildByName(inst, &string, 1), 13, {0});
                string.destroy();
                auto* local2 = local.get();
                if (self->field_134 <= s32(addressOf(local2))) {
                    Object_11* subscript = pointer<Object_11>(exe::STL_StringMapCI_Subscript(&exe::AwardTracker_GetSingleton(0)->scrollButton, &string4));
                    if (subscript->field_8 == 0) {
                        auto* inst2 = exe::STL_inst_A9BE00(self->cheatList, s32(addressOf(local2)) - self->field_134);
                        string2.construct(pointer<char>(kText_felkialtojel_Text));
                        callVirtual(exe::GuiWidget_FindChildByName(inst2, &string2, 1), 13, {0});
                        string2.destroy();
                    }
                }
                exe::HintDefinition_Destruct(&hintDefinition);
                string3.destroy();
                exe::PooledStringList_ClearStorage(&pooledStringList);
                exe::free(pooledStringList.awardTracker_4);
                auto* characters3 = string4.characters.get();
                pooledStringList.awardTracker_4.address = 0;
                if (characters3) {
                    SizedStoragePool* sizedStoragePool2 = pointer<SizedStoragePool>(string4.length + 1);
                    exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(characters3), characters3, sizedStoragePool2, 1);
                }
            }
        }
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::hud::BSP_HudPauseScreen_UpdateHints), "auto_menu", "HudPauseScreen_UpdateHints", GAME_MEMBER(HudPauseScreen_UpdateHints)},
};
extern "C" const x32::Fn k3a_006037D0 = GAME_MEMBER(HudPauseScreen_UpdateHints); extern "C" void k3_006037D0(x32::Cpu& c) { k3a_006037D0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
