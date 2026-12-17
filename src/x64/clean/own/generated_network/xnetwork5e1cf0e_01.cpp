// xnetwork5e1cf0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork5e1cf0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xnetwork5e1cf0e {
namespace {
// 5E1CF0
void MultiGameLobby_StepSetting(MultiGameLobby* self, MultiGameLobby* multiGameLobby) {
    Object_3 local5{};
    local5.multiGameLobby_0.address = addressOf(multiGameLobby);
    auto* game2 = g_E188A8.get();
    const s32 sessionMode = game2->sessionMode;
    Object_3 local{};
    local.multiGameLobby_0.address = addressOf(self);
    if (sessionMode == 2 || !game2->mission) return;
    auto* slotForMenuRow = exe::LobbySettings_SlotForMenuRow(exe::GuiListbox_GetSelectedIndex(self->guiListbox_228));
    if (slotForMenuRow == pointer<MultiGameLobby>(0x1)) {
        exe::MultiGameLobby_StepMapIndex(self, local5.multiGameLobby_0);
        exe::NativeString_AssignCString(&g_E195BC, s32(game::exe::var::strings::empty));
        exe::NativeString_AssignCString(&g_E195C4, s32(game::exe::var::strings::empty));
        const s32 value_2F8 = self->field_2F8;
        if (value_2F8 != -1) {
            auto* result = exe::function_5D4AF0(&self->field_2E0, value_2F8);
            if (*result == g_E188A8->mission->field_1098) {
                self->field_2F0 = self->field_2F8;
                self->field_2F4 = self->field_2FC;
                part<s32>(self->items_0, 16) = 2;
                return;
            }
        }
        self->field_2F4 = -1;
        self->field_2F0 = -1;
        part<s32>(self->items_0, 16) = 2;
        return;
    }
    if (slotForMenuRow == pointer<MultiGameLobby>(0xD)) {
        if (!exe::LobbySlotSwap_HasPair(self)) {
            part<s32>(self->items_0, 16) = 2;
            return;
        }
        auto* multiGameLobby_0 = local5.multiGameLobby_0.get();
        if (s32(addressOf(multiGameLobby_0)) > 0) {
            ++self->field_2F4;
            const s32 size = exe::NativeStringVector_Size(exe::function_5D5160(self) + 4);
            if (self->field_2F4 != size) {
                part<s32>(self->items_0, 16) = 2;
                return;
            }
            self->field_2F4 = 0;
            part<s32>(self->items_0, 16) = 2;
            return;
        }
        if (s32(addressOf(multiGameLobby_0)) >= 0) {
            part<s32>(self->items_0, 16) = 2;
            return;
        }
        const s32 value = self->field_2F4 - 1;
        self->field_2F4 = value;
        if (value >= 0) {
            part<s32>(self->items_0, 16) = 2;
            return;
        }
        self->field_2F4 = exe::NativeStringVector_Size(exe::function_5D5160(self) + 4) - 1;
        part<s32>(self->items_0, 16) = 2;
        return;
    }
    Object_3 local2{};
    Object_3 local3{};
    Object_3 local4{};
    if (slotForMenuRow == pointer<MultiGameLobby>(0x5)) {
        local4.multiGameLobby_0.address = g_E19570.address;
        local.multiGameLobby_0.address = addressOf(pointer<MultiGameLobby>(0x5));
        auto* result2 = exe::function_575E80(&exe::MultiLobbyOptionRegistry_GetSingleton(0)->field_10, &local);
        const u32 value_8 = result2->field_8;
        MultiGameLobby* multiGameLobby2 = pointer<MultiGameLobby>(u32(s32(g_E19570.address - local5.multiGameLobby_0.address) + s32(value_8)) % value_8);
        local2.multiGameLobby_0.address = addressOf(pointer<MultiGameLobby>(0x5));
        g_E19570.address = addressOf(multiGameLobby2);
        local.multiGameLobby_0.address = addressOf(multiGameLobby2);
        auto* result3 = exe::function_5C49C0(exe::function_5C6850(exe::LobbySettings_GetOptionTable(), &local2), &local);
        if (*result3 != 0) {
            part<s32>(self->items_0, 16) = 2;
            return;
        }
        local.multiGameLobby_0.address = addressOf(pointer<MultiGameLobby>(0x5));
        auto* result4 = exe::function_575E80(&exe::MultiLobbyOptionRegistry_GetSingleton(0)->field_10, &local);
        if (result4->field_8 != 0u) {
            local3.multiGameLobby_0.address = addressOf(pointer<MultiGameLobby>(0x5));
            local.multiGameLobby_0.address = addressOf(pointer<MultiGameLobby>(0x5));
            u32 value2 = 0u;
            Object_10* result5{};
            do {
                MultiGameLobby* multiGameLobby3 = pointer<MultiGameLobby>(u32(s32(g_E19570.address - local5.multiGameLobby_0.address) + s32(value_8)) % value_8);
                g_E19570.address = addressOf(multiGameLobby3);
                local2.multiGameLobby_0.address = addressOf(multiGameLobby3);
                auto* result6 = exe::function_5C49C0(exe::function_5C6850(exe::LobbySettings_GetOptionTable(), &local3), &local2);
                if (*result6 == 1) {
                    part<s32>(self->items_0, 16) = 2;
                    return;
                }
                ++value2;
                result5 = exe::function_575E80(&exe::MultiLobbyOptionRegistry_GetSingleton(0)->field_10, &local);
            } while (value2 < result5->field_8);
        }
        g_E19570.address = local4.multiGameLobby_0.address;
        part<s32>(self->items_0, 16) = 2;
        return;
    }
    local2.multiGameLobby_0.address = table_E1955C[s32(addressOf(slotForMenuRow))].address;
    local4.multiGameLobby_0.address = addressOf(slotForMenuRow);
    auto* result7 = exe::function_575E80(&exe::MultiLobbyOptionRegistry_GetSingleton(0)->field_10, &local4);
    const u32 value_82 = result7->field_8;
    auto* multiGameLobby_02 = local5.multiGameLobby_0.get();
    MultiGameLobby* multiGameLobby4 = pointer<MultiGameLobby>(addressOf(advance(table_E1955C[s32(addressOf(slotForMenuRow))].get(), s32(value_82) + s32(addressOf(multiGameLobby_02)))) % value_82);
    local4.multiGameLobby_0.address = addressOf(slotForMenuRow);
    table_E1955C[s32(addressOf(slotForMenuRow))].address = addressOf(multiGameLobby4);
    local5.multiGameLobby_0.address = addressOf(multiGameLobby4);
    auto* result8 = exe::function_5C49C0(exe::function_5C6850(exe::LobbySettings_GetOptionTable(), &local4), &local5);
    if (*result8 != 0) {
        part<s32>(self->items_0, 16) = 2;
        return;
    }
    local5.multiGameLobby_0.address = addressOf(slotForMenuRow);
    auto* result9 = exe::function_575E80(&exe::MultiLobbyOptionRegistry_GetSingleton(0)->field_10, &local5);
    if (result9->field_8 != 0u) {
        local3.multiGameLobby_0.address = addressOf(slotForMenuRow);
        local5.multiGameLobby_0.address = addressOf(slotForMenuRow);
        u32 value3 = 0u;
        Object_10* result10{};
        do {
            MultiGameLobby* multiGameLobby5 = pointer<MultiGameLobby>(addressOf(advance(table_E1955C[s32(addressOf(slotForMenuRow))].get(), s32(value_82) + s32(addressOf(multiGameLobby_02)))) % value_82);
            table_E1955C[s32(addressOf(slotForMenuRow))].address = addressOf(multiGameLobby5);
            local4.multiGameLobby_0.address = addressOf(multiGameLobby5);
            auto* result11 = exe::function_5C49C0(exe::function_5C6850(exe::LobbySettings_GetOptionTable(), &local3), &local4);
            if (*result11 == 1) {
                part<s32>(local.multiGameLobby_0->items_0, 16) = 2;
                return;
            }
            ++value3;
            result10 = exe::function_575E80(&exe::MultiLobbyOptionRegistry_GetSingleton(0)->field_10, &local5);
        } while (value3 < result10->field_8);
    }
    self = local.multiGameLobby_0.get();
    table_E1955C[s32(addressOf(slotForMenuRow))].address = local2.multiGameLobby_0.address;
    part<s32>(self->items_0, 16) = 2;
}

// 5E21B0
// to polish: block left with break
void LobbySettings_StepOption(LobbySettings* self) {
    auto* game2 = g_E188A8.get();
    if (game2->sessionMode == 2 || !game2->mission) return;
    Object_3 local3{};
    local3.multiGameLobby_4.address = table_E1955C[s32(addressOf(self))].address;
    Object_3 local{};
    local.multiGameLobby_0.address = addressOf(self);
    auto* result = exe::function_575E80(&exe::MultiLobbyOptionRegistry_GetSingleton(self)->field_10, &local);
    const u32 value_8 = result->field_8;
    MultiGameLobby* multiGameLobby = pointer<MultiGameLobby>(addressOf(advance(table_E1955C[s32(addressOf(self))].get(), s32(value_8) + 1)) % value_8);
    Object_3 local2{};
    local2.multiGameLobby_0.address = addressOf(self);
    table_E1955C[s32(addressOf(self))].address = addressOf(multiGameLobby);
    local.multiGameLobby_0.address = addressOf(multiGameLobby);
    auto* result2 = exe::function_5C49C0(exe::function_5C6850(exe::LobbySettings_GetOptionTable(), &local2), &local);
    if (*result2 == 0) {
        local.multiGameLobby_0.address = addressOf(self);
        auto* result3 = exe::function_575E80(&exe::MultiLobbyOptionRegistry_GetSingleton(0)->field_10, &local);
        if (result3->field_8 != 0u) {
            local3.multiGameLobby_0.address = addressOf(self);
            local.multiGameLobby_0.address = addressOf(self);
            u32 value = 0u;
            void* p{};
            MultiGameLobby* multiGameLobby2{};
            s32 value2{};
            Object_12* object_12{};
            Object_13* result4{};
            Object_10* result5{};
            do {
                do {
                    multiGameLobby2 = pointer<MultiGameLobby>(addressOf(advance(table_E1955C[s32(addressOf(self))].get(), s32(value_8) + 1)) % value_8);
                    object_12 = g_E198AC.get();
                    table_E1955C[s32(addressOf(self))].address = addressOf(multiGameLobby2);
                    local2.multiGameLobby_0.address = addressOf(multiGameLobby2);
                    if (object_12 && object_12->field_5C != 0) {
                        value2 = object_12->field_5C + 36;
                        result4 = exe::function_4B4E60(value2, exe::MenuRecords_FindForEntryKind(g_E19594));
                        if (result4->field_424 != 0) {
                            p = &result4->field_428;
                            break;
                        }
                    }
                    p = &exe::MultiLobbyOptionRegistry_GetSingleton(0)->field_28;
                } while (false);
                auto* result6 = exe::function_5C49C0(exe::function_5C6850(p, &local3), &local2);
                if (*result6 == 1) return;
                ++value;
                result5 = exe::function_575E80(&exe::MultiLobbyOptionRegistry_GetSingleton(0)->field_10, &local);
            } while (value < result5->field_8);
        }
        table_E1955C[s32(addressOf(self))].address = local3.multiGameLobby_4.address;
    }
}

// 5E2750
// to be polished: plain form, because: plain form asked for
void enter_5E2750(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool carry = false, zero = false;
    push(c, ebp);
    ebp = esp;
    esp &= 0xFFFFFFF8u;
    push(c, 0xFFFFFFFFu);
    push(c, game::exe::fn::eh::BSP_MultiGameLobby_FormatSettingsSummary);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x54u;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    push(c, edi);
    ebp = edx;
    push(c, 1);
    memory<u32>(esp + 0x28) = ecx;
    edi = 0;
    push(c, 4);
    ecx = esp + 0x24;
    memory<u32>(esp + 0x18) = ebp;
    memory<u32>(esp + 0x24) = edi;
    memory<u32>(esp + 0x28) = edi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x43);  // NativeString_Resize
    eax = memory<u32>(esp + 0x20);
    if (eax == edi) goto at5E27B1;
    ecx = memory<u32>(esp + 0x1C);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::rdata::rdata_CF2500);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x5E);  // _memcpy
    esp += 0xCu;
