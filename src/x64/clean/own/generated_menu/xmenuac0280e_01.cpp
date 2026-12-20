// xmenuac0280e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenuac0280e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenuac0280e {
namespace {
// AC0280
void GuiSection_ReadProperties(GuiSection* self, Object_2* object) {
    exe::GuiWidget_ReadPropertiesAndChildren(self, object);
    String string{};
    string.length = 0;
    string.characters.address = 0;
    callVirtual(object, 3, {0, kText_Value, 2, &self->field_F4, 2, 0});
    callVirtual(object, 3, {0, kText_StartAngle, 2, &self->field_F8, 2, 0});
    callVirtual(object, 3, {0, kText_Texture, 0, &string, 0, s32(game::exe::var::strings::empty)});
    callVirtual(object, 3, {0, kText_ClockWise, 3, &self->field_10C, 3, 1});
    callVirtual(object, 3, {0, kText_TextureAngle, 2, &self->field_FC, 2, 0});
    callVirtual(object, 3, {0, kText_U0, 2, &self->field_100, 2, 0});
    callVirtual(object, 3, {0, kText_U1, 2, &self->field_104, 2, 1.0f});
    callVirtual(object, 3, {0, kText_RimWidthPercent, 2, &self->field_108, 2, 0.5f});
    callVirtual(object, 3, {0, kText_TextureMode, 1, &self->field_110, 1, 0});
    exe::GuiSection_SetTexture(self, &string);
    string.destroy();
}

// AC06C0
// to polish: block left with break
void GuiWidget_MeasurePaddedRelativeBounds(GuiWidget* self, Object_5* object, Object_6* object2, Object_7* object3, float x3) {
    auto* size = exe::GuiWidget_GetSize(self);
    const float x = size->field_4 + object3->field_4;
    object->field_0 = size->field_0 + object3->field_0;
    object->field_4 = x;
    const float x2 = 0.5f * -object3->field_4;
    object2->field_0 = -object3->field_0 * 0.5f;
    object2->field_4 = x2;
    if (callVirtual<s32>(self, 23 /* GetTypeId */) == 3) {
        if (x3 == 0.0f) x3 = self->field_114 / 9.6e+02f + object3->field_0;
        s32 secondPair{};
        do {
            object->field_0 = x3;
            const float normalizedTextHeight = exe::TextContext_GetNormalizedTextHeight(self);
            object->field_4 = normalizedTextHeight + object3->field_4;
            secondPair = self->secondPair;
            float x4{};
            if (secondPair == 1) {
                auto* size2 = exe::GuiWidget_GetSize(self);
                x4 = (size2->field_0 - (object->field_0 - object3->field_0)) * 0.5f;
            }
            else {
                if (secondPair != 2) break;
                auto* size3 = exe::GuiWidget_GetSize(self);
                x4 = size3->field_0 - (object->field_0 - object3->field_0);
            }
            object2->field_0 = x4 + object2->field_0;
        } while (false);
        if (self->field_104 == 1) {
            auto* size4 = exe::GuiWidget_GetSize(self);
            const float x_4 = object2->field_4;
            const float x5 = (size4->field_4 - (object->field_4 - object3->field_4)) * 0.5f + x_4;
            object2->field_4 = x5;
        }
        else if (secondPair == 2) {
            auto* size5 = exe::GuiWidget_GetSize(self);
            const float x_42 = object2->field_4;
            const float x6 = size5->field_4 - (object->field_4 - object3->field_4) + x_42;
            object2->field_4 = x6;
        }
    }
}

// AC2DE0
void GuiLine_ReadProperties(GuiLine* self, Object_2* object) {
    exe::GuiWidget_ReadPropertiesAndChildren(self, object);
    if (callVirtual<bool>(object, 5, {0, kText_Points})) {
        callVirtual(object, 1, {0, kText_Points});
        s32 value = 1;
        Object_11 local{};
        for (;;) {
            if (!callVirtual<bool>(object, 5, {1, value})) {
                callVirtual(object, 2);
                return;
            }
            callVirtual(object, 4, {1, value, 6, &local});
            local.field_8 = local.field_0;
            local.field_C = local.field_4;
            exe::function_4222C0(&self->newPoints, &local.field_8);
            ++value;
        }
    }
}

// AC3570
FontRegistry* FontRegistry_FindByName(FontRegistry* self, Object_14* name) {
    auto* object = &self->field_4;
    auto* child_0 = self->field_4.field_4->field_0.get();
    for (;;) {
        auto* child_4 = object->field_4.get();
        checked::checkIterator(addressOf(object) == addressOf(object));
        if (child_0 == child_4) return nullptr;
        checked::checkIterator(child_0 != object->field_4.get());
        auto* fontRegistry_8 = child_0->fontRegistry_8.get();
        const s32 value_0 = name->field_0;
        const s32 value_8 = fontRegistry_8->field_4.field_8;
        auto* object2 = as<Object_16>(&fontRegistry_8->field_4.field_8);
        if (value_0 == value_8) {
            s32 stricmp{};
            if (value_0 == 0) {
                stricmp = value_8 != 0 ? -1 : 0;
            }
            else if (value_8 == 0) {
                stricmp = value_8 + 1;
            }
            else {
                stricmp = exe::stricmp(name->field_4, object2->field_4);
            }
            if (stricmp == 0) {
                checked::checkIterator(child_0 != object->field_4.get());
                return child_0->fontRegistry_8.get();
            }
        }
        checked::checkIterator(child_0 != object->field_4.get());
        child_0 = child_0->field_0.get();
    }
}

// AC3610
void FontRegistry_ReloadPaths(FontRegistry* self, s32 arg1, s32 arg2) {
    auto* child_0 = self->field_4.field_4->field_0.get();
    auto* object = &self->field_4;
    for (;;) {
        auto* child_4 = object->field_4.get();
        checked::checkIterator(addressOf(object) == addressOf(object));
        if (child_0 == child_4) return;
        checked::checkIterator(child_0 != object->field_4.get());
        exe::FontRegistry_ReplacePath(child_0->fontRegistry_8, arg1, arg2);
        checked::checkIterator(child_0 != object->field_4.get());
        child_0 = child_0->field_0.get();
    }
}

// AC3690
FontRegistry* FontRegistry_Construct(FontRegistry* self) {
    auto* object = &self->field_4;
    self->vtable = kTable_FontRegistry;
    object->field_4.address = addressOf(exe::FontRegistry_AllocateListSentinel_Provisional());
    object->field_8 = 0;
    return self;
}

// AC36F0
void FontRegistry_Destroy(FontRegistry* self) {
    self->vtable = kTable_FontRegistry;
    auto* child_0 = self->field_4.field_4->field_0.get();
    auto* object = &self->field_4;
    for (;;) {
        auto* child_4 = object->field_4.get();
        checked::checkIterator(addressOf(object) == addressOf(object));
        if (child_0 == child_4) break;
        checked::checkIterator(child_0 != object->field_4.get());
        auto* fontRegistry_8 = child_0->fontRegistry_8.get();
        if (fontRegistry_8) {
            exe::Font_Destroy(fontRegistry_8);
            exe::free(fontRegistry_8);
        }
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
    exe::free(object->field_4);
    object->field_4.address = 0;
    g_F8BF44 = 0;
    self->vtable = kText_A;
}

// AC59A0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_AC59A0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40);
    u32 &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50);
    u32 &word54 = memory<u32>(entry - 0x54), &word58 = memory<u32>(entry - 0x58), &word5C = memory<u32>(entry - 0x5C), &word60 = memory<u32>(entry - 0x60);
    u32 &word64 = memory<u32>(entry - 0x64), &word68 = memory<u32>(entry - 0x68), &word6C = memory<u32>(entry - 0x6C), &word70 = memory<u32>(entry - 0x70);
    u32 &word74 = memory<u32>(entry - 0x74), &word78 = memory<u32>(entry - 0x78), &word7C = memory<u32>(entry - 0x7C), &word80 = memory<u32>(entry - 0x80);
    u32 &word84 = memory<u32>(entry - 0x84), &word88 = memory<u32>(entry - 0x88), &word8C = memory<u32>(entry - 0x8C), &word90 = memory<u32>(entry - 0x90);
    u32 &word94 = memory<u32>(entry - 0x94), &word98 = memory<u32>(entry - 0x98), &word9C = memory<u32>(entry - 0x9C), &wordA0 = memory<u32>(entry - 0xA0);
    u32 &wordA4 = memory<u32>(entry - 0xA4), &wordA8 = memory<u32>(entry - 0xA8);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::other::fn_CB89AD;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word90 = ebx;
    word94 = esi;
    ebx = 0;
    esi = ecx;
    word8C = ebx;
    enter(c, entry - 0x94, game::exe::fn::gui::managerOf, game::exe::fn::menu::GuiLayer_AcquireCameraStore + 0x2A);  // GuiManager_GetOrCreate
    ecx = esi + 0x108;
    word98 = ecx;
    ecx = eax;
    enter(c, entry - 0x98, game::exe::fn::camera::BSP_GuiManager_FindCameraStore, game::exe::fn::menu::GuiLayer_AcquireCameraStore + 0x38);  // GuiManager_FindCameraStore
    { const u8 left = memory<u8>(esi + 0x120), right = u8(ebx), result = u8(left - right); zero = result == 0; }
    memory<u32>(esi + 0xF0) = eax;
    if (zero) goto atAC5A1A;
    if (eax == ebx) goto atAC5A1A;
    memory<u8>(esi + 0xF4) = u8(u8(ebx));
    eax = memory<u32>(eax + 0x1C);
    memory<u32>(esi + 0xEC) = eax;
    eax += 4;
    word98 = eax;
    enter(c, entry - 0x98, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::menu::GuiLayer_AcquireCameraStore + 0x63);
    esi = word94;
    ebx = word90;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
atAC5A1A:
    word98 = 0x24u;
    memory<u8>(esi + 0xF4) = u8(1);
    enter(c, entry - 0x98, game::exe::fn::crt::newMemory, game::exe::fn::menu::GuiLayer_AcquireCameraStore + 0x88);  // operator_new_00bf681b
    word88 = eax;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    word4 = ebx;
    if (zero) goto atAC5A4A;
    ecx = esi + 0x100;
    word98 = ecx;
    ecx = eax;
    enter(c, entry - 0x98, game::exe::fn::other::BSP_NativeScene_Construct, game::exe::fn::menu::GuiLayer_AcquireCameraStore + 0xA8);  // NativeScene_Construct
    goto atAC5A4C;
atAC5A4A:
    eax = 0;
atAC5A4C:
    word98 = ebp;
    word9C = edi;
    ecx = 0x458u;
    word4 = 0xFFFFFFFFu;
    memory<u32>(esi + 0xEC) = eax;
    enter(c, entry - 0x9C, game::exe::fn::render::takeCamera, game::exe::fn::menu::GuiLayer_AcquireCameraStore + 0xC9);  // CameraPool_AllocateStaticRawSlot
    edi = eax;
    word88 = edi;
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    ebp = 1;
    word4 = ebp;
    if (zero) goto atAC5AC8;
    wordA0 = game::exe::var::text::GuiCam;  // "GuiCam_"
    ecx = entry - 0x84;
    enter(c, entry - 0xA0, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::menu::GuiLayer_AcquireCameraStore + 0xED);  // NativeString_Assign
    edx = esi + 0x100;
    wordA0 = edx;
    ecx = entry - 0x6C;
    wordA4 = ecx;
    ecx = eax;
    part<u8>(word4, 0) = u8(2);
    word8C = ebp;
    enter(c, entry - 0xA4, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::menu::GuiLayer_AcquireCameraStore + 0x10C);  // NativeString_Concat
    ebx = 3;
    wordA0 = eax;
    ecx = edi;
    word4 = ebx;
    word8C = ebx;
    enter(c, entry - 0xA0, game::exe::fn::render::startCamera, game::exe::fn::menu::GuiLayer_AcquireCameraStore + 0x124);  // Camera_Construct
    ebp = eax;
    goto atAC5ACA;
atAC5AC8:
    ebp = 0;
atAC5ACA:
    { const u8 result = u8(u8(ebx) & 2); zero = result == 0; }
    word4 = 4;
    if (zero) goto atAC5B00;
    ecx = word68;
    ebx &= 0xFFFFFFFDu;
    { const u32 result = u32(ecx); zero = result == 0; }
    word8C = ebx;
    if (zero) goto atAC5B00;
    eax = word6C;
    wordA0 = 1;
    eax += 1;
    wordA4 = eax;
    wordA8 = ecx;
    enter(c, entry - 0xA8, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::menu::GuiLayer_AcquireCameraStore + 0x159);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0xA8, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::menu::GuiLayer_AcquireCameraStore + 0x160);  // SizedStoragePool_ReturnBlock
