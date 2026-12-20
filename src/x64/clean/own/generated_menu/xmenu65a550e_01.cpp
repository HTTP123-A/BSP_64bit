// xmenu65a550e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu65a550e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmenu65a550e {
namespace {
// 65A550
// to be polished: plain form, because: plain form asked for
void enter_65A550(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    bool zero = false, negative = false, less = false;
    const u32 entry = c.esp;
    u32 &word14 = memory<u32>(entry - 0x14), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24);
    u32 &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34);
    u32 &word38 = memory<u32>(entry - 0x38);
    word24 = ebx;
    word28 = esi;
    word2C = edi;
    edi = ecx;
    { const u32 left = memory<u32>(edi + 0x308), right = 0, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    eax = memory<u32>(edi + 0x1F0);
    esi = memory<u32>(eax);
    ebx = edi + 0x1EC;
    word20 = 0;
    if (less || zero) goto at65A596;
at65A577:
    if (esi != memory<u32>(ebx + 4)) goto at65A581;
    enter(c, entry - 0x2C, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManagerScreen_UpdateSlotStrip + 0x31);  // LIBCRT_unmatched_00bf6713
at65A581:
    eax = word20;
    esi = memory<u32>(esi);
    eax += 1;
    { const u32 left = eax, right = memory<u32>(edi + 0x308), result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    word20 = eax;
    if (less) goto at65A577;
at65A596:
    ecx = memory<u32>(edi + 0x30C);
    word30 = esi;
    word1C = ecx;
    word34 = ebx;
    ecx = edi;
    enter(c, entry - 0x34, game::exe::fn::hud::BSP_HudSupportManager_UnitSlotKind, game::exe::fn::hud::BSP_HudSupportManagerScreen_UpdateSlotStrip + 0x59);  // HudSupportManager_UnitSlotKind
    ecx = word1C;
    memory<u32>(entry + ecx * 4 - 0x10) = eax;
    eax = ecx - 1;
    { const u32 result = u32(eax); less = s32(result) < 0; }
    word20 = 1;
    word1C = eax;
    if (less) goto at65A61F;
    eax += 2;
    word20 = eax;
    goto at65A5D0;
at65A5D0:
    { const u32 result = u32(ebx); zero = result == 0; }
    edx = memory<u32>(ebx + 4);
    eax = memory<u32>(edx);
    word14 = eax;
    if (zero) goto at65A5E1;
    if (ebx == ebx) goto at65A5E6;
at65A5E1:
    enter(c, entry - 0x2C, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManagerScreen_UpdateSlotStrip + 0x96);  // LIBCRT_unmatched_00bf6713
at65A5E6:
    if (esi != word14) goto at65A5EF;
    esi = memory<u32>(ebx + 4);
at65A5EF:
    if (ebx != 0) goto at65A5F8;
    enter(c, entry - 0x2C, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManagerScreen_UpdateSlotStrip + 0xA8);  // LIBCRT_unmatched_00bf6713
at65A5F8:
    esi = memory<u32>(esi + 4);
    if (esi != memory<u32>(ebx + 4)) goto at65A605;
    enter(c, entry - 0x2C, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManagerScreen_UpdateSlotStrip + 0xB5);  // LIBCRT_unmatched_00bf6713
at65A605:
    word30 = esi;
    word34 = ebx;
    ecx = edi;
    enter(c, entry - 0x34, game::exe::fn::hud::BSP_HudSupportManager_UnitSlotKind, game::exe::fn::hud::BSP_HudSupportManagerScreen_UpdateSlotStrip + 0xBE);  // HudSupportManager_UnitSlotKind
    ecx = word1C;
    memory<u32>(entry + ecx * 4 - 0x10) = eax;
    { const u32 left = ecx, right = 1, result = u32(left - right); ecx = result; negative = s32(result) < 0; }
    word1C = ecx;
    if (!negative) goto at65A5D0;
at65A61F:
    ecx = memory<u32>(ebx + 4);
    esi = memory<u32>(ecx);
    word30 = ebp;
    ebp = 0;
    if (s32(memory<u32>(edi + 0x308)) <= s32(ebp)) goto at65A652;
at65A630:
    eax = ebx;
    if (eax != 0) goto at65A63B;
    enter(c, entry - 0x30, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManagerScreen_UpdateSlotStrip + 0xEB);  // LIBCRT_unmatched_00bf6713
at65A63B:
    if (esi != memory<u32>(ebx + 4)) goto at65A645;
    enter(c, entry - 0x30, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManagerScreen_UpdateSlotStrip + 0xF5);  // LIBCRT_unmatched_00bf6713
at65A645:
    esi = memory<u32>(esi);
    ebp += 1;
    if (s32(ebp) < s32(memory<u32>(edi + 0x308))) goto at65A630;
at65A652:
    ebp = memory<u32>(edi + 0x30C);
    ebp += 1;
    if (s32(ebp) > 3) goto at65A6BB;
at65A660:
    eax = ebx;
    if (eax != 0) goto at65A66B;
    enter(c, entry - 0x30, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManagerScreen_UpdateSlotStrip + 0x11B);  // LIBCRT_unmatched_00bf6713
at65A66B:
    eax = ebx;
    if (esi != memory<u32>(eax + 4)) goto at65A677;
    enter(c, entry - 0x30, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManagerScreen_UpdateSlotStrip + 0x127);  // LIBCRT_unmatched_00bf6713
at65A677:
    edx = memory<u32>(ebx + 4);
    esi = memory<u32>(esi);
    eax = ebx;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    word14 = edx;
    if (zero) goto at65A68B;
    enter(c, entry - 0x30, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManagerScreen_UpdateSlotStrip + 0x13B);  // LIBCRT_unmatched_00bf6713
at65A68B:
    if (esi != word14) goto at65A69F;
    if (memory<u32>(edi + 0x1F4) <= 4) goto at65A6BB;
    eax = memory<u32>(ebx + 4);
    esi = memory<u32>(eax);
at65A69F:
    word34 = esi;
    eax = ebx;
    word38 = eax;
    ecx = edi;
    enter(c, entry - 0x38, game::exe::fn::hud::BSP_HudSupportManager_UnitSlotKind, game::exe::fn::hud::BSP_HudSupportManagerScreen_UpdateSlotStrip + 0x15A);  // HudSupportManager_UnitSlotKind
    word20 += 1;
    memory<u32>(entry + ebp * 4 - 0x10) = eax;
    ebp += 1;
    if (s32(ebp) <= 3) goto at65A660;
at65A6BB:
    esi = edi + 0x8C;
    edi = esi;
    ebx = 4;
    ebp = word30;
at65A6D0:
    ecx = memory<u32>(edi);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    word30 = 0;
    enter(c, entry - 0x30, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_UpdateSlotStrip + 0x18B);
    edi += 4;
    ebx -= 1;
    if (ebx != 0) goto at65A6D0;
    ebx = word20;
    edi = 0;
    if (s32(ebx) <= 0) goto at65A732;
    ecx = ecx;
at65A6F0:
    ecx = memory<u32>(esi);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    word30 = 1;
    enter(c, entry - 0x30, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_UpdateSlotStrip + 0x1AB);
    fpu.push(1.0);
    ecx = memory<u32>(esi);
    eax = memory<u16>(entry + edi * 4 - 0x10);
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x88);
    word30 = ecx;
    part<float>(word30, 0) = float(fpu.pop());
    word34 = 0;
    word38 = eax;
    enter(c, entry - 0x38, edx, game::exe::fn::hud::BSP_HudSupportManagerScreen_UpdateSlotStrip + 0x1C5);
    { const u32 left = memory<u32>(entry + edi * 4 - 0x10), right = 3, result = u32(left - right); zero = result == 0; }
    ecx = memory<u32>(esi + 0x10);
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x34);
    setLow(edx, (!zero) ? 1 : 0);
    word30 = edx;
    enter(c, entry - 0x30, eax, game::exe::fn::hud::BSP_HudSupportManagerScreen_UpdateSlotStrip + 0x1D8);
    edi += 1;
    esi += 4;
    if (s32(edi) < s32(ebx)) goto at65A6F0;
