// xmenu4b7a80e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu4b7a80e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmenu4b7a80e {
namespace {
// 4B7A80
Object_1* function_4B7A80(Object_1* self) {
    auto* child_8 = self->field_8.get();
    if (child_8->field_13D != 0) return self;
    for (;;) {
        auto* child_82 = child_8->field_8.get();
        if (child_82->field_13D != 0) return child_8;
        child_8 = child_82;
    }
}

// 4B7D60
void function_4B7D60(Object_2* self) {
    checked::checkIterator(at<u32>(self, 0) != 0);
    auto* child_4 = self->field_4.get();
    if (child_4->field_13D != 0) {
        checked::checkIterator(false);
        return;
    }
    auto* child_8 = child_4->field_8.get();
    if (child_8->field_13D != 0) {
        auto* child_42 = child_4->field_4.get();
        if (child_42->field_13D == 0) {
            while (self->field_4.get() == child_42->field_8.get()) {
                self->field_4.address = addressOf(child_42);
                child_42 = child_42->field_4.get();
                if (child_42->field_13D != 0) break;
            }
        }
        self->field_4.address = addressOf(child_42);
        return;
    }
    auto* child_0 = child_8->field_0.get();
    if (child_0->field_13D == 0) {
        for (;;) {
            auto* child_02 = child_0->field_0.get();
            if (child_02->field_13D != 0) break;
            child_0 = child_02;
        }
    }
    else {
        child_0 = child_8;
    }
    self->field_4.address = addressOf(child_0);
}

// 4BAC20
void Game_RaiseOptionsMenu(Game* self) {
    if (!g_E198B8) {
        auto* allocate2 = as<OptionsMenu>(allocate(76u));
        Object_6* construct{};
        if (!allocate2) {
            construct = nullptr;
        }
        else {
            construct = exe::OptionsMenu_Construct(allocate2);
        }
        g_E198B8.address = addressOf(construct);
        callVirtual(construct, 1);
        auto* luaMachine_4 = self->scriptHost->luaMachine_4.get();
        if (luaMachine_4) exe::LuaMachine_RunString(luaMachine_4, kText_collectgarbage_collect, 0, 0, 2);
    }
    callVirtual(g_E198B8.get(), 2);
    self->state = 21;
}

// 4BB600
// to be polished: plain form, because: plain form asked for
void enter_4BB600(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    ecx = memory<u32>(game::exe::var::users);
    word4 = esi;
    esi = ecx;
    enter(c, entry - 4, game::exe::fn::other::BSP_XenonSystemManager_HasSelectedUser, game::exe::fn::other::BSP_Platform_SelectedUserLiveByte + 0xE);  // XenonSystemManager_HasSelectedUser
    if (u8(eax) == 0) goto at4BB61E;
    ecx = esi;
    enter(c, entry - 4, game::exe::fn::other::BSP_XenonSystemManager_GetSelectedSignInState, game::exe::fn::other::BSP_Platform_SelectedUserLiveByte + 0x19);  // XenonSystemManager_GetSelectedSignInState
    if (eax == 2) goto at4BB622;
at4BB61E:
    setLow(eax, 0);
    esi = word4;
    c.esp = entry + 4; return;
at4BB622:
    ecx = memory<u32>(game::exe::var::users);
    esi = word4;
    { leaveTo(c, entry, game::exe::fn::other::BSP_XenonSystemManager_GetActiveSlotByte118); return; }  // XenonSystemManager_GetActiveSlotByte118
}

// 4BC830
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_4BC830(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    word4 = ecx;
    word8 = ebx;
    wordC = esi;
    esi = memory<u32>(game::exe::var::inputDevices);
    eax = memory<u32>(esi + 0xB8);
    esi += 0xB4u;
    setLow(ebx, 0);
    if (eax == 0) goto at4BC87D;
    ecx = memory<u32>(esi + 8);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 2)); ecx = result; zero = result == 0; }
    if (zero) goto at4BC87D;
    if (eax == 0) goto at4BC863;
    edx = memory<u32>(esi + 8);
    edx -= eax;
    { const u32 old = u32(s32(edx)); const u32 result = u32(u32(s32(edx) >> 2)); edx = result; zero = result == 0; }
    if (!zero) goto at4BC868;