atAC5B00:
    { const u8 result = u8(u8(ebx) & 1); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto atAC5B32;
    ecx = word80;
    ebx &= 0xFFFFFFFEu;
    if (ecx == 0) goto atAC5B32;
    eax = word84;
    wordA0 = 1;
    eax += 1;
    wordA4 = eax;
    wordA8 = ecx;
    enter(c, entry - 0xA8, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::menu::GuiLayer_AcquireCameraStore + 0x18B);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0xA8, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::menu::GuiLayer_AcquireCameraStore + 0x192);  // SizedStoragePool_ReturnBlock
atAC5B32:
    enter(c, entry - 0x9C, game::exe::fn::gui::managerOf, game::exe::fn::menu::GuiLayer_AcquireCameraStore + 0x197);  // GuiManager_GetOrCreate
    edx = memory<u32>(esi + 0xEC);
    ecx = esi + 0x108;
    wordA0 = ecx;
    wordA4 = edx;
    wordA8 = ebp;
    ecx = eax;
    enter(c, entry - 0xA8, game::exe::fn::camera::BSP_GuiManager_CreateCameraStore, game::exe::fn::menu::GuiLayer_AcquireCameraStore + 0x1AD);  // GuiManager_CreateCameraStore
    wordA0 = 0x3Cu;
    memory<u32>(esi + 0xF0) = eax;
    enter(c, entry - 0xA0, game::exe::fn::crt::newMemory, game::exe::fn::menu::GuiLayer_AcquireCameraStore + 0x1BA);  // operator_new_00bf681b
    edi = eax;
    word88 = edi;
    { const u32 result = u32(edi); zero = result == 0; }
    word4 = 6;
    if (zero) goto atAC5BA3;
    wordA0 = game::exe::var::text::GuiLights;  // "GuiLights"
    ecx = entry - 0x74;
    enter(c, entry - 0xA0, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::menu::GuiLayer_AcquireCameraStore + 0x1E0);  // NativeString_Assign
    eax = entry - 0x74;
    ebx |= 4;
    wordA0 = eax;
    ecx = edi;
    part<u8>(word4, 0) = u8(7);
    word8C = ebx;
    enter(c, entry - 0xA0, game::exe::fn::files::BSP_SceneResource_Construct, game::exe::fn::menu::GuiLayer_AcquireCameraStore + 0x1FB);  // SceneResource_Construct
    edi = eax;
    word88 = edi;
    goto atAC5BAF;
