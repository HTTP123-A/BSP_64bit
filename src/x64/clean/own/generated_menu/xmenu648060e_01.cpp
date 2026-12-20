// xmenu648060e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu648060e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmenu648060e {
namespace {
// 648060
void InGameHudRootScreen_AdvanceAwardTicker(InGameHudRootScreen* self) {
    String string{};
    string.construct(pointer<char>(kText_gui));
    struct { String part; u8 rest[8]; } string2_{};
    String& string2 = string2_.part;
    string2.construct(pointer<char>(kText_fe));
    const s32 characters = string2.characters.address;
    auto* object = &self->field_AC;
    checked::checkIterator(object->field_4 != 0 && (s32(at<u32>(object, 8) - u32(object->field_4)) >> 4) != 0);
    exe::String_ReplaceSubstrings(object->field_4 + 8, &string2, &string, 0x7fffffff);
    if (characters != 0) {
        const s32 value = string2.length + 1;
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value, 1);
    }
    string.destroy();
    string2.length = bitsOf(0.0f);
    string2.characters.address = bitsOf(0.0f);
    at<float>(&string2, 8) = 1.0f;
    at<float>(&string2, 12) = 1.0f;
    checked::checkIterator(object->field_4 != 0 && (s32(at<u32>(object, 8) - u32(object->field_4)) >> 4) != 0);
    exe::GUI_SetStateTexture(self->gui_5C, 0, object->field_4 + 8, &string2);
    checked::checkIterator(object->field_4 != 0 && (s32(at<u32>(object, 8) - u32(object->field_4)) >> 4) != 0);
    exe::GuiText_SetLocalisedSource(self->guiText_60, 0, object->field_4, 1);
    const s32 value_4 = object->field_4;
    checked::checkIteratorRange(value_4, at<u32>(object, 8));
    exe::STL_Vector_Erase(object, &string2, object, value_4);
    callVirtual(self->gui_5C.get(), 19, {1.0f});
    auto* orCreate = exe::GuiTimedEntry_GetOrCreate(self->gui_5C, 0, 0);
    exe::InGameHudTicker_SetRange(orCreate, 0, 1.0f);
    orCreate->field_4 = 5.0f;
    callVirtual(self->guiText_60.get(), 19 /* SetAlpha */, {1.0f});
    auto* orCreate2 = exe::GuiTimedEntry_GetOrCreate(self->guiText_60, 0, 0);
    exe::InGameHudTicker_SetRange(orCreate2, 0, 1.0f);
    orCreate2->field_4 = 5.0f;
}

// 6485A0
void InGameHudRoot_ForceSelectUnit(InGameHudRoot* self) {
    self->field_C0 = 0;
    exe::InGameHudRootScreen_RebuildUnitLists(self);
    exe::InGameHudRootScreen_ClampSelection(self);
    const s32 value_90 = self->field_90;
    if (value_90 != 0 && self->field_94 - value_90 >> 2 != 0) {
        exe::InGameHudRoot_SetControlledUnit(self, exe::InGameHudRootScreen_GetSelectedListUnit(self));
        if (g_E188D8 != 0) exe::InGameHudRoot_PushControlledUnitInterface();
    }
    else {
        exe::InGameHudRoot_SetControlledUnit(self, 0);
        auto* frontEndManager = g_E198C4.get();
        const s32 currentInterface = frontEndManager->currentInterface;
        if (currentInterface == 52 && g_E188A8->sessionMode != 0) {
            if (frontEndManager->requestedInterface == currentInterface && frontEndManager->currentArgument == frontEndManager->requestedArgument) {
                exe::FrontEndManager_PushInterfaceRequest(frontEndManager, 42, 0);
            }
        }
        else if (currentInterface == frontEndManager->requestedInterface && frontEndManager->currentArgument == frontEndManager->requestedArgument) {
            exe::FrontEndManager_PushInterfaceRequest(frontEndManager, 52, 0);
        }
    }
}

