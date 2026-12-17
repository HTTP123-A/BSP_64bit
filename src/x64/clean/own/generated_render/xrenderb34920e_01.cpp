// xrenderb34920e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb34920e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xrenderb34920e {
namespace {
// B34920
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3); moved to tools/_retired/laneF_gen
void enter_B34920(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    word4 = esi;
    word8 = edi;
    edi = arg2;
    esi = 0;
    if (memory<u32>(edi + 0xBC) <= esi) goto atB34965;
    wordC = ebx;
    ebx = arg1;
    goto atB34940;
atB34940:
    eax = memory<u32>(edi + 0xB8);
    ecx = memory<u32>(eax + esi * 8 + 4);
    edx = memory<u32>(eax + esi * 8);
    eax = eax + esi * 8;
    word10 = ecx;
    word14 = edx;
    ecx = ebx;
    enter(c, entry - 0x14, game::exe::fn::render::BSP_MaterialPass_SetRenderState, game::exe::fn::render::BSP_ShaderBuilder_ApplyDescriptorRenderStates + 0x39);  // MaterialPass_SetRenderState
    esi += 1;
    if (esi < memory<u32>(edi + 0xBC)) goto atB34940;
    ebx = wordC;
atB34965:
    edi = word8;
    esi = word4;
    c.esp = entry + 0xC; return;
}

// B34A50
void ShaderInterpolatorWordArray_Resize(ShaderInterpolatorWordArray* self, s32 arg1) {
    if (arg1 > self->field_8) exe::ShaderInterpolatorWordArray_Reserve(self, arg1);
    for (s32 i = self->field_4; i < arg1; ++i) {
        Object_5* object = pointer<Object_5>(self->field_0 + i * 2);
        if (object) {
            object->field_0 = 255;
            object->field_1 = 255;
        }
    }
    while (arg1 < self->field_4) --self->field_4;
    self->field_4 = arg1;
}

// B34AA0
// to polish: 6 places without a name
ShaderBuilder* ShaderBuilder_AppendInterpolatorMapping(ShaderBuilder* self, ShaderBuilder* shaderBuilder, Object_7* object) {
    if (object->field_4 <= 1u) return shaderBuilder;
    s32 value = 4;
    u32 value2 = 1u;
    s32 value_8{};
    s32 value3{};
    ShaderInterpolatorWordArray* shaderInterpolatorWordArray{};
    s32 value4{};
    s32 value_82{};
    u32 value5{};
    ShaderInterpolatorWordArray* shaderInterpolatorWordArray2{};
    s32 value6{};
    for (;;) {
        ShaderBuilder* shaderBuilder2 = pointer<ShaderBuilder>(at<s32>(object->field_0, value));
        if (shaderBuilder2->field_14 == 2) {
            u32 value7 = 0u;
            do {
                shaderBuilder2 = pointer<ShaderBuilder>(at<s32>(object->field_0, value));
                if (shaderBuilder2->field_10 & (1u << s32(value7 & 0x1Fu))) {
                    value_8 = self->field_54.field_8;
                    shaderInterpolatorWordArray = &self->field_54;
                    value6 = (u8(value2) & 0xFFFF00FFu) | u16(u8(value7) * 256);
                    if (shaderInterpolatorWordArray->field_4 == value_8) {
                        value4 = value_8 * 2;
                        if (value4 <= 1) value4 = 1;
                        exe::ShaderInterpolatorWordArray_Reserve(shaderInterpolatorWordArray, value4);
                    }
                    shaderBuilder2 = pointer<ShaderBuilder>(shaderInterpolatorWordArray->field_0 + shaderInterpolatorWordArray->field_4 * 2);
                    if (shaderBuilder2) shaderBuilder2->vtable00 = u16(value6);
                    ++shaderInterpolatorWordArray->field_4;
                }
                ++value7;
            } while (value7 < 4u);
        }
        else if (shaderBuilder2->field_14 == 1) {
            u32 value8 = 0u;
            do {
                shaderBuilder2 = pointer<ShaderBuilder>(at<s32>(object->field_0, value));
                if (shaderBuilder2->field_10 & (1u << s32(value8 & 0x1Fu))) {
                    value_82 = self->field_60.field_8;
                    shaderInterpolatorWordArray2 = &self->field_60;
                    value5 = (u8(value2) & 0xFFFF00FFu) | u16(u8(value8) * 256);
                    if (shaderInterpolatorWordArray2->field_4 == value_82) {
                        value3 = value_82 * 2;
                        if (value3 <= 1) value3 = 1;
                        exe::ShaderInterpolatorWordArray_Reserve(shaderInterpolatorWordArray2, value3);
                    }
                    shaderBuilder2 = pointer<ShaderBuilder>(shaderInterpolatorWordArray2->field_0 + shaderInterpolatorWordArray2->field_4 * 2);
                    if (shaderBuilder2) shaderBuilder2->vtable00 = u16(value5);
                    ++shaderInterpolatorWordArray2->field_4;
                }
                ++value8;
            } while (value8 < 4u);
        }
        else if (shaderBuilder2->field_14 == 8) {
            value5 = ((value5 & 0xFF00FFFFu) | u8(value2) * 65536) & 0xFFFFFFu;
            self->field_6C = u16(value5 >> 16);
            shaderBuilder2 = self;
        }
        ++value2;
        value += 4;
        if (value2 >= object->field_4) return shaderBuilder2;
    }
}