atAC5BA3:
    word88 = 0;
    edi = word88;
atAC5BAF:
    { const u8 result = u8(u8(ebx) & 4); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto atAC5BE1;
    ecx = word70;
    ebx &= 0xFFFFFFFBu;
    if (ecx == 0) goto atAC5BE1;
    eax = word74;
    wordA0 = 1;
    eax += 1;
    wordA4 = eax;
    wordA8 = ecx;
    enter(c, entry - 0xA8, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::menu::GuiLayer_AcquireCameraStore + 0x23A);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0xA8, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::menu::GuiLayer_AcquireCameraStore + 0x241);  // SizedStoragePool_ReturnBlock
atAC5BE1:
    ecx = memory<u32>(esi + 0xEC);
    wordA0 = edi;
    enter(c, entry - 0xA0, game::exe::fn::files::BSP_Scene_SetSceneResource, game::exe::fn::menu::GuiLayer_AcquireCameraStore + 0x24D);  // Scene_SetSceneResource
    ecx = edi + 4;
    wordA0 = ecx;
    enter(c, entry - 0xA0, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::menu::GuiLayer_AcquireCameraStore + 0x257);
    if (eax != 0) goto atAC5C03;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, entry - 0x9C, eax, game::exe::fn::menu::GuiLayer_AcquireCameraStore + 0x263);
