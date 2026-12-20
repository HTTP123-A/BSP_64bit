// xmenu4faa90e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu4faa90e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu4faa90e {
namespace {
// 4FAA90
void OwnedObject_Delete(OwnedObject* self) {
    auto* child_8 = self->field_8.get();
    if (child_8) {
        callVirtual(child_8, 0, {1});
        self->field_8.address = 0;
    }
}

// 4FAAC0
s32 TacticalLibraryEntries_FindIndexById(Object_3* object, s32 arg2) {
    const s32 value = 0;
    for (s32 i = 0; u32(i) < exe::function_4F92E0(object); ++i) {
        checked::checkIndex<108>(object, i);
        if (at<s32>(object->field_4, i * 108 + 72) == arg2) return i;
    }
    return -1;
}

// 4FAC50
// to polish: 3 places without a name
void TacticalLibraryScreen_BuildEntryIndex(TacticalLibraryScreen* self) {
    u32 value = 0u;
    s32 value2 = 0;
    for (;;) {
        auto* child_3C8 = self->field_3C8.get();
        if (!child_3C8) break;
        const u32 value3 = (self->field_3CC - s32(addressOf(child_3C8))) / 108;
        if (value >= value3) break;
        checked::checkIndex<108>(advance(self, 0x3C4), value);
        const s32 value4 = at<s32>(self->field_3C8, value2 + 52);
        if (value4 != 0 && exe::stricmp(value4, s32(game::exe::var::strings::empty)) != 0) {
            checked::checkIndex<108>(advance(self, 0x3C4), value);
            if (!exe::Profile_IsUnlockSatisfied(g_E188A8 + 1616, advance(self->field_3C8.get(), value2 + 48))) {
                checked::checkIndex<108>(advance(self, 0x3C4), value);
                self->field_3C8->items_45[value2] = 1;
                ++value;
                value2 += 108;
                continue;
            }
        }
        checked::checkIndex<108>(advance(self, 0x3C4), value);
        self->field_3C8->items_45[value2] = 0;
        ++value;
        value2 += 108;
    }
}

// 4FAE70
bool TacticalLibraryScreen_CountAcademyEntries(TacticalLibraryScreen* self, s32 arg1) {
    u32 value = 0u;
    s32 value2 = 0;
    for (;;) {
        auto* child_408 = self->field_408.get();
        if (!child_408) break;
        const u32 value3 = (self->field_40C - s32(addressOf(child_408))) / 108;
        if (value >= value3) break;
        checked::checkIndex<108>(advance(self, 0x404), value);
        auto* child_4083 = self->field_408.get();
        if (at<s32>(child_4083, value2 + 64) == arg1) {
            checked::checkIndex<108>(advance(self, 0x404), value);
            if (self->field_408->items_44[value2] != 0) return false;
        }
        ++value;
        value2 += 108;
    }
    return true;
}

// 4FB090
Object_10* TacticalLibrary_FindEntryById(TacticalLibrary* self, s32 arg1) {
    u32 value = 0u;
    s32 value2 = 0;
    for (;;) {
        auto* child_3F8 = self->field_3F8.get();
        if (!child_3F8) return nullptr;
        const u32 value3 = (self->field_3FC - s32(addressOf(child_3F8))) / 108;
        if (value >= value3) return nullptr;
        checked::checkIndex<108>(advance(self, 0x3F4), value);
        auto* child_3F83 = self->field_3F8.get();
        if (at<s32>(&child_3F83->items_0, value2 + 72) == arg1) break;
        ++value;
        value2 += 108;
    }
    checked::checkIndex<108>(advance(self, 0x3F4), value);
    return &self->field_3F8->items_0[s32(value)];
}

// 4FB150
void IconAtlas_ApplyById(IconAtlas* self, s32 arg1, GUI* gui) {
    auto* entryById = exe::TacticalLibrary_FindEntryById(self, arg1);
    if (entryById) exe::GUI_SetStateTextureAndUV(gui, 0, entryById->field_0, &entryById->field_4);
}

// 4FB1F0
void NativeString_ToUpperAscii(String* self, u32 extra) {
    auto* characters = self->characters.get();
    if (characters && self->length != 0) {
        u32 value = 0u;
        do {
            const s32 value2 = (extra & 0xFFFFFF00u) | *characters;
            extra = s8(value2) >= 97 && s8(value2) <= 122 ? u32(s8(value2) - 32) : u32(s8(value2));
            *characters = u8(extra);
            ++value;
            ++characters;
        } while (value < u32(self->length));
    }
}

// 4FBE90
void TacticalLibraryScreen_SetMapsAvailable(TacticalLibraryScreen* self, s32 arg1) {
    if (u8(arg1) != 0) {
        u32 value = 0u;
        s32 value2 = 0;
        for (;;) {
            checked::checkIndex<44>(advance(self, 0x46C), 0);
            auto* child_4702 = self->field_470.get();
            auto* child_4 = child_4702->field_18.field_4.get();
            auto* object = &child_4702->field_18;
            if (!child_4 || value >= u32(object->field_8 - s32(addressOf(child_4)) >> 2)) break;
            if (u8(value2) != 0) return;
            checked::checkIndex<44>(advance(self, 0x46C), 0);
            auto* child_4704 = self->field_470.get();
            auto* object2 = &child_4704->field_18;
            checked::checkIndex<4>(object2, value);
            if (object2->field_4.get()[s32(value)] == self->unlockClass) value2 = 1;
            ++value;
        }
        if (u8(value2) != 0) return;
    }
    exe::Session_SendPlayerUnlockUnit(self, -1, 0);
}

// 4FC070
void IconAtlas_ApplyByName(IconAtlas* self, s32 arg1, GUI* gui) {
    auto* entryByName = exe::TacticalLibrary_FindEntryByName(self, arg1);
    if (entryByName) exe::GUI_SetStateTextureAndUV(gui, 0, entryByName->field_0, &entryByName->field_4);
}

// 4FC720
void TacticalLibraryCarousel_StepBack(TacticalLibraryCarousel* self) {
    const s32 kind94 = self->kind94;
    if (kind94 != 0) {
        self->kind94 = kind94 - 1;
        exe::TacticalLibraryScreen_ResetOrderState(g_E198AC->tacticalLibraryScreen_70);
        if (exe::function_A9CA00(g_E198AC->tacticalLibraryScreen_70->listbox) != 0) {
            auto* result = callVirtual<Object_19*>(pointer<void>(exe::function_A9CA00(g_E198AC->tacticalLibraryScreen_70->listbox)), 10);
            s32 value_4 = result->field_4;
            if (value_4 == 0) value_4 = game::exe::var::data::emptyText;
            const s32 result2 = exe::function_BF8417(value_4);
            auto* tacticalLibraryScreen_70 = g_E198AC->tacticalLibraryScreen_70.get();
            at<s32>(tacticalLibraryScreen_70, result2 * 4 + 312) = tacticalLibraryScreen_70->field_434;
        }
    }
}

// 4FC7A0
void TacticalLibraryCarousel_StepForward(TacticalLibraryCarousel* self) {
    s32 value_14 = self->field_14;
    if (value_14 != 0) {
        const s32 value = (self->field_18 - value_14) / 108;
        value_14 = value;
    }
    const s32 kind94 = self->kind94;
    if (kind94 != value_14 - 1) {
        self->kind94 = kind94 + 1;
        exe::TacticalLibraryScreen_ResetOrderState(g_E198AC->tacticalLibraryScreen_70);
        if (exe::function_A9CA00(g_E198AC->tacticalLibraryScreen_70->listbox) != 0) {
            auto* result = callVirtual<Object_21*>(pointer<void>(exe::function_A9CA00(g_E198AC->tacticalLibraryScreen_70->listbox)), 10);
            s32 value_4 = result->field_4;
            if (value_4 == 0) value_4 = game::exe::var::data::emptyText;
            const s32 result2 = exe::function_BF8417(value_4);
            auto* tacticalLibraryScreen_70 = g_E198AC->tacticalLibraryScreen_70.get();
            at<s32>(tacticalLibraryScreen_70, result2 * 4 + 312) = tacticalLibraryScreen_70->field_434;
        }
    }
}

// 4FC840
// to polish: 2 places without a name
bool TacticalLibrary_OrderOfBattleContains(s32 arg1, s32 arg2, s32 arg3) {
    Object_23* object = pointer<Object_23>(arg2 * 340 + arg1 + 332);
    u32 value = 0u;
    for (;;) {
        auto* child_4 = object->field_4.get();
        if (!child_4 || value >= u32(object->field_8 - s32(addressOf(child_4)) >> 3)) return false;
        checked::checkIterator(at<u32>(object, 4) && u32(value) < u32(s32(at<u32>(object, 8) - at<u32>(object, 4)) >> 3));
        s32 value2 = at<s32>(object->field_4, s32(value) * 8 + 4);
        if (value2 == 0) value2 = game::exe::var::data::emptyText;
        if (arg3 == exe::function_BF8417(value2)) return true;
        ++value;
    }
}

// ---- functions whose arguments come in registers
void enter_4FB1F0(Cpu& c) { enterPrivate(c, 0, [&] { return NativeString_ToUpperAscii(incoming<String*>(c.ecx), incoming<u32>(c.eax)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::OwnedObject_Delete), "auto_menu", "OwnedObject_Delete", GAME_MEMBER(OwnedObject_Delete)},
    {EXE_ROW(fn::other::BSP_TacticalLibraryEntries_FindIndexById), "auto_menu", "TacticalLibraryEntries_FindIndexById", GAME_STDCALL(TacticalLibraryEntries_FindIndexById)},
    {EXE_ROW(fn::other::BSP_TacticalLibraryScreen_BuildEntryIndex), "auto_menu", "TacticalLibraryScreen_BuildEntryIndex", GAME_MEMBER(TacticalLibraryScreen_BuildEntryIndex)},
    {EXE_ROW(fn::menu::TacticalLibraryScreen_CountAcademyEntries), "auto_menu", "TacticalLibraryScreen_CountAcademyEntries", GAME_MEMBER(TacticalLibraryScreen_CountAcademyEntries)},
    {EXE_ROW(fn::other::BSP_TacticalLibrary_FindEntryById), "auto_menu", "TacticalLibrary_FindEntryById", GAME_MEMBER(TacticalLibrary_FindEntryById)},
    {EXE_ROW(fn::hud::BSP_IconAtlas_ApplyById), "auto_menu", "IconAtlas_ApplyById", GAME_MEMBER(IconAtlas_ApplyById)},
    {s32(game::exe::fn::other::BSP_NativeString_ToUpperAscii), "auto_menu", "NativeString_ToUpperAscii", enter_4FB1F0},
    {EXE_ROW(fn::other::BSP_TacticalLibraryScreen_SetMapsAvailable), "auto_menu", "TacticalLibraryScreen_SetMapsAvailable", GAME_MEMBER(TacticalLibraryScreen_SetMapsAvailable)},
    {EXE_ROW(fn::hud::BSP_IconAtlas_ApplyByName), "auto_menu", "IconAtlas_ApplyByName", GAME_MEMBER(IconAtlas_ApplyByName)},
    {EXE_ROW(fn::other::BSP_TacticalLibraryCarousel_StepBack), "auto_menu", "TacticalLibraryCarousel_StepBack", GAME_MEMBER(TacticalLibraryCarousel_StepBack)},
    {EXE_ROW(fn::other::BSP_TacticalLibraryCarousel_StepForward), "auto_menu", "TacticalLibraryCarousel_StepForward", GAME_MEMBER(TacticalLibraryCarousel_StepForward)},
    {EXE_ROW(fn::other::BSP_TacticalLibrary_OrderOfBattleContains), "auto_menu", "TacticalLibrary_OrderOfBattleContains", GAME_STDCALL(TacticalLibrary_OrderOfBattleContains)},
};
extern "C" const x32::Fn k3a_004FAAC0 = GAME_STDCALL(TacticalLibraryEntries_FindIndexById); extern "C" void k3_004FAAC0(x32::Cpu& c) { k3a_004FAAC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004FAC50 = GAME_MEMBER(TacticalLibraryScreen_BuildEntryIndex); extern "C" void k3_004FAC50(x32::Cpu& c) { k3a_004FAC50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004FB090 = GAME_MEMBER(TacticalLibrary_FindEntryById); extern "C" void k3_004FB090(x32::Cpu& c) { k3a_004FB090(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004FB150 = GAME_MEMBER(IconAtlas_ApplyById); extern "C" void k3_004FB150(x32::Cpu& c) { k3a_004FB150(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004FBE90 = GAME_MEMBER(TacticalLibraryScreen_SetMapsAvailable); extern "C" void k3_004FBE90(x32::Cpu& c) { k3a_004FBE90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004FC070 = GAME_MEMBER(IconAtlas_ApplyByName); extern "C" void k3_004FC070(x32::Cpu& c) { k3a_004FC070(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004FC720 = GAME_MEMBER(TacticalLibraryCarousel_StepBack); extern "C" void k3_004FC720(x32::Cpu& c) { k3a_004FC720(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004FC7A0 = GAME_MEMBER(TacticalLibraryCarousel_StepForward); extern "C" void k3_004FC7A0(x32::Cpu& c) { k3a_004FC7A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