// B34C80
void ShaderBinaryCacheRecord_Destroy(ShaderBinaryCacheRecord* self) {
    const s32 value_8 = self->field_8;
    if (value_8 != 0) {
        exe::free(value_8);
        self->field_8 = 0;
    }
    as<String>(self)->destroy();
}

// B34CC0
void PooledStringAt14_ReleaseStorage(PooledStringAt14* self) {
    self->field_14.destroy();
}

// B34E20
ShaderField* ShaderField_ConstructNamed(ShaderField* self, String* string, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    self->name = 0;
    self->field_4 = 0;
    as<String>(self)->assign(*string);
    self->scalarType = arg2;
    self->componentCount = arg3;
    self->componentMask = arg6;
    self->semantic = arg4;
    self->semanticIndex = arg5;
    return self;
}

// B34E90
String* ShaderField_ConstructComponentSwizzle(ShaderField* self, String* string) {
    string->length = 0;
    string->characters.address = 0;
    const s32 value = self->componentCount - 1;
    s32 value2{};
    switch (value) {
    case 0: {
        value2 = game::exe::var::rdata::rdata_CEB488;
        break;
    }
    case 1: {
        value2 = kText_xy;
        break;
    }
    case 2: {
        value2 = kText_xyz;
        break;
    }
    case 3: {
        value2 = kText_xyzw;
        break;
    }
    default: {
        return string;
    }
    }
    exe::NativeString_AssignCString(string, value2);
    return string;
}

// B34F20
void ShaderSource_AppendCStringLine(ShaderSource* self, s32 arg1) {
    String string{};
    exe::NativeString_Assign(&string, arg1);
    const s32 length2 = string.length;
    auto* characters = string.characters.get();
    if (length2 != 0) {
        const s32 value_0 = self->field_0;
        exe::NativeString_Resize(self, length2 + value_0, 1);
        std::memcpy(pointer<void>(self->field_4 + value_0), characters, u32(length2));
    }
    if (characters) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 1, 1);
    auto* characters2 = string.characters.get();
    const s32 length3 = string.length;
    if (characters2) std::memcpy(characters2, pointer<void>(game::exe::var::rdata::rdata_CE4390), u32(length3 + 1));
    if (length3 != 0) {
        const s32 value_02 = self->field_0;
        exe::NativeString_Resize(self, length3 + value_02, 1);
        std::memcpy(pointer<void>(self->field_4 + value_02), characters2, u32(length3));
    }
    if (characters2) {
        auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters2, length3 + 1, 1);
    }
}

// B35030
void ShaderSource_AppendStringLine(ShaderSource* self, Object_15* object) {
    const s32 value_0 = object->field_0;
    if (value_0 != 0) {
        const s32 value_02 = self->field_0;
        exe::NativeString_Resize(self, value_0 + value_02, 1);
        std::memcpy(pointer<void>(self->field_4 + value_02), pointer<void>(object->field_4), u32(value_0));
    }
    String string{};
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 1, 1);
    auto* characters = string.characters.get();
    const s32 length2 = string.length;
    if (characters) std::memcpy(characters, pointer<void>(game::exe::var::rdata::rdata_CE4390), u32(length2 + 1));
    if (length2 != 0) {
        const s32 value_03 = self->field_0;
        exe::NativeString_Resize(self, value_03 + length2, 1);
        std::memcpy(pointer<void>(self->field_4 + value_03), characters, u32(length2));
    }
    if (characters) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
    }
}