at5E27B1:
    { const u32 left = memory<u32>(ebp + 0x20), right = 8, result = u32(left - right); carry = left < right; }
    memory<u32>(esp + 0x6C) = edi;
    if (carry) goto at5E27C0;
    eax = memory<u32>(ebp + 0xC);
    goto at5E27C3;
at5E27C0:
    eax = ebp + 0xC;
at5E27C3:
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ConstructFromWideLowBytes, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x7D);  // NativeString_ConstructFromWideLowBytes
    push(c, 1);
    push(c, 1);
    ecx = esp + 0x38;
    memory<u8>(esp + 0x74) = u8(1);
    memory<u32>(esp + 0x38) = edi;
    memory<u32>(esp + 0x3C) = edi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x97);  // NativeString_Resize
    esi = memory<u32>(esp + 0x34);
    { const u32 left = esi, right = edi, result = u32(left - right); zero = result == 0; }
    ebx = memory<u32>(esp + 0x30);
    if (zero) goto at5E2805;
    edx = ebx + 1;
    push(c, edx);
    push(c, game::exe::var::strings::dot);
    push(c, esi);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0xB2);  // _memcpy
    esp += 0xCu;
at5E2805:
    eax = esp + 0x14;
    push(c, eax);
    ecx = esp + 0x44;
    push(c, ecx);
    ecx = esp + 0x38;
    memory<u8>(esp + 0x74) = u8(2);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0xCD);  // NativeString_Concat
    edx = esp + 0x1C;
    push(c, edx);
    ecx = esp + 0x2C;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x74) = u8(3);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0xE3);  // NativeString_Concat
    eax = memory<u32>(esp + 0x44);
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x6C) = u8(5);
    if (zero) goto at5E2857;
    ecx = memory<u32>(esp + 0x40);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x100);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x107);  // SizedStoragePool_ReturnBlock
at5E2857:
    { const u32 left = esi, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x6C) = u8(6);
    if (zero) goto at5E2873;
    push(c, 1);
    eax = ebx + 1;
    push(c, eax);
    push(c, esi);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x11C);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x123);  // SizedStoragePool_ReturnBlock
at5E2873:
    ecx = memory<u32>(esp + 0x18);
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x6C) = u8(7);
    if (zero) goto at5E2897;
    eax = memory<u32>(esp + 0x14);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x140);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x147);  // SizedStoragePool_ReturnBlock
at5E2897:
    ecx = memory<u32>(esp + 0x20);
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x6C) = u8(8);
    if (zero) goto at5E28BB;
    eax = memory<u32>(esp + 0x1C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x164);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x16B);  // SizedStoragePool_ReturnBlock
at5E28BB:
    push(c, 1);
    push(c, 1);
    ecx = esp + 0x38;
    memory<u32>(esp + 0x38) = edi;
    memory<u32>(esp + 0x3C) = edi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x180);  // NativeString_Resize
    eax = memory<u32>(esp + 0x34);
    if (eax == edi) goto at5E28EE;
    edx = memory<u32>(esp + 0x30);
    edx += 1;
    push(c, edx);
    push(c, game::exe::var::rdata::rdata_CE4390);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x19B);  // _memcpy
    esp += 0xCu;
at5E28EE:
    eax = memory<u32>(ebp + 0x54);
    memory<u8>(esp + 0x6C) = u8(9);
    memory<u32>(esp + 0x14) = eax;
    memory<u32>(esp + 0x1C) = 2;
    enter(c, esp, game::exe::fn::network::BSP_MultiLobbyOptionRegistry_GetSingleton, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x1B7);  // MultiLobbyOptionRegistry_GetSingleton
    ecx = esp + 0x14;
    push(c, ecx);
    edx = esp + 0x20;
    push(c, edx);
    ecx = eax + 0x10;
    enter(c, esp, game::exe::fn::network::fn_575E80, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x1C9);
    ecx = eax;
    enter(c, esp, game::exe::fn::network::fn_5732C0, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x1D0);
    eax = memory<u32>(eax);
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x1DC);  // NativeString_Assign
    push(c, 1);
    push(c, 0xBu);
    ecx = esp + 0x24;
    memory<u8>(esp + 0x74) = u8(0xAu);
    memory<u32>(esp + 0x24) = edi;
    memory<u32>(esp + 0x28) = edi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x1F6);  // NativeString_Resize
    ebx = memory<u32>(esp + 0x20);
    if (ebx == edi) goto at5E2964;
    ecx = memory<u32>(esp + 0x1C);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::game_mode);  // "game mode: "
    push(c, ebx);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x211);  // _memcpy
    esp += 0xCu;
at5E2964:
    edx = esp + 0x14;
    push(c, edx);
    eax = esp + 0x4C;
    push(c, eax);
    ecx = esp + 0x24;
    memory<u8>(esp + 0x74) = u8(0xBu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x22C);  // NativeString_Concat
    ecx = esp + 0x30;
    push(c, ecx);
    edx = esp + 0x3C;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x74) = u8(0xCu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x242);  // NativeString_Concat
    edi = eax;
    esi = memory<u32>(edi);
    { const u32 result = u32(esi); zero = result == 0; }
    memory<u8>(esp + 0x6C) = u8(0xDu);
    if (zero) goto at5E29CB;
    eax = memory<u32>(esp + 0x28);
    ebp = eax;
    push(c, 1);
    eax += esi;
    push(c, eax);
    ecx = esp + 0x30;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x263);  // NativeString_Resize
    eax = memory<u32>(edi + 4);
    ecx = memory<u32>(esp + 0x2C);
    push(c, esi);
    push(c, eax);
    ecx += ebp;
    push(c, ecx);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x274);  // _memcpy
    ebp = memory<u32>(esp + 0x1C);
    esp += 0xCu;
at5E29CB:
    ecx = memory<u32>(esp + 0x3C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x6C) = u8(0xCu);
    if (zero) goto at5E29EF;
    eax = memory<u32>(esp + 0x38);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x298);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x29F);  // SizedStoragePool_ReturnBlock
at5E29EF:
    ecx = memory<u32>(esp + 0x4C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x6C) = u8(0xBu);
    if (zero) goto at5E2A13;
    eax = memory<u32>(esp + 0x48);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x2BC);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x2C3);  // SizedStoragePool_ReturnBlock
