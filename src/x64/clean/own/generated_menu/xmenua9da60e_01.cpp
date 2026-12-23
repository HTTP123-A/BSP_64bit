// xmenua9da60e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenua9da60e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmenua9da60e {
namespace {
// A9DA60
s32 GuiListbox_Navigate(GuiListbox* self, s32 arg1) {
    if (self->field_149 == 0) return callVirtual<s32>(self, 34 /* NavigateOneStep */, {arg1});
    if (!callVirtual<bool>(self, 35 /* HasSelectableRow */)) {
        self->selection.field_0.address = addressOf(&self->items);
        self->selection.field_4.address = self->items.field_4.address;
        return callVirtual<s32>(self, 32 /* RefreshSelection */, {0});
    }
    if (u8(arg1) == 0) {
        auto* object = &self->items;
        bool leave = false;
        for (;;) {
            auto* child_0 = object->field_4->field_0.get();
            checked::checkIteratorOwner(self->selection.field_0.address, addressOf(&self->items));
            if (self->selection.field_4.get() == child_0) {
                const s32 value_EC = self->field_EC;
                if (value_EC != 0) self->field_EC = value_EC - 1;
                if (self->isPaged == 0) {
                    auto* child_4 = object->field_4.get();
                    self->selection.field_0.address = addressOf(object);
                    self->selection.field_4.address = addressOf(child_4);
                }
                else {
                    const s32 firstOfPage = self->firstOfPage;
                    if (firstOfPage <= 0) break;
                    self->firstOfPage = firstOfPage - 1;
                    exe::GuiListbox_RebuildPage(self);
                    auto* child_02 = object->field_4->field_0.get();
                    self->selection.field_0.address = addressOf(object);
                    self->selection.field_4.address = addressOf(child_02);
                    checked::checkIteratorNode(self->selection.field_0.address, self->selection.field_4.address);
                    self->selection.field_4.address = self->selection.field_4->field_0.address;
                }
            }
            checked::checkIterator(self->selection.field_0.address != 0);
            auto* child_42 = self->selection.field_4->field_4.get();
            self->selection.field_4.address = addressOf(child_42);
            checked::checkIterator(self->selection.field_4.address != at<u32>(self->selection.field_0.address, 4));
            checked::checkIteratorNode(self->selection.field_0.address, self->selection.field_4.address);
            if (self->selection.field_4->field_8->field_77 == 0 || at<u8>(self, 289) != 0) {
                leave = true;
                break;
            }
        }
        if (!leave) {
            auto* child_114 = self->field_114.get();
            if (!child_114) {
                if (self->isPaged == 0) return callVirtual<s32>(self, 32 /* RefreshSelection */, {0});
            }
            else {
                callVirtual(child_114, 3, {1, 0, self});
                if (self->isPaged == 0) return callVirtual<s32>(self, 32 /* RefreshSelection */, {0});
            }
        }
        else if (self->isPaged == 0) return callVirtual<s32>(self, 32 /* RefreshSelection */, {0});
        for (;;) {
            checked::checkIteratorNode(self->selection.field_0.address, self->selection.field_4.address);
            if (self->selection.field_4->field_8->field_77 == 0 || at<u8>(self, 289) != 0) {
                return callVirtual<s32>(self, 32 /* RefreshSelection */, {0});
            }
            checked::checkIteratorNode(self->selection.field_0.address, self->selection.field_4.address);
            self->selection.field_4.address = self->selection.field_4->field_0.address;
        }
    }
    auto* object2 = &self->selection;
    auto* object3 = &self->items;
    auto* child_43 = object3->field_4.get();
    checked::checkIteratorOwner(self->selection.field_0.address, addressOf(&self->items));
    if (object2->field_4.get() == child_43) {
        auto* child_03 = object3->field_4->field_0.get();
        object2->field_0.address = addressOf(object3);
        object2->field_4.address = addressOf(child_03);
    }
    bool leave2 = false;
    for (;;) {
        checked::checkIteratorNode(self->selection.field_0.address, self->selection.field_4.address);
        object2->field_4.address = object2->field_4->field_0.address;
        auto* child_44 = object3->field_4.get();
        checked::checkIteratorOwner(self->selection.field_0.address, addressOf(&self->items));
        if (object2->field_4.get() == child_44) {
            const u32 pageSize = self->pageSize;
            const u32 itemCount = self->itemCount;
            if (itemCount > pageSize) {
                const s32 value_EC2 = self->field_EC;
                if (value_EC2 != s32(itemCount - pageSize)) self->field_EC = value_EC2 + 1;
            }
            if (self->isPaged == 0) {
                auto* child_04 = object3->field_4->field_0.get();
                object2->field_0.address = addressOf(object3);
                object2->field_4.address = addressOf(child_04);
            }
            else {
                const s32 firstOfPage2 = self->firstOfPage;
                if (firstOfPage2 >= s32(itemCount - pageSize)) break;
                self->firstOfPage = firstOfPage2 + 1;
                exe::GuiListbox_RebuildPage(self);
                auto* child_45 = object3->field_4.get();
                object2->field_0.address = addressOf(object3);
                object2->field_4.address = addressOf(child_45);
                checked::checkIterator(self->selection.field_0.address != 0);
                auto* child_46 = object2->field_4->field_4.get();
                object2->field_4.address = addressOf(child_46);
                checked::checkIterator(self->selection.field_4.address != at<u32>(self->selection.field_0.address, 4));
            }
        }
        checked::checkIteratorNode(self->selection.field_0.address, self->selection.field_4.address);
        if (object2->field_4->field_8->field_77 == 0 || at<u8>(self, 289) != 0) {
            leave2 = true;
            break;
        }
    }
    if (!leave2) {
        u32 local[2]{};
        exe::function_A9AF90(object2, local, 0);
        auto* child_1142 = self->field_114.get();
        if (child_1142) callVirtual(child_1142, 3, {0, 1, self});
    }
    if (self->isPaged == 0) return callVirtual<s32>(self, 32 /* RefreshSelection */, {0});
    for (;;) {
        checked::checkIteratorNode(self->selection.field_0.address, self->selection.field_4.address);
        if (object2->field_4->field_8->field_77 == 0 || at<u8>(self, 289) != 0) {
            return callVirtual<s32>(self, 32 /* RefreshSelection */, {0});
        }
        checked::checkIterator(self->selection.field_0.address != 0);
        auto* child_47 = object2->field_4->field_4.get();
        object2->field_4.address = addressOf(child_47);
        checked::checkIterator(self->selection.field_4.address != at<u32>(self->selection.field_0.address, 4));
    }
}

// A9EBA0
s32 Localization_UppercaseCodeUnit(Localization* self, s32 arg1) {
    u32 value = 0u;
    u16* child_4024{};
    for (;;) {
        auto* child_40242 = self->field_4024.get();
        if (!child_40242 || value >= u32(self->field_4028 - s32(addressOf(child_40242)) >> 1)) return exe::function_C0391C(arg1);
        checked::checkIndexShift<1>(advance(self, 0x4020), value);
        child_4024 = self->field_4024.get();
        if (u16(arg1) == *advance(child_4024, s32(value << 1))) break;
        ++value;
    }
    checked::checkIndexShift<1>(advance(self, 0x4030), value);
    const u32 count = u32(s32(u32(self->field_4038) - self->field_4034.address) >> 1);
    const s32 value2 = (count & 0xFFFF0000u) | *advance(self->field_4034.get(), s32(value << 1));
    return value2;
}

// A9EC30
void Localization_UppercaseWideStringInPlace(Localization* self, Object_13* text2) {
    if (text2->field_0 != 0u) {
        u32 value = 0u;
        for (;;) {
            auto* child_4 = text2->field_4.get();
            const s32 uppercaseCodeUnit = exe::Localization_UppercaseCodeUnit(self, child_4[s32(value)]);
            const u32 value2 = value + 1;
            child_4[s32(value)] = u16(uppercaseCodeUnit);
            if (value2 >= text2->field_0) break;
            value = value2;
        }
    }
}

// A9EF60
Localization* WideString_FindFirstOf(WideString* self, WideString* wideString, Localization* localization) {
    auto* text2 = wideString->text.get();
    auto* text3 = self->text.get();
    if (text3) {
        auto* length2 = self->length.get();
        if (length2 && text2) {
            if (s32(addressOf(localization)) >= 0) {
                if (localization > length2) return pointer<Localization>(0xFFFFFFFF);
            }
            else {
                localization = nullptr;
            }
            auto* localization2 = as<Localization>(&localization->items_0[exe::wcscspn(advance(text3, s32(addressOf(localization)) * 2), text2)]);
            if (localization2 != self->length.get()) return localization2;
        }
    }
    return pointer<Localization>(0xFFFFFFFF);
}

// A9F060
Object_16* function_A9F060(Object_16* object, Object_16* object2, Object_17* object3) {
    for (; object != object2; object = advance(object, 2)) part<u16>(object->items_0, 0) = part<u16>(object3->field_0, 0);
    return object;
}

// A9F080
s32 function_A9F080(Object_16* object, Object_16* object2, Object_16* object3) {
    const s32 value = s32(addressOf(object2) - addressOf(object)) >> 1;
    const s32 value2 = value * 2;
    const s32 value3 = s32(addressOf(object3)) - value2;
    if (value > 0) exe::memmove_s(value3, value2, object, value2);
    return value3;
}

// A9F400
Object_16* function_A9F400(Object_16* object, Object_16* object2, Object_16* object3) {
    const s32 value = s32(addressOf(object2) - addressOf(object)) >> 1;
    const s32 value2 = value * 2;
    auto* object4 = as<Object_16>(&object3->items_0[value2]);
    if (value != 0) exe::memmove_s(object3, value2, object, value2);
    return object4;
}

// A9F430
void* function_A9F430(Object_16* object, u32 arg2, Object_17* object2) {
    auto* object3 = object;
    for (u32 i = arg2; i != 0u; --i) {
        part<u16>(object3->items_0, 0) = part<u16>(object2->field_0, 0);
        object3 = advance(object3, 2);
    }
    return as<void>(advance(object, s32(arg2) * 2));
}

// A9FD50
void function_A9FD50(Object_20* self, u32, Object_16* object, u32 arg3, Object_21* object2) {
    Object_17 local{};
    local.field_0.address = addressOf(object2);
    local.field_0.address = local.field_0->field_0;
    const s32 value_4 = self->field_4;
    const u32 value = value_4 != 0 ? u32(self->field_C - value_4 >> 1) : 0u;
    if (arg3 == 0u) return;
    const s32 value2 = value_4 != 0 ? s32(self->field_8.address) - value_4 >> 1 : 0;
    if (u32(s32(maxItems(2)) - value2) < arg3) exe::function_73C340();
    const s32 value3 = value_4 != 0 ? s32(self->field_8.address) - value_4 >> 1 : 0;
    if (value >= u32(value3 + s32(arg3))) {
        auto* child_8 = self->field_8.get();
        const s32 value4 = arg3 * 2;
        if (u32(s32(addressOf(child_8) - addressOf(object)) >> 1) >= arg3) {
            Object_16* object3 = pointer<Object_16>(s32(addressOf(child_8)) - value4);
            self->field_8.address = addressOf(exe::function_A9F400(object3, child_8, child_8));
            exe::function_A9F080(object, object3, child_8);
            exe::function_A9F060(object, &object->items_0[value4], &local);
            return;
        }
        exe::function_A9F400(object, child_8, &object->items_0[value4]);
        auto* child_82 = self->field_8.get();
        exe::function_A9F430(child_82, s32(arg3) - (s32(addressOf(child_82) - addressOf(object)) >> 1), &local);
        self->field_8.address = addressOf(&self->field_8->items_0[value4]);
        exe::function_A9F060(object, s32(self->field_8.address) - value4, &local);
        return;
    }
    const s32 value5 = value >> 1;
    auto* bad_alloc_std = u32(s32(maxItems(2)) - value5) >= value ? pointer<Bad_alloc_std>(s32(value) + value5) : nullptr;
    const s32 value6 = value_4 != 0 ? s32(self->field_8.address) - value_4 >> 1 : 0;
    if (addressOf(bad_alloc_std) < u32(value6 + s32(arg3))) {
        const s32 value7 = value_4 != 0 ? s32(self->field_8.address) - value_4 >> 1 : 0;
        bad_alloc_std = pointer<Bad_alloc_std>(value7 + s32(arg3));
    }
    const s32 result = exe::function_567EE0(bad_alloc_std);
    const s32 value_42 = self->field_4;
    const s32 value8 = s32(addressOf(object)) - value_42 >> 1;
    const s32 value9 = value8 * 2;
    Object_16* object4 = pointer<Object_16>(value9 + result);
    if (value8 != 0) exe::memmove_s(result, value9, value_42, value9);
    void* result2 = pointer<void>(exe::function_A9F430(object4, arg3, &local));
    const s32 value10 = s32(self->field_8.address - addressOf(object)) >> 1;
    if (value10 != 0) {
        const s32 value11 = value10 * 2;
        exe::memmove_s(result2, value11, object, value11);
    }
    const s32 value_43 = self->field_4;
    const s32 value12 = value_43 != 0 ? s32(self->field_8.address) - value_43 >> 1 : 0;
    const s32 value13 = s32(arg3) + value12;
    if (value_43 != 0) exe::free(value_43);
    self->field_4 = result;
    self->field_C = result + s32(addressOf(bad_alloc_std)) * 2;
    self->field_8.address = result + value13 * 2;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::GuiListbox_Navigate), "auto_menu", "GuiListbox_Navigate", GAME_MEMBER(GuiListbox_Navigate)},
    {EXE_ROW(fn::other::BSP_Localization_UppercaseCodeUnit), "auto_menu", "Localization_UppercaseCodeUnit", GAME_MEMBER(Localization_UppercaseCodeUnit)},
    {EXE_ROW(fn::menu::upperCase), "auto_menu", "Localization_UppercaseWideStringInPlace", GAME_MEMBER(Localization_UppercaseWideStringInPlace)},
    {EXE_ROW(fn::other::BSP_WideString_FindFirstOf), "auto_menu", "WideString_FindFirstOf", GAME_MEMBER(WideString_FindFirstOf)},
    {EXE_ROW(fn::menu::fn_A9F060), "auto_menu", "function_A9F060", GAME_CDECL(function_A9F060)},
    {EXE_ROW(fn::menu::fn_A9F080), "auto_menu", "function_A9F080", GAME_CDECL(function_A9F080)},
    {EXE_ROW(fn::menu::fn_A9F400), "auto_menu", "function_A9F400", GAME_STDCALL(function_A9F400)},
    {EXE_ROW(fn::menu::fn_A9F430), "auto_menu", "function_A9F430", GAME_STDCALL(function_A9F430)},
    {EXE_ROW(fn::menu::function_A9FD50), "auto_menu", "function_A9FD50", GAME_MEMBER(function_A9FD50)},
};
extern "C" const x32::Fn k3a_00A9EBA0 = GAME_MEMBER(Localization_UppercaseCodeUnit); extern "C" void k3_00A9EBA0(x32::Cpu& c) { k3a_00A9EBA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A9EF60 = GAME_MEMBER(WideString_FindFirstOf); extern "C" void k3_00A9EF60(x32::Cpu& c) { k3a_00A9EF60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A9F080 = GAME_CDECL(function_A9F080); extern "C" void k3_00A9F080(x32::Cpu& c) { k3a_00A9F080(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A9F400 = GAME_STDCALL(function_A9F400); extern "C" void k3_00A9F400(x32::Cpu& c) { k3a_00A9F400(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A9F060 = GAME_CDECL(function_A9F060); extern "C" void k3_00A9F060(x32::Cpu& c) { k3a_00A9F060(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A9F430 = GAME_STDCALL(function_A9F430); extern "C" void k3_00A9F430(x32::Cpu& c) { k3a_00A9F430(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
