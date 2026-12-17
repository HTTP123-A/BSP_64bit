// xmenu407290e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu407290e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu407290e {
namespace {
// 407290
LegacySboString* LegacySboString_ConstructFromCString(LegacySboString* self, u8* to) {
    self->field_18 = 15;
    self->field_14 = 0;
    self->field_4 = 0;
    const s32 value = addressOf(to + 1);
    auto* p = to;
    for (;;) {
        auto* p2 = p + 1;
        if (*p == 0) {
            exe::CharacterString_AssignCounted(self, to, s32(addressOf(p2)) - value);
            return self;
        }
        p = p2;
    }
}

// 4116A0
LegacySboString* LegacySboString_CopyConstruct(LegacySboString* self, s32 arg1) {
    self->field_14 = 0;
    self->field_18 = 15;
    self->field_4 = 0;
    exe::LegacySboString_AssignSubstring(self, arg1, 0, -1);
    return self;
}

// 41E7A0
// to polish: 3 places without a name
void CountedRecord_Destruct(CountedRecord* self) {
    auto* child_2C = self->field_2C.get();
    const s32 global_CE2220 = g_CE2220;
    if (child_2C) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_2C, 4)}) == 0) callVirtual(child_2C, 0);
        self->field_2C.address = 0;
    }
    auto* child_28 = self->field_28.get();
    if (child_28) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_28, 4)}) == 0) callVirtual(child_28, 0);
        self->field_28.address = 0;
    }
    auto* child_24 = self->field_24.get();
    if (child_24) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_24, 4)}) == 0) callVirtual(child_24, 0);
        self->field_24.address = 0;
    }
    as<String>(self)->destroy();
}

// 41F370
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3); moved to tools/_retired/laneF_gen
void enter_41F370(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    word4 = ebp;
    ebp = arg1;
    word8 = esi;
    esi = ecx;
    if (s32(ebp) <= s32(memory<u32>(esi + 8))) goto at41F383;
    wordC = ebp;
    enter(c, entry - 0xC, game::exe::fn::other::BSP_CountedPtrArray_Reserve, game::exe::fn::other::BSP_CountedPtrArray_Resize + 0x13);  // CountedPtrArray_Reserve
at41F383:
    eax = memory<u32>(esi + 4);
    if (s32(eax) >= s32(ebp)) goto at41F3A6;
    ebx = ebx;
at41F390:
    ecx = memory<u32>(esi);
    ecx = ecx + eax * 4;
    if (ecx == 0) goto at41F39F;
    memory<u32>(ecx) = 0;
at41F39F:
    eax += 1;
    if (s32(eax) < s32(ebp)) goto at41F390;
at41F3A6:
    if (s32(ebp) >= s32(memory<u32>(esi + 4))) goto at41F3E6;
    wordC = ebx;
    word10 = edi;
    ecx = ecx;
at41F3B0:
    memory<u32>(esi + 4) += 0xFFFFFFFFu;
    eax = memory<u32>(esi + 4);
    edx = memory<u32>(esi);
    edi = memory<u32>(edx + eax * 4);
    { const u32 result = u32(edi); zero = result == 0; }
    ebx = edx + eax * 4;
    if (zero) goto at41F3DF;
    eax = edi + 4;
    word14 = eax;
    enter(c, entry - 0x14, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::other::BSP_CountedPtrArray_Resize + 0x5D);
    if (eax != 0) goto at41F3D9;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, entry - 0x10, eax, game::exe::fn::other::BSP_CountedPtrArray_Resize + 0x69);
at41F3D9:
    memory<u32>(ebx) = 0;
at41F3DF:
    if (s32(ebp) < s32(memory<u32>(esi + 4))) goto at41F3B0;
    edi = word10;
    ebx = wordC;
at41F3E6:
    memory<u32>(esi + 4) = ebp;
    esi = word8;
    ebp = word4;
    c.esp = entry + 8; return;
}