at5E2A13:
    { const u32 result = u32(ebx); zero = result == 0; }
    memory<u8>(esp + 0x6C) = u8(0xAu);
    if (zero) goto at5E2A33;
    eax = memory<u32>(esp + 0x1C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ebx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x2DC);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x2E3);  // SizedStoragePool_ReturnBlock
at5E2A33:
    ecx = memory<u32>(esp + 0x18);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x6C) = u8(9);
    if (zero) goto at5E2A57;
    eax = memory<u32>(esp + 0x14);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x300);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x307);  // SizedStoragePool_ReturnBlock
at5E2A57:
    ecx = memory<u32>(esp + 0x34);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x6C) = u8(8);
    if (zero) goto at5E2A7B;
    eax = memory<u32>(esp + 0x30);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x324);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x32B);  // SizedStoragePool_ReturnBlock
at5E2A7B:
    eax = memory<u32>(ebp + 0x54);
    if (eax > 3) goto at5E2D35;
    push(c, game::exe::var::rdata::rdata_CE4390);
    ecx = esp + 0x3C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x345);  // NativeString_Assign
    edx = memory<u32>(ebp + 0x58);
    memory<u8>(esp + 0x6C) = u8(0xEu);
    memory<u32>(esp + 0x1C) = edx;
    memory<u32>(esp + 0x14) = 3;
    enter(c, esp, game::exe::fn::network::BSP_MultiLobbyOptionRegistry_GetSingleton, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x35E);  // MultiLobbyOptionRegistry_GetSingleton
    ecx = esp + 0x1C;
    push(c, ecx);
    edx = esp + 0x18;
    push(c, edx);
    ecx = eax + 0x10;
    enter(c, esp, game::exe::fn::network::fn_575E80, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x370);
    ecx = eax;
    enter(c, esp, game::exe::fn::network::fn_5732C0, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x377);
    eax = memory<u32>(eax);
    push(c, eax);
    ecx = esp + 0x34;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x383);  // NativeString_Assign
    push(c, game::exe::var::text::map_size);  // "map size: "
    ecx = esp + 0x5C;
    memory<u8>(esp + 0x70) = u8(0xFu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x396);  // NativeString_Assign
    ecx = esp + 0x30;
    push(c, ecx);
    edx = esp + 0x54;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x74) = u8(0x10u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x3AC);  // NativeString_Concat
    ecx = esp + 0x38;
    push(c, ecx);
    edx = esp + 0x4C;
    setLow(ebx, 0x11u);
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x74) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x3C3);  // NativeString_Concat
    edi = eax;
    esi = memory<u32>(edi);
    { const u32 result = u32(esi); zero = result == 0; }
    memory<u8>(esp + 0x6C) = u8(0x12u);
    if (zero) goto at5E2B4C;
    eax = memory<u32>(esp + 0x28);
    ebp = eax;
    push(c, 1);
    eax += esi;
    push(c, eax);
    ecx = esp + 0x30;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x3E4);  // NativeString_Resize
    ecx = memory<u32>(edi + 4);
    edx = memory<u32>(esp + 0x2C);
    push(c, esi);
    push(c, ecx);
    edx += ebp;
    push(c, edx);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x3F5);  // _memcpy
    ebp = memory<u32>(esp + 0x1C);
    esp += 0xCu;
at5E2B4C:
    ecx = memory<u32>(esp + 0x4C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x6C) = u8(u8(ebx));
    if (zero) goto at5E2B6F;
    eax = memory<u32>(esp + 0x48);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x418);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x41F);  // SizedStoragePool_ReturnBlock
at5E2B6F:
    ecx = memory<u32>(esp + 0x54);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x6C) = u8(0x10u);
    if (zero) goto at5E2B93;
    eax = memory<u32>(esp + 0x50);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x43C);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x443);  // SizedStoragePool_ReturnBlock
at5E2B93:
    ecx = memory<u32>(esp + 0x5C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x6C) = u8(0xFu);
    if (zero) goto at5E2BB7;
    eax = memory<u32>(esp + 0x58);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x460);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x467);  // SizedStoragePool_ReturnBlock
at5E2BB7:
    ecx = memory<u32>(esp + 0x34);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x6C) = u8(0xEu);
    if (zero) goto at5E2BDB;
    eax = memory<u32>(esp + 0x30);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x484);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x48B);  // SizedStoragePool_ReturnBlock
at5E2BDB:
    ecx = memory<u32>(esp + 0x3C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x6C) = u8(8);
    if (zero) goto at5E2BFF;
    eax = memory<u32>(esp + 0x38);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x4A8);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x4AF);  // SizedStoragePool_ReturnBlock
at5E2BFF:
    push(c, game::exe::var::rdata::rdata_CE4390);
    ecx = esp + 0x3C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x4BD);  // NativeString_Assign
    eax = memory<u32>(ebp + 0x60);
    push(c, game::exe::var::text::resource);  // "resource: "
    ecx = esp + 0x4C;
    memory<u8>(esp + 0x70) = u8(0x13u);
    memory<u32>(esp + 0x20) = eax;
    memory<u32>(esp + 0x18) = 5;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x4DF);  // NativeString_Assign
    esi = eax;
    memory<u8>(esp + 0x6C) = u8(0x14u);
    enter(c, esp, game::exe::fn::network::BSP_MultiLobbyOptionRegistry_GetSingleton, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x4EB);  // MultiLobbyOptionRegistry_GetSingleton
    ecx = esp + 0x1C;
    push(c, ecx);
    edx = esp + 0x18;
    push(c, edx);
    ecx = eax + 0x1C;
    enter(c, esp, game::exe::fn::network::fn_575FD0, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x4FD);
    ecx = eax;
    enter(c, esp, game::exe::fn::network::fn_573410, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x504);
    eax = memory<u32>(eax);
    push(c, eax);
    ecx = esp + 0x54;
    push(c, ecx);
    ecx = esi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ConcatInt, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x513);  // NativeString_ConcatInt
    edx = esp + 0x38;
    push(c, edx);
    ecx = esp + 0x5C;
    push(c, ecx);
    setLow(ebx, 0x15u);
    ecx = eax;
    memory<u8>(esp + 0x74) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x52A);  // NativeString_Concat
    edi = eax;
    esi = memory<u32>(edi);
    { const u32 result = u32(esi); zero = result == 0; }
    memory<u8>(esp + 0x6C) = u8(0x16u);
    if (zero) goto at5E2CB0;
    eax = memory<u32>(esp + 0x28);
    push(c, 1);
    edx = esi + eax;
    push(c, edx);
    ecx = esp + 0x30;
    ebp = eax;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x54C);  // NativeString_Resize
    eax = memory<u32>(edi + 4);
    ecx = memory<u32>(esp + 0x2C);
    push(c, esi);
    push(c, eax);
    ecx += ebp;
    push(c, ecx);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x55D);  // _memcpy
    esp += 0xCu;
at5E2CB0:
    ecx = memory<u32>(esp + 0x5C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x6C) = u8(u8(ebx));
    if (zero) goto at5E2CD3;
    eax = memory<u32>(esp + 0x58);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x57C);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x583);  // SizedStoragePool_ReturnBlock
at5E2CD3:
    ecx = memory<u32>(esp + 0x54);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x6C) = u8(0x14u);
    if (zero) goto at5E2CF7;
    eax = memory<u32>(esp + 0x50);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x5A0);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x5A7);  // SizedStoragePool_ReturnBlock
at5E2CF7:
    ecx = memory<u32>(esp + 0x4C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x6C) = u8(0x13u);
    if (zero) goto at5E2D1B;
    eax = memory<u32>(esp + 0x48);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x5C4);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x5CB);  // SizedStoragePool_ReturnBlock
at5E2D1B:
    ecx = memory<u32>(esp + 0x3C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x6C) = u8(8);
    if (zero) goto at5E2EB2;
    eax = memory<u32>(esp + 0x38);
    goto at5E2E9F;
at5E2D35:
    if (eax != 4) goto at5E2EB2;
    push(c, game::exe::var::rdata::rdata_CE4390);
    ecx = esp + 0x34;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x5FC);  // NativeString_Assign
    edx = memory<u32>(ebp + 0x5C);
    memory<u8>(esp + 0x6C) = u8(0x17u);
    memory<u32>(esp + 0x1C) = edx;
    memory<u32>(esp + 0x14) = 4;
    enter(c, esp, game::exe::fn::network::BSP_MultiLobbyOptionRegistry_GetSingleton, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x615);  // MultiLobbyOptionRegistry_GetSingleton
    ecx = esp + 0x1C;
    push(c, ecx);
    edx = esp + 0x18;
    push(c, edx);
    ecx = eax + 0x10;
    enter(c, esp, game::exe::fn::network::fn_575E80, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x627);
    ecx = eax;
    enter(c, esp, game::exe::fn::network::fn_5732C0, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x62E);
    eax = memory<u32>(eax);
    push(c, eax);
    ecx = esp + 0x3C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x63A);  // NativeString_Assign
    push(c, game::exe::var::text::unit_type);  // "unit type: "
    ecx = esp + 0x4C;
    memory<u8>(esp + 0x70) = u8(0x18u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x64D);  // NativeString_Assign
    ecx = esp + 0x38;
    push(c, ecx);
    edx = esp + 0x54;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x74) = u8(0x19u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x663);  // NativeString_Concat
    ecx = esp + 0x30;
    push(c, ecx);
    edx = esp + 0x5C;
    setLow(ebx, 0x1Au);
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x74) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x67A);  // NativeString_Concat
    edi = eax;
    esi = memory<u32>(edi);
    { const u32 result = u32(esi); zero = result == 0; }
    memory<u8>(esp + 0x6C) = u8(0x1Bu);
    if (zero) goto at5E2DFF;
    eax = memory<u32>(esp + 0x28);
    ebp = eax;
    push(c, 1);
    eax += esi;
    push(c, eax);
    ecx = esp + 0x30;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x69B);  // NativeString_Resize
    ecx = memory<u32>(edi + 4);
    edx = memory<u32>(esp + 0x2C);
    push(c, esi);
    push(c, ecx);
    edx += ebp;
    push(c, edx);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x6AC);  // _memcpy
    esp += 0xCu;
