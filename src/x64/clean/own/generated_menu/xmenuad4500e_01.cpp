// xmenuad4500e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenuad4500e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenuad4500e {
namespace {
// AD4500
bool Font_HasGlyph(Font* self, s32 key) {
    s32 local2{};
    local2 = key;
    const s32 glyphMapHead = self->glyphMapHead;
    u32 local[2]{};
    auto* lboundU16 = exe::STL_Tree_LboundU16(self, local, &local2);
    checked::checkIteratorOwner(at<u32>(lboundU16, 0), addressOf(self));
    return lboundU16->field_4 != glyphMapHead;
}

// AD51D0
void FontRegistry_ReplacePath(FontRegistry* self, s32 arg1, s32 arg2) {
    if (exe::NativeString_EqualsInsensitive(&self->field_38, arg1) && exe::NativeString_EqualsInsensitive(&self->field_40, arg2)) {
        return;
    }
    auto* child_0 = self->field_4->field_0.get();
    Object_5 local{};
    local.field_4.address = addressOf(child_0);
    local.fontRegistry_0.address = addressOf(self);
    for (;;) {
        auto* child_4 = self->field_4.get();
        checked::checkIteratorOwner(local.fontRegistry_0.address, addressOf(self));
        if (child_0 == child_4) break;
        checked::checkIteratorNode(local.fontRegistry_0.address, addressOf(child_0));
        const s32 value_10 = child_0->field_10;
        if (value_10 != 0) {
            exe::free(value_10);
            child_0->field_10 = 0;
        }
        exe::function_AD40D0(&local);
        child_0 = local.field_4.get();
    }
    auto* child_42 = self->field_4->field_4.get();
    if (child_42->field_15 == 0) {
        for (;;) {
            exe::function_AD41F0(self, child_42->field_8);
            auto* child_02 = child_42->field_0.get();
            exe::free(child_42);
            if (child_02->field_15 != 0) break;
            child_42 = child_02;
        }
    }
    auto* child_43 = self->field_4.get();
    const s32 global_CE2220 = g_CE2220;
    child_43->field_4.address = addressOf(child_43);
    auto* child_44 = self->field_4.get();
    self->head = 0;
    child_44->field_0.address = addressOf(child_44);
    auto* child_45 = self->field_4.get();
    child_45->field_8.address = addressOf(child_45);
    auto* child_64 = self->field_64.get();
    if (child_64) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_64, 4)}) == 0) callVirtual(child_64, 0);
        self->field_64.address = 0;
    }
    auto* child_68 = self->field_68.get();
    if (child_68) {
        if (call<s32>(u32(global_CE2220), 0, {advance(child_68, 4)}) == 0) callVirtual(child_68, 0);
        self->field_68.address = 0;
    }
    exe::Font_LoadGlyphDataAndTextures(self, arg1, &self->field_20, &self->field_30, &self->field_28, arg2);
}

// AD55C0
FontDescriptor* FontDescriptor_Construct_Provisional(FontDescriptor* self, String* string, float x2, float x3, s32 arg4) {
    auto* buyHeadNode = exe::STL_Tree_BuyHeadNode();
    self->field_4.address = addressOf(buyHeadNode);
    buyHeadNode->field_15 = 1;
    auto* child_4 = self->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = self->field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = self->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    self->field_8 = 0;
    auto* string2 = &self->field_C;
    string2->length = 0;
    string2->characters.address = 0;
    string2->assign(*string);
    self->field_18 = x2;
    self->field_14 = 0;
    self->field_1C = x3;
    self->field_20 = 0;
    self->field_24 = 0;
    self->field_28 = 0;
    self->field_2C = 0;
    self->field_30 = 0;
    self->field_34 = 0;
    self->field_38 = 0;
    self->field_3C = 0;
    self->field_40 = 0;
    self->field_44 = 0;
    self->field_48 = u8(arg4);
    return self;
}

// AEE1E0
void NativePooledText_ReleaseBytes(SizedStoragePool* self, SizedStoragePool* storage) {
    const s32 value = addressOf(&storage->field_1);
    auto* sizedStoragePool = storage;
    for (;;) {
        self = pointer<SizedStoragePool>((addressOf(self) & 0xFFFFFF00u) | sizedStoragePool->config);
        sizedStoragePool = advance(sizedStoragePool, 1);
        if (u8(addressOf(self)) == 0) {
            auto* singleton = exe::SizedStoragePool_GetSingleton(self);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, storage, s32(addressOf(sizedStoragePool)) - value + 1, 1);
            return;
        }
    }
}