// 4278A0
void AutoTest_ParseTestName(AutoTest* self, String* string) {
    g_1090AB8 = kFunction_AutoTest_FatalHook;
    Object_10 local{};
    auto* result = callVirtual<Object_11*>(g_1090AB0.get(), 8, {&local});
    g_E08060 = result->field_0;
    g_E08064 = result->field_4;
    g_E08068 = result->field_8;
    g_E0806C = result->field_C;
    g_E17660 = call<s32>(imported(kImport_GetCurrentThreadId), 0);
    self->field_4 = call<s32>(imported(kImport_CreateThread), 0, {0, 0, kFunction_AutoTest_WatchdogThread, 0, 0, 0});
    local.field_10.address = 0;
    local.field_14 = 0;
    local.field_18 = 0;
    exe::String_SplitNonemptyOnByte(string, 58, &local.field_10);
    const s32 value_4 = local.field_10->field_4;
    if (value_4 != 0 && exe::stricmp(value_4, kText_LoadWaitQuit) == 0) {
        local.field_0.address = 0;
        local.field_4 = 0;
        local.field_8 = 0;
        exe::String_SplitNonemptyOnByte(&local.field_10->field_8, 44, &local);
        s32 value = at<s32>(local.field_0, 12);
        if (value == 0) value = game::exe::var::data::data_E17668;
        const s32 result2 = exe::function_BF8417(value);
        auto* child_0 = local.field_0.get();
        self->field_1C = result2 - 1;
        if (!exe::NativeString_EqualsCStringInsensitive(child_0, kText_usa)) {
            if (!exe::NativeString_EqualsCStringInsensitive(local.field_0, kText_japan)) {
                if (!exe::NativeString_EqualsCStringInsensitive(local.field_0, kText_multi)) {
                    if (exe::NativeString_EqualsCStringInsensitive(local.field_0, kText_training)) self->field_18 = 3;
                }
                else {
                    self->field_18 = 2;
                }
            }
            else {
                self->field_18 = 1;
            }
        }
        else {
            self->field_18 = 0;
        }
        self->field_8 = 3;
        exe::NativeStringVector_Resize(&local, 0);
        exe::free(local.field_0);
    }
    exe::NativeStringVector_Resize(&local.field_10, 0);
    exe::free(local.field_10);
}

// 435960
// to polish: 5 places without a name
void VehicleClassPartyRows_Reserve(VehicleClassPartyRows* self, s32 arg1) {
    if (arg1 < 1) arg1 = 1;
    if (self->field_8 >= arg1) return;
    auto* new_ = exe::operator_new(arg1 * 3);
    auto* object = new_;
    const s32 value = 0;
    for (s32 i = 0; i < self->field_4; ++i) {
        if (object) {
            auto* child_0 = self->field_0.get();
            at<u16>(object, i * 3) = at<u16>(child_0, i * 3);
            at<u8>(object, i * 3 + 2) = at<u8>(child_0, i * 3 + 2);
        }
    }
    exe::free(self->field_0);
    self->field_0.address = addressOf(new_);
    self->field_8 = arg1;
}

// 4359E0
void VehicleClassPartyRows_Resize(VehicleClassPartyRows* self, s32 arg1) {
    if (arg1 > self->field_8) exe::VehicleClassPartyRows_Reserve(self, arg1);
    const s32 value_4 = self->field_4;
    if (value_4 < arg1) {
        s32 value = value_4 * 3;
        s32 value2 = arg1 - value_4;
        for (;;) {
            auto* object = as<Object_15>(&self->field_0->items_0[value]);
            if (object) {
                object->field_0 = 0;
                object->field_2 = 0;
            }
            value += 3;
            const s32 value3 = value2 - 1;
            if (value2 == 1) break;
            value2 = value3;
        }
    }
    while (arg1 < self->field_4) --self->field_4;
    self->field_4 = arg1;
}

// 439020
void Game_RequestMissionStart() {
    exe::Game_RequestState(g_E188A8, 6);
    exe::Game_RequestState(g_E188A8, 10);
}

// 44A3F0
s32 DialogCommand_ReadBase(DialogCommandHidePanel* self, Object_17* object) {
    auto* p = &self->field_4;
    const s32 result = callVirtual<s32>(object, 3, {0, kText_panel, 1, p, 1, 1});
    *p = 0;
    return result;
}

// 44A440
s32 DialogCommandMsg_Read(DialogCommand* self, Object_19* object) {
    auto* p = &self->field_4;
    callVirtual(object, 3, {0, kText_panel, 1, p, 1, 1});
    *p = 0;
    return callVirtual<s32>(object, 4, {0, kText_message, 0, &self->value});
}