// 648AB0
// to polish: 3 places without a name
void InGameHudRootScreen_QueueAwardTicker(InGameHudRootScreen* self, s32 arg1, s32 arg2) {
    String& string3 = argumentObject<String>(1);
    struct { String part; u8 rest[8]; } string2_{};
    String& string2 = string2_.part;
    string2.length = 0;
    string2.characters.address = 0;
    at<s32>(&string2, 8) = 0;
    at<s32>(&string2, 12) = 0;
    String string{};
    auto* copyRecordBuffer00 = exe::AwardTable_CopyRecordBuffer00(g_E19900, &string, &string3);
    string2.assign(*copyRecordBuffer00);
    string.destroy();
    auto* copyRecordBuffer14 = exe::AwardTable_CopyRecordBuffer14(g_E19900, &string, &string3);
    advance(&string2, 8)->assign(*copyRecordBuffer14);
    string.destroy();
    exe::function_648A20(&self->field_AC, &string2);
    exe::NativeStringPair_DestroyStorage(&string2);
    string3.destroy();
}

// 64A4F0
HudWidgetQuadFade* HudWidgetQuadFade_Construct(HudWidgetQuadFade* self) {
    self->field_0.address = 0;
    self->field_4.address = 0;
    self->field_8.address = 0;
    self->field_C.address = 0;
    self->field_10 = 0.0f;
    self->field_14 = 0.0f;
    self->field_18 = 0.0f;
    self->field_1C = 0.0f;
    self->field_20 = 1;
    return self;
}

// 64A540
void HudWidgetQuadFade_Bind(HudWidgetQuadFade* self, Object_10* object, Object_11* object2, Object_12* object3, Object_13* object4) {
    self->field_4.address = addressOf(object2);
    self->field_C.address = addressOf(object4);
    self->field_0.address = addressOf(object);
    self->field_8.address = addressOf(object3);
    callVirtual(object, 13, {0});
    callVirtual(self->field_4.get(), 13, {0});
    callVirtual(self->field_8.get(), 13, {0});
    callVirtual(self->field_C.get(), 13, {0});
}

// 64B780
Unknown* Unknown_VtCF5E30_Construct(Unknown* self) {
    exe::FrontEndScreen_Construct(self);
    self->vtable = kTable_Unknown;
    exe::function_BF7CD1(&self->field_C, 4, 4, kFunction_RefCountedHandle_InitializeSlot, kFunction_RefCountedHandle_Release);
    self->field_1C = 0;
    self->field_20 = 0;
    self->field_174 = 0;
    self->field_178 = 0;
    self->field_17C = 0;
    self->field_184 = 0;
    self->field_170 = kTable_LandStateObserverVector;
    self->field_180 = 1;
    self->field_18C = 0;
    self->field_190 = 0;
    self->field_194 = 0;
    self->field_198 = 0;
    self->field_1AC = 1;
    self->field_19C = 0.0f;
    self->field_1A0 = 0.0f;
    self->field_1A4 = 0.0f;
    self->field_1A8 = 0.0f;
    self->field_78 = 0;
    self->field_7C = 0;
    self->field_80 = 0;
    return self;
}

// 6506E0
void HudPeriscopeScreen_DetachUnit(HudPeriscopeScreen* self) {
    exe::HudWeaponGroupScreen_Release(g_E198C4->hudWeaponGroupScreen_50);
    auto* unitInstance_24 = self->unitInstance_24.get();
    if (unitInstance_24) exe::UnitInstance_SendRoleTransfer(unitInstance_24, 510, 0);
    self->field_74 = 0;
    self->field_5C = 1.0f;
    exe::Game_SetViewFov(g_E188A8, 1.0f, 1);
    if (self->field_5 != 0) {
        callVirtual(self->field_70.get(), 13, {0});
        callVirtual(self->field_20.get(), 13, {0});
    }
}

