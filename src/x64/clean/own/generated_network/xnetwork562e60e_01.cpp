// xnetwork562e60e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork562e60e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xnetwork562e60e {
namespace {
// 562E60
s32 TMPL_LeaderboardRow_CopyBackward(LeaderboardRow* leaderboardRow, LeaderboardRow* leaderboardRow2, LeaderboardRow* leaderboardRow3) {
    const s32 value = s32(addressOf(leaderboardRow3)) - (s32(addressOf(leaderboardRow2) - addressOf(leaderboardRow)) >> 6) * 64;
    if (leaderboardRow != leaderboardRow2) {
        const s32 value2 = s32(addressOf(leaderboardRow3) - addressOf(leaderboardRow2));
        do {
            leaderboardRow2 = advance(leaderboardRow2, -64);
            exe::LeaderboardRow_Assign(advance(leaderboardRow2, value2), leaderboardRow2);
        } while (leaderboardRow2 != leaderboardRow);
    }
    return value;
}

// 562EE0
LeaderboardRow* function_562EE0(LeaderboardRowVector* self, LeaderboardRow* leaderboardRow, u32 arg2, LeaderboardRow* leaderboardRow2) {
    exe::function_562C80(leaderboardRow, arg2, leaderboardRow2, self, leaderboardRow2, addressOf(self) & 0xFFFFFF00u);
    return advance(leaderboardRow, s32(arg2) * 64);
}

// 562F20
void function_562F20(LeaderboardRow* leaderboardRow, LeaderboardRow* leaderboardRow2) {
    for (; leaderboardRow != leaderboardRow2; leaderboardRow = advance(leaderboardRow, 64)) {
        exe::LeaderboardRow_Destroy(leaderboardRow);
    }
}

// 5630F0
// to polish: 5 places without a name
void LeaderboardRowVector_InsertN(LeaderboardRowVector* self, u32, LeaderboardRow* leaderboardRow, u32 arg3, s32 arg4) {
    struct { LeaderboardRow part; u8 rest[4]; } leaderboardRow2_{};
    LeaderboardRow& leaderboardRow2 = leaderboardRow2_.part;
    leaderboardRow2.leaderboardRowVector_44.address = addressOf(self);
    exe::LeaderboardRow_CopyConstruct(&leaderboardRow2, arg4);
    auto* leaderboardRow_4 = self->leaderboardRow_4.get();
    const u32 value = leaderboardRow_4 ? u32(self->field_C - s32(addressOf(leaderboardRow_4)) >> 6) : 0u;
    if (arg3 != 0u) {
        const s32 value2 = !leaderboardRow_4 ? 0 : s32(self->leaderboardRow_8.address - addressOf(leaderboardRow_4)) >> 6;
        if (u32(s32(maxItems(64)) - value2) < arg3) exe::function_562BA0();
        const s32 value3 = leaderboardRow_4 ? s32(self->leaderboardRow_8.address - addressOf(leaderboardRow_4)) >> 6 : 0;
        if (value >= u32(value3 + s32(arg3))) {
            auto* leaderboardRow_8 = self->leaderboardRow_8.get();
            leaderboardRow2.leaderboardRow_40.address = addressOf(leaderboardRow_8);
            if (u32(s32(addressOf(leaderboardRow_8) - addressOf(leaderboardRow)) >> 6) >= arg3) {
                const s32 value4 = arg3 * 64;
                LeaderboardRow* leaderboardRow3 = pointer<LeaderboardRow>(s32(addressOf(leaderboardRow_8)) - value4);
                self->leaderboardRow_8.address = addressOf(exe::function_563070(self, leaderboardRow3, leaderboardRow_8, leaderboardRow_8));
                exe::TMPL_LeaderboardRow_CopyBackward(leaderboardRow, leaderboardRow3, leaderboardRow2.leaderboardRow_40);
                exe::function_562C50(leaderboardRow, advance(leaderboardRow, value4), &leaderboardRow2);
            }
            else {
                const s32 value5 = arg3 * 64;
                exe::function_563070(self, leaderboardRow, leaderboardRow_8, advance(leaderboardRow, value5));
                auto* leaderboardRow_82 = self->leaderboardRow_8.get();
                exe::function_562EE0(self, leaderboardRow_82, s32(arg3) - (s32(addressOf(leaderboardRow_82) - addressOf(leaderboardRow)) >> 6), &leaderboardRow2);
                self->leaderboardRow_8.address = addressOf(advance(self->leaderboardRow_8.get(), value5));
                exe::function_562C50(leaderboardRow, s32(self->leaderboardRow_8.address) - value5, &leaderboardRow2);
            }
        }
        else {
            const s32 value6 = value >> 1;
            auto* bad_alloc_std = u32(s32(maxItems(64)) - value6) >= value ? pointer<Bad_alloc_std>(s32(value) + value6) : nullptr;
            const s32 value7 = leaderboardRow_4 ? s32(self->leaderboardRow_8.address - addressOf(leaderboardRow_4)) >> 6 : 0;
            if (addressOf(bad_alloc_std) < u32(value7 + s32(arg3))) {
                const s32 value8 = leaderboardRow_4 ? s32(self->leaderboardRow_8.address - addressOf(leaderboardRow_4)) >> 6 : 0;
                bad_alloc_std = pointer<Bad_alloc_std>(value8 + s32(arg3));
            }
            auto* result = exe::function_561250(bad_alloc_std);
            auto* leaderboardRow_42 = self->leaderboardRow_4.get();
            part<u8>(leaderboardRow2.leaderboardRow_40, 0) = 0;
            auto* result2 = exe::function_562EE0(self, exe::function_562B10(leaderboardRow_42, leaderboardRow, result, self, result, leaderboardRow2.leaderboardRow_40), arg3, &leaderboardRow2);
            auto* leaderboardRow_83 = self->leaderboardRow_8.get();
            part<u8>(leaderboardRow2.leaderboardRow_40, 0) = 0;
            exe::function_562B10(leaderboardRow, leaderboardRow_83, result2, self, result2, leaderboardRow2.leaderboardRow_40);
            auto* leaderboardRow_43 = self->leaderboardRow_4.get();
            const s32 value9 = leaderboardRow_43 ? s32(self->leaderboardRow_8.address - addressOf(leaderboardRow_43)) >> 6 : 0;
            const s32 value10 = s32(arg3) + value9;
            if (leaderboardRow_43) {
                exe::function_562F20(leaderboardRow_43, self->leaderboardRow_8);
                exe::free(self->leaderboardRow_4);
            }
            self->field_C = addressOf(advance(result, s32(addressOf(bad_alloc_std)) * 64));
            self->leaderboardRow_8.address = addressOf(advance(result, value10 * 64));
            self->leaderboardRow_4.address = addressOf(result);
        }
    }
    exe::LeaderboardRow_Destroy(&leaderboardRow2);
}

// 563370
LeaderboardsScreen* LeaderboardsScreen_Construct(LeaderboardsScreen* self) {
    exe::FrontEndScreen_Construct(self);
    self->field_8 = kTable_BriefingScreen;
    self->field_C = kTable_BriefingScreen_;
    self->field_0 = kTable_LeaderboardsScreen;
    self->field_8 = kText__4V;
    self->field_C = kTable_LeaderboardsScreen_;
    self->field_10.field_4 = 0;
    self->field_10.field_8 = 0;
    self->field_10.field_C = 0;
    exe::GuiScroller_Construct(&self->field_34);
    exe::GuiScroller_Construct(&self->field_BC);
    return self;
}

// 5633F0
s32 LeaderboardsScreen_GetScreenId() {
    return 10;
}

// 563400
// to be polished: plain form, because: plain form asked for
void enter_563400(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = esi;
    esi = ecx;
    ecx = esi + 0x28;
    enter(c, entry - 4, game::exe::fn::screen::recaptureScroller, game::exe::fn::hud::BSP_LeaderboardsWidgetListener_Current1C + 0xB);  // GuiScroller_RecaptureBasePositions
    ecx = esi + 0xB0;
    esi = word4;
    { leaveTo(c, entry, game::exe::fn::screen::recaptureScroller); return; }  // GuiScroller_RecaptureBasePositions
}

// 563430
s32 LeaderboardsScreen_CollectChildren(LeaderboardsScreen* self, s32 arg1) {
    return exe::function_4D6790(arg1, &self->field_30);
}

// 563440
void LeaderboardsScreen_Destruct(LeaderboardsScreen* self) {
    self->field_0 = kTable_LeaderboardsScreen;
    self->field_8 = kText__4V;
    self->field_C = kTable_LeaderboardsScreen_;
    auto* orCreate = exe::GuiManager_GetOrCreate(self);
    exe::GuiManager_RemoveAndDestroyPage(orCreate, self->field_30);
    const s32 value_4 = self->field_10.field_4;
    auto* object = &self->field_10;
    if (value_4 != 0) {
        exe::function_4D0B80(value_4, object->field_8, object, self);
        exe::free(object->field_4);
    }
    object->field_4 = 0;
    object->field_8 = 0;
    object->field_C = 0;
    self->field_8 = kTable_BriefingScreen;
    exe::FrontEndScreen_Destruct(self);
}

// 563500
void function_563500(Object_5* self) {
    const s32 value_8 = self->field_8;
    const s32 value_4 = self->field_4;
    u32 local[2]{};
    exe::STL_LocalisedEntryVector_EraseRange(self, local, self, value_4, self, value_8);
}

// 563760
Object_5* function_563760(Object_5* self, Object_5* results) {
    if (self != results) {
        const s32 value_4 = results->field_4;
        if (value_4 != 0) {
            const s32 value_8 = results->field_8;
            const u32 value = (value_8 - value_4) / 96;
            const u32 value2 = value;
            if (value2 != 0u) {
                const s32 value_42 = self->field_4;
                u32 value3{};
                if (value_42 == 0) {
                    value3 = 0u;
                }
                else {
                    const u32 value4 = (self->field_8 - value_42) / 96;
                    value3 = value4;
                }
                if (value2 <= value3) {
                    const s32 result = exe::function_4CC7A0(results->field_4, value_8, value_42);
                    exe::function_4D0B80(result, self->field_8, self, addressOf(results) & 0xFFFFFF00u);
                    const s32 value_43 = results->field_4;
                    if (value_43 == 0) {
                        self->field_8 = value_43 * 96 + self->field_4;
                        return self;
                    }
                    const s32 value5 = (results->field_8 - value_43) / 96;
                    self->field_8 = value5 * 96 + self->field_4;
                    return self;
                }
                u32 value6{};
                if (value_42 == 0) {
                    value6 = 0u;
                }
                else {
                    const u32 value7 = (self->field_C - value_42) / 96;
                    value6 = value7;
                }
                if (value2 <= value6) {
                    const s32 result2 = exe::function_4B5800(self);
                    const s32 value_44 = results->field_4;
                    const s32 value8 = result2 * 96 + value_44;
                    exe::function_4CE1E0(value_44, value8, value_42);
                    self->field_8 = exe::function_563040(self, value8, results->field_8, self->field_8);
                    return self;
                }
                if (value_42 != 0) {
                    exe::function_4D4580(self, value_42, self->field_8);
                    exe::free(self->field_4);
                }
                if (exe::function_4D19C0(self, exe::function_4B5800(results))) {
                    self->field_8 = exe::function_563040(self, results->field_4, results->field_8, self->field_4);
                }
                return self;
            }
        }
        exe::function_563500(self);
    }
    return self;
}

// 564E70
// to polish: 2 places without a name
void LeaderboardsScreen_ResetRows(LeaderboardsScreen* self, s32 extra) {
    self->field_148 = 0;
    exe::GuiListbox_SetListener(self->lowerList, 0);
    exe::GuiListbox_ClearRows(self->lowerList);
    auto* upperArrows = self->upperArrows.get();
    u32 value_B8{};
    if (upperArrows->field_85 == 0) {
        value_B8 = self->field_B8;
    }
    else {
        value_B8 = exe::GuiListbox_GetSelectedIndex(upperArrows);
    }
    auto* object_9 = g_E19468.get();
    if (!object_9 || value_B8 >= u32(g_E1946C - s32(addressOf(object_9)) >> 6)) object_9 = g_E19468.get();
    exe::GuiText_SetEllipsizedSource(self->guiText_138, extra, advance(object_9, s32(value_B8) * 64 + 12), -1.0f, 1);
    auto* upperArrows2 = self->upperArrows.get();
    self->field_24 = 0;
    u32 value_B82{};
    if (upperArrows2->field_85 == 0) {
        value_B82 = self->field_B8;
    }
    else {
        value_B82 = exe::GuiListbox_GetSelectedIndex(upperArrows2);
    }
    auto* object_92 = g_E19468.get();
    if (!object_92 || value_B82 >= u32(g_E1946C - s32(addressOf(object_92)) >> 6)) object_92 = g_E19468.get();
    exe::MultiMenu_SetLimboState(self, at<s32>(object_92, s32(value_B82) * 64));
    self->field_154 = 2;
}

// ---- functions whose arguments come in registers
void enter_564E70(Cpu& c) { enterPrivate(c, 0, [&] { return LeaderboardsScreen_ResetRows(incoming<LeaderboardsScreen*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::other::TMPL_LeaderboardRow_CopyBackward_00562e60), "auto_network", "TMPL_LeaderboardRow_CopyBackward", GAME_CDECL(TMPL_LeaderboardRow_CopyBackward)},
    {EXE_ROW(fn::network::fn_562EE0), "auto_network", "function_562EE0", GAME_MEMBER(function_562EE0)},
    {EXE_ROW(fn::network::fn_562F20), "auto_network", "function_562F20", GAME_STDCALL(function_562F20)},
    {EXE_ROW(fn::network::LeaderboardRowVector_InsertN), "auto_network", "LeaderboardRowVector_InsertN", GAME_MEMBER(LeaderboardRowVector_InsertN)},
    {EXE_ROW(fn::other::BSP_LeaderboardsScreen_Construct), "auto_network", "LeaderboardsScreen_Construct", GAME_MEMBER(LeaderboardsScreen_Construct)},
    {EXE_ROW(fn::network::LeaderboardsScreen_GetScreenId), "auto_network", "LeaderboardsScreen_GetScreenId", GAME_STDCALL(LeaderboardsScreen_GetScreenId)},
    {s32(game::exe::fn::hud::BSP_LeaderboardsWidgetListener_Current1C), "auto_network", "LeaderboardsWidgetListener_Current1C", enter_563400},
    {EXE_ROW(fn::network::LeaderboardsScreen_CollectChildren), "auto_network", "LeaderboardsScreen_CollectChildren", GAME_MEMBER(LeaderboardsScreen_CollectChildren)},
    {EXE_ROW(fn::other::BSP_LeaderboardsScreen_Destruct), "auto_network", "LeaderboardsScreen_Destruct", GAME_MEMBER(LeaderboardsScreen_Destruct)},
    {EXE_ROW(fn::network::fn_563500), "auto_network", "function_563500", GAME_MEMBER(function_563500)},
    {EXE_ROW(fn::network::fn_563760), "auto_network", "function_563760", GAME_MEMBER(function_563760)},
    {s32(game::exe::fn::other::BSP_LeaderboardsScreen_ResetRows), "auto_network", "LeaderboardsScreen_ResetRows", enter_564E70},
};
extern "C" const x32::Fn k3a_00562E60 = GAME_CDECL(TMPL_LeaderboardRow_CopyBackward); extern "C" void k3_00562E60(x32::Cpu& c) { k3a_00562E60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00562EE0 = GAME_MEMBER(function_562EE0); extern "C" void k3_00562EE0(x32::Cpu& c) { k3a_00562EE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00562F20 = GAME_STDCALL(function_562F20); extern "C" void k3_00562F20(x32::Cpu& c) { k3a_00562F20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00563370 = GAME_MEMBER(LeaderboardsScreen_Construct); extern "C" void k3_00563370(x32::Cpu& c) { k3a_00563370(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00563500 = GAME_MEMBER(function_563500); extern "C" void k3_00563500(x32::Cpu& c) { k3a_00563500(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00563760 = GAME_MEMBER(function_563760); extern "C" void k3_00563760(x32::Cpu& c) { k3a_00563760(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00564E70 = &::game::xnetwork562e60e::enter_564E70; extern "C" void k3_00564E70(x32::Cpu& c) { k3a_00564E70(c); }   // K3 direct target (batch 6: adapter of this module)