at65A732:
    edi = word2C;
    esi = word28;
    ebx = word24;
    c.esp = entry + 4; return;
}

// 65AB40
s32 HudSupportManager_GetCatalogEntryAtIndex(HudSupportManager* self) {
    auto* child_0 = (*self->field_380.get()).get();
    const u32 owner = addressOf(self) + 0x37C;
    for (s32 i = 0; i < self->field_310; ++i) {
        checked::checkIteratorNode(owner, addressOf(child_0));
        child_0 = child_0->field_0.get();
    }
    checked::checkIteratorNode(owner, addressOf(child_0));
    return child_0->field_8;
}

// 65ABB0
void HudSupportManager_ClearLoadoutIcons(HudSupportManager* self) {
    auto* object = &self->field_15C;
    auto* child_0 = self->field_15C.field_4->field_0.get();
    for (;;) {
        auto* child_4 = object->field_4.get();
        checked::checkIterator(addressOf(object) == addressOf(object));
        if (child_0 == child_4) break;
        checked::checkIterator(child_0 != object->field_4.get());
        auto* child_8 = child_0->field_8.get();
        if (child_8) callVirtual(child_8, 1, {1});
        checked::checkIterator(child_0 != object->field_4.get());
        child_0 = child_0->field_0.get();
    }
    auto* child_42 = object->field_4.get();
    auto* child_02 = child_42->field_0.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_4.address = addressOf(child_43);
    object->field_8 = 0;
    if (child_02 != object->field_4.get()) {
        for (;;) {
            auto* child_03 = child_02->field_0.get();
            exe::free(child_02);
            if (child_03 == object->field_4.get()) break;
            child_02 = child_03;
        }
    }
}