atAC5C03:
    ecx = memory<u32>(esi + 0xEC);
    wordA0 = ecx;
    ecx = ebp;
    enter(c, entry - 0xA0, game::exe::fn::ship::initModel, game::exe::fn::menu::GuiLayer_AcquireCameraStore + 0x271);  // Node_PropagateRootRegistration
    wordA0 = 7;
    ecx = ebp;
    enter(c, entry - 0xA0, game::exe::fn::render::clearFlags, game::exe::fn::menu::GuiLayer_AcquireCameraStore + 0x27A);  // Camera_SetClearFlags
    part<u8>(word8C, 2) = u8(0);
    part<u8>(word8C, 1) = u8(0);
    part<u8>(word8C, 0) = u8(0);
    part<u8>(word8C, 3) = u8(0);
    edx = word8C;
    wordA0 = edx;
    ecx = ebp;
    enter(c, entry - 0xA0, game::exe::fn::render::clearColour, game::exe::fn::menu::GuiLayer_AcquireCameraStore + 0x29A);  // Camera_SetClearColorWord
    wordA0 = 0x34u;
    enter(c, entry - 0xA0, game::exe::fn::crt::newMemory, game::exe::fn::menu::GuiLayer_AcquireCameraStore + 0x2A1);  // operator_new_00bf681b
    word8C = eax;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = 9;
    if (zero) goto atAC5C62;
    ecx = eax;
    enter(c, entry - 0x9C, game::exe::fn::render::startViewport, game::exe::fn::menu::GuiLayer_AcquireCameraStore + 0x2BE);  // Viewport_Construct
    edi = eax;
    goto atAC5C64;