// 650970
// to polish: 6 places without a name
void HudPeriscopeScreen_Destruct(HudPeriscopeScreen* self) {
    self->field_0 = kTable_HudPeriscopeScreen;
    self->field_8.field_0 = kTable_HudPeriscopeScreen_;
    auto* orCreate = exe::GuiManager_GetOrCreate(self);
    exe::GuiManager_RemoveAndDestroyPage(orCreate, self->guiWidget_6C);
    auto* child_50 = self->field_50.get();
    const s32 global_CE2220 = g_CE2220;
    if (child_50) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_50, 4)}) == 0) callVirtual(child_50, 0);
        self->field_50.address = 0;
    }
    auto* child_4C = self->field_4C.get();
    if (child_4C) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_4C, 4)}) == 0) callVirtual(child_4C, 0);
        self->field_4C.address = 0;
    }
    auto* child_40 = self->field_40.get();
    if (child_40) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_40, 4)}) == 0) callVirtual(child_40, 0);
        self->field_40.address = 0;
    }
    auto* child_3C = self->field_3C.get();
    if (child_3C) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_3C, 4)}) == 0) callVirtual(child_3C, 0);
        self->field_3C.address = 0;
    }
    auto* child_38 = self->field_38.get();
    if (child_38) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_38, 4)}) == 0) callVirtual(child_38, 0);
        self->field_38.address = 0;
    }
    auto* child_30 = self->field_30.get();
    if (child_30) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_30, 4)}) == 0) callVirtual(child_30, 0);
        self->field_30.address = 0;
    }
    exe::CallbackOwner_Destroy(&self->field_8);
    exe::FrontEndScreen_Destruct(self);
}

// 650E00
// to be polished: plain form, because: plain form asked for
void enter_650E00(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0];
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40);
    u32 &word44 = memory<u32>(entry - 0x44);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_HudPeriscopeScreen_Register;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word2C = ebp;
    word30 = esi;
    word34 = edi;
    esi = ecx;
    enter(c, entry - 0x34, game::exe::fn::weaponGroups::beginScreen, game::exe::fn::ships::BSP_HudPeriscopeScreen_Register + 0x22);  // FrontEndScreen_Register
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A260); x0 = {}; x0.u[0] = bits; }
    ebp = 0;
    word38 = 1;
    word3C = 0xDu;
    ecx = entry - 0x28;
    memory<u32>(esi + 0x24) = ebp;
    memory<u32>(esi + 0x2C) = ebp;
    memory<u32>(esi + 0x60) = x0.u[0];
    memory<u8>(esi + 0x1C) = u8(0);
    word28 = ebp;
    word24 = ebp;
    enter(c, entry - 0x3C, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ships::BSP_HudPeriscopeScreen_Register + 0x50);  // NativeString_Resize
    eax = word24;
    if (eax == ebp) goto at650E6E;
    ecx = word28;
    ecx += 1;
    word38 = ecx;
    word3C = game::exe::var::text::GUI_periscope;  // "GUI_periscope"
    word40 = eax;
    enter(c, entry - 0x40, game::exe::fn::other::memcpy, game::exe::fn::ships::BSP_HudPeriscopeScreen_Register + 0x6B);  // _memcpy
at650E6E:
    word38 = ebx;
    word4 = ebp;
    enter(c, entry - 0x38, game::exe::fn::gui::managerOf, game::exe::fn::ships::BSP_HudPeriscopeScreen_Register + 0x78);  // GuiManager_GetOrCreate
    word3C = ebp;
    word40 = 1;
    edx = entry - 0x28;
    word44 = edx;
    ecx = eax;
    enter(c, entry - 0x44, game::exe::fn::weaponGroups::loadPage, game::exe::fn::ships::BSP_HudPeriscopeScreen_Register + 0x87);  // GuiManager_LoadPage
    memory<u32>(esi + 0x6C) = eax;
    eax = word24;
    ebx |= 0xFFFFFFFFu;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    word4 = ebx;
    if (zero) goto at650EB0;
    ecx = word28;
    word3C = 1;
    ecx += 1;
    word40 = ecx;
    word44 = eax;
    enter(c, entry - 0x44, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ships::BSP_HudPeriscopeScreen_Register + 0xA9);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x44, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ships::BSP_HudPeriscopeScreen_Register + 0xB0);  // SizedStoragePool_ReturnBlock
at650EB0:
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x14);
    ecx = esi;
    enter(c, entry - 0x38, edx, game::exe::fn::ships::BSP_HudPeriscopeScreen_Register + 0xB9);
    word3C = 1;
    word40 = 0x16u;
    ecx = entry - 0x1C;
    word1C = ebp;
    word18 = ebp;
    enter(c, entry - 0x40, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ships::BSP_HudPeriscopeScreen_Register + 0xCE);  // NativeString_Resize
    eax = word18;
    if (eax == ebp) goto at650EEC;
    ecx = word1C;
    ecx += 1;
    word3C = ecx;
    word40 = game::exe::var::text::Warning_Dive_DIVE_Dive;  // "Warning Dive DIVE Dive"
    word44 = eax;
    enter(c, entry - 0x44, game::exe::fn::other::memcpy, game::exe::fn::ships::BSP_HudPeriscopeScreen_Register + 0xE9);  // _memcpy