// 65AC30
// to polish: block left with break
s32 HudSupportManager_GetSelectedStockCount(HudSupportManager* self) {
    auto selected = [&]() {
        checked::checkIteratorNode(at<u32>(self, 0x300), self->field_304.address);
        return self->field_304.get();
    };
    if (!callVirtual<bool>(selected()->field_8.get(), 23, {69}) && !callVirtual<bool>(selected()->field_8.get(), 23, {9})) {
        if (callVirtual<bool>(selected()->field_8.get(), 23, {70})) {
            auto* object = as<Object_10>(advance(selected()->field_8.get(), 0x770));
            auto* child_4 = object->field_4.get();
            if (child_4 && object->field_8 - s32(addressOf(child_4)) >> 5 != 0) {
                exe::function_653490(object, 0);
                u32 value = 0u;
                s32 value2 = 0;
                for (;;) {
                    auto* child_42 = object->field_4.get();
                    if (!child_42 || value >= u32(object->field_8 - s32(addressOf(child_42)) >> 5)) break;
                    checked::checkIterator(child_42 && value < u32(s32(u32(object->field_8) - addressOf(child_42)) >> 5));
                    auto* child_43 = object->field_4.get();
                    auto* object2 = as<Object_12>(advance(child_43, value2));
                    if (at<s32>(child_43, value2 + 4) == self->field_3A4) return object2->field_8;
                    ++value;
                    value2 += 32;
                }
            }
        }
    }
    else {
        Object_9* child_0{};
        Object_8* object3{};
        do {
            if (!callVirtual<bool>(selected()->field_8.get(), 23, {69})) {
                auto* child_8 = selected()->field_8.get();
                if (child_8) {
                    object3 = &child_8->field_1188;
                    child_0 = object3->field_44->field_0.get();
                    break;
                }
            }
            else {
                auto* child_82 = selected()->field_8.get();
                if (child_82) {
                    object3 = &child_82->field_72C;
                    child_0 = object3->field_44->field_0.get();
                    break;
                }
            }
            object3 = nullptr;
            child_0 = object3->field_44->field_0.get();
        } while (false);
        for (; child_0 != object3->field_44.get(); child_0 = child_0->field_0.get()) {
            if (child_0->field_8 == self->field_2A0) {
                checked::checkIterator(child_0 != object3->field_44.get());
                return child_0->field_C;
            }
            checked::checkIterator(child_0 != object3->field_44.get());
        }
    }
    return -1;
}

