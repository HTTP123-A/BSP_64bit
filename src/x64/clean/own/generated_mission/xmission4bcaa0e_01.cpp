// xmission4bcaa0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/ships/role_state.h"   // the cost of a unit lives in the owner of the role owner layer
#include "own/auto/checked_iterators.h"
#include "xmission4bcaa0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmission4bcaa0e {
namespace {
// 4BCAA0
void Game_AdjustMissionStartCounters(Game* self, s32 arg1) {
    auto* object_3 = g_F8A2FC.get();
    if (!object_3 || !callVirtual<bool>(object_3, 102)) return;
    const s32 value_F0 = self->profile.field_F0;
    s32 value_EC{};
    s32 value{};
    if (u8(arg1) == 0) {
        value = value_F0 == 0 ? 0 : value_F0 - 1;
        value_EC = self->profile.field_EC;
    }
    else {
        value_EC = self->profile.field_EC + 1;
        value = value_F0 + 1;
    }
    auto* playerProfile = &self->profile;
    playerProfile->field_F0 = value;
    playerProfile->field_EC = value_EC;
    exe::PlayerProfile_SaveThenCall(playerProfile, 0, kFunction_StorageOperation_EmptyContinuation);
}

// 4BCB10
// to polish: 4 places without a name
void* function_4BCB10(Object_4* self, s32 arg1) {
    checked::checkIterator(u32(arg1) <= at<u32>(self, 20));
    if (self->field_18 < 16u) return as<void>(advance(self, arg1 + 4));
    return pointer<void>(at<s32>(self, 4) + arg1);
}

// 4BCE50
Object_5* function_4BCE50(Object_5* self) {
    checked::checkIterator(at<u32>(self, 0) != 0);
    checked::checkIterator(at<u32>(self, 4) < at<u32>(at<u32>(self, 0), 8));
    self->field_4 += 28;
    return self;
}

// 4BFE50
bool Game_IsMultiplayerSpectatorActive() {
    auto* object_6 = g_E188A8.get();
    s32 value_614{};
    if (object_6->field_61C == 0) {
        value_614 = object_6->field_614;
        if (object_6->field_1FE4 == 0 && value_614 != 9 && value_614 != 8) return false;
    }
    else {
        value_614 = object_6->field_614;
    }
    if ((value_614 == 4 || value_614 == 5 || value_614 == 6 || value_614 == 7) && exe::function_6529E0(g_E198C4->hudSupportManagerScreen_BC) && exe::HudSupportManagerScreen_IsMode1(g_E198C4->hudSupportManagerScreen_BC)) {
        return true;
    }
    return false;
}

// 4C0C30
void GameSingleton_Delete_E18E6C() {
    if (g_E18E6C) {
        auto* manager = exe::SingletonLifetime_GetManager();
        auto* child_10 = manager->field_10.get();
        if (child_10) {
            call(imported(kImport_EnterCriticalSection), 0, {child_10});
            ++child_10->field_18;
        }
        auto* object_10 = g_E18E6C.get();
        if (object_10) {
            exe::SingletonLifetime_Unregister(exe::SingletonLifetime_GetManager(), advance(object_10, 12));
            auto* object_102 = g_E18E6C.get();
            if (object_102) callVirtual(object_102, 3, {1});
            g_E18E6C.address = 0;
        }
        if (child_10) {
            --child_10->field_18;
            call(imported(kImport_LeaveCriticalSection), 0, {child_10});
        }
    }
}

// 4C0CE0
void GameSingleton_Delete_E18D80() {
    if (g_E18D80) {
        auto* manager = exe::SingletonLifetime_GetManager();
        auto* child_10 = manager->field_10.get();
        if (child_10) {
            call(imported(kImport_EnterCriticalSection), 0, {child_10});
            ++child_10->field_18;
        }
        auto* object_11 = g_E18D80.get();
        if (object_11) {
            exe::SingletonLifetime_Unregister(exe::SingletonLifetime_GetManager(), advance(object_11, 8));
            auto* object_112 = g_E18D80.get();
            if (object_112) callVirtual(object_112, 3, {1});
            g_E18D80.address = 0;
        }
        if (child_10) {
            --child_10->field_18;
            call(imported(kImport_LeaveCriticalSection), 0, {child_10});
        }
    }
}

// 4C0D90
void GameSingleton_Delete_F89B34() {
    if (g_F89B34) {
        auto* manager = exe::SingletonLifetime_GetManager();
        auto* child_10 = manager->field_10.get();
        if (child_10) {
            call(imported(kImport_EnterCriticalSection), 0, {child_10});
            ++child_10->field_18;
        }
        if (g_F89B34) {
            auto* manager2 = exe::SingletonLifetime_GetManager();
            exe::SingletonLifetime_Unregister(manager2, g_F89B34);
            auto* object_12 = g_F89B34.get();
            if (object_12) callVirtual(object_12, 0, {1});
            g_F89B34.address = 0;
        }
        if (child_10) {
            --child_10->field_18;
            call(imported(kImport_LeaveCriticalSection), 0, {child_10});
        }
    }
}

// 4C2BE0
void UnitList_AppendAll(UnitList* self, Object_14* src) {
    auto* child_4 = src->field_4.get();
    while (child_4) {
        const s32 value_8 = child_4->field_8;
        auto* allocate2 = as<Object_16>(allocate(12u));
        if (!allocate2) {
            allocate2 = nullptr;
        }
        else {
            allocate2->field_0.address = 0;
            allocate2->field_4.address = 0;
            allocate2->field_8 = 0;
        }
        allocate2->field_8 = value_8;
        allocate2->field_0.address = self->first.address;
        if (self->count == 0) {
            self->last.address = addressOf(allocate2);
        }
        else {
            self->first->field_4.address = addressOf(allocate2);
        }
        self->first.address = addressOf(allocate2);
        allocate2->field_4.address = 0;
        ++self->count;
        child_4 = child_4->field_4.get();
    }
}

// 4C2DF0
u8 CommandLine_MatchesToken(Object_17* object, u8* to) {
    const s32 value = addressOf(to + 1);
    auto* p = to;
    for (;;) {
        auto* p2 = p + 1;
        if (*p == 0) {
            return u8(u8(exe::STL_LegacySboString_CompareSubstring(object, 0, object->field_14, to, s32(addressOf(p2)) - value) != 0 ? -1 : 0) + 1);
        }
        p = p2;
    }
}

// 4C3840
// to be polished: plain form, because: argument nobody takes at 4C39C0
void enter_4C3840(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    bool carry = false, zero = false, negative = false, parity = false, less = false;
    push(c, 0xFFFFFFFFu);
    push(c, game::exe::fn::eh::BSP_Game_AssignPartyPlayerSlots);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0xACu;
    eax = 0;
    push(c, ebx);
    push(c, ebp);
    memory<u32>(esp + 0x18) = eax;
    memory<u32>(esp + 0x1C) = eax;
    memory<u32>(esp + 0x20) = eax;
    memory<u32>(esp + 0x24) = eax;
    memory<u32>(esp + 0x28) = eax;
    memory<u32>(esp + 0x2C) = eax;
    eax = memory<u32>(game::exe::var::theGame);
    ebp = ecx;
    ecx = memory<u32>(eax + 0x5FC);
    ebx = memory<u32>(ecx + 0x988);
    push(c, esi);
    esi = 0;
    { const u32 result = u32(ebx); zero = result == 0; less = s32(result) < 0; }
    push(c, edi);
    memory<u32>(esp + 0x10) = ebp;
    if (less || zero) goto at4C38D5;
    edi = ebp + 0x18CC;
    esp = esp;
at4C38A0:
    eax = memory<u32>(edi);
    if (memory<u8>(eax + 8) == 0) goto at4C38CB;
    if (memory<u8>(eax + 9) == 0) goto at4C38B4;
    if (memory<u8>(eax + 0xA) == 0) goto at4C38CB;
at4C38B4:
    eax = memory<u32>(eax + 0x28);
    edx = memory<u32>(esp + eax * 4 + 0x20);
    ecx = esp + eax * 4 + 0x20;
    eax = edx + eax * 8;
    edx += 1;
    memory<u32>(esp + eax * 4 + 0x5C) = esi;
    memory<u32>(ecx) = edx;
at4C38CB:
    esi += 1;
    edi += 4;
    if (s32(esi) < s32(ebx)) goto at4C38A0;
at4C38D5:
    ecx = memory<u32>(game::exe::var::data::data_F87198);
    edi = memory<u32>(ecx);
    memory<u32>(esp + 0x1C) = edi;
at4C38E1:
    if (edi == memory<u32>(game::exe::var::data::data_F87198)) goto at4C3A5C;
    { const u8 left = memory<u8>(esp + 0xCC), right = 0, result = u8(left - right); zero = result == 0; }
    esi = memory<u32>(edi + 8);
    if (zero) goto at4C3931;
    { const u32 bits = bitsOf(::units::roleOf(esi).cost); x0 = {}; x0.u[0] = bits; }
    { const double left = x0.f[0], right = memory<float>(game::exe::var::rdata::rdata_D7A218); carry = !(left >= right); zero = sameOrUnordered(left, right); negative = false; parity = left != left || right != right; }
    setHigh(eax, 2u | u32(carry) | u32(parity) << 2 | u32(zero) << 6 | u32(negative) << 7);
    if (even((high(eax) & 0x44u))) goto at4C3931;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x1Cu);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::mission::shareUnits + 0xDA);
    if (u8(eax) != 0) goto at4C3931;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x5C);
    push(c, 9);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::mission::shareUnits + 0xE9);
    if (u8(eax) == 0) goto at4C3A42;