at5E2DFF:
    ecx = memory<u32>(esp + 0x5C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x6C) = u8(u8(ebx));
    if (zero) goto at5E2E22;
    eax = memory<u32>(esp + 0x58);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x6CB);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x6D2);  // SizedStoragePool_ReturnBlock
at5E2E22:
    ecx = memory<u32>(esp + 0x54);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x6C) = u8(0x19u);
    if (zero) goto at5E2E46;
    eax = memory<u32>(esp + 0x50);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x6EF);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x6F6);  // SizedStoragePool_ReturnBlock
at5E2E46:
    ecx = memory<u32>(esp + 0x4C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x6C) = u8(0x18u);
    if (zero) goto at5E2E6A;
    eax = memory<u32>(esp + 0x48);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x713);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x71A);  // SizedStoragePool_ReturnBlock
at5E2E6A:
    ecx = memory<u32>(esp + 0x3C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x6C) = u8(0x17u);
    if (zero) goto at5E2E8E;
    eax = memory<u32>(esp + 0x38);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x737);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x73E);  // SizedStoragePool_ReturnBlock
at5E2E8E:
    ecx = memory<u32>(esp + 0x34);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x6C) = u8(8);
    if (zero) goto at5E2EB2;
    eax = memory<u32>(esp + 0x30);
at5E2E9F:
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x75B);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x762);  // SizedStoragePool_ReturnBlock
at5E2EB2:
    ecx = memory<u32>(esp + 0x24);
    push(c, 1);
    eax = esp + 0x2C;
    push(c, eax);
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x772);  // GuiText_SetLocalisedSource
    ecx = memory<u32>(esp + 0x2C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0x6C) = 0xFFFFFFFFu;
    if (zero) goto at5E2EE9;
    eax = memory<u32>(esp + 0x28);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x792);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary + 0x799);  // SizedStoragePool_ReturnBlock
at5E2EE9:
    ecx = memory<u32>(esp + 0x64);
    edi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
}

// 5E2F00
// to polish: 4 places without a name, block left with break
void Game_SyncLobbySettingsFromLua() {
    String string2{};
    exe::NativeString_Assign(&string2, g_E08904);
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_Destruct(&luaObject, exe::LuaObject_SetNil(exe::LuaStateOwner_GetGlobals(&g_E188A8->lua, &luaObject), &string2));
    string2.destroy();
    bool leave{};
    float x{};
    Game* game2{};
    do {
        game2 = g_E188A8.get();
        leave = false;
        if (game2->sessionMode == 0) {
            if (game2->oneSlotAlways == 0) {
                g_E0C978 = 1;
                g_E17BF2 = 0;
                g_E08880 = 1;
                if (exe::Game_GetEffectiveGameMode(game2) <= 3u) {
                    leave = true;
                    break;
                }
                x = 2.4e+03f;
                g_E0CFB4 = x;
                return;
            }
        }
        else if (game2->oneSlotAlways == 0) break;
        const u32 effectiveGameMode = exe::Game_GetEffectiveGameMode(game2);
        g_E19564 = effectiveGameMode;
        if (effectiveGameMode <= 3u) g_E19568 = effectiveGameMode;
    } while (false);
    String string{};
    String string3{};
    String string4{};
    LobbySettings lobbySettings{};
    struct { LuaObject part; u8 rest[13]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    if (!leave) {
        g_E0C978 = g_E19584 == 0;
        g_E08880 = g_E19588 == 0;
        g_E17BF2 = g_E1958C == 0;
        exe::NativeString_Assign(&string2, g_E08904);
        exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_SetNewTable(exe::LuaStateOwner_GetGlobals(&g_E188A8->lua, &luaObject2), &string2));
        string2.destroy();
        auto* globals = exe::LuaStateOwner_GetGlobals(&g_E188A8->lua, &luaObject2);
        auto* destruct = exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_GetByName(globals, &luaObject, g_E08904));
        LobbySettings* lobbySettings2 = nullptr;
        s32* result{};
        s32 formatOptionLabel{};
        LobbySettings* length2{};
        SizedStoragePool* sizedStoragePool{};
        s32 entry_E08908{};
        s32* result2{};
        SizedStoragePool* singleton{};
        do {
            do {
                if (lobbySettings2 != pointer<LobbySettings>(0xD)) {
                    if (exe::LobbySettings_MenuRowForSlot(lobbySettings2) == -1 && lobbySettings2 != pointer<LobbySettings>(0x2) && lobbySettings2) {
                        exe::NativeString_Assign(&string3, table_E08908[s32(addressOf(lobbySettings2))]);
                        exe::LuaObject_SetNil(&luaObject, &string3);
                        destruct = string3.characters.get();
                        if (!destruct) break;
                        length2 = pointer<LobbySettings>(string3.length);
                    }
                    else {
                        string.length = 0;
                        string2.length = addressOf(lobbySettings2);
                        result2 = exe::function_573410(exe::function_575FD0(advance(exe::MultiLobbyOptionRegistry_GetSingleton(0), 28), &string2), &string);
                        if (*result2 == 0) {
                            formatOptionLabel = exe::LobbySettings_FormatOptionLabel(&lobbySettings, lobbySettings2);
                            exe::LuaObject_SetString(&luaObject, table_E08908[s32(addressOf(lobbySettings2))], formatOptionLabel);
                            destruct = pointer<char>(part<s32>(lobbySettings.items_1, 3));
                            if (!destruct) break;
                            length2 = pointer<LobbySettings>(at<s32>(&lobbySettings, 0));
                        }
                        else {
                            entry_E08908 = table_E08908[s32(addressOf(lobbySettings2))];
                            string2.length = table_E1955C[s32(addressOf(lobbySettings2))].address;
                            string.length = addressOf(lobbySettings2);
                            exe::NativeString_Assign(&string4, entry_E08908);
                            result = exe::function_573410(exe::function_575FD0(advance(exe::MultiLobbyOptionRegistry_GetSingleton(0), 28), &string), &string2);
                            exe::LuaObject_SetNativeStringInteger(&luaObject, &string4, *result);
                            destruct = string4.characters.get();
                            if (!destruct) break;
                            length2 = pointer<LobbySettings>(string4.length);
                        }
                    }
                    sizedStoragePool = as<SizedStoragePool>(length2->items_1);
                    singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
                    destruct = exe::SizedStoragePool_ReturnBlock(singleton, singleton, destruct, sizedStoragePool, 1);
                }
            } while (false);
            lobbySettings2 = advance(lobbySettings2, 1);
        } while (s32(addressOf(lobbySettings2)) < 14);
        exe::LuaObject_Destruct(&luaObject, destruct);
        game2 = g_E188A8.get();
        if (exe::Game_GetEffectiveGameMode(game2) > 3u) {
            x = 2.4e+03f;
            g_E0CFB4 = x;
            return;
        }
    }
    string2.length = g_E19570.address;
    string.length = 5;
    auto* result3 = exe::function_573410(exe::function_575FD0(advance(exe::MultiLobbyOptionRegistry_GetSingleton(game2), 28), &string), &string2);
    x = float(*result3 * 2);
    g_E0CFB4 = x;
}

