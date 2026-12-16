// xmenuac0280e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenuac0280e_calls.h"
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
        if (child_0 == child_4) return nullptr;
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
            if (stricmp == 0) return child_0->fontRegistry_8.get();
        }
        child_0 = child_0->field_0.get();
    }
}

// AC3610
void FontRegistry_ReloadPaths(FontRegistry* self, s32 arg1, s32 arg2) {
    auto* child_0 = self->field_4.field_4->field_0.get();
    auto* object = &self->field_4;
    for (;;) {
        auto* child_4 = object->field_4.get();
        if (child_0 == child_4) return;
        exe::FontRegistry_ReplacePath(child_0->fontRegistry_8, arg1, arg2);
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
        if (child_0 == child_4) break;
        auto* fontRegistry_8 = child_0->fontRegistry_8.get();
        if (fontRegistry_8) {
            exe::Font_Destroy(fontRegistry_8);
            exe::free(fontRegistry_8);
        }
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
// to polish: long
void GuiLayer_AcquireCameraStore(GuiLayer* self) {
    auto* cameraStore = exe::GuiManager_FindCameraStore(exe::GuiManager_GetOrCreate(self), &self->field_108);
    self->cameraStore.address = addressOf(cameraStore);
    if (self->field_120 != 0 && cameraStore) {
        self->firstPair = 0;
        auto* scene_1C = cameraStore->scene_1C.get();
        self->sceneRoot.address = addressOf(scene_1C);
        hold(scene_1C);
        return;
    }
    self->firstPair = 1;
    auto* allocate2 = as<RefCounted>(allocate(36u));
    Scene* construct{};
    if (!allocate2) {
        construct = nullptr;
    }
    else {
        construct = exe::NativeScene_Construct(allocate2, &self->name);
    }
    self->sceneRoot.address = addressOf(construct);
    auto* allocateStaticRawSlot = exe::CameraPool_AllocateStaticRawSlot();
    struct { String part; u8 rest[8]; } string_{};
    String& string = string_.part;
    struct { String part; u8 rest[8]; } string3_{};
    String& string3 = string3_.part;
    Node* construct2{};
    u32 value{};
    if (!allocateStaticRawSlot) {
        value = 0u;
        construct2 = nullptr;
    }
    else {
        construct2 = exe::Camera_Construct(allocateStaticRawSlot, exe::NativeString_Concat(exe::NativeString_Assign(&string, kText_GuiCam), &string3, &self->name));
        value = 3u;
    }
    if (value & 2) {
        const s32 characters = string3.characters.address;
        value &= 0xFDu;
        if (characters != 0) {
            const s32 value2 = string3.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value2, 1);
        }
    }
    if (value & 1) {
        const s32 characters2 = string.characters.address;
        value &= 0xFEu;
        if (characters2 != 0) {
            const s32 value3 = string.length + 1;
            auto* singleton2 = exe::SizedStoragePool_GetSingleton(characters2);
            exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters2, value3, 1);
        }
    }
    auto* orCreate = exe::GuiManager_GetOrCreate(0);
    self->cameraStore.address = addressOf(exe::GuiManager_CreateCameraStore(orCreate, construct2, self->sceneRoot, &self->field_108));
    auto* allocate3 = as<SceneResource>(allocate(60u));
    String string2{};
    Object_27* construct3{};
    if (!allocate3) {
        construct3 = nullptr;
    }
    else {
        exe::NativeString_Assign(&string2, kText_GuiLights);
        value = u8(value | 4);
        construct3 = exe::SceneResource_Construct(allocate3, &string2);
    }
    if (value & 4) {
        const s32 characters3 = string2.characters.address;
        value &= 0xFBu;
        if (characters3 != 0) {
            const s32 value4 = string2.length + 1;
            auto* singleton3 = exe::SizedStoragePool_GetSingleton(characters3);
            exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, characters3, value4, 1);
        }
    }
    exe::Scene_SetSceneResource(self->sceneRoot, construct3);
    s32 result = call<s32>(imported(kImport_InterlockedDecrement), 0, {advance(construct3, 4)});
    if (result == 0) result = callVirtual<s32>(construct3, 0);
    exe::Node_PropagateRootRegistration(construct2, result, self->sceneRoot);
    exe::Camera_SetClearFlags(construct2, 7);
    exe::Camera_SetClearColorWord(construct2, 0);
    auto* allocate4 = as<Viewport>(allocate(52u));
    Object_29* construct4{};
    if (!allocate4) {
        construct4 = nullptr;
    }
    else {
        construct4 = exe::Viewport_Construct(allocate4);
    }
    exe::Camera_SetViewport(construct2, construct4);
    letGo(construct4);
    auto* allocate5 = as<SystemFogOwner>(allocate(148u));
    SystemFogOwner* construct5{};
    if (!allocate5) {
        construct5 = nullptr;
    }
    else {
        construct5 = exe::SystemFogOwner_Construct(allocate5);
    }
    exe::SystemFogOwner_SetScalar68(construct5, 0);
    exe::SystemFogOwner_SetScalar78(construct5, 0);
    exe::Camera_SetSystemFogOwner(construct2, construct5);
    letGo(construct5);
    const s32 allocateStaticSlot = exe::DirectionalLightPool_AllocateStaticSlot();
    string.length = allocateStaticSlot;
    Light* construct6{};
    if (allocateStaticSlot == 0) {
        construct6 = nullptr;
    }
    else {
        exe::NativeString_Assign(&string3, kText_GuiDirectionalLight);
        value = u8(value | 8);
        construct6 = exe::DirectionalLight_Construct(allocateStaticSlot, &string3);
    }
    if (value & 8) string3.destroy();
    Object_19 local2{};
    local2.field_0 = 1.0f;
    local2.field_4 = 0.0f;
    local2.field_8 = 0.0f;
    local2.field_C = 0.0f;
    local2.field_10 = 0.0f;
    local2.field_14 = 1.0f;
    local2.field_18 = 0.0f;
    local2.field_1C = 0.0f;
    local2.field_20 = 0.0f;
    local2.field_24 = 0.0f;
    local2.field_28 = 1.0f;
    local2.field_2C = 0.0f;
    local2.field_30 = 0.0f;
    local2.field_34 = 0.0f;
    local2.field_38 = 0.0f;
    local2.field_3C = 1.0f;
    callVirtual(construct6, 13 /* SetWorldMatrix */, {&local2});
    construct6->field_1E0 = 0.0f;
    construct6->field_1E4 = 0.0f;
    construct6->field_1E8 = 1.0f;
    string.length = bitsOf(0.0f);
    string.characters.address = bitsOf(0.0f);
    at<float>(&string, 8) = 0.0f;
    at<float>(&string, 12) = 1.0f;
    const s32 setBaseDiffuse = exe::Light_SetBaseDiffuse(construct6, &string);
    exe::Node_PropagateRootRegistration(construct6, setBaseDiffuse, self->sceneRoot);
    auto* ambientLight_10 = construct3->ambientLight_10.get();
    string3.length = bitsOf(0.5f);
    string3.characters.address = bitsOf(0.5f);
    at<float>(&string3, 8) = 0.5f;
    at<float>(&string3, 12) = 1.0f;
    exe::AmbientLight_SetAmbient(ambientLight_10, &string3);
    exe::Camera_SetClearFlags(self->cameraStore->camera_18, self->field_108 | 6);
    auto* camera_18 = self->cameraStore->camera_18.get();
    exe::Camera_SetClearColorWord(camera_18, 0);
    const s32 currentPriority = self->currentPriority;
    if (self->priority != currentPriority) {
        self->priority = currentPriority;
        exe::GuiManager_RegisterPageByPriority(exe::GuiManager_GetOrCreate(camera_18), self);
    }
    if (self->field_74 != 0) return;
    Object_18 local{};
    local.field_0 = 0.5f;
    local.field_4 = 0.5f;
    local.field_8 = 0.0f;
    auto* sceneNode = self->sceneNode.get();
    local.field_C = float(s32(std::sqrt(2.0f)));
    exe::Group_SetExplicitLocalSphere(sceneNode, &local);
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
    {EXE_ROW(fn::menu::GuiLayer_AcquireCameraStore), "auto_menu", "GuiLayer_AcquireCameraStore", GAME_MEMBER(GuiLayer_AcquireCameraStore)},
    {EXE_ROW(fn::menu::GuiGroup_ReadProperties), "auto_menu", "GuiGroup_ReadProperties", GAME_MEMBER(GuiGroup_ReadProperties)},
    {EXE_ROW(fn::menu::GuiWidget_DescribeProperties), "auto_menu", "GuiWidget_DescribeProperties", GAME_MEMBER(GuiWidget_DescribeProperties)},
    {EXE_ROW(fn::menu::GuiProgbar_WriteQuad), "auto_menu", "GuiProgbar_WriteQuad", GAME_MEMBER(GuiProgbar_WriteQuad)},
};
extern "C" const x32::Fn k3a_00AC06C0 = GAME_REGISTERS(GuiWidget_MeasurePaddedRelativeBounds); extern "C" void k3_00AC06C0(x32::Cpu& c) { k3a_00AC06C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AC3610 = GAME_MEMBER(FontRegistry_ReloadPaths); extern "C" void k3_00AC3610(x32::Cpu& c) { k3a_00AC3610(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