// AF55F0
void TextBuffer_Rewind(TextBuffer* self) {
    self->position = 0;
    self->field_18 = 0;
}

// AF5600
Object_13* NativeTextBuffer_Construct(Object_13* self) {
    self->field_C = 0;
    self->field_10 = 0;
    self->field_4 = 0;
    self->field_0 = 0;
    self->field_14 = 0;
    self->field_18 = 0;
    return self;
}

// AF5660
// to polish: 2 places without a name
SizedStoragePool* NativePooledText_Construct(SizedStoragePool* self, SizedStoragePool* sizedStoragePool) {
    if (!sizedStoragePool) {
        at<s32>(self, 0) = addressOf(sizedStoragePool);
        return self;
    }
    const s32 value = addressOf(&sizedStoragePool->field_1);
    auto* sizedStoragePool2 = sizedStoragePool;
    auto* sizedStoragePool3 = self;
    do {
        sizedStoragePool3 = pointer<SizedStoragePool>((addressOf(sizedStoragePool3) & 0xFFFFFF00u) | sizedStoragePool2->config);
        sizedStoragePool2 = advance(sizedStoragePool2, 1);
    } while (u8(addressOf(sizedStoragePool3)) != 0);
    auto* allocateBlock = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(sizedStoragePool3), s32(addressOf(sizedStoragePool2)) - value + 1, 1);
    at<s32>(self, 0) = addressOf(allocateBlock);
    for (;;) {
        SizedStoragePool* config = pointer<SizedStoragePool>(sizedStoragePool->config);
        allocateBlock->config = addressOf(config);
        sizedStoragePool = advance(sizedStoragePool, 1);
        allocateBlock = advance(allocateBlock, 1);
        if (u8(addressOf(config)) == 0) return self;
    }
}

// AF56C0
// to polish: 4 places without a name
Ref<SizedStoragePool>* NativePooledText_Assign(Ref<SizedStoragePool>* self, SizedStoragePool* sizedStoragePool) {
    auto* sizedStoragePool2 = (*self).get();
    if (sizedStoragePool2) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool2);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, sizedStoragePool2, s32(std::strlen(as<char>(sizedStoragePool2))) + 1, 1);
    }
    SizedStoragePool* sizedStoragePool3 = pointer<SizedStoragePool>(at<s32>(sizedStoragePool, 0));
    if (sizedStoragePool3) {
        const s32 value = addressOf(&sizedStoragePool3->field_1);
        SizedStoragePool* config{};
        do {
            config = pointer<SizedStoragePool>(sizedStoragePool3->config);
            sizedStoragePool3 = advance(sizedStoragePool3, 1);
        } while (u8(addressOf(config)) != 0);
        auto* allocateBlock = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(config), s32(addressOf(sizedStoragePool3)) - value + 1, 1);
        (*self).address = addressOf(allocateBlock);
        SizedStoragePool* sizedStoragePool4 = pointer<SizedStoragePool>(at<s32>(sizedStoragePool, 0));
        SizedStoragePool* config2{};
        do {
            config2 = pointer<SizedStoragePool>(sizedStoragePool4->config);
            allocateBlock->config = addressOf(config2);
            sizedStoragePool4 = advance(sizedStoragePool4, 1);
            allocateBlock = advance(allocateBlock, 1);
        } while (u8(addressOf(config2)) != 0);
    }
    return self;
}