// 65AE90
s32 HudSupportManager_GetCatalogEntry2E4AtIndex(HudSupportManager* self) {
    auto* child_0 = (*self->field_2E8.get()).get();
    const u32 owner = addressOf(self) + 0x2E4;
    for (s32 i = 0; i < self->field_310; ++i) {
        checked::checkIteratorNode(owner, addressOf(child_0));
        child_0 = child_0->field_0.get();
    }
    checked::checkIteratorNode(owner, addressOf(child_0));
    return child_0->field_8;
}

// 65B1F0
void function_65B1F0(Object_14* self, s32* value) {
    auto* child_4 = self->field_4.get();
    const s32 value2 = *value;
    auto* child_0 = child_4->field_0.get();
    for (;;) {
        checked::checkIteratorOwner(addressOf(self), addressOf(self));
        if (child_0 == child_4) return;
        checked::checkIteratorNode(addressOf(self), addressOf(child_0));
        if (child_0->field_8 == value2) {
            checked::checkIterator(child_0 != self->field_4.get());
            auto* child_02 = child_0->field_0.get();
            if (child_0 != self->field_4.get()) {
                (*child_0->field_4.get()).address = addressOf(child_02);
                child_0->field_0->field_4.address = child_0->field_4.address;
                exe::free(child_0);
                --self->field_8;
            }
            child_0 = child_02;
        }
        else {
            checked::checkIterator(child_0 != self->field_4.get());
            child_0 = child_0->field_0.get();
        }
    }
}

// 65BB00
void UnitSlotEntry_Destroy(UnitSlotEntry* self) {
    self->field_0 = kTable_HudSupportManagerScreen;
    exe::TargetObserver_Destruct(&self->field_34);
    if (self->field_28 >= 16u) exe::free(self->field_14);
    self->field_28 = 15u;
    self->field_24 = 0;
    part<u8>(self->field_14, 0) = 0;
}

// 65BBA0
void HudSupportManagerScreen_ListRemove(HudSupportManagerScreen* self, s32 arg1) {
    s32 local{};
    local = arg1;
    exe::function_65B1F0(&self->knownUnits, &local);
}