// B352B0
// to polish: 2 places without a name
void ShaderBinaryCache_Destroy(ShaderBinaryCache* self) {
    if (g_108D6F1 == 0) {
        if (g_108D6F0 != 0) {
            callVirtual(self->field_8.get(), 7, {0, 0, 0});
            callVirtual(self->field_8.get(), 21, {self->field_4, 0});
        }
        auto* child_C = self->field_C.get();
        if (child_C) {
            exe::destroyArray(child_C, 16, at<s32>(child_C, -4), kFunction_ShaderBinaryCacheRecord_Destroy);
            exe::free(advance(child_C, -4));
            self->field_C.address = 0;
        }
        auto* child_8 = self->field_8.get();
        if (child_8) {
            letGo(child_8);
            self->field_8.address = 0;
        }
    }
}

// B35340
// to polish: 6 places without a name
void ShaderBinaryCache_LoadRecords(ShaderBinaryCache* self) {
    if (g_108D6F1 == 0) {
        self->field_0 = 0;
        const u32 result = callVirtual<u32>(self->field_8.get(), 14, {0});
        self->field_4 = result;
        const u32 value = (highProductUnsigned(result, 16u) != 0u ? -1 : 0) | result * 16;
        const u32 value2 = value + 4;
        auto* new_ = exe::operator_new((value2 < value ? -1 : 0) | value2);
        Object_17* object{};
        if (!new_) {
            object = nullptr;
        }
        else {
            object = as<Object_17>(new_ + 1);
            *new_ = result;
            exe::function_BF7CD1(object, 16, result, kFunction_ShaderBinaryCacheRecord_InitializePrefix, kFunction_ShaderBinaryCacheRecord_Destroy);
        }
        self->field_C.address = addressOf(object);
        const s32 value3 = 0;
        String string{};
        for (u32 i = 0u; i < self->field_4; ++i) {
            auto* result2 = callVirtual<String*>(self->field_8.get(), 24, {&string, 0});
            auto* string2 = as<String>(self->field_C.get() + i);
            string2->assign(*result2);
            string.destroy();
            const s32 result3 = callVirtual<s32>(self->field_8.get(), 14, {0});
            at<s32>(self->field_C, s32(i) * 16 + 12) = result3;
            const s32 new_2 = addressOf(exe::operator_new(at<s32>(self->field_C, s32(i) * 16 + 12)));
            at<s32>(self->field_C, s32(i) * 16 + 8) = new_2;
            auto* child_C = self->field_C.get();
            const s32 value4 = at<s32>(child_C, s32(i) * 16 + 8);
            callVirtual(self->field_8.get(), 9, {value4, at<s32>(child_C, s32(i) * 16 + 12), 0});
        }
    }
}

// B354D0
ShaderBuilder* ShaderBuilder_ConstructNativeStorage(ShaderBuilder* self) {
    at<s32>(self, 0) = kTable_ShaderBuilder;
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_10 = 0u;
    self->field_14 = 0;
    self->field_18 = 0;
    self->field_1C = 0;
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
    self->field_48 = 0;
    self->field_4C = 0;
    self->field_50 = 0;
    self->field_54.field_0 = 0;
    self->field_54.field_4 = 0;
    self->field_54.field_8 = 0;
    self->field_60.field_0 = 0;
    self->field_60.field_4 = 0;
    self->field_60.field_8 = 0;
    part<u8>(self->field_6C, 0) = 255;
    part<u8>(self->field_6C, 1) = 255;
    self->field_9C = 0;
    self->field_A0 = 0;
    return self;
}