// 5E3290
// to polish: block left with break
MultiGameLobbyScreen* MultiGameLobbyScreen_Construct(MultiGameLobbyScreen* self) {
    Object_18 local2{};
    local2.multiGameLobbyScreen_4.address = addressOf(self);
    exe::FrontEndScreen_Construct(self);
    self->lobbyPage = kTable_BriefingScreen;
    self->lobbySettingsPage.address = addressOf(pointer<Object_19>(kTable_BriefingScreen_));
    self->base = kTable_MultiGameLobbyScreen;
    self->lobbyPage = kTable_MultiGameLobbyScreen_;
    self->lobbySettingsPage.address = addressOf(pointer<Object_19>(kTable_MultiGameLobbyScreen__));
    exe::GuiScroller_Construct(&self->field_30);
    exe::GuiScroller_Construct(&self->field_CC);
    exe::GuiScroller_Construct(&self->field_158);
    self->field_1F8 = 0;
    self->field_1FC = 0;
    self->field_200 = 0;
    self->field_234 = 0;
    self->field_238 = 0;
    self->field_23C = 0;
    self->field_244 = 0;
    self->field_248 = 0;
    self->field_24C = 0;
    self->field_270 = 0;
    self->field_271 = 0;
    self->field_2E4 = 0;
    self->field_2E8 = 0;
    self->field_2EC = 0;
    self->guiListbox_1C.address = 0;
    auto* menuRecords_60C = g_E188A8->menuRecords_60C.get();
    g_E19594.address = addressOf(menuRecords_60C);
    Object_3 local{};
    local.multiGameLobby_0.address = 0;
    MultiGameLobby* multiGameLobby = nullptr;
    Object_21* object{};
    Object_12* object_12{};
    Object_10* result{};
    Object_22* object2{};
    Object_12* object_122{};
    Object_23* object3{};
    s32 forEntryKind{};
    void* p{};
    s32 value_4{};
    Object_24* object4{};
    s32 forEntryKind2{};
    u8* result2{};
    void* p2{};
    s32 value_42{};
    MultiGameLobby* multiGameLobby_0{};
    u8* result3{};
    Object_11* singleton{};
    Object_11* singleton2{};
    MultiGameLobby* multiGameLobby2{};
    do {
        if (multiGameLobby == pointer<MultiGameLobby>(0x8)) {
            local2.multiGameLobby_0.address = 0;
            auto* result4 = exe::function_575E80(&exe::MultiLobbyOptionRegistry_GetSingleton(0)->field_10, &local);
            if (result4->field_8 != 0u) {
                MultiGameLobby* multiGameLobby3 = nullptr;
                do {
                    do {
                        object_122 = g_E198AC.get();
                        if (object_122 && object_122->field_5C != 0) {
                            object4 = pointer<Object_24>(object_122->field_5C + 36);
                            forEntryKind2 = exe::MenuRecords_FindForEntryKind(g_E19594);
                            value_42 = object4->field_4;
                            object2 = pointer<Object_22>(forEntryKind2 * 1076 + object4->field_4);
                            if (object2->field_424 != 0) {
                                p2 = &object2->field_428;
                                break;
                            }
                        }
                        p2 = &exe::MultiLobbyOptionRegistry_GetSingleton(0)->field_28;
                    } while (false);
                    result3 = exe::function_5C49C0(exe::function_5C6850(p2, &local), &local2);
                    if (*result3 == 1) {
                        g_E1957C.address = addressOf(multiGameLobby3);
                        singleton2 = exe::MultiLobbyOptionRegistry_GetSingleton(0);
                        if (multiGameLobby3 == singleton2->multiGameLobby_60.get()) break;
                    }
                    multiGameLobby3 = advance(multiGameLobby3, 1);
                    local2.multiGameLobby_0.address = addressOf(multiGameLobby3);
                    result = exe::function_575E80(&exe::MultiLobbyOptionRegistry_GetSingleton(0)->field_10, &local);
                } while (addressOf(multiGameLobby3) < result->field_8);
            }
        }
        else {
            auto* result5 = exe::function_575E80(&exe::MultiLobbyOptionRegistry_GetSingleton(0)->field_10, &local);
            const u32 value_8 = result5->field_8;
            MultiGameLobby* multiGameLobby4 = pointer<MultiGameLobby>(value_8 - 1);
            local2.multiGameLobby_0.address = addressOf(multiGameLobby4);
            if (s32(value_8 - 1) >= 0) {
                for (;;) {
                    do {
                        object_12 = g_E198AC.get();
                        if (object_12 && object_12->field_5C != 0) {
                            object3 = pointer<Object_23>(object_12->field_5C + 36);
                            forEntryKind = exe::MenuRecords_FindForEntryKind(g_E19594);
                            value_4 = object3->field_4;
                            object = pointer<Object_21>(forEntryKind * 1076 + object3->field_4);
                            if (object->field_424 != 0) {
                                p = &object->field_428;
                                break;
                            }
                        }
                        p = &exe::MultiLobbyOptionRegistry_GetSingleton(0)->field_28;
                    } while (false);
                    result2 = exe::function_5C49C0(exe::function_5C6850(p, &local), &local2);
                    if (*result2 == 1) {
                        multiGameLobby_0 = local.multiGameLobby_0.get();
                        table_E1955C[s32(addressOf(multiGameLobby_0))].address = addressOf(multiGameLobby4);
                        singleton = exe::MultiLobbyOptionRegistry_GetSingleton(0);
                        if (addressOf(multiGameLobby4) == u32(at<s32>(singleton, s32(addressOf(multiGameLobby_0)) * 4 + 64))) break;
                    }
                    multiGameLobby2 = advance(multiGameLobby4, -1);
                    local2.multiGameLobby_0.address = addressOf(multiGameLobby2);
                    if (s32(addressOf(advance(multiGameLobby4, -1))) < 0) break;
                    multiGameLobby4 = multiGameLobby2;
                }
            }
        }
        multiGameLobby = advance(local.multiGameLobby_0.get(), 1);
        local.multiGameLobby_0.address = addressOf(multiGameLobby);
    } while (s32(addressOf(multiGameLobby)) < 14);
    auto* guiListbox = g_F8A2FC.get();
    if (guiListbox) guiListbox->field_75 = 0;
    return self;
}