at4BC863:
    enter(c, entry - 0xC, game::exe::fn::crt::invalidParameter, game::exe::fn::menu::fn_4BC830 + 0x38);  // LIBCRT_unmatched_00bf6713
at4BC868:
    eax = memory<u32>(esi + 4);
    ecx = memory<u32>(eax);
    if (ecx == 0) goto at4BC87D;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    esi = wordC;
    ebx = word8;
    { leaveTo(c, entry, eax); return; }
at4BC87D:
    esi = wordC;
    setLow(eax, u8(ebx));
    ebx = word8;
    ecx = word4;
    c.esp = entry + 4; return;
}

// 4BCDF0
u32 function_4BCDF0(Object_12* self) {
    checked::checkIterator(self->field_0.address != 0);
    const u32 value_4 = self->field_4;
    checked::checkIterator(value_4 < self->field_0->field_8);
    return self->field_4;
}

// 4BCE80
Object_15* function_4BCE80(Object_14* self, Object_15* object, u32) {
    const s32 value_0 = self->field_0;
    const s32 value_4 = self->field_4;
    object->field_0 = value_0;
    object->field_4 = value_4;
    checked::checkIterator(value_0 != 0);
    checked::checkIterator(at<u32>(self, 4) < at<u32>(at<u32>(self, 0), 8));
    self->field_4 += 28;
    return object;
}

// 4BCEC0
Object_16* function_4BCEC0(Object_16* self, s32 arg1) {
    checked::checkIterator(at<u32>(self, 0) != 0);
    const s32 value = arg1 * 28;
    checked::checkIteratorPoint(pointer<u8>(at<u32>(self, 0)), at<u32>(self, 4) + u32(value));
    self->field_4 += value;
    return self;
}

// 4BEA40
void CutscenePlayerPtr_Delete(CutscenePlayerPtr* self) {
    auto* cutscenePlayer_0 = self->cutscenePlayer_0.get();
    if (cutscenePlayer_0) {
        exe::CutscenePlayer_Destruct(cutscenePlayer_0);
        exe::free(cutscenePlayer_0);
        self->cutscenePlayer_0.address = 0;
    }
}

// 4BFBF0
void Screenshot_BeginSequence() {
    u32 local[128]{};
    for (;;) {
        s32 global_E1899C = g_E1899C;
        ++g_E08210;
        if (global_E1899C == 0) global_E1899C = game::exe::var::data::data_E18B1C;
        exe::FormatString512(local, kText_s_04d, global_E1899C, g_E08210);
        const s32 result = exe::function_BF94C6(local);
        if (result == 0) {
            g_E188B8 = result;
            return;
        }
    }
}

// 4BFC70
void Game_RaiseMultiplayerMenu(Game* self) {
    if (!g_E198B4) {
        auto* allocate2 = as<MultiMenu>(allocate(104u));
        MultiMenu* construct{};
        if (!allocate2) {
            construct = nullptr;
        }
        else {
            construct = exe::MultiMenu_Construct(allocate2);
        }
        g_E198B4.address = addressOf(construct);
        callVirtual(construct, 1 /* Init */);
        auto* luaMachine_4 = self->scriptHost->luaMachine_4.get();
        if (luaMachine_4) exe::LuaMachine_RunString(luaMachine_4, kText_collectgarbage_collect, 0, 0, 2);
    }
    if (g_F8A2FC->field_4C == 0) exe::MultiMenu_PopRequestInterfaceUpTo(g_E198B4, 15);
    callVirtual(g_E198B4.get(), 2 /* Activate */);
    if (self->paused != 0) {
        g_E19610 = 0;
        exe::MultiMenu_PushRequestInterfaceLogged(g_E198B4, 16);
        auto* multiMenu = g_E198B4.get();
        const s32 board = multiMenu->board;
        if (multiMenu->field_4 != board || multiMenu->field_1C != multiMenu->field_38) {
            callVirtual(multiMenu, 4 /* ApplyPendingInterface */, {board, multiMenu->field_38});
        }
    }
    self->state = 8;
}