at4C3931:
    if (memory<u8>(esi + 0x5C) == 0) goto at4C3A42;
    if (memory<u8>(esi + 0x5D) != 0) goto at4C3A42;
    if (memory<u8>(esi + 0x60) != 0) goto at4C3A42;
    if (memory<u8>(esi + 0x5E) != 0) goto at4C3A42;
    ecx = memory<u32>(esi + 0x188);
    if (ecx > 7) goto at4C3A42;
    eax = memory<u32>(ebp + ecx * 4 + 0x18CC);
    if (memory<u8>(eax + 8) == 0) goto at4C3989;
    if (memory<u8>(eax + 9) == 0) goto at4C3A42;
    if (memory<u8>(eax + 0xA) != 0) goto at4C3A42;
at4C3989:
    eax = memory<u32>(eax + 0x28);
    edx = memory<u32>(esp + eax * 4 + 0x20);
    { const u32 result = u32(edx); zero = result == 0; }
    memory<u32>(esp + 0x14) = edx;
    if (!zero) goto at4C39B0;
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x148);
    push(c, 8);
    push(c, 0x1FFu);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::mission::shareUnits + 0x16B);
    goto at4C3A42;
at4C39B0:
    ebp = memory<u32>(esp + eax * 4 + 0x2C);
    edi = esp + eax * 4 + 0x2C;
    edx = ebp + eax * 8;
    ebx = memory<u32>(esp + edx * 4 + 0x5C);
    push(c, ebx);
    push(c, ecx);
    push(c, eax);
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x10);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::mission::shareUnits + 0x18C);
    push(c, eax);
    push(c, game::exe::var::text::s_party_d_player_d_player_d);  // "%s(party %d player %d)=>player %d"
    enter(c, esp, game::exe::fn::planes::complain, game::exe::fn::mission::shareUnits + 0x197);
    esp += 0x14u;
    push(c, 0x53u);
    ecx = esp + 0x3C;
    enter(c, esp, game::exe::fn::message::construct, game::exe::fn::mission::shareUnits + 0x1A5);  // SessionMessage_ConstructBase
    eax = 0;
    memory<u16>(esp + 0x50) = u16(u16(eax));
    memory<u8>(esp + 0x52) = u8(u8(eax));
    memory<u32>(esp + 0x3C) = 1;
    memory<u8>(esp + 0x54) = u8(u8(eax));
    memory<u32>(esp + 0x38) = game::exe::var::rdata::rdata_CE74B4;
    memory<u32>(esp + 0x58) = ebx;
    push(c, eax);
    push(c, eax);
    memory<u32>(esp + 0xCC) = eax;
    eax = esp + 0x40;
    push(c, eax);
    ecx = esi;
    enter(c, esp, game::exe::fn::message::sendToHost, game::exe::fn::mission::shareUnits + 0x1DD);  // Session_RouteMessage
    eax = ebp + 1;
    edx = u32(s32(eax) >> 31);
    { const int64_t number = int64_t(wide(eax, edx)), by = s32(memory<u32>(esp + 0x14)); eax = u32(number / by); edx = u32(number % by); }
    ebp = memory<u32>(esp + 0x10);
    memory<u32>(esp + 0xC4) = 0xFFFFFFFFu;
    memory<u32>(esp + 0x38) = game::exe::vtable::Message;
    memory<u32>(edi) = edx;
    edi = memory<u32>(esp + 0x1C);