// 5E4490
// to polish: 22 places without a name, block left with break, long
u8 MultiGameLobbyScreen_HandleGuiEvent(MultiGameLobbyScreen* self, s32 event, GuiListbox* host) {
    GuiListbox* guiListbox_228{};
    if (callVirtual<s32>(host, 23 /* GetTypeId */) == 2) {
        auto* multiGameLobby = as<MultiGameLobby>(advance(self, -12));
        if (callVirtual<bool>(self->lobbySettingsPage.get(), 14)) {
            guiListbox_228 = multiGameLobby->guiListbox_228.get();
            if (guiListbox_228->field_85 != 0) return u8(addressOf(guiListbox_228));
        }
        exe::GuiListbox_SelectIndex(self->guiListbox_9C, host->field_D8);
        if (self->animation.get() == self->guiListbox_144.get()) {
            auto* multiChatScreen_54 = g_E198B4->multiChatScreen_54.get();
            call(u32(multiChatScreen_54->part6c->field_C), &multiChatScreen_54->part6c);
        }
        return u8(exe::MultiGameLobby_SetFocus(multiGameLobby, self->guiListbox_98));
    }
    String string{};
    if (callVirtual<s32>(host, 23 /* GetTypeId */) == 3) {
        callVirtual(host, 19 /* SetAlpha */, {1.0f});
        auto* guiListbox_F0 = host->guiListbox_F0.get();
        if (!guiListbox_F0) guiListbox_F0 = pointer<GuiListbox>(game::exe::var::data::data_E19608);
        if (guiListbox_F0->vtable == 162) {
            auto* multiGameLobby2 = as<MultiGameLobby>(advance(self, -12));
            if (exe::MultiGameLobby_IsSettingsOpen(multiGameLobby2)) return u8(exe::MultiGameLobby_ApplySelectedMap(multiGameLobby2));
            guiListbox_228 = self->animation.get();
            if (guiListbox_228 == self->guiListbox_14.get()) return u8(exe::MultiGameLobby_ApplyLocalMap());
            if (guiListbox_228 == self->guiListbox_80.get()) {
                exe::InputManager_Update(exe::InputManager_GetSingleton(0), 0);
                return u8(exe::MultiGameLobbyScreen_SetEditable(multiGameLobby2, 1));
            }
            if (guiListbox_228 == self->guiListbox_1C.get()) {
                auto* game2 = g_E188A8.get();
                const s32 scale = game2->players[s32(game2->players[8].address)]->scale;
                g_E198AC->tacticalLibraryScreen_70->returnState = scale;
                g_E198AC->tacticalLibraryScreen_70->view = 8;
                return u8(exe::MultiMenu_PushRequestInterfaceLogged(g_E198B4, 11));
            }
            if (guiListbox_228 != self->guiListbox_98.get()) return u8(addressOf(guiListbox_228));
            auto* guiListbox_9C = self->guiListbox_9C.get();
            Object_31* object = pointer<Object_31>(at<s32>(self, -4));
            auto* selectedIndex = exe::GuiListbox_GetSelectedIndex(guiListbox_9C);
            const s32 inst = exe::STL_inst(self->guiListbox_9C, selectedIndex);
            return u8(call<s32>(u32(object->field_4), advance(self, -4), {inst, guiListbox_9C}));
        }
        auto* guiListbox_F02 = host->guiListbox_F0.get();
        if (!guiListbox_F02) guiListbox_F02 = pointer<GuiListbox>(game::exe::var::data::data_E19608);
        if (guiListbox_F02->vtable == 183) return u8(exe::MultiGameLobbyScreen_StepSelectedSlotAi(advance(self, -12), 0, 1));
        auto* guiListbox_F03 = host->guiListbox_F0.get();
        if (!guiListbox_F03) guiListbox_F03 = pointer<GuiListbox>(game::exe::var::data::data_E19608);
        if (guiListbox_F03->vtable == 184) {
            auto* multiGameLobby3 = as<MultiGameLobby>(advance(self, -12));
            if (callVirtual<bool>(g_F8A2FC.get(), 102)) {
                guiListbox_228 = g_F8A2FC.get();
                if (guiListbox_228->field_4D != 0) return u8(addressOf(guiListbox_228));
            }
            exe::NativeString_Assign(&string, kText_Players_Listbox);
            multiGameLobby3->guiListbox_A8.address = addressOf(exe::GuiWidget_FindChildByName(part<s32>(multiGameLobby3->items_0, 20), &string, 1));
            string.destroy();
            GuiListbox* players{};
            if (s32(addressOf(exe::GuiListbox_GetSelectedIndex(multiGameLobby3->guiListbox_A8))) <= -1) {
                players = nullptr;
            }
            else {
                auto* selectedIndex2 = exe::GuiListbox_GetSelectedIndex(multiGameLobby3->guiListbox_A8);
                players = g_E188A8->players[s32(addressOf(selectedIndex2))].get();
            }
            s32 value{};
            Session* session{};
            if ((!players || players->field_A == 0) && !exe::Game_IsStandardGameMode(multiGameLobby3)) {
                auto* session2 = &g_E188A8->session;
                exe::Session_RequestSlotAiEnable(session2, exe::GuiListbox_GetSelectedIndex(multiGameLobby3->guiListbox_A8), 1);
                session = &g_E188A8->session;
                value = 3;
            }
            else {
                auto* selectedIndex3 = exe::GuiListbox_GetSelectedIndex(multiGameLobby3->guiListbox_A8);
                auto* game3 = g_E188A8.get();
                const s32 value_2C = game3->players[s32(addressOf(selectedIndex3))]->field_2C;
                if (value_2C != 3 && value_2C != 1) {
                    if (value_2C != 4) {
                        guiListbox_228 = pointer<GuiListbox>(exe::Game_IsStandardGameMode(multiGameLobby3));
                        if (u8(addressOf(guiListbox_228)) != 0) return u8(addressOf(guiListbox_228));
                        auto* session3 = &g_E188A8->session;
                        return u8(exe::Session_RequestSlotAiEnable(session3, exe::GuiListbox_GetSelectedIndex(multiGameLobby3->guiListbox_A8), 0));
                    }
                    session = &game3->session;
                    value = 5;
                }
                else {
                    session = &game3->session;
                    value = 4;
                }
            }
            return u8(exe::Session_SetSlotAiSkillLevel(session, exe::GuiListbox_GetSelectedIndex(multiGameLobby3->guiListbox_A8), value));
        }
        auto* guiListbox_F04 = host->guiListbox_F0.get();
        if (!guiListbox_F04) guiListbox_F04 = pointer<GuiListbox>(game::exe::var::data::data_E19608);
        if (guiListbox_F04->vtable == 163) return u8(exe::MultiGameLobby_ConfirmLeave(advance(self, -12), event));
        auto* guiListbox_F05 = host->guiListbox_F0.get();
        if (!guiListbox_F05) guiListbox_F05 = pointer<GuiListbox>(game::exe::var::data::data_E19608);
        if (guiListbox_F05->vtable != 167) {
            guiListbox_228 = host->guiListbox_F0.get();
            if (!guiListbox_228) guiListbox_228 = pointer<GuiListbox>(game::exe::var::data::data_E19608);
            if (guiListbox_228->vtable != 165) {
                auto* guiListbox_F06 = host->guiListbox_F0.get();
                if (!guiListbox_F06) guiListbox_F06 = pointer<GuiListbox>(game::exe::var::data::data_E19608);
                if (guiListbox_F06->vtable != 177) return u8(addressOf(guiListbox_228));
                return exe::MultiGameLobby_CheckClientCompatibility(advance(self, -12));
            }
            if (s32(addressOf(exe::GuiListbox_GetSelectedIndex(self->guiListbox_9C))) <= -1) {
                guiListbox_228 = nullptr;
            }
            else {
                auto* selectedIndex4 = exe::GuiListbox_GetSelectedIndex(self->guiListbox_9C);
                guiListbox_228 = g_E188A8->players[s32(addressOf(selectedIndex4))].get();
            }
            const bool yes = !guiListbox_228 || guiListbox_228->allowHidden121 != 0;
            if (self->guiListbox_9C->field_85 == 0 || !guiListbox_228 || yes) return u8(addressOf(guiListbox_228));
            const s32 clock = guiListbox_228->clock;
            const s32 value2 = at<s32>(guiListbox_228, 132);
            return u8(exe::function_A4D440(exe::XenonSystemManager_GetActiveUserSlot(g_F8ABE8), clock, value2));
        }
        guiListbox_228 = self->animation.get();
        if (guiListbox_228 != self->guiListbox_98.get()) {
            if (guiListbox_228 != self->guiListbox_80.get()) return u8(addressOf(guiListbox_228));
            auto* game4 = g_E188A8.get();
            const s32 scale2 = game4->players[s32(game4->players[8].address)]->scale;
            const s32 result = exe::function_5D8650();
            exe::BriefingScreen_SetMissionData(g_E198AC->briefingScreen_64, result, scale2);
            return u8(exe::MultiMenu_PushRequestInterfaceLogged(g_E198B4, 3));
        }
        Game* game5{};
        GuiListbox* players2{};
        if (s32(addressOf(exe::GuiListbox_GetSelectedIndex(self->guiListbox_9C))) <= -1) {
            game5 = g_E188A8.get();
            players2 = nullptr;
        }
        else {
            auto* selectedIndex5 = exe::GuiListbox_GetSelectedIndex(self->guiListbox_9C);
            game5 = g_E188A8.get();
            players2 = game5->players[s32(addressOf(selectedIndex5))].get();
        }
        const bool yes2 = !players2 || players2->allowHidden121 != 0;
        guiListbox_228 = pointer<GuiListbox>(players2 && players2->field_A != 0);
        if (game5->sessionMode != 1 || !players2) return u8(addressOf(guiListbox_228));
        if (yes2) {
            return u8(exe::Session_RequestSlotAiEnable(&game5->session, exe::GuiListbox_GetSelectedIndex(self->guiListbox_9C), (addressOf(game5) & 0xFFFFFF00u) | (u8(addressOf(guiListbox_228)) == 0)));
        }
        guiListbox_228 = exe::Game_GetLocalSlotRecord(game5);
        if (players2 == guiListbox_228) return u8(addressOf(guiListbox_228));
        return u8(exe::MultiGameLobby_ConfirmKickPlayer(players2, event));
    }
    if (host == self->guiListbox_98.get()) {
        auto* multiGameLobby4 = as<MultiGameLobby>(advance(self, -12));
        guiListbox_228 = pointer<GuiListbox>(exe::MultiGameLobby_IsSettingsOpen(multiGameLobby4));
        if (u8(addressOf(guiListbox_228)) != 0) return u8(addressOf(guiListbox_228));
        if (self->animation.get() == self->guiListbox_144.get()) {
            auto* multiChatScreen_542 = g_E198B4->multiChatScreen_54.get();
            call(u32(multiChatScreen_542->part6c->field_C), &multiChatScreen_542->part6c);
        }
        return u8(exe::MultiGameLobby_SetFocus(multiGameLobby4, self->guiListbox_98));
    }
    if (host == self->guiListbox_14.get()) {
        auto* multiGameLobby5 = as<MultiGameLobby>(advance(self, -12));
        guiListbox_228 = pointer<GuiListbox>(exe::MultiGameLobby_IsSettingsOpen(multiGameLobby5));
        if (u8(addressOf(guiListbox_228)) != 0) return u8(addressOf(guiListbox_228));
        if (self->animation.get() == self->guiListbox_144.get()) {
            auto* multiChatScreen_543 = g_E198B4->multiChatScreen_54.get();
            call(u32(multiChatScreen_543->part6c->field_C), &multiChatScreen_543->part6c);
        }
        return u8(exe::MultiGameLobby_SetFocus(multiGameLobby5, self->guiListbox_14));
    }
    auto* guiListbox_80 = self->guiListbox_80.get();
    if (host == guiListbox_80) {
        auto* multiGameLobby6 = as<MultiGameLobby>(advance(self, -12));
        guiListbox_228 = pointer<GuiListbox>(exe::MultiGameLobby_IsSettingsOpen(multiGameLobby6));
        if (u8(addressOf(guiListbox_228)) != 0) return u8(addressOf(guiListbox_228));
        if (self->animation.get() == self->guiListbox_144.get()) {
            auto* multiChatScreen_544 = g_E198B4->multiChatScreen_54.get();
            call(u32(multiChatScreen_544->part6c->field_C), &multiChatScreen_544->part6c);
        }
        return u8(exe::MultiGameLobby_SetFocus(multiGameLobby6, self->guiListbox_80));
    }
    if (host == self->guiListbox_1C.get()) {
        auto* multiGameLobby7 = as<MultiGameLobby>(advance(self, -12));
        guiListbox_228 = pointer<GuiListbox>(exe::MultiGameLobby_IsSettingsOpen(multiGameLobby7));
        if (u8(addressOf(guiListbox_228)) != 0) return u8(addressOf(guiListbox_228));
        if (self->animation.get() == self->guiListbox_144.get()) {
            auto* multiChatScreen_545 = g_E198B4->multiChatScreen_54.get();
            call(u32(multiChatScreen_545->part6c->field_C), &multiChatScreen_545->part6c);
        }
        return u8(exe::MultiGameLobby_SetFocus(multiGameLobby7, self->guiListbox_1C));
    }
    if (host == self->guiListbox_144.get()) {
        auto* multiGameLobby8 = as<MultiGameLobby>(advance(self, -12));
        guiListbox_228 = pointer<GuiListbox>(exe::MultiGameLobby_IsSettingsOpen(multiGameLobby8));
        if (u8(addressOf(guiListbox_228)) != 0) return u8(addressOf(guiListbox_228));
        guiListbox_228 = as<GuiListbox>(g_E198B4.get());
        if (!guiListbox_228 || guiListbox_228->field_54->field_5 == 0) return u8(addressOf(guiListbox_228));
        guiListbox_228 = as<GuiListbox>(g_E188A8.get());
        if (guiListbox_228->field_218C != 0) return u8(addressOf(guiListbox_228));
        exe::MultiGameLobby_SetFocus(multiGameLobby8, self->guiListbox_144);
        exe::MultiChatScreen_SetChatMode(g_E198B4->multiChatScreen_54, 2);
        return u8(exe::InputManager_SetContextLevel(exe::InputManager_GetSingleton(0), 30, 0));
    }
    do {
        s32 value3{};
        GuiScroller* guiScroller{};
        if (host == self->guiListbox_90.get()) {
            if (self->animation.get() != guiListbox_80) exe::MultiGameLobby_SetFocus(advance(self, -12), guiListbox_80);
            value3 = 2;
        }
        else {
            if (host != self->guiListbox_8C.get()) {
                if (host == self->guiListbox_84.get()) {
                    if (self->animation.get() != guiListbox_80) exe::MultiGameLobby_SetFocus(advance(self, -12), guiListbox_80);
                    exe::GuiScroller_BeginThumbDrag(&self->field_24);
                    break;
                }
                if (host == self->guiListbox_130.get()) {
                    guiScroller = &self->field_14C;
                    value3 = 2;
                    exe::GuiScroller_SetAutoScroll(guiScroller, value3, s32(floatBits(0.004f)), 1);
                    break;
                }
                if (host == self->guiListbox_12C.get()) {
                    guiScroller = &self->field_14C;
                    value3 = 1;
                    exe::GuiScroller_SetAutoScroll(guiScroller, value3, s32(floatBits(0.004f)), 1);
                    break;
                }
                if (host == self->guiListbox_148.get()) {
                    exe::GuiScroller_BeginThumbDrag(&self->field_14C);
                    break;
                }
                if (host == self->guiListbox_B0.get()) {
                    guiScroller = &self->field_C0;
                    value3 = 2;
                    exe::GuiScroller_SetAutoScroll(guiScroller, value3, s32(floatBits(0.004f)), 1);
                    break;
                }
                if (host == self->guiListbox_AC.get()) {
                    guiScroller = &self->field_C0;
                    value3 = 1;
                    exe::GuiScroller_SetAutoScroll(guiScroller, value3, s32(floatBits(0.004f)), 1);
                    break;
                }
                if (host == self->guiListbox_BC.get()) {
                    exe::GuiScroller_BeginThumbDrag(&self->field_C0);
                    break;
                }
                if (host == self->guiListbox_214.get()) {
                    exe::MultiGameLobby_StepSetting(advance(self, -12), -1);
                    break;
                }
                if (host == self->guiListbox_218.get()) {
                    exe::MultiGameLobby_StepSetting(advance(self, -12), 1);
                    break;
                }
                if (host == self->guiListbox_138.get()) {
                    exe::MultiChatScreen_SetTeamOnly(g_E198B4->multiChatScreen_54, 0);
                    callVirtual(self->guiListbox_138.get(), 34 /* NavigateOneStep */, {2, 0, 1.0f});
                    callVirtual(self->guiListbox_13C.get(), 34 /* NavigateOneStep */, {0, 0, 1.0f});
                    return u8(callVirtual<s32>(self->guiListbox_140.get(), 34 /* NavigateOneStep */, {0, 0, 1.0f}));
                }
                if (host != self->guiListbox_13C.get() && host != self->guiListbox_140.get()) {
                    guiListbox_228 = pointer<GuiListbox>(exe::MultiGameLobby_IsSettingsOpen(advance(self, -12)));
                    if (u8(addressOf(guiListbox_228)) != 0) return u8(addressOf(guiListbox_228));
                    break;
                }
                exe::MultiChatScreen_SetTeamOnly(g_E198B4->multiChatScreen_54, 1);
                callVirtual(self->guiListbox_138.get(), 34 /* NavigateOneStep */, {0, 0, 1.0f});
                callVirtual(self->guiListbox_13C.get(), 34 /* NavigateOneStep */, {2, 0, 1.0f});
                return u8(callVirtual<s32>(self->guiListbox_140.get(), 34 /* NavigateOneStep */, {2, 0, 1.0f}));
            }
            if (self->animation.get() != guiListbox_80) exe::MultiGameLobby_SetFocus(advance(self, -12), guiListbox_80);
            value3 = 1;
        }
        guiScroller = &self->field_24;
        exe::GuiScroller_SetAutoScroll(guiScroller, value3, s32(floatBits(0.004f)), 1);
    } while (false);
    if (callVirtual<s32>(host, 23 /* GetTypeId */) == 6) return u8(callVirtual<s32>(host, 34 /* NavigateOneStep */, {2, 0, 1.0f}));
    guiListbox_228 = callVirtual<GuiListbox*>(host, 23 /* GetTypeId */);
    if (guiListbox_228 == pointer<GuiListbox>(0x12)) guiListbox_228 = callVirtual<GuiListbox*>(host, 33 /* Navigate */, {2});
    return u8(addressOf(guiListbox_228));
}