// 4C1AC0
s32 FrontEndFrame_GetOrCreate() {
    const s32 global_E18D80 = g_E18D80;
    if (global_E18D80 != 0) return global_E18D80;
    auto* manager = exe::SingletonLifetime_GetManager();
    auto* child_10 = manager->field_10.get();
    if (child_10) {
        call(imported(kImport_EnterCriticalSection), 0, {child_10});
        ++child_10->field_18;
    }
    if (g_E18D80 == 0) {
        auto* allocate2 = as<FrontEndFrame>(allocate(356u));
        s32 construct{};
        if (!allocate2) {
            construct = 0;
        }
        else {
            construct = exe::FrontEndFrame_Construct(allocate2);
        }
        g_E18D80 = construct;
        const s32 global_E18D802 = g_E18D80;
        const s32 value = global_E18D802 == 0 ? 0 : global_E18D802 + 8;
        exe::SingletonLifetime_Register(exe::SingletonLifetime_GetManager(), value);
    }
    if (child_10) {
        --child_10->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_10});
    }
    const s32 global_E18D803 = g_E18D80;
    return global_E18D803;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::fn_4B7A80), "auto_menu", "function_4B7A80", GAME_MEMBER(function_4B7A80)},
    {EXE_ROW(fn::menu::fn_4B7D60), "auto_menu", "function_4B7D60", GAME_MEMBER(function_4B7D60)},
    {EXE_ROW(fn::menu::Game_RaiseOptionsMenu), "auto_menu", "Game_RaiseOptionsMenu", GAME_MEMBER(Game_RaiseOptionsMenu)},
    {s32(game::exe::fn::other::BSP_Platform_SelectedUserLiveByte), "auto_menu", "Platform_SelectedUserLiveByte", enter_4BB600},
    {EXE_ROW(fn::menu::fn_4BC830), "auto_menu", "function_4BC830", enter_4BC830},
    {EXE_ROW(fn::menu::fn_4BCDF0), "auto_menu", "function_4BCDF0", GAME_MEMBER(function_4BCDF0)},
    {EXE_ROW(fn::menu::function_4BCE80), "auto_menu", "function_4BCE80", GAME_MEMBER(function_4BCE80)},
    {EXE_ROW(fn::menu::function_4BCEC0), "auto_menu", "function_4BCEC0", GAME_MEMBER(function_4BCEC0)},
    {EXE_ROW(fn::menu::CutscenePlayerPtr_Delete), "auto_menu", "CutscenePlayerPtr_Delete", GAME_MEMBER(CutscenePlayerPtr_Delete)},
    {EXE_ROW(fn::other::BSP_Screenshot_BeginSequence), "auto_menu", "Screenshot_BeginSequence", GAME_STDCALL(Screenshot_BeginSequence)},
    {EXE_ROW(fn::hud::BSP_Game_RaiseMultiplayerMenu), "auto_menu", "Game_RaiseMultiplayerMenu", GAME_MEMBER(Game_RaiseMultiplayerMenu)},
    {EXE_ROW(fn::menu::frameOwner), "auto_menu", "FrontEndFrame_GetOrCreate", GAME_STDCALL(FrontEndFrame_GetOrCreate)},
};
extern "C" const x32::Fn k3a_004B7D60 = GAME_MEMBER(function_4B7D60); extern "C" void k3_004B7D60(x32::Cpu& c) { k3a_004B7D60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004BC830 = enter_4BC830; extern "C" void k3_004BC830(x32::Cpu& c) { k3a_004BC830(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004BCDF0 = GAME_MEMBER(function_4BCDF0); extern "C" void k3_004BCDF0(x32::Cpu& c) { k3a_004BCDF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004BFBF0 = GAME_STDCALL(Screenshot_BeginSequence); extern "C" void k3_004BFBF0(x32::Cpu& c) { k3a_004BFBF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004BFC70 = GAME_MEMBER(Game_RaiseMultiplayerMenu); extern "C" void k3_004BFC70(x32::Cpu& c) { k3a_004BFC70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004C1AC0 = GAME_STDCALL(FrontEndFrame_GetOrCreate); extern "C" void k3_004C1AC0(x32::Cpu& c) { k3a_004C1AC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004B7A80 = GAME_MEMBER(function_4B7A80); extern "C" void k3_004B7A80(x32::Cpu& c) { k3a_004B7A80(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_004BB600 = &::game::xmenu4b7a80e::enter_4BB600; extern "C" void k3_004BB600(x32::Cpu& c) { k3a_004BB600(c); }   // K3 direct target (batch 6: adapter of this module)
