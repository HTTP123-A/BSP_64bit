// xmenu646350_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu646350_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmenu646350 {
namespace {
// 646350
// to polish: 4 places without a name
String* STL_CopyBackward_NativeStringPair(String* string, String* string2, String* string3) {
    if (string != string2) {
        auto* string4 = advance(string3, 8);
        auto* string5 = advance(string2, 8);
        do {
            string2 += -2;
            string3 += -2;
            string5 += -2;
            string4 += -2;
            if (string3 != string2) {
                exe::NativeString_Resize(string3, string2->length, 1);
                if (string2->length != 0) {
                    std::memcpy(pointer<void>(at<s32>(string4, -4)), pointer<void>(at<s32>(string5, -4)), u32(string3->length));
                }
            }
            string4->assign(*string5);
        } while (string2 != string);
    }
    return string3;
}

// 646F20
// to polish: 3 places without a name
void STL_Fill_NativeStringPair(String* string, String* string2, String* string3) {
    auto* string4 = advance(string3, 8);
    auto* string5 = advance(string, 8);
    for (; string != string2; string += 2) {
        if (string != string3) {
            exe::NativeString_Resize(string, string3->length, 1);
            if (string3->length != 0) std::memcpy(pointer<void>(at<s32>(string5, -4)), string3->characters.get(), u32(string->length));
        }
        string5->assign(*string4);
        string5 += 2;
    }
}

// 6474C0
void function_6474C0(s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_CopyBackward_NativeStringPair(arg1, arg2, arg3);
}

// 647CA0
// to polish: 2 places without a name
Object_3* STL_Vector_Erase(Object_2* self, Object_3* object, s32 arg2, s32 arg3) {
    exe::STL_Copy_NativeStringPair(arg3 + 16, self->field_8, arg3);
    auto* child_8 = self->field_8.get();
    for (auto* object2 = advance(child_8, -16); object2 != child_8; object2 = advance(object2, 16)) {
        exe::NativeStringPair_DestroyStorage(object2);
    }
    self->field_8.address = addressOf(advance(self->field_8.get(), -16));
    object->field_4 = arg3;
    object->field_0 = arg2;
    return object;
}

// 648040
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_648040(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::hud::BSP_InGameHudRootScreen_Destruct, game::exe::fn::shared::fn_648040 + 0x8);  // InGameHudRootScreen_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at648058;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_648040 + 0x15);  // _free
at648058:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 648650
void STL_Vector_InsertN(Object_5* self, u32, s32 arg2, u32 arg3, s32 arg4) {
    struct { Object_4 part; u8 rest[4]; } local_{};
    Object_4& local = local_.part;
    local.field_14.address = addressOf(self);
    exe::NativeStringPair_CopyConstruct(&local, arg4);
    const s32 value_4 = self->field_4;
    const u32 value = value_4 != 0 ? u32(self->field_C - value_4 >> 4) : 0u;
    if (arg3 != 0u) {
        const s32 value2 = value_4 == 0 ? 0 : self->field_8 - value_4 >> 4;
        if (u32(s32(maxItems(16)) - value2) < arg3) exe::function_6473E0();
        const s32 value3 = value_4 != 0 ? self->field_8 - value_4 >> 4 : 0;
        if (value >= u32(value3 + s32(arg3))) {
            const s32 value_8 = self->field_8;
            local.field_10 = value_8;
            if (u32(value_8 - arg2 >> 4) >= arg3) {
                const s32 value4 = arg3 * 16;
                const s32 value5 = value_8 - value4;
                self->field_8 = exe::function_647D80(self, value5, value_8, value_8);
                exe::function_6474C0(arg2, value5, local.field_10);
                exe::STL_Fill_NativeStringPair(arg2, value4 + arg2, &local);
            }
            else {
                const s32 value6 = arg3 * 16;
                exe::function_647D80(self, arg2, value_8, value6 + arg2);
                const s32 value_82 = self->field_8;
                exe::function_647B20(self, value_82, s32(arg3) - (value_82 - arg2 >> 4), &local);
                self->field_8 += value6;
                exe::STL_Fill_NativeStringPair(arg2, self->field_8 - value6, &local);
            }
        }
        else {
            const s32 value7 = value >> 1;
            auto* bad_alloc_std = u32(s32(maxItems(16)) - value7) >= value ? pointer<Bad_alloc_std>(s32(value) + value7) : nullptr;
            const s32 value8 = value_4 != 0 ? self->field_8 - value_4 >> 4 : 0;
            if (addressOf(bad_alloc_std) < u32(value8 + s32(arg3))) {
                const s32 value9 = value_4 != 0 ? self->field_8 - value_4 >> 4 : 0;
                bad_alloc_std = pointer<Bad_alloc_std>(value9 + s32(arg3));
            }
            const s32 result = exe::function_644680(bad_alloc_std);
            const s32 value_42 = self->field_4;
            part<u8>(local.field_10, 0) = 0;
            const s32 result2 = exe::function_647B20(self, exe::function_647270(value_42, arg2, result, self, result, local.field_10), arg3, &local);
            const s32 value_83 = self->field_8;
            part<u8>(local.field_10, 0) = 0;
            exe::function_647270(arg2, value_83, result2, self, result2, local.field_10);
            const s32 value_43 = self->field_4;
            const s32 value10 = value_43 != 0 ? self->field_8 - value_43 >> 4 : 0;
            const s32 value11 = s32(arg3) + value10;
            if (value_43 != 0) {
                exe::function_647AA0(value_43, self->field_8);
                exe::free(self->field_4);
            }
            self->field_C = s32(addressOf(bad_alloc_std)) * 16 + result;
            self->field_8 = value11 * 16 + result;
            self->field_4 = result;
        }
    }
    exe::NativeStringPair_DestroyStorage(&local);
}

// 64A360
void HudScreenSlot46_Register(HudScreenSlot46* self) {
    exe::FrontEndScreen_Register(self);
    self->field_20 = 0;
}

// 64A400
void HudShipView_UpdateViewInput(HudShipView* self, float x1) {
    exe::HudBinoculars_UpdateView(g_E198C4->hudBinoculars_4C, x1);
    if (self->field_20 != 0) {
        auto* object_9 = g_E198C4.get();
        exe::HudScreen2E_SetViewCentre(object_9->hudScreen2E_50, 0.5f, 0.5f, object_9->hudBinoculars_4C->field_38);
    }
}

// 64A450
void HudScreenSlot46_Enter(HudScreenSlot46* self) {
    exe::HudWeaponGroupScreen_BindUnit(g_E198C4->hudScreen2E_50, self->observer_1C, self->field_20);
    auto* observer_1C = self->observer_1C.get();
    if (observer_1C) {
        void* p = &self->field_8;
        if (!exe::Observer_IsPairRegistered(observer_1C, p)) exe::Observer_RegisterPair(self->observer_1C, p);
    }
}

// 64A490
void HudScreenSlot46_Exit(HudScreenSlot46* self) {
    exe::HudWeaponGroupScreen_Release(g_E198C4->hudScreen2E_50);
    auto* observer_1C = self->observer_1C.get();
    if (observer_1C) exe::UnitInstance_SendRoleTransfer(observer_1C, 510, 0);
}

// 64A4C0
s32 HudShipViewScreen_OnObservedDestroyed(HudScreenSlot46* self, s32 arg1) {
    if (arg1 == self->field_14) {
        self->field_14 = 0;
        return arg1;
    }
    if (arg1 == self->field_18) self->field_18 = 0;
    return arg1;
}

// 64ADE0
SessionMessage160* SessionMessage160_ScalarDelete(SessionMessage160* self, u32 arg1) {
    self->type = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 64AE00
SessionMessage148* SessionMessage148_ScalarDelete(SessionMessage148* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 64B5C0
void ShipAi_ObstacleOwnerCallback(LandStateObserverVector* self, Object_15* object) {
    auto* result = callVirtual<Observer*>(object, 1);
    if (result == self->observer_14.get()) {
        self->observer_14.address = 0;
        exe::Observer_UnregisterPair(result, self);
    }
}

// 64B6D0
s32 ShipCaptainCamera_Slot130_GetUnit(ShipCaptainCamera* self) {
    if (self->field_400 == 0) return self->ship;
    return 0;
}

// 64B760
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_64B760(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::ships::BSP_ShipCamera_Destruct, game::exe::fn::shared::fn_64B760 + 0x8);  // ShipCamera_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at64B778;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::crt::free, game::exe::fn::shared::fn_64B760 + 0x15);  // _free_00bf6989
at64B778:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

// 64D610
void HudShipViewScreen46_Update(HudShipViewScreen46* self, float x1) {
    if (self->field_4 != 0 && self->unit_1C) {
        exe::HudShipView_UpdateViewInput(self, x1);
        exe::HudUnitOrder_UpdateIntegratedControls(self, x1);
        auto* object_9 = g_E198C4.get();
        if (object_9 && object_9->hudScreen2E_50) exe::HudWeaponGroupScreen_Update(object_9->hudScreen2E_50);
        exe::Unit_TorpedoStockTotal(self->unit_1C);
        if (exe::InputAction_WasPressedThisFrame(149) && callVirtual<bool>(self->unit_1C.get(), 141, {0}) && exe::UnitInstance_IsLocalPlayerRole(self->unit_1C, 0)) {
            if (!callVirtual<bool>(self->unit_1C.get(), 23, {12})) {
                struct { SessionMessage148 part; u8 rest[25]; } sessionMessage148_{};
                SessionMessage148& sessionMessage148 = sessionMessage148_.part;
                const s32 construct = exe::SessionMessage148_Construct(&sessionMessage148);
                exe::Session_RouteMessage(self->unit_1C, construct, 2, 0);
            }
            else {
                const s32 result = exe::function_812960(self->unit_1C);
                if (result != 0) {
                    struct { CommandTarget part; u8 rest[20]; } commandTarget_{};
                    CommandTarget& commandTarget = commandTarget_.part;
                    const s32 fromEntity = exe::CommandTarget_FromEntity(&commandTarget, result, 0);
                    exe::Entity_IssueCommand(self->unit_1C, game::exe::var::attackMoveOrder, fromEntity, 1);
                }
            }
        }
    }
}

// 650190
void HudSubmarineScreen_Enter() {

}

// 650430
SessionMessage161* SessionMessage161_ScalarDelete(SessionMessage161* self, u32 arg1) {
    self->field_0 = kTable_SessionMessageRoot;
    if (arg1 & 1) exe::free(self);
    return self;
}

// 650750
s32 HudPeriscopeScreen_Enter(HudPeriscopeScreen* self) {
    exe::HudPeriscopeScreen_AttachUnit(self);
    self->field_34 = -1.0f;
    callVirtual(self->field_70.get(), 13, {0});
    callVirtual(self->field_20.get(), 13, {0});
    auto* child_24 = self->field_24.get();
    if (child_24->field_122C != 2 && child_24->field_1234 != 0) {
        self->field_74 = 2;
        auto* submarineCamera_2C = self->submarineCamera_2C.get();
        if (submarineCamera_2C) {
            exe::SubmarineCamera_SelectMode(submarineCamera_2C, 1);
            self->submarineCamera_2C->field_388 = 0.0f;
        }
        callVirtual(self->field_70.get(), 13, {1});
        self->field_5C = 1.0f;
    }
    else {
        auto* submarineCamera_2C2 = self->submarineCamera_2C.get();
        self->field_74 = 0;
        if (submarineCamera_2C2) exe::SubmarineCamera_SelectMode(submarineCamera_2C2, 0);
    }
    const s32 result = callVirtual<s32>(self, 8, {0});
    auto* submarineCamera_2C3 = self->submarineCamera_2C.get();
    if (!submarineCamera_2C3) return result;
    const s32 result2 = callVirtual<s32>(submarineCamera_2C3, 55 /* Step */, {0});
    return result2;
}

// 650870
s32 SubmarineCamera_GetViewKind() {
    return 0;
}

// 650880
s32 CG_scalar_deleting_dtor_006508f0_Adjustor10(SubmarineCamera* self, s32 arg1) {
    return exe::SubmarineCamera_ScalarDeletingDtor(advance(self, -16), arg1);
}

// 650890
s32 CG_scalar_deleting_dtor_006508f0_Adjustor170(SubmarineCamera* self, s32 arg1) {
    return exe::SubmarineCamera_ScalarDeletingDtor(advance(self, -368), arg1);
}

// 6508A0
s32 CG_scalar_deleting_dtor_006508f0_Adjustor24(SubmarineCamera* self, s32 arg1) {
    return exe::SubmarineCamera_ScalarDeletingDtor(advance(self, -36), arg1);
}

// 650AE0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_650AE0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::ships::BSP_HudPeriscopeScreen_Destruct, game::exe::fn::shared::fn_650AE0 + 0x8);  // HudPeriscopeScreen_Destruct
    if ((part<u8>(arg1, 0) & 1) == 0) goto at650AF8;
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::ship::deleteSlot, game::exe::fn::shared::fn_650AE0 + 0x15);  // _free
at650AF8:
    eax = esi;
    esi = word4;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::STL_CopyBackward_NativeStringPair_00646350), "lanec_menu", "STL_CopyBackward_NativeStringPair", GAME_CDECL(STL_CopyBackward_NativeStringPair)},
    {EXE_ROW(fn::other::STL_Fill_NativeStringPair_00646F20), "lanec_menu", "STL_Fill_NativeStringPair", GAME_CDECL(STL_Fill_NativeStringPair)},
    {EXE_ROW(fn::menu::fn_6474C0), "lanec_menu", "function_6474C0", GAME_CDECL(function_6474C0)},
    {EXE_ROW(fn::other::STL_Vector_Erase_00647CA0), "lanec_menu", "STL_Vector_Erase", GAME_MEMBER(STL_Vector_Erase)},
    {s32(game::exe::fn::shared::fn_648040), "lanec_menu", "sub_648040", enter_648040},
    {EXE_ROW(fn::menu::STL_Vector_InsertN), "lanec_menu", "STL_Vector_InsertN", GAME_MEMBER(STL_Vector_InsertN)},
    {EXE_ROW(fn::menu::HudScreenSlot46_Register), "lanec_menu", "HudScreenSlot46_Register", GAME_MEMBER(HudScreenSlot46_Register)},
    {EXE_ROW(fn::ships::BSP_HudShipView_UpdateViewInput), "lanec_menu", "HudShipView_UpdateViewInput", GAME_MEMBER(HudShipView_UpdateViewInput)},
    {EXE_ROW(fn::menu::HudScreenSlot46_Enter), "lanec_menu", "HudScreenSlot46_Enter", GAME_MEMBER(HudScreenSlot46_Enter)},
    {EXE_ROW(fn::menu::HudScreenSlot46_Exit), "lanec_menu", "HudScreenSlot46_Exit", GAME_MEMBER(HudScreenSlot46_Exit)},
    {EXE_ROW(fn::menu::HudShipViewScreen_OnObservedDestroyed), "lanec_menu", "HudShipViewScreen_OnObservedDestroyed", GAME_MEMBER(HudShipViewScreen_OnObservedDestroyed)},
    {EXE_ROW(fn::menu::SessionMessage160_ScalarDelete), "lanec_menu", "SessionMessage160_ScalarDelete", GAME_MEMBER(SessionMessage160_ScalarDelete)},
    {EXE_ROW(fn::menu::SessionMessage148_ScalarDelete), "lanec_menu", "SessionMessage148_ScalarDelete", GAME_MEMBER(SessionMessage148_ScalarDelete)},
    {EXE_ROW(fn::menu::ShipAi_ObstacleOwnerCallback), "lanec_menu", "ShipAi_ObstacleOwnerCallback", GAME_MEMBER(ShipAi_ObstacleOwnerCallback)},
    {EXE_ROW(fn::menu::ShipCaptainCamera_Slot130_GetUnit), "lanec_menu", "ShipCaptainCamera_Slot130_GetUnit", GAME_MEMBER(ShipCaptainCamera_Slot130_GetUnit)},
    {s32(game::exe::fn::shared::fn_64B760), "lanec_menu", "sub_64B760", enter_64B760},
    {EXE_ROW(fn::menu::HudShipViewScreen46_Update), "lanec_menu", "HudShipViewScreen46_Update", GAME_MEMBER(HudShipViewScreen46_Update)},
    {EXE_ROW(fn::menu::HudSubmarineScreen_Enter), "lanec_menu", "HudSubmarineScreen_Enter", GAME_STDCALL(HudSubmarineScreen_Enter)},
    {EXE_ROW(fn::menu::SessionMessage161_ScalarDelete), "lanec_menu", "SessionMessage161_ScalarDelete", GAME_MEMBER(SessionMessage161_ScalarDelete)},
    {EXE_ROW(fn::menu::HudPeriscopeScreen_Enter), "lanec_menu", "HudPeriscopeScreen_Enter", GAME_MEMBER(HudPeriscopeScreen_Enter)},
    {EXE_ROW(fn::menu::SubmarineCamera_GetViewKind), "lanec_menu", "SubmarineCamera_GetViewKind", GAME_STDCALL(SubmarineCamera_GetViewKind)},
    {EXE_ROW(fn::menu::CG_scalar_deleting_dtor_006508f0_Adjustor10), "lanec_menu", "CG_scalar_deleting_dtor_006508f0_Adjustor10", GAME_MEMBER(CG_scalar_deleting_dtor_006508f0_Adjustor10)},
    {EXE_ROW(fn::menu::CG_scalar_deleting_dtor_006508f0_Adjustor170), "lanec_menu", "CG_scalar_deleting_dtor_006508f0_Adjustor170", GAME_MEMBER(CG_scalar_deleting_dtor_006508f0_Adjustor170)},
    {EXE_ROW(fn::menu::CG_scalar_deleting_dtor_006508f0_Adjustor24), "lanec_menu", "CG_scalar_deleting_dtor_006508f0_Adjustor24", GAME_MEMBER(CG_scalar_deleting_dtor_006508f0_Adjustor24)},
    {s32(game::exe::fn::shared::fn_650AE0), "lanec_menu", "sub_650AE0", enter_650AE0},
};
extern "C" const x32::Fn k3a_00646350 = GAME_CDECL(STL_CopyBackward_NativeStringPair); extern "C" void k3_00646350(x32::Cpu& c) { k3a_00646350(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00646F20 = GAME_CDECL(STL_Fill_NativeStringPair); extern "C" void k3_00646F20(x32::Cpu& c) { k3a_00646F20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006474C0 = GAME_CDECL(function_6474C0); extern "C" void k3_006474C0(x32::Cpu& c) { k3a_006474C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00647CA0 = GAME_MEMBER(STL_Vector_Erase); extern "C" void k3_00647CA0(x32::Cpu& c) { k3a_00647CA0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