// AF5740
bool TextBuffer_ReadNormalizedLine(TextBuffer* self, Ref<SizedStoragePool>* to) {
    auto* text2 = self->text.get();
    if (text2) {
        s32 position = self->position;
        SizedStoragePool sizedStoragePool{};
        if (position < self->size) {
            s32 value{};
            do {
                const s32 position2 = self->position;
                if (text2[position2] == 10) break;
                value = position2 + 1;
                self->position = value;
            } while (value < self->size);
            const s32 position3 = self->position;
            if (position < position3) {
                while (s8(text2[position]) <= 32) {
                    ++position;
                    if (position >= position3) break;
                }
            }
            Object_14* object{};
            if (u32(position) >= u32(position3)) {
                object = nullptr;
            }
            else {
                object = nullptr;
                do {
                    auto* text3 = self->text.get();
                    const s32 value2 = (addressOf(text3) & 0xFFFFFF00u) | text3[position];
                    if (s8(value2) >= 32 && addressOf(object) < 4095u) {       // guard by hand: the line buffer has 4096 places, the exe writes a longer line over the data behind it
                        object->field_F8C2C8 = u8(value2);
                        object = advance(object, 1);
                    }
                    ++position;
                } while (u32(position) < u32(self->position));
            }
            object->field_F8C2C8 = 0;
            ++self->position;
            exe::NativePooledText_Assign(to, exe::NativePooledText_Construct(&sizedStoragePool, &g_F8C2C8));
            SizedStoragePool* sizedStoragePool2 = pointer<SizedStoragePool>(at<s32>(&sizedStoragePool, 0));
            if (!sizedStoragePool2) return true;
            void* p = &sizedStoragePool2->field_1;
            auto* sizedStoragePool3 = sizedStoragePool2;
            for (;;) {
                SizedStoragePool* config = pointer<SizedStoragePool>(sizedStoragePool3->config);
                sizedStoragePool3 = advance(sizedStoragePool3, 1);
                if (u8(addressOf(config)) == 0) {
                    auto* singleton = exe::SizedStoragePool_GetSingleton(config);
                    exe::SizedStoragePool_ReturnBlock(singleton, singleton, sizedStoragePool2, s32(addressOf(sizedStoragePool3) - addressOf(p)) + 1, 1);
                    return true;
                }
            }
        }
    }
    return false;
}

// B40860
void SystemParameters_PublishSlot(SystemParameters* self, Object_16* object) {
    Object_17* object2 = pointer<Object_17>(s32(addressOf(self)) * 16 + game::exe::var::data::data_108FC30);
    object2->field_0 = object->field_0;
    object2->field_4 = object->field_4;
    object2->field_8 = object->field_8;
    object2->field_C = object->field_C;
}

// B64470
Matrix* Matrix_ComposeEulerScaleTranslation(Matrix* self, Vec3* translation, Vec3* euler, Vec3* scale) {
    const float x = float(std::sin(double(euler->z)));
    const float x2 = float(std::sin(double(euler->y)));
    const float x3 = float(std::sin(double(euler->x)));
    const float x4 = float(std::cos(double(euler->y)));
    const float x5 = float(std::cos(double(euler->x)));
    const float x6 = float(std::cos(double(euler->z)));
    self->w0 = 0.0f;
    const float x7 = x5 * x6;
    const float x8 = -x6 * x3;
    const float x9 = x3 * x;
    const float x10 = -x * x5;
    const float x11 = scale->x;
    self->row = (x7 - x2 * x9) * x11;
    self->field_4 = x * x4 * x11;
    self->field_8 = x11 * (x2 * x10 + x8);
    const float y = scale->y;
    self->w1 = 0.0f;
    self->up = (x2 * x8 + x10) * y;
    self->w2 = 0.0f;
    self->one = 1.0f;
    self->field_14 = x6 * x4 * y;
    self->field_18 = y * (x9 - x2 * x7);
    const float z = scale->z;
    self->forward = x3 * x4 * z;
    self->field_24 = x2 * z;
    self->field_28 = z * x5 * x4;
    self->place = translation->x;
    self->field_34 = translation->y;
    self->field_38 = translation->z;
    return self;
}