// ---- functions whose arguments come in registers
void enter_B34AA0(Cpu& c) { enterPrivate(c, 1, [&] { return ShaderBuilder_AppendInterpolatorMapping(incoming<ShaderBuilder*>(c.ecx), incoming<ShaderBuilder*>(c.eax), incomingArgument<Object_7*>(c, 0)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_ShaderBuilder_ApplyDescriptorRenderStates), "auto_render", "ShaderBuilder_ApplyDescriptorRenderStates", enter_B34920},
    {EXE_ROW(fn::render::ShaderInterpolatorWordArray_Resize), "auto_render", "ShaderInterpolatorWordArray_Resize", GAME_MEMBER(ShaderInterpolatorWordArray_Resize)},
    {s32(game::exe::fn::render::BSP_ShaderBuilder_AppendInterpolatorMapping), "auto_render", "ShaderBuilder_AppendInterpolatorMapping", enter_B34AA0},
    {EXE_ROW(fn::render::BSP_ShaderBinaryCacheRecord_Destroy), "auto_render", "ShaderBinaryCacheRecord_Destroy", GAME_MEMBER(ShaderBinaryCacheRecord_Destroy)},
    {EXE_ROW(fn::render::PooledStringAt14_ReleaseStorage), "auto_render", "PooledStringAt14_ReleaseStorage", GAME_MEMBER(PooledStringAt14_ReleaseStorage)},
    {EXE_ROW(fn::render::BSP_ShaderField_ConstructNamed), "auto_render", "ShaderField_ConstructNamed", GAME_MEMBER(ShaderField_ConstructNamed)},
    {EXE_ROW(fn::render::BSP_ShaderField_ConstructComponentSwizzle), "auto_render", "ShaderField_ConstructComponentSwizzle", GAME_MEMBER(ShaderField_ConstructComponentSwizzle)},
    {EXE_ROW(fn::render::BSP_ShaderSource_AppendCStringLine), "auto_render", "ShaderSource_AppendCStringLine", GAME_MEMBER(ShaderSource_AppendCStringLine)},
    {EXE_ROW(fn::render::BSP_ShaderSource_AppendStringLine), "auto_render", "ShaderSource_AppendStringLine", GAME_MEMBER(ShaderSource_AppendStringLine)},
    {EXE_ROW(fn::render::BSP_ShaderBinaryCache_Destroy), "auto_render", "ShaderBinaryCache_Destroy", GAME_MEMBER(ShaderBinaryCache_Destroy)},
    {EXE_ROW(fn::render::BSP_ShaderBinaryCache_LoadRecords), "auto_render", "ShaderBinaryCache_LoadRecords", GAME_MEMBER(ShaderBinaryCache_LoadRecords)},
    {EXE_ROW(fn::render::BSP_ShaderBuilder_ConstructNativeStorage), "auto_render", "ShaderBuilder_ConstructNativeStorage", GAME_MEMBER(ShaderBuilder_ConstructNativeStorage)},
};
extern "C" const x32::Fn k3a_00B34920 = enter_B34920; extern "C" void k3_00B34920(x32::Cpu& c) { k3a_00B34920(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B34F20 = GAME_MEMBER(ShaderSource_AppendCStringLine); extern "C" void k3_00B34F20(x32::Cpu& c) { k3a_00B34F20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B34E20 = GAME_MEMBER(ShaderField_ConstructNamed); extern "C" void k3_00B34E20(x32::Cpu& c) { k3a_00B34E20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B34E90 = GAME_MEMBER(ShaderField_ConstructComponentSwizzle); extern "C" void k3_00B34E90(x32::Cpu& c) { k3a_00B34E90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B35030 = GAME_MEMBER(ShaderSource_AppendStringLine); extern "C" void k3_00B35030(x32::Cpu& c) { k3a_00B35030(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B352B0 = GAME_MEMBER(ShaderBinaryCache_Destroy); extern "C" void k3_00B352B0(x32::Cpu& c) { k3a_00B352B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B35340 = GAME_MEMBER(ShaderBinaryCache_LoadRecords); extern "C" void k3_00B35340(x32::Cpu& c) { k3a_00B35340(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B354D0 = GAME_MEMBER(ShaderBuilder_ConstructNativeStorage); extern "C" void k3_00B354D0(x32::Cpu& c) { k3a_00B354D0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00B34AA0 = &::game::xrenderb34920e::enter_B34AA0; extern "C" void k3_00B34AA0(x32::Cpu& c) { k3a_00B34AA0(c); }   // K3 direct target (batch 6: adapter of this module)