// 65BBC0
// to polish: 5 places without a name
void HudSupportManager_LayoutNameLabel(HudSupportManager* self, s32 extra) {
    auto* guiText_170 = self->guiText_170.get();
    struct { String part; u8 rest[12]; } string_{};
    String& string = string_.part;
    string.length = bitsOf(guiText_170->width / 9.6e+02f);
    if (floatOf(string.length) == 0.0f) {
        s32 value_F0 = guiText_170->field_F0;
        if (value_F0 == 0) value_F0 = game::exe::var::data::data_E19834;
        exe::NativeString_ConstructFromWideLowBytes(&string, value_F0);
        exe::GuiText_SetLocalisedCString(self->guiText_170, extra, s32(game::exe::var::strings::empty), 1);
        exe::GuiText_SetLocalisedSource(self->guiText_170, extra, &string, 1);
        string.destroy();
    }
    auto* guiText_1702 = self->guiText_170.get();
    const float x_74 = self->field_74;
    string.length = bitsOf(guiText_1702->width / 9.6e+02f);
    if (floatOf(string.length) >= x_74) {
        const float x = guiText_1702->width / 9.6e+02f;
        auto* guiWidget_18C = self->guiWidget_18C.get();
        string.characters.address = bitsOf(self->field_198);
        string.length = bitsOf(x);
        string.length = bitsOf(floatOf(string.length) + 0.21f);
        callVirtual(guiWidget_18C, 22 /* SetSize */, {&string});
        self->field_74 = self->guiText_170->width / 9.6e+02f;
    }
    auto* size = exe::GuiWidget_GetSize(self->guiWidget_18C);
    if (g_E188A8->field_620 == 0) {
        auto* guiText_1703 = self->guiText_170.get();
        const float x2 = *size - self->field_194;
        string.length = bitsOf(guiText_1703->width / 9.6e+02f);
        at<float>(&string, 8) = (x2 - floatOf(string.length) + 0.018f) * 0.5f + 0.0035f;
        at<float>(&string, 8) = self->field_19C + at<float>(&string, 8);
        at<float>(&string, 12) = self->field_1A0 + 0.0f;
        at<float>(&string, 16) = 0.0f + self->field_1A4;
        exe::GuiWidget_SetResolvedPosition(guiText_1703, advance(&string, 8));
    }
    callVirtual(self->guiText_170.get(), 13 /* SetVisible */, {1});
}

// 65BD90
void HudSupportManagerScreen_UpdateNameLabelFade(HudSupportManagerScreen* self, s32 extra, float x1) {
    if (self->field_1E4 != 0) {
        const float x = x1 * 4.0f + self->field_1E8;
        self->field_1E8 = x;
        if (x >= 1.0f) {
            self->field_1E4 = 0;
            self->field_1E8 = 1.0f;
            callVirtual(self->field_170.get(), 13, {1});
            self->field_74 = self->field_170->field_114 / 9.6e+02f;
        }
        const float x2 = self->field_170->field_114 / 9.6e+02f;
        auto* child_18C = self->field_18C.get();
        Object_25 local{};
        local.field_4 = self->field_198;
        local.field_0 = x2 * self->field_1E8 + 0.21f;
        callVirtual(child_18C, 22, {&local});
        exe::GuiWidget_SetAlphaRecursive(self->guiWidget_78, self->field_1E8);
        if (self->field_1E4 == 0) exe::HudSupportManager_LayoutNameLabel(self, extra);
    }
}

// 65C9A0
void HudSupportManagerScreen_SelectValue(HudSupportManagerScreen* self, Object_30* entry) {
    if (self->field_58 != 0) {
        auto* child_0 = self->field_50.field_4->field_0.get();
        auto* object = &self->field_50;
        Object_31 local{};
        local.field_4.address = addressOf(child_0);
        local.field_0.address = addressOf(object);
        for (;;) {
            auto* child_4 = object->field_4.get();
            checked::checkIteratorOwner(local.field_0.address, addressOf(object));
            if (child_0 == child_4) break;
            checked::checkIteratorNode(local.field_0.address, addressOf(child_0));
            if (child_0->field_C.get() == entry) {
                checked::checkIterator(addressOf(child_0) != at<u32>(local.field_0.address, 4));
                self->field_334 = child_0->field_10;
                return;
            }
            exe::function_654D50(&local);
            child_0 = local.field_4.get();
        }
    }
    self->field_334 = entry->field_134;
}