at650EEC:
    word3C = 1;
    edx = entry - 0x1C;
    ecx = entry - 0x28;
    word4 = 1;
    enter(c, entry - 0x3C, game::exe::fn::other::BSP_EffectHandle_AcquireByName, game::exe::fn::ships::BSP_HudPeriscopeScreen_Register + 0x103);  // EffectHandle_AcquireByName
    eax = memory<u32>(eax);
    edi = memory<u32>(esi + 0x30);
    { const u32 left = edi, right = eax, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(2);
    if (zero) goto at650F3C;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 0x30) = eax;
    if (zero) goto at650F22;
    eax += 4;
    word3C = eax;
    enter(c, entry - 0x3C, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::ships::BSP_HudPeriscopeScreen_Register + 0x122);
at650F22:
    if (edi == ebp) goto at650F3C;
    edx = edi + 4;
    word3C = edx;
    enter(c, entry - 0x3C, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::ships::BSP_HudPeriscopeScreen_Register + 0x130);
    if (eax != 0) goto at650F3C;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax);
    ecx = edi;
    enter(c, entry - 0x38, edx, game::exe::fn::ships::BSP_HudPeriscopeScreen_Register + 0x13C);
at650F3C:
    eax = word28;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(1);
    if (zero) goto at650F65;
    edi = eax;
    eax += 4;
    word3C = eax;
    enter(c, entry - 0x3C, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::ships::BSP_HudPeriscopeScreen_Register + 0x155);
    if (eax != 0) goto at650F61;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax);
    ecx = edi;
    enter(c, entry - 0x38, edx, game::exe::fn::ships::BSP_HudPeriscopeScreen_Register + 0x161);
at650F61:
    word28 = ebp;
at650F65:
    ecx = word18;
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    word4 = ebx;
    if (zero) goto at650F88;
    eax = word1C;
    word3C = 1;
    eax += 1;
    word40 = eax;
    word44 = ecx;
    enter(c, entry - 0x44, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ships::BSP_HudPeriscopeScreen_Register + 0x181);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x44, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ships::BSP_HudPeriscopeScreen_Register + 0x188);  // SizedStoragePool_ReturnBlock
at650F88:
    word3C = 1;
    word40 = 9;
    ecx = entry - 0x1C;
    word1C = ebp;
    word18 = ebp;
    enter(c, entry - 0x40, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ships::BSP_HudPeriscopeScreen_Register + 0x19D);  // NativeString_Resize
    eax = word18;
    if (eax == ebp) goto at650FBB;
    ecx = word1C;
    ecx += 1;
    word3C = ecx;
    word40 = game::exe::var::text::Lvl3Water;  // "Lvl3Water"
    word44 = eax;
    enter(c, entry - 0x44, game::exe::fn::other::memcpy, game::exe::fn::ships::BSP_HudPeriscopeScreen_Register + 0x1B8);  // _memcpy
at650FBB:
    ebx = 3;
    word3C = 1;
    edx = entry - 0x1C;
    ecx = entry - 0x28;
    word4 = ebx;
    enter(c, entry - 0x3C, game::exe::fn::other::BSP_EffectHandle_AcquireByName, game::exe::fn::ships::BSP_HudPeriscopeScreen_Register + 0x1D3);  // EffectHandle_AcquireByName
    eax = memory<u32>(eax);
    edi = memory<u32>(esi + 0x38);
    { const u32 left = edi, right = eax, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(4);
    if (zero) goto at65100C;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 0x38) = eax;
    if (zero) goto at650FF2;
    eax += 4;
    word3C = eax;
    enter(c, entry - 0x3C, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::ships::BSP_HudPeriscopeScreen_Register + 0x1F2);
at650FF2:
    if (edi == ebp) goto at65100C;
    edx = edi + 4;
    word3C = edx;
    enter(c, entry - 0x3C, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::ships::BSP_HudPeriscopeScreen_Register + 0x200);
    if (eax != 0) goto at65100C;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax);
    ecx = edi;
    enter(c, entry - 0x38, edx, game::exe::fn::ships::BSP_HudPeriscopeScreen_Register + 0x20C);