atAC5C62:
    edi = 0;
atAC5C64:
    wordA0 = edi;
    ecx = ebp;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0xA0, game::exe::fn::render::setViewport, game::exe::fn::menu::GuiLayer_AcquireCameraStore + 0x2D7);  // Camera_SetViewport
    eax = edi + 4;
    wordA0 = eax;
    enter(c, entry - 0xA0, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::menu::GuiLayer_AcquireCameraStore + 0x2E1);
    if (eax != 0) goto atAC5C8D;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, entry - 0x9C, eax, game::exe::fn::menu::GuiLayer_AcquireCameraStore + 0x2ED);
atAC5C8D:
    wordA0 = 0x94u;
    enter(c, entry - 0xA0, game::exe::fn::crt::newMemory, game::exe::fn::menu::GuiLayer_AcquireCameraStore + 0x2F7);  // operator_new_00bf681b
    word8C = eax;
    { const u32 result = u32(eax); zero = result == 0; }
    word4 = 0xAu;
    if (zero) goto atAC5CB8;
    ecx = eax;
    enter(c, entry - 0x9C, game::exe::fn::ocean::startFog, game::exe::fn::menu::GuiLayer_AcquireCameraStore + 0x314);  // SystemFogOwner_Construct
    edi = eax;
    goto atAC5CBA;
atAC5CB8:
    edi = 0;
atAC5CBA:
    fpu.push(0.0);
    wordA0 = ecx;
    ecx = edi;
    part<float>(wordA0, 0) = float(fpu.pop());
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0xA0, game::exe::fn::ocean::fog68, game::exe::fn::menu::GuiLayer_AcquireCameraStore + 0x332);  // SystemFogOwner_SetScalar68
    fpu.push(0.0);
    wordA0 = ecx;
    part<float>(wordA0, 0) = float(fpu.pop());
    ecx = edi;
    enter(c, entry - 0xA0, game::exe::fn::ocean::fog78, game::exe::fn::menu::GuiLayer_AcquireCameraStore + 0x33F);  // SystemFogOwner_SetScalar78
    wordA0 = edi;
    ecx = ebp;
    enter(c, entry - 0xA0, game::exe::fn::render::BSP_Camera_SetSystemFogOwner, game::exe::fn::menu::GuiLayer_AcquireCameraStore + 0x347);  // Camera_SetSystemFogOwner
    ecx = edi + 4;
    wordA0 = ecx;
    enter(c, entry - 0xA0, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::menu::GuiLayer_AcquireCameraStore + 0x351);
    if (eax != 0) goto atAC5CFD;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, entry - 0x9C, eax, game::exe::fn::menu::GuiLayer_AcquireCameraStore + 0x35D);