// ---- functions whose arguments come in registers
void enter_65BBC0(Cpu& c) { enterPrivate(c, 0, [&] { return HudSupportManager_LayoutNameLabel(incoming<HudSupportManager*>(c.ecx), incoming<s32>(c.ebx)); }); }
void enter_65BD90(Cpu& c) { enterPrivate(c, 1, [&] { return HudSupportManagerScreen_UpdateNameLabelFade(incoming<HudSupportManagerScreen*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<float>(c, 0)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::hud::BSP_HudSupportManagerScreen_UpdateSlotStrip), "auto_menu", "HudSupportManagerScreen_UpdateSlotStrip", enter_65A550},
    {EXE_ROW(fn::hud::BSP_HudSupportManager_GetCatalogEntryAtIndex), "auto_menu", "HudSupportManager_GetCatalogEntryAtIndex", GAME_MEMBER(HudSupportManager_GetCatalogEntryAtIndex)},
    {EXE_ROW(fn::hud::BSP_HudSupportManager_ClearLoadoutIcons), "auto_menu", "HudSupportManager_ClearLoadoutIcons", GAME_MEMBER(HudSupportManager_ClearLoadoutIcons)},
    {EXE_ROW(fn::hud::BSP_HudSupportManager_GetSelectedStockCount), "auto_menu", "HudSupportManager_GetSelectedStockCount", GAME_MEMBER(HudSupportManager_GetSelectedStockCount)},
    {EXE_ROW(fn::hud::BSP_HudSupportManager_GetCatalogEntry2E4AtIndex), "auto_menu", "HudSupportManager_GetCatalogEntry2E4AtIndex", GAME_MEMBER(HudSupportManager_GetCatalogEntry2E4AtIndex)},
    {EXE_ROW(fn::menu::fn_65B1F0), "auto_menu", "function_65B1F0", GAME_MEMBER(function_65B1F0)},
    {EXE_ROW(fn::other::BSP_UnitSlotEntry_Destroy), "auto_menu", "UnitSlotEntry_Destroy", GAME_MEMBER(UnitSlotEntry_Destroy)},
    {EXE_ROW(fn::hudSupportManagerScreen::listRemove), "auto_menu", "HudSupportManagerScreen_ListRemove", GAME_MEMBER(HudSupportManagerScreen_ListRemove)},
    {s32(game::exe::fn::hud::BSP_HudSupportManager_LayoutNameLabel), "auto_menu", "HudSupportManager_LayoutNameLabel", enter_65BBC0},
    {s32(game::exe::fn::hud::BSP_HudSupportManagerScreen_UpdateNameLabelFade), "auto_menu", "HudSupportManagerScreen_UpdateNameLabelFade", enter_65BD90},
    {EXE_ROW(fn::hud::BSP_HudSupportManagerScreen_SelectValue), "auto_menu", "HudSupportManagerScreen_SelectValue", GAME_MEMBER(HudSupportManagerScreen_SelectValue)},
};
extern "C" const x32::Fn k3a_0065ABB0 = GAME_MEMBER(HudSupportManager_ClearLoadoutIcons); extern "C" void k3_0065ABB0(x32::Cpu& c) { k3a_0065ABB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0065B1F0 = GAME_MEMBER(function_65B1F0); extern "C" void k3_0065B1F0(x32::Cpu& c) { k3a_0065B1F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0065BB00 = GAME_MEMBER(UnitSlotEntry_Destroy); extern "C" void k3_0065BB00(x32::Cpu& c) { k3a_0065BB00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0065BBA0 = GAME_MEMBER(HudSupportManagerScreen_ListRemove); extern "C" void k3_0065BBA0(x32::Cpu& c) { k3a_0065BBA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0065C9A0 = GAME_MEMBER(HudSupportManagerScreen_SelectValue); extern "C" void k3_0065C9A0(x32::Cpu& c) { k3a_0065C9A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_0065A550 = &::game::xmenu65a550e::enter_65A550; extern "C" void k3_0065A550(x32::Cpu& c) { k3a_0065A550(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_0065BBC0 = &::game::xmenu65a550e::enter_65BBC0; extern "C" void k3_0065BBC0(x32::Cpu& c) { k3a_0065BBC0(c); }   // K3 direct target (batch 6: adapter of this module)