at4C3A42:
    if (edi != memory<u32>(game::exe::var::data::data_F87198)) goto at4C3A4F;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::mission::shareUnits + 0x20F);  // LIBCRT_unmatched_00bf6713
at4C3A4F:
    ecx = memory<u32>(edi);
    memory<u32>(esp + 0x1C) = ecx;
    edi = ecx;
    goto at4C38E1;
at4C3A5C:
    ecx = memory<u32>(esp + 0xBC);
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esp += 0xB8u;
    c.esp = esp + 8; return;
}

// 4C3A80
// to polish: 4 places without a name
void Game_UpdatePlayerSlotUnitFlags(Game* self) {
    if (self->state == 13) {
        const s32 localPlayer = self->localPlayer;
        if (localPlayer >= 0 && localPlayer <= 7) {
            auto* object_7 = g_E198C4.get();
            if (object_7 && object_7->inGameHudRoot_40) exe::InGameHudRoot_EnsureSelectableControlledUnit(object_7->inGameHudRoot_40);
            const u32 owner = game::exe::var::data::data_F87194;
            auto* child_0 = g_F87198->field_0.get();
            const u32 value = pointer<u8>(at<s32>(self, self->localPlayer * 4 + 6348))[25] * 0x1000000;
            bool leave = false;
            Unit* unit_8{};
            for (;;) {
                auto* object_18 = g_F87198.get();
                checked::checkIteratorOwner(owner, game::exe::var::data::data_F87194);
                if (child_0 == object_18) {
                    leave = true;
                    break;
                }
                checked::checkIteratorNode(owner, addressOf(child_0));
                unit_8 = child_0->unit_8.get();
                if ((callVirtual<bool>(unit_8, 23, {5}) || callVirtual<bool>(unit_8, 23, {24})) && exe::Unit_IsSelectableForCurrentPlayer(unit_8, 0)) {
                    break;
                }
                checked::checkIterator(addressOf(child_0) != at<u32>(owner, 4));
                child_0 = child_0->field_0.get();
            }
            s32 value2{};
            if (!leave) {
                value2 = 0;
            }
            else {
                value2 = 1;
                unit_8 = nullptr;
            }
            if (value >> 24 != 0u && u8(value2) == 0) {
                exe::InGameHudRoot_SetSpectatedUnit(g_E198C4->inGameHudRoot_40, unit_8);
                if (exe::InGameHud_GetControlledUnit() == 0) value2 = 1;
            }
            pointer<u8>(at<s32>(self, self->localPlayer * 4 + 6348))[25] = u8(value2);
            if (self->field_2194 != 0) {
                auto* object_72 = g_E198C4.get();
                if (object_72 && object_72->field_B8) {
                    auto* child_B8 = object_72->field_B8.get();
                    if (child_B8->field_10) callVirtual(child_B8->field_10.get(), 13, {value2});
                }
            }
            auto* child_02 = g_F87198->field_0.get();
            bool leave2 = false;
            for (;;) {
                auto* object_182 = g_F87198.get();
                checked::checkIteratorOwner(owner, game::exe::var::data::data_F87194);
                if (child_02 == object_182) {
                    leave2 = true;
                    break;
                }
                checked::checkIteratorNode(owner, addressOf(child_02));
                if (exe::Unit_IsSelectableForControl(child_02->unit_8, g_E188C4, 0)) break;
                checked::checkIterator(addressOf(child_02) != at<u32>(owner, 4));
                child_02 = child_02->field_0.get();
            }
            const bool yes = leave2;
            pointer<u8>(at<s32>(self, g_E188C4 * 4 + 6348))[25] = yes;
            s32 value3 = (g_E188C4 + 1) & 0x80000007u;
            if (value3 < 0) value3 = ((value3 - 1) | 0xFFFFFFF8u) + 1;
            g_E188C4 = value3;
        }
    }
}