// 44A570
s32 DialogCommandPause_Read(DialogCommand* self, Object_20* object) {
    self->field_4 = 0;
    return callVirtual<s32>(object, 4, {0, kText_time, 2, &self->value});
}

// CE0A80
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3); moved to tools/_retired/laneF_gen
void enter_CE0A80(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    ecx = game::exe::var::menu::textPool;
    { leaveTo(c, entry, game::exe::fn::hud::BSP_GuiTextPool_Destroy); return; }  // GuiTextPool_Destroy
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_LegacySboString_ConstructFromCString), "auto_menu", "LegacySboString_ConstructFromCString", GAME_MEMBER(LegacySboString_ConstructFromCString)},
    {EXE_ROW(fn::other::BSP_LegacySboString_CopyConstruct), "auto_menu", "LegacySboString_CopyConstruct", GAME_MEMBER(LegacySboString_CopyConstruct)},
    {EXE_ROW(fn::other::BSP_CountedRecord_Destruct), "auto_menu", "CountedRecord_Destruct", GAME_MEMBER(CountedRecord_Destruct)},
    {EXE_ROW(fn::other::BSP_CountedPtrArray_Resize), "auto_menu", "CountedPtrArray_Resize", enter_41F370},
    {EXE_ROW(fn::other::BSP_AutoTest_ParseTestName), "auto_menu", "AutoTest_ParseTestName", GAME_MEMBER(AutoTest_ParseTestName)},
    {EXE_ROW(fn::other::BSP_VehicleClassPartyRows_Reserve), "auto_menu", "VehicleClassPartyRows_Reserve", GAME_MEMBER(VehicleClassPartyRows_Reserve)},
    {EXE_ROW(fn::other::BSP_VehicleClassPartyRows_Resize), "auto_menu", "VehicleClassPartyRows_Resize", GAME_MEMBER(VehicleClassPartyRows_Resize)},
    {EXE_ROW(fn::script::BSP_Game_RequestMissionStart), "auto_menu", "Game_RequestMissionStart", GAME_STDCALL(Game_RequestMissionStart)},
    {EXE_ROW(fn::menu::DialogCommand_ReadBase), "auto_menu", "DialogCommand_ReadBase", GAME_MEMBER(DialogCommand_ReadBase)},
    {EXE_ROW(fn::menu::DialogCommandMsg_Read), "auto_menu", "DialogCommandMsg_Read", GAME_MEMBER(DialogCommandMsg_Read)},
    {EXE_ROW(fn::menu::DialogCommandPause_Read), "auto_menu", "DialogCommandPause_Read", GAME_MEMBER(DialogCommandPause_Read)},
    {EXE_ROW(fn::hud::BSP_GuiTextPool_DestroyGlobal), "auto_menu", "GuiTextPool_DestroyGlobal", enter_CE0A80},
};
extern "C" const x32::Fn k3a_00407290 = GAME_MEMBER(LegacySboString_ConstructFromCString); extern "C" void k3_00407290(x32::Cpu& c) { k3a_00407290(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004116A0 = GAME_MEMBER(LegacySboString_CopyConstruct); extern "C" void k3_004116A0(x32::Cpu& c) { k3a_004116A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0041E7A0 = GAME_MEMBER(CountedRecord_Destruct); extern "C" void k3_0041E7A0(x32::Cpu& c) { k3a_0041E7A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0041F370 = enter_41F370; extern "C" void k3_0041F370(x32::Cpu& c) { k3a_0041F370(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004278A0 = GAME_MEMBER(AutoTest_ParseTestName); extern "C" void k3_004278A0(x32::Cpu& c) { k3a_004278A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00435960 = GAME_MEMBER(VehicleClassPartyRows_Reserve); extern "C" void k3_00435960(x32::Cpu& c) { k3a_00435960(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004359E0 = GAME_MEMBER(VehicleClassPartyRows_Resize); extern "C" void k3_004359E0(x32::Cpu& c) { k3a_004359E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00439020 = GAME_STDCALL(Game_RequestMissionStart); extern "C" void k3_00439020(x32::Cpu& c) { k3a_00439020(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