at65100C:
    eax = word28;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(u8(ebx));
    if (zero) goto at651034;
    edi = eax;
    eax += 4;
    word3C = eax;
    enter(c, entry - 0x3C, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::ships::BSP_HudPeriscopeScreen_Register + 0x224);
    if (eax != 0) goto at651030;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax);
    ecx = edi;
    enter(c, entry - 0x38, edx, game::exe::fn::ships::BSP_HudPeriscopeScreen_Register + 0x230);
at651030:
    word28 = ebp;
at651034:
    ecx = word18;
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto at65105B;
    eax = word1C;
    word3C = 1;
    eax += 1;
    word40 = eax;
    word44 = ecx;
    enter(c, entry - 0x44, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ships::BSP_HudPeriscopeScreen_Register + 0x254);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x44, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ships::BSP_HudPeriscopeScreen_Register + 0x25B);  // SizedStoragePool_ReturnBlock
at65105B:
    word3C = 1;
    word40 = 0xFu;
    ecx = entry - 0x1C;
    word1C = ebp;
    word18 = ebp;
    enter(c, entry - 0x40, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ships::BSP_HudPeriscopeScreen_Register + 0x270);  // NativeString_Resize
    eax = word18;
    if (eax == ebp) goto at65108E;
    ecx = word1C;
    ecx += 1;
    word3C = ecx;
    word40 = game::exe::var::text::PeriscopeEmerge;  // "PeriscopeEmerge"
    word44 = eax;
    enter(c, entry - 0x44, game::exe::fn::other::memcpy, game::exe::fn::ships::BSP_HudPeriscopeScreen_Register + 0x28B);  // _memcpy
at65108E:
    ebx = 5;
    word3C = 1;
    edx = entry - 0x1C;
    ecx = entry - 0x28;
    word4 = ebx;
    enter(c, entry - 0x3C, game::exe::fn::other::BSP_EffectHandle_AcquireByName, game::exe::fn::ships::BSP_HudPeriscopeScreen_Register + 0x2A6);  // EffectHandle_AcquireByName
    eax = memory<u32>(eax);
    edi = memory<u32>(esi + 0x3C);
    { const u32 left = edi, right = eax, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(6);
    if (zero) goto at6510DF;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 0x3C) = eax;
    if (zero) goto at6510C5;
    eax += 4;
    word3C = eax;
    enter(c, entry - 0x3C, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::ships::BSP_HudPeriscopeScreen_Register + 0x2C5);
at6510C5:
    if (edi == ebp) goto at6510DF;
    edx = edi + 4;
    word3C = edx;
    enter(c, entry - 0x3C, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::ships::BSP_HudPeriscopeScreen_Register + 0x2D3);
    if (eax != 0) goto at6510DF;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax);
    ecx = edi;
    enter(c, entry - 0x38, edx, game::exe::fn::ships::BSP_HudPeriscopeScreen_Register + 0x2DF);
at6510DF:
    eax = word28;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(u8(ebx));
    if (zero) goto at651107;
    edi = eax;
    eax += 4;
    word3C = eax;
    enter(c, entry - 0x3C, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::ships::BSP_HudPeriscopeScreen_Register + 0x2F7);
    if (eax != 0) goto at651103;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax);
    ecx = edi;
    enter(c, entry - 0x38, edx, game::exe::fn::ships::BSP_HudPeriscopeScreen_Register + 0x303);
at651103:
    word28 = ebp;
at651107:
    ecx = word18;
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto at65112E;
    eax = word1C;
    word3C = 1;
    eax += 1;
    word40 = eax;
    word44 = ecx;
    enter(c, entry - 0x44, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ships::BSP_HudPeriscopeScreen_Register + 0x327);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x44, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ships::BSP_HudPeriscopeScreen_Register + 0x32E);  // SizedStoragePool_ReturnBlock