// 4C4A50
void GamePointerBlocks_DestroyActualStorage(GamePointerBlocks* self) {
    while (self->field_10 != 0) {
        const s32 value_10 = self->field_10;
        if (value_10 != 0) {
            const s32 value = value_10 - 1;
            self->field_10 = value;
            if (value == 0) self->field_C = 0;
        }
    }
    s32 value_8 = self->field_8;
    while (value_8 != 0) {
        auto* child_4 = self->field_4.get();
        --value_8;
        auto* p = child_4 + value_8;
        if (child_4[value_8] != 0) exe::free(*p);
    }
    auto* child_42 = self->field_4.get();
    if (child_42) exe::free(child_42);
    self->field_4.address = 0;
    self->field_8 = 0;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_Game_AdjustMissionStartCounters), "auto_mission", "Game_AdjustMissionStartCounters", GAME_MEMBER(Game_AdjustMissionStartCounters)},
    {EXE_ROW(fn::mission::function_4BCB10), "auto_mission", "function_4BCB10", GAME_MEMBER(function_4BCB10)},
    {EXE_ROW(fn::mission::fn_4BCE50), "auto_mission", "function_4BCE50", GAME_MEMBER(function_4BCE50)},
    {EXE_ROW(fn::mission::Game_IsMultiplayerSpectatorActive), "auto_mission", "Game_IsMultiplayerSpectatorActive", GAME_STDCALL(Game_IsMultiplayerSpectatorActive)},
    {EXE_ROW(fn::mission::GameSingleton_Delete_E18E6C), "auto_mission", "GameSingleton_Delete_E18E6C", GAME_STDCALL(GameSingleton_Delete_E18E6C)},
    {EXE_ROW(fn::mission::GameSingleton_Delete_E18D80), "auto_mission", "GameSingleton_Delete_E18D80", GAME_STDCALL(GameSingleton_Delete_E18D80)},
    {EXE_ROW(fn::mission::GameSingleton_Delete_F89B34), "auto_mission", "GameSingleton_Delete_F89B34", GAME_STDCALL(GameSingleton_Delete_F89B34)},
    {EXE_ROW(fn::mission::UnitList_AppendAll), "auto_mission", "UnitList_AppendAll", GAME_MEMBER(UnitList_AppendAll)},
    {EXE_ROW(fn::other::BSP_CommandLine_MatchesToken), "auto_mission", "CommandLine_MatchesToken", GAME_CDECL(CommandLine_MatchesToken)},
    {s32(game::exe::fn::mission::shareUnits), "auto_mission", "Game_AssignPartyPlayerSlots", enter_4C3840},
    {EXE_ROW(fn::other::BSP_Game_UpdatePlayerSlotUnitFlags), "auto_mission", "Game_UpdatePlayerSlotUnitFlags", GAME_MEMBER(Game_UpdatePlayerSlotUnitFlags)},
    {EXE_ROW(fn::other::BSP_GamePointerBlocks_DestroyActualStorage), "auto_mission", "GamePointerBlocks_DestroyActualStorage", GAME_MEMBER(GamePointerBlocks_DestroyActualStorage)},
};
extern "C" const x32::Fn k3a_004BCE50 = GAME_MEMBER(function_4BCE50); extern "C" void k3_004BCE50(x32::Cpu& c) { k3a_004BCE50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004C2DF0 = GAME_CDECL(CommandLine_MatchesToken); extern "C" void k3_004C2DF0(x32::Cpu& c) { k3a_004C2DF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004C3A80 = GAME_MEMBER(Game_UpdatePlayerSlotUnitFlags); extern "C" void k3_004C3A80(x32::Cpu& c) { k3a_004C3A80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004C4A50 = GAME_MEMBER(GamePointerBlocks_DestroyActualStorage); extern "C" void k3_004C4A50(x32::Cpu& c) { k3a_004C4A50(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_004C3840 = &::game::xmission4bcaa0e::enter_4C3840; extern "C" void k3_004C3840(x32::Cpu& c) { k3a_004C3840(c); }   // K3 direct target (batch 6: adapter of this module)