atAC5CFD:
    ecx = 0x1ECu;
    enter(c, entry - 0x9C, game::exe::fn::render::BSP_DirectionalLightPool_AllocateStaticSlot, game::exe::fn::menu::GuiLayer_AcquireCameraStore + 0x367);  // DirectionalLightPool_AllocateStaticSlot
    edi = eax;
    word84 = edi;
    { const u32 result = u32(edi); zero = result == 0; }
    word4 = 0xBu;
    if (zero) goto atAC5D49;
    wordA0 = game::exe::var::text::GuiDirectionalLight;  // "GuiDirectionalLight"
    ecx = entry - 0x6C;
    enter(c, entry - 0xA0, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::menu::GuiLayer_AcquireCameraStore + 0x38A);  // NativeString_Assign
    ecx = entry - 0x6C;
    ebx |= 8;
    wordA0 = ecx;
    ecx = edi;
    part<u8>(word4, 0) = u8(0xCu);
    word8C = ebx;
    enter(c, entry - 0xA0, game::exe::fn::render::BSP_DirectionalLight_Construct, game::exe::fn::menu::GuiLayer_AcquireCameraStore + 0x3A5);  // DirectionalLight_Construct
    edi = eax;
    goto atAC5D4B;
atAC5D49:
    edi = 0;
atAC5D4B:
    { const u8 result = u8(u8(ebx) & 8); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto atAC5D7A;
    eax = word68;
    if (eax == 0) goto atAC5D7A;
    edx = word6C;
    wordA0 = 1;
    edx += 1;
    wordA4 = edx;
    wordA8 = eax;
    enter(c, entry - 0xA8, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::menu::GuiLayer_AcquireCameraStore + 0x3D3);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0xA8, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::menu::GuiLayer_AcquireCameraStore + 0x3DA);  // SizedStoragePool_ReturnBlock