at65112E:
    word3C = 1;
    word40 = 0xEu;
    ecx = entry - 0x14;
    word14 = ebp;
    word10 = ebp;
    enter(c, entry - 0x40, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::ships::BSP_HudPeriscopeScreen_Register + 0x343);  // NativeString_Resize
    eax = word10;
    if (eax == ebp) goto at651161;
    ecx = word14;
    ecx += 1;
    word3C = ecx;
    word40 = game::exe::var::text::PeriscopeDrops;  // "PeriscopeDrops"
    word44 = eax;
    enter(c, entry - 0x44, game::exe::fn::other::memcpy, game::exe::fn::ships::BSP_HudPeriscopeScreen_Register + 0x35E);  // _memcpy
at651161:
    ebx = 7;
    word3C = 1;
    edx = entry - 0x14;
    ecx = entry - 0x20;
    word4 = ebx;
    enter(c, entry - 0x3C, game::exe::fn::other::BSP_EffectHandle_AcquireByName, game::exe::fn::ships::BSP_HudPeriscopeScreen_Register + 0x379);  // EffectHandle_AcquireByName
    eax = memory<u32>(eax);
    edi = memory<u32>(esi + 0x4C);
    { const u32 left = edi, right = eax, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(8);
    if (zero) goto at6511B2;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 0x4C) = eax;
    if (zero) goto at651198;
    eax += 4;
    word3C = eax;
    enter(c, entry - 0x3C, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::ships::BSP_HudPeriscopeScreen_Register + 0x398);
at651198:
    if (edi == ebp) goto at6511B2;
    edx = edi + 4;
    word3C = edx;
    enter(c, entry - 0x3C, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::ships::BSP_HudPeriscopeScreen_Register + 0x3A6);
    if (eax != 0) goto at6511B2;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax);
    ecx = edi;
    enter(c, entry - 0x38, edx, game::exe::fn::ships::BSP_HudPeriscopeScreen_Register + 0x3B2);
at6511B2:
    eax = word20;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(u8(ebx));
    ebx = word38;
    if (zero) goto at6511DB;
    edi = eax;
    eax += 4;
    word38 = eax;
    enter(c, entry - 0x38, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::ships::BSP_HudPeriscopeScreen_Register + 0x3CB);
    if (eax != 0) goto at6511D7;
    eax = memory<u32>(edi);
    edx = memory<u32>(eax);
    ecx = edi;
    enter(c, entry - 0x34, edx, game::exe::fn::ships::BSP_HudPeriscopeScreen_Register + 0x3D7);
at6511D7:
    word20 = ebp;
at6511DB:
    ecx = word10;
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto at651202;
    eax = word14;
    word38 = 1;
    eax += 1;
    word3C = eax;
    word40 = ecx;
    enter(c, entry - 0x40, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::ships::BSP_HudPeriscopeScreen_Register + 0x3FB);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x40, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::ships::BSP_HudPeriscopeScreen_Register + 0x402);  // SizedStoragePool_ReturnBlock
at651202:
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    ecx = wordC;
    edi = word34;
    memory<u32>(esi + 0x64) = x0.u[0];
    memory<u8>(esi + 0x68) = u8(0);
    memory<u8>(esi + 0x69) = u8(0);
    memory<u8>(esi + 0x6A) = u8(0);
    esi = word30;
    ebp = word2C;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
}

// 651230
void HudPeriscopeScreen_LoadLayout(HudPeriscopeScreen* self) {
    String string{};
    string.construct(pointer<char>(kText_Periscope_Model));
    self->field_70.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_6C, &string, 1));
    string.destroy();
    String string2{};
    string2.construct(pointer<char>(kText_Tavcso_Model));
    self->field_20.address = addressOf(exe::GuiWidget_FindChildByName(self->guiWidget_6C, &string2, 1));
    string2.destroy();
}

// 651760
void HudUnitView_BindUnitAndReset(HudUnitView* self, Observer* observer) {
    exe::HudPeriscopeScreen_DetachUnit(self);
    auto* observer_24 = self->observer_24.get();
    if (observer_24) {
        void* p = &self->field_8;
        if (exe::Observer_IsPairRegistered(observer_24, p)) exe::Observer_UnregisterPair(self->observer_24, p);
    }
    self->observer_24.address = addressOf(observer);
    if (observer->field_122C != 2) observer->field_122C = 0;
    exe::HudPeriscopeScreen_AttachUnit(self);
    exe::HudUnitView_EnsureSubmarineCamera(self);
    exe::HudScreen2E_SetViewCentre(g_E198C4->hudWeaponGroupScreen_50, 0.5f, 0.5f, self->field_5C);
    self->field_74 = 0;
    self->field_5C = 1.0f;
    exe::Game_SetViewFov(g_E188A8, 1.0f, 1);
}