// B848C0
// to polish: 2 places without a name
void Camera_SaveScreenshotBmp_Provisional(Camera* self, String* string, s32 arg1) {
    struct { String part; u8 rest[4]; } string3_{};
    String& string3 = string3_.part;
    at<s32>(&string3, 8) = addressOf(string);
    auto* size = exe::Viewport_GetSize(exe::Camera_GetViewport(self));
    const s32 value_0 = size->field_0;
    auto* size2 = exe::Viewport_GetSize(exe::Camera_GetViewport(self));
    auto* child_4 = size2->field_4.get();
    auto* object_24 = g_F8D394.get();
    string3.length = addressOf(child_4);
    auto* result = callVirtual<Object_25*>(object_24, 33, {value_0, child_4, 22, 2});
    if (!result) return;
    callVirtual(object_24, 3);
    String string2{};
    String string4{};
    string4.length = addressOf(&string2);
    exe::NativeString_Assign(&string2, s32(game::exe::var::rdata::passName));
    auto* root = self->root.get();
    auto* singleton = exe::RenderCommandQueue_GetSingleton(root);
    exe::RenderCommandQueue_SubmitScene(singleton, root, self, arg1, string2.length, string2.characters);
    callVirtual(object_24, 5);
    struct { Object_20 part; u8 rest[48]; } local_{};
    Object_20& local = local_.part;
    exe::D3D9Surface_ConstructDefault(&local.field_10);
    callVirtual(object_24, 31, {&local.field_10});
    local.field_C.address = string3.length;
    local.field_0 = 0;
    local.field_8 = value_0;
    local.field_4 = 0;
    callVirtual(result, 14, {&local.field_10, &local, &local});
    exe::NativeString_Assign(&string4, kText_bmp);
    callVirtual(result, 13, {exe::NativeString_Concat(at<s32>(&string3, 8), &string3, &string4), 0});
    string3.destroy();
    string4.destroy();
    letGo(result);
    exe::NativeSurfaceOwner_Destroy(&local.field_10);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::font::hasGlyph), "auto_menu", "Font_HasGlyph", GAME_MEMBER(Font_HasGlyph)},
    {EXE_ROW(fn::hud::BSP_FontRegistry_ReplacePath), "auto_menu", "FontRegistry_ReplacePath", GAME_MEMBER(FontRegistry_ReplacePath)},
    {EXE_ROW(fn::script::BSP_FontDescriptor_Construct_Provisional), "auto_menu", "FontDescriptor_Construct_Provisional", GAME_MEMBER(FontDescriptor_Construct_Provisional)},
    {EXE_ROW(fn::menu::NativePooledText_ReleaseBytes), "auto_menu", "NativePooledText_ReleaseBytes", GAME_MEMBER(NativePooledText_ReleaseBytes)},
    {EXE_ROW(fn::scene::toStart), "auto_menu", "TextBuffer_Rewind", GAME_MEMBER(TextBuffer_Rewind)},
    {EXE_ROW(fn::scene::beginFile), "auto_menu", "NativeTextBuffer_Construct", GAME_MEMBER(NativeTextBuffer_Construct)},
    {EXE_ROW(fn::hud::BSP_NativePooledText_Construct), "auto_menu", "NativePooledText_Construct", GAME_MEMBER(NativePooledText_Construct)},
    {EXE_ROW(fn::hud::BSP_NativePooledText_Assign), "auto_menu", "NativePooledText_Assign", GAME_MEMBER(NativePooledText_Assign)},
    {EXE_ROW(fn::scene::nextLine), "auto_menu", "TextBuffer_ReadNormalizedLine", GAME_MEMBER(TextBuffer_ReadNormalizedLine)},
    {EXE_ROW(fn::other::BSP_SystemParameters_PublishSlot), "auto_menu", "SystemParameters_PublishSlot", GAME_REGISTERS(SystemParameters_PublishSlot)},
    {EXE_ROW(fn::matrix::composeEulerScaleTranslation), "auto_menu", "Matrix_ComposeEulerScaleTranslation", GAME_REGISTERS(Matrix_ComposeEulerScaleTranslation)},
    {EXE_ROW(fn::menu::Camera_SaveScreenshotBmp_Provisional), "auto_menu", "Camera_SaveScreenshotBmp_Provisional", GAME_REGISTERS(Camera_SaveScreenshotBmp_Provisional)},
};
extern "C" const x32::Fn k3a_00AD4500 = GAME_MEMBER(Font_HasGlyph); extern "C" void k3_00AD4500(x32::Cpu& c) { k3a_00AD4500(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AD51D0 = GAME_MEMBER(FontRegistry_ReplacePath); extern "C" void k3_00AD51D0(x32::Cpu& c) { k3a_00AD51D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AD55C0 = GAME_MEMBER(FontDescriptor_Construct_Provisional); extern "C" void k3_00AD55C0(x32::Cpu& c) { k3a_00AD55C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AF5660 = GAME_MEMBER(NativePooledText_Construct); extern "C" void k3_00AF5660(x32::Cpu& c) { k3a_00AF5660(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AF56C0 = GAME_MEMBER(NativePooledText_Assign); extern "C" void k3_00AF56C0(x32::Cpu& c) { k3a_00AF56C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B40860 = GAME_REGISTERS(SystemParameters_PublishSlot); extern "C" void k3_00B40860(x32::Cpu& c) { k3a_00B40860(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B64470 = GAME_REGISTERS(Matrix_ComposeEulerScaleTranslation); extern "C" void k3_00B64470(x32::Cpu& c) { k3a_00B64470(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