atAC5D7A:
    x0 = {};
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    eax = memory<u32>(edi);
    edx = memory<u32>(eax + 0x34);
    ecx = entry - 0x4C;
    wordA0 = ecx;
    ecx = edi;
    word4C = x1.u[0];
    word48 = x0.u[0];
    word44 = x0.u[0];
    word40 = x0.u[0];
    word3C = x0.u[0];
    word38 = x1.u[0];
    word34 = x0.u[0];
    word30 = x0.u[0];
    word2C = x0.u[0];
    word28 = x0.u[0];
    word24 = x1.u[0];
    word20 = x0.u[0];
    word1C = x0.u[0];
    word18 = x0.u[0];
    word14 = x0.u[0];
    word10 = x1.u[0];
    enter(c, entry - 0xA0, edx, game::exe::fn::menu::GuiLayer_AcquireCameraStore + 0x462);
    x0 = {};
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    eax = entry - 0x84;
    wordA0 = eax;
    ecx = edi;
    memory<u32>(edi + 0x1E0) = x0.u[0];
    memory<u32>(edi + 0x1E4) = x0.u[0];
    memory<u32>(edi + 0x1E8) = x1.u[0];
    word84 = x0.u[0];
    word80 = x0.u[0];
    word7C = x0.u[0];
    word78 = x1.u[0];
    enter(c, entry - 0xA0, game::exe::fn::effects::lightColour, game::exe::fn::menu::GuiLayer_AcquireCameraStore + 0x4A9);  // Light_SetBaseDiffuse
    ecx = memory<u32>(esi + 0xEC);
    wordA0 = ecx;
    ecx = edi;
    enter(c, entry - 0xA0, game::exe::fn::ship::initModel, game::exe::fn::menu::GuiLayer_AcquireCameraStore + 0x4B7);  // Node_PropagateRootRegistration
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3800); x0 = {}; x0.u[0] = bits; }
    eax = word88;
    ecx = memory<u32>(eax + 0x10);
    edx = entry - 0x6C;
    word6C = x0.u[0];
    word68 = x0.u[0];
    word64 = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    wordA0 = edx;
    word60 = x0.u[0];
    enter(c, entry - 0xA0, game::exe::fn::render::BSP_AmbientLight_SetAmbient, game::exe::fn::menu::GuiLayer_AcquireCameraStore + 0x4F0);  // AmbientLight_SetAmbient
    ecx = memory<u32>(esi + 0x108);
    edx = memory<u32>(esi + 0xF0);
    ecx |= 6;
    wordA0 = ecx;
    ecx = memory<u32>(edx + 0x18);
    part<u8>(word8C, 2) = u8(0);
    part<u8>(word8C, 1) = u8(0);
    part<u8>(word8C, 0) = u8(0);
    part<u8>(word8C, 3) = u8(0);
    enter(c, entry - 0xA0, game::exe::fn::render::clearFlags, game::exe::fn::menu::GuiLayer_AcquireCameraStore + 0x51C);  // Camera_SetClearFlags
    eax = word8C;
    ecx = memory<u32>(esi + 0xF0);
    ecx = memory<u32>(ecx + 0x18);
    wordA0 = eax;
    enter(c, entry - 0xA0, game::exe::fn::render::clearColour, game::exe::fn::menu::GuiLayer_AcquireCameraStore + 0x52F);  // Camera_SetClearColorWord
    eax = memory<u32>(esi + 0x118);
    { const u32 left = memory<u32>(esi + 0xFC), right = eax, result = u32(left - right); zero = result == 0; }
    edi = word9C;
    ebp = word98;
    if (zero) goto atAC5EF2;
    word98 = esi;
    memory<u32>(esi + 0xFC) = eax;
    enter(c, entry - 0x98, game::exe::fn::gui::managerOf, game::exe::fn::menu::GuiLayer_AcquireCameraStore + 0x54B);  // GuiManager_GetOrCreate
    ecx = eax;
    enter(c, entry - 0x98, game::exe::fn::hud::BSP_GuiManager_RegisterPageByPriority, game::exe::fn::menu::GuiLayer_AcquireCameraStore + 0x552);  // GuiManager_RegisterPageByPriority
atAC5EF2:
    if (memory<u8>(esi + 0x74) != 0) goto atAC5F44;
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3800); x0 = {}; x0.u[0] = bits; }
    fpu.push(memory<double>(game::exe::var::rdata::rdata_D7A308));
    word5C = x0.u[0];
    word58 = x0.u[0];
    x0 = {};
    word54 = x0.u[0];
    fpu[0] = fpu.root(fpu[0]);  // sqrt
    part<float>(word88, 0) = float(fpu.pop());
    fpu.push(part<float>(word88, 0));
    eax = truncated(fpu.pop());  // to a whole number
    ecx = memory<u32>(esi + 0x4C);
    edx = entry - 0x5C;
    x0.f[0] = float(s32(eax));
    word98 = edx;
    word50 = x0.u[0];
    enter(c, entry - 0x98, game::exe::fn::other::BSP_Group_SetExplicitLocalSphere, game::exe::fn::menu::GuiLayer_AcquireCameraStore + 0x5A4);  // Group_SetExplicitLocalSphere
atAC5F44:
    ecx = wordC;
    esi = word94;
    ebx = word90;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
}


// AC6FD0
void GuiGroup_ReadProperties(GuiGroup* self, Object_2* object) {
    exe::GuiWidget_ReadPropertiesAndChildren(self, object);
}

// AC6FE0
void GuiWidget_DescribeProperties(GuiGroup* self, Object_10* object) {
    exe::GuiWidget_DescribeProperties(self, object);
}