// 5E4F90
void MultiGameLobbyScreen_OnValueChanged(MultiGameLobbyScreen* self, u32, GuiListbox* host) {
    if (host != self->guiListbox_8C.get() && g_E188A8->sessionMode != 2) exe::MultiGameLobby_StepSetting(advance(self, -8), -1);
}

// 5E4FC0
void MultiGameLobbyScreen_UpdatePlayersTitle(MultiGameLobbyScreen* self) {
    LobbySettings lobbySettings{};
    const s32 formatOptionLabel = exe::LobbySettings_FormatOptionLabel(&lobbySettings, 0);
    String string{};
    string.construct(pointer<char>(kText_FE_multi_lobby_players));
    auto* characters = string.characters.get();
    String string2{};
    auto* concat = exe::NativeString_Concat(&string, &string2, formatOptionLabel);
    exe::GuiText_SetLocalisedSource(self->guiText_210, 0, concat, 1);
    string2.destroy();
    if (characters) {
        SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(string.length + 1);
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, sizedStoragePool, 1);
    }
    as<String>(&lobbySettings)->destroy();
}

// 5E50D0
void MultiGameLobby_CheckSettingsChanged(MultiGameLobby* self, s32 extra) {
    auto* object = &self->field_18;
    auto* object2 = pointer<Object_34>(game::exe::var::data::data_E1955C);
    auto* object3 = object;
    bool leave{};
    for (;;) {
        leave = false;
        if (object2->field_0 != object3->field_0) break;
        object2 = advance(object2, 4);
        object3 = advance(object3, 4);
        if (s32(addressOf(object2)) >= s32(game::exe::var::data::data_E19594)) {
            leave = true;
            break;
        }
    }
    if (!leave) {
        auto* game2 = g_E188A8.get();
        exe::Session_RequestPlayerReady(&game2->session, game2->localSlot, 0, 1);
    }
    if ((g_E19560 != self->field_18.field_4 || g_E19564 != self->field_20 || g_E19568 != self->field_24 || g_E1956C != self->field_28) && g_E198AC) {
        auto* multiMenu = g_E198B4.get();
        if (multiMenu && exe::MenuManager_HasScreen(multiMenu, 11, 0)) {
            exe::TacticalLibraryScreen_Leave(g_E198AC->tacticalLibraryScreen_70, extra);
        }
    }
    auto* object4 = pointer<Object_35>(game::exe::var::data::data_E1955C);
    do {
        object4->field_0 = object->field_0;
        object4 = advance(object4, 4);
        object = advance(object, 4);
    } while (s32(addressOf(object4)) < s32(game::exe::var::data::data_E19594));
    const u32 global_E19564 = g_E19564;
    exe::Game_SetGameMode(g_E188A8, global_E19564 <= 3u ? g_E19568 : global_E19564, 0);
    auto* multiMenu2 = g_E198B4.get();
    if (multiMenu2 && multiMenu2->multiGameLobbyScreen_48) {
        auto* multiGameLobbyScreen_48 = multiMenu2->multiGameLobbyScreen_48.get();
        if (multiGameLobbyScreen_48->field_5 != 0) {
            multiGameLobbyScreen_48->animation.address = addressOf(pointer<GuiListbox>(0x1));
            exe::MultiGameLobbyScreen_RefreshSettingRows(g_E198B4->multiGameLobbyScreen_48);
        }
    }
}

// 5E5AE0
void MultiGameLobby_OnSceneIndexReceived(MultiGameLobby* self) {
    auto* game2 = g_E188A8.get();
    const s32 players = game2->players[8].address;
    if (players < 0 || players > 7) return;
    g_E19594.address = game2->menuRecords_60C.address;
    part<s32>(self->items_0, 16) = 1;
    exe::MultiGameLobbyScreen_RefreshSettingRows(self);
    exe::MultiGameLobbyScreen_RefreshMapAvailabilityIcon(self);
    exe::MultiGameLobby_RefreshMapAvailability(self);
    exe::MultiGameLobby_ResetSlotsOnEnter();
}