// 6529B0
void function_6529B0(Object_28* self, s32 arg1) {
    self->field_66 = u8(arg1);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::InGameHudRootScreen_AdvanceAwardTicker), "auto_menu", "InGameHudRootScreen_AdvanceAwardTicker", GAME_MEMBER(InGameHudRootScreen_AdvanceAwardTicker)},
    {EXE_ROW(fn::inGameHudRoot::forceSelectUnit), "auto_menu", "InGameHudRoot_ForceSelectUnit", GAME_MEMBER(InGameHudRoot_ForceSelectUnit)},
    {EXE_ROW(fn::hud::BSP_InGameHudRootScreen_QueueAwardTicker), "auto_menu", "InGameHudRootScreen_QueueAwardTicker", GAME_MEMBER(InGameHudRootScreen_QueueAwardTicker)},
    {EXE_ROW(fn::hud::BSP_HudWidgetQuadFade_Construct), "auto_menu", "HudWidgetQuadFade_Construct", GAME_MEMBER(HudWidgetQuadFade_Construct)},
    {EXE_ROW(fn::hud::BSP_HudWidgetQuadFade_Bind), "auto_menu", "HudWidgetQuadFade_Bind", GAME_MEMBER(HudWidgetQuadFade_Bind)},
    {EXE_ROW(fn::other::Unknown_VtCF5E30_Construct_0064b780), "auto_menu", "Unknown_VtCF5E30_Construct", GAME_MEMBER(Unknown_VtCF5E30_Construct)},
    {EXE_ROW(fn::periscope::releaseUnit), "auto_menu", "HudPeriscopeScreen_DetachUnit", GAME_MEMBER(HudPeriscopeScreen_DetachUnit)},
    {EXE_ROW(fn::ships::BSP_HudPeriscopeScreen_Destruct), "auto_menu", "HudPeriscopeScreen_Destruct", GAME_MEMBER(HudPeriscopeScreen_Destruct)},
    {s32(game::exe::fn::ships::BSP_HudPeriscopeScreen_Register), "auto_menu", "HudPeriscopeScreen_Register", enter_650E00},
    {EXE_ROW(fn::menu::HudPeriscopeScreen_LoadLayout), "auto_menu", "HudPeriscopeScreen_LoadLayout", GAME_MEMBER(HudPeriscopeScreen_LoadLayout)},
    {EXE_ROW(fn::hud::BSP_HudUnitView_BindUnitAndReset), "auto_menu", "HudUnitView_BindUnitAndReset", GAME_MEMBER(HudUnitView_BindUnitAndReset)},
    {EXE_ROW(fn::menu::fn_6529B0), "auto_menu", "function_6529B0", GAME_MEMBER(function_6529B0)},
};
extern "C" const x32::Fn k3a_006485A0 = GAME_MEMBER(InGameHudRoot_ForceSelectUnit); extern "C" void k3_006485A0(x32::Cpu& c) { k3a_006485A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0064A540 = GAME_MEMBER(HudWidgetQuadFade_Bind); extern "C" void k3_0064A540(x32::Cpu& c) { k3a_0064A540(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0064B780 = GAME_MEMBER(Unknown_VtCF5E30_Construct); extern "C" void k3_0064B780(x32::Cpu& c) { k3a_0064B780(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006506E0 = GAME_MEMBER(HudPeriscopeScreen_DetachUnit); extern "C" void k3_006506E0(x32::Cpu& c) { k3a_006506E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00651760 = GAME_MEMBER(HudUnitView_BindUnitAndReset); extern "C" void k3_00651760(x32::Cpu& c) { k3a_00651760(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0064A4F0 = GAME_MEMBER(HudWidgetQuadFade_Construct); extern "C" void k3_0064A4F0(x32::Cpu& c) { k3a_0064A4F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006529B0 = GAME_MEMBER(function_6529B0); extern "C" void k3_006529B0(x32::Cpu& c) { k3a_006529B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