// AC7930
Object_36* GuiProgbar_WriteQuad(GuiProgbar* self, Object_36* object, Object_37* object2, u32, Object_38* object3) {
    Vec3* p = pointer<Vec3>(object->field_8 + object->field_10);
    p->x = 0.0f;
    p->y = 0.0f;
    p->z = 0.0f;
    const float x_4 = object2->field_4;
    Object_39* object4 = pointer<Object_39>(object->field_28 + object->field_8);
    object4->field_0 = object2->field_0;
    object4->field_4 = x_4;
    Vec3* p2 = pointer<Vec3>(object->field_C + object->field_8 + object->field_10);
    const float x = object3->field_0 * self->field_138;
    p2->y = 0.0f;
    p2->z = 0.0f;
    p2->x = x;
    Object_40* object5 = pointer<Object_40>(object->field_28 + object->field_C + object->field_8);
    const float x_0 = object2->field_0;
    const float x2 = object2->field_8 - x_0;
    const float x_138 = self->field_138;
    object5->field_4 = object2->field_4;
    object5->field_0 = x2 * x_138 + x_0;
    Vec3* p3 = pointer<Vec3>(object->field_C * 3 + object->field_8 + object->field_10);
    const float x3 = object3->field_0 * self->field_138;
    const float x_42 = object3->field_4;
    p3->z = 0.0f;
    const float global_E13004 = g_E13004;
    p3->x = x3;
    p3->y = x_42 * global_E13004;
    const float x_02 = object2->field_0;
    Object_41* object6 = pointer<Object_41>(object->field_C * 3 + object->field_28 + object->field_8);
    const float x4 = (object2->field_8 - x_02) * self->field_138 + x_02;
    object6->field_4 = object2->field_C;
    object6->field_0 = x4;
    Vec3* p4 = pointer<Vec3>(object->field_8 + object->field_C * 2 + object->field_10);
    p4->y = global_E13004 * object3->field_4;
    p4->x = 0.0f;
    p4->z = 0.0f;
    const float x_C = object2->field_C;
    Object_42* object7 = pointer<Object_42>(object->field_28 + object->field_C * 2 + object->field_8);
    object7->field_0 = object2->field_0;
    object7->field_4 = x_C;
    return object;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::GuiSection_ReadProperties), "auto_menu", "GuiSection_ReadProperties", GAME_MEMBER(GuiSection_ReadProperties)},
    {EXE_ROW(fn::hud::BSP_GuiWidget_MeasurePaddedRelativeBounds), "auto_menu", "GuiWidget_MeasurePaddedRelativeBounds", GAME_REGISTERS(GuiWidget_MeasurePaddedRelativeBounds)},
    {EXE_ROW(fn::menu::GuiLine_ReadProperties), "auto_menu", "GuiLine_ReadProperties", GAME_MEMBER(GuiLine_ReadProperties)},
    {EXE_ROW(fn::menu::findFont), "auto_menu", "FontRegistry_FindByName", GAME_MEMBER(FontRegistry_FindByName)},
    {EXE_ROW(fn::hud::BSP_FontRegistry_ReloadPaths), "auto_menu", "FontRegistry_ReloadPaths", GAME_MEMBER(FontRegistry_ReloadPaths)},
    {EXE_ROW(fn::menu::FontRegistry_Construct), "auto_menu", "FontRegistry_Construct", GAME_MEMBER(FontRegistry_Construct)},
    {EXE_ROW(fn::menu::FontRegistry_Destroy), "auto_menu", "FontRegistry_Destroy", GAME_MEMBER(FontRegistry_Destroy)},
    {EXE_ROW(fn::menu::GuiLayer_AcquireCameraStore), "auto_menu", "GuiLayer_AcquireCameraStore", enter_AC59A0},
    {EXE_ROW(fn::menu::GuiGroup_ReadProperties), "auto_menu", "GuiGroup_ReadProperties", GAME_MEMBER(GuiGroup_ReadProperties)},
    {EXE_ROW(fn::menu::GuiWidget_DescribeProperties), "auto_menu", "GuiWidget_DescribeProperties", GAME_MEMBER(GuiWidget_DescribeProperties)},
    {EXE_ROW(fn::menu::GuiProgbar_WriteQuad), "auto_menu", "GuiProgbar_WriteQuad", GAME_MEMBER(GuiProgbar_WriteQuad)},
};
extern "C" const x32::Fn k3a_00AC06C0 = GAME_REGISTERS(GuiWidget_MeasurePaddedRelativeBounds); extern "C" void k3_00AC06C0(x32::Cpu& c) { k3a_00AC06C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AC3610 = GAME_MEMBER(FontRegistry_ReloadPaths); extern "C" void k3_00AC3610(x32::Cpu& c) { k3a_00AC3610(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