// 5E9BE0
// to polish: block left with break
void MultiMainMenuScreen_UpdateSessionList(MultiMainMenuScreen* self) {
    auto* achievements = self->achievements.get();
    auto* child_0 = achievements->field_68->field_0.get();
    void* p = &achievements->field_64;
    for (;;) {
        auto* achievements2 = self->achievements.get();
        auto* child_68 = achievements2->field_68.get();
        if (child_0 == child_68 || child_0->guiWidget_8->field_76 != 0) break;
        child_0 = child_0->field_0.get();
    }
    s32 value = self->field_E4 * 3 + self->field_E0;
    for (;;) {
        auto* achievements3 = self->achievements.get();
        auto* child_682 = achievements3->field_68.get();
        if (child_0 == child_682 || value <= 0) break;
        --value;
        child_0 = child_0->field_0.get();
    }
    auto* achievements4 = self->achievements.get();
    auto* child_683 = achievements4->field_68.get();
    if (child_0 == child_683) {
        child_0 = child_0->field_4.get();
        auto* localPosition = exe::GuiWidget_GetLocalPosition(child_0->guiWidget_8);
        const float x_0 = localPosition->field_0;
        auto* localPosition2 = exe::GuiWidget_GetLocalPosition(self->firstIcon);
        const float x = (x_0 - localPosition2->field_0) / 0.084375f;
        float x2 = std::floor(x);
        if (std::fabs(x - x2) > 0.5f) x2 += 1.0f;
        const s32 value2 = s32(x2);
        auto* localPosition3 = exe::GuiWidget_GetLocalPosition(child_0->guiWidget_8);
        const float x_4 = localPosition3->field_4;
        auto* localPosition4 = exe::GuiWidget_GetLocalPosition(self->firstIcon);
        const float x3 = (x_4 - localPosition4->field_4) / 0.102778f;
        float x4 = std::floor(x3);
        if (std::fabs(x3 - x4) > 0.5f) x4 += 1.0f;
        self->field_E0 = value2;
        self->field_E4 = s32(x4);
    }
    struct { Object_37 part; u8 rest[68]; } local_{};
    Object_37& local = local_.part;
    auto* resolvedPosition = exe::GuiWidget_GetResolvedPosition(child_0->guiWidget_8, &local.field_8);
    float x_02 = resolvedPosition->field_4 - self->field_EC;
    const float x5 = x_02 - 0.102778f;
    local.field_0 = x5 - 0.102778f;
    const float x6 = !(x_02 > 0.0f) ? -0.0f - x_02 : x_02;
    const float x7 = !(x5 > 0.0f) ? -0.0f - x5 : x5;
    do {
        if (!(x7 > x6)) {
            const float x8 = !(x5 > 0.0f) ? -0.0f - x5 : x5;
            x_02 = local.field_0;
            const float x9 = !(x_02 > 0.0f) ? -0.0f - x_02 : x_02;
            if (x9 > x8) {
                self->field_F0 = x5;
                break;
            }
        }
        self->field_F0 = x_02;
    } while (false);
    const s32 result = callVirtual<s32>(child_0->guiWidget_8.get(), 10 /* GetCurrentNodeName */);
    exe::AwardRecord_CopyConstruct(&local.field_14, exe::AwardTable_FindRecord(g_E19900 + 16, result));
    auto* guiWidget_E8 = self->guiWidget_E8.get();
    local.field_0 = 1.0f;
    local.field_4 = 1.0f;
    callVirtual(guiWidget_E8, 18 /* SetScale */, {&local});
    auto* guiWidget_8 = child_0->guiWidget_8.get();
    local.field_0 = 1.25f;
    local.field_4 = 1.25f;
    callVirtual(guiWidget_8, 18 /* SetScale */, {&local});
    auto* localPosition5 = exe::GuiWidget_GetLocalPosition(child_0->guiWidget_8);
    exe::GuiWidget_SetLocalPositionAndBounds(self->guiWidget_D4, localPosition5);
    exe::GuiWidget_SetLocalZ(self->guiWidget_D4, -1e+02f);
    callVirtual(self->guiWidget_D4.get(), 13 /* SetVisible */, {1});
    exe::GuiText_SetLocalisedSource(self->guiText_48, p, &local.field_14, 1);
    exe::GuiText_SetLocalisedSource(self->guiText_4C, p, &local.field_20, 1);
    self->guiWidget_E8.address = child_0->guiWidget_8.address;
    exe::AwardRecord_DestroyActualStorage(&local.field_14);
}

// 5EA810
void MultiSessionBrowser_ReleaseQos(MultiSessionBrowser* self) {
    auto* guiListbox = g_F8A2FC.get();
    if (guiListbox && callVirtual<bool>(guiListbox, 102)) {
        const s32 value_10 = self->field_10;
        auto* p = &self->field_10;
        if (value_10 != 0) {
            exe::function_A4D45E(value_10);
            *p = 0;
        }
        if (exe::function_A4D458(0, 0, p) == 0) {
            struct { Object_44 part; u8 rest[4]; } local_{};
            Object_44& local = local_.part;
            local.field_0 = 8;
            exe::function_A4D452(6, &local.field_4, &local);
        }
    }
}

// ---- functions whose arguments come in registers
void enter_5E4490(Cpu& c) { enterPrivate(c, 1, [&] { return MultiGameLobbyScreen_HandleGuiEvent(incoming<MultiGameLobbyScreen*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<GuiListbox*>(c, 0)); }); }
void enter_5E50D0(Cpu& c) { enterPrivate(c, 0, [&] { return MultiGameLobby_CheckSettingsChanged(incoming<MultiGameLobby*>(c.ecx), incoming<s32>(c.ebx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_MultiGameLobby_StepSetting), "auto_network", "MultiGameLobby_StepSetting", GAME_MEMBER(MultiGameLobby_StepSetting)},
    {EXE_ROW(fn::network::BSP_LobbySettings_StepOption), "auto_network", "LobbySettings_StepOption", GAME_MEMBER(LobbySettings_StepOption)},
    {s32(game::exe::fn::network::BSP_MultiGameLobby_FormatSettingsSummary), "auto_network", "MultiGameLobby_FormatSettingsSummary", enter_5E2750},
    {EXE_ROW(fn::script::BSP_Game_SyncLobbySettingsFromLua), "auto_network", "Game_SyncLobbySettingsFromLua", GAME_STDCALL(Game_SyncLobbySettingsFromLua)},
    {EXE_ROW(fn::network::BSP_MultiGameLobbyScreen_Construct), "auto_network", "MultiGameLobbyScreen_Construct", GAME_MEMBER(MultiGameLobbyScreen_Construct)},
    {s32(game::exe::fn::hud::BSP_MultiGameLobbyScreen_HandleGuiEvent), "auto_network", "MultiGameLobbyScreen_HandleGuiEvent", enter_5E4490},
    {EXE_ROW(fn::network::MultiGameLobbyScreen_OnValueChanged), "auto_network", "MultiGameLobbyScreen_OnValueChanged", GAME_MEMBER(MultiGameLobbyScreen_OnValueChanged)},
    {EXE_ROW(fn::network::BSP_MultiGameLobbyScreen_UpdatePlayersTitle), "auto_network", "MultiGameLobbyScreen_UpdatePlayersTitle", GAME_MEMBER(MultiGameLobbyScreen_UpdatePlayersTitle)},
    {s32(game::exe::fn::network::BSP_MultiGameLobby_CheckSettingsChanged), "auto_network", "MultiGameLobby_CheckSettingsChanged", enter_5E50D0},
    {EXE_ROW(fn::network::BSP_MultiGameLobby_OnSceneIndexReceived), "auto_network", "MultiGameLobby_OnSceneIndexReceived", GAME_MEMBER(MultiGameLobby_OnSceneIndexReceived)},
    {EXE_ROW(fn::hud::BSP_MultiMainMenuScreen_UpdateSessionList), "auto_network", "MultiMainMenuScreen_UpdateSessionList", GAME_MEMBER(MultiMainMenuScreen_UpdateSessionList)},
    {EXE_ROW(fn::network::MultiSessionBrowser_ReleaseQos), "auto_network", "MultiSessionBrowser_ReleaseQos", GAME_MEMBER(MultiSessionBrowser_ReleaseQos)},
};
extern "C" const x32::Fn k3a_005E1CF0 = GAME_MEMBER(MultiGameLobby_StepSetting); extern "C" void k3_005E1CF0(x32::Cpu& c) { k3a_005E1CF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005E2F00 = GAME_STDCALL(Game_SyncLobbySettingsFromLua); extern "C" void k3_005E2F00(x32::Cpu& c) { k3a_005E2F00(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005E4FC0 = GAME_MEMBER(MultiGameLobbyScreen_UpdatePlayersTitle); extern "C" void k3_005E4FC0(x32::Cpu& c) { k3a_005E4FC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005E9BE0 = GAME_MEMBER(MultiMainMenuScreen_UpdateSessionList); extern "C" void k3_005E9BE0(x32::Cpu& c) { k3a_005E9BE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005E21B0 = GAME_MEMBER(LobbySettings_StepOption); extern "C" void k3_005E21B0(x32::Cpu& c) { k3a_005E21B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005E3290 = GAME_MEMBER(MultiGameLobbyScreen_Construct); extern "C" void k3_005E3290(x32::Cpu& c) { k3a_005E3290(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
