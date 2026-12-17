// xrenderb585a0f_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb585a0f_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xrenderb585a0f {
namespace {
// B585A0
// to polish: long
void ShaderStateDefinitions_Initialize(ShaderStateDefinitions* self) {
    exe::ShaderStateDefinitionsBase_Construct(self);
    auto* shaderStateDefinitions = as<ShaderStateDefinitions>(&self->field_4);
    self->field_0 = kTable_ShaderStateDefinitions;
    shaderStateDefinitions->field_0 = 0;
    shaderStateDefinitions->field_4 = 0;
    shaderStateDefinitions->field_8 = 0;
    self->field_10 = 0;
    self->field_14 = 0;
    self->field_18 = 0;
    auto* shaderStateDefinitions2 = advance(self, 28);
    shaderStateDefinitions2->field_0 = 0;
    shaderStateDefinitions2->field_4 = 0;
    shaderStateDefinitions2->field_8 = 0;
    String string{};
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 6, 1);
    auto* characters = string.characters.get();
    const s32 length2 = string.length;
    if (characters) std::memcpy(characters, pointer<void>(kText_ZWRITE), u32(length2 + 1));
    exe::ShaderStateDefinitions_Register(shaderStateDefinitions, &string, 14, 0);
    if (characters) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 5, 1);
    auto* characters2 = string.characters.get();
    const s32 length3 = string.length;
    if (characters2) std::memcpy(characters2, pointer<void>(kText_ZTEST), u32(length3 + 1));
    exe::ShaderStateDefinitions_Register(shaderStateDefinitions, &string, 7, 0);
    if (characters2) {
        auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters2, length3 + 1, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 5, 1);
    auto* characters3 = string.characters.get();
    const s32 length4 = string.length;
    if (characters3) std::memcpy(characters3, pointer<void>(kText_ZFUNC), u32(length4 + 1));
    exe::ShaderStateDefinitions_Register(shaderStateDefinitions, &string, 23, 0);
    if (characters3) {
        auto* singleton3 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, characters3, length4 + 1, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 10, 1);
    auto* characters4 = string.characters.get();
    const s32 length5 = string.length;
    if (characters4) std::memcpy(characters4, pointer<void>(kText_ALPHABLEND), u32(length5 + 1));
    exe::ShaderStateDefinitions_Register(shaderStateDefinitions, &string, 27, 0);
    if (characters4) {
        auto* singleton4 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton4, singleton4, characters4, length5 + 1, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 9, 1);
    auto* characters5 = string.characters.get();
    const s32 length6 = string.length;
    if (characters5) std::memcpy(characters5, pointer<void>(kText_ALPHATEST), u32(length6 + 1));
    exe::ShaderStateDefinitions_Register(shaderStateDefinitions, &string, 15, 0);
    if (characters5) {
        auto* singleton5 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton5, singleton5, characters5, length6 + 1, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 9, 1);
    auto* characters6 = string.characters.get();
    const s32 length7 = string.length;
    if (characters6) std::memcpy(characters6, pointer<void>(kText_ALPHAFUNC), u32(length7 + 1));
    exe::ShaderStateDefinitions_Register(shaderStateDefinitions, &string, 25, 0);
    if (characters6) {
        auto* singleton6 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton6, singleton6, characters6, length7 + 1, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 8, 1);
    auto* characters7 = string.characters.get();
    const s32 length8 = string.length;
    if (characters7) std::memcpy(characters7, pointer<void>(kText_ALPHAREF), u32(length8 + 1));
    exe::ShaderStateDefinitions_Register(shaderStateDefinitions, &string, 24, 0);
    if (characters7) {
        auto* singleton7 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton7, singleton7, characters7, length8 + 1, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 8, 1);
    auto* characters8 = string.characters.get();
    const s32 length9 = string.length;
    if (characters8) std::memcpy(characters8, pointer<void>(kText_CULLMODE), u32(length9 + 1));
    exe::ShaderStateDefinitions_Register(shaderStateDefinitions, &string, 22, 0);
    if (characters8) {
        auto* singleton8 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton8, singleton8, characters8, length9 + 1, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 7, 1);
    auto* characters9 = string.characters.get();
    const s32 length10 = string.length;
    if (characters9) std::memcpy(characters9, pointer<void>(kText_BLENDOP), u32(length10 + 1));
    exe::ShaderStateDefinitions_Register(shaderStateDefinitions, &string, 171, 0);
    if (characters9) {
        auto* singleton9 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton9, singleton9, characters9, length10 + 1, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 8, 1);
    auto* characters10 = string.characters.get();
    const s32 length11 = string.length;
    if (characters10) std::memcpy(characters10, pointer<void>(kText_SRCBLEND), u32(length11 + 1));
    exe::ShaderStateDefinitions_Register(shaderStateDefinitions, &string, 19, 0);
    if (characters10) {
        auto* singleton10 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton10, singleton10, characters10, length11 + 1, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 9, 1);
    auto* characters11 = string.characters.get();
    const s32 length12 = string.length;
    if (characters11) std::memcpy(characters11, pointer<void>(kText_DESTBLEND), u32(length12 + 1));
    exe::ShaderStateDefinitions_Register(shaderStateDefinitions, &string, 20, 0);
    if (characters11) {
        auto* singleton11 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton11, singleton11, characters11, length12 + 1, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 16, 1);
    auto* characters12 = string.characters.get();
    const s32 length13 = string.length;
    if (characters12) std::memcpy(characters12, pointer<void>(kText_COLORWRITEENABLE), u32(length13 + 1));
    exe::ShaderStateDefinitions_Register(shaderStateDefinitions, &string, 168, 0);
    if (characters12) {
        auto* singleton12 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton12, singleton12, characters12, length13 + 1, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 17, 1);
    auto* characters13 = string.characters.get();
    const s32 length14 = string.length;
    if (characters13) std::memcpy(characters13, pointer<void>(kText_COLORWRITEENABLE1), u32(length14 + 1));
    exe::ShaderStateDefinitions_Register(shaderStateDefinitions, &string, 190, 0);
    if (characters13) {
        auto* singleton13 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton13, singleton13, characters13, length14 + 1, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 17, 1);
    auto* characters14 = string.characters.get();
    const s32 length15 = string.length;
    if (characters14) std::memcpy(characters14, pointer<void>(kText_COLORWRITEENABLE2), u32(length15 + 1));
    exe::ShaderStateDefinitions_Register(shaderStateDefinitions, &string, 191, 0);
    if (characters14) {
        auto* singleton14 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton14, singleton14, characters14, length15 + 1, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 17, 1);
    auto* characters15 = string.characters.get();
    const s32 length16 = string.length;
    if (characters15) std::memcpy(characters15, pointer<void>(kText_COLORWRITEENABLE3), u32(length16 + 1));
    exe::ShaderStateDefinitions_Register(shaderStateDefinitions, &string, 192, 0);
    if (characters15) {
        auto* singleton15 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton15, singleton15, characters15, length16 + 1, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 20, 1);
    auto* characters16 = string.characters.get();
    const s32 length17 = string.length;
    if (characters16) std::memcpy(characters16, pointer<void>(kText_MULTISAMPLEANTIALIAS), u32(length17 + 1));
    exe::ShaderStateDefinitions_Register(shaderStateDefinitions, &string, 161, 0);
    if (characters16) {
        auto* singleton16 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton16, singleton16, characters16, length17 + 1, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 12, 1);
    auto* characters17 = string.characters.get();
    const s32 length18 = string.length;
    if (characters17) std::memcpy(characters17, pointer<void>(kText_BLENDOPALPHA), u32(length18 + 1));
    exe::ShaderStateDefinitions_Register(shaderStateDefinitions, &string, 209, 0);
    if (characters17) {
        auto* singleton17 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton17, singleton17, characters17, length18 + 1, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 24, 1);
    auto* characters18 = string.characters.get();
    const s32 length19 = string.length;
    if (characters18) std::memcpy(characters18, pointer<void>(kText_SEPARATEALPHABLENDENABLE), u32(length19 + 1));
    exe::ShaderStateDefinitions_Register(shaderStateDefinitions, &string, 206, 0);
    if (characters18) {
        auto* singleton18 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton18, singleton18, characters18, length19 + 1, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 13, 1);
    auto* characters19 = string.characters.get();
    const s32 length20 = string.length;
    if (characters19) std::memcpy(characters19, pointer<void>(kText_SRCBLENDALPHA), u32(length20 + 1));
    exe::ShaderStateDefinitions_Register(shaderStateDefinitions, &string, 207, 0);
    if (characters19) {
        auto* singleton19 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton19, singleton19, characters19, length20 + 1, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 14, 1);
    auto* characters20 = string.characters.get();
    const s32 length21 = string.length;
    if (characters20) std::memcpy(characters20, pointer<void>(kText_DESTBLENDALPHA), u32(length21 + 1));
    exe::ShaderStateDefinitions_Register(shaderStateDefinitions, &string, 208, 0);
    if (characters20) {
        auto* singleton20 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton20, singleton20, characters20, length21 + 1, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 13, 1);
    auto* characters21 = string.characters.get();
    const s32 length22 = string.length;
    if (characters21) std::memcpy(characters21, pointer<void>(kText_STENCILENABLE), u32(length22 + 1));
    exe::ShaderStateDefinitions_Register(shaderStateDefinitions, &string, 52, 0);
    if (characters21) {
        auto* singleton21 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton21, singleton21, characters21, length22 + 1, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 10, 1);
    auto* characters22 = string.characters.get();
    const s32 length23 = string.length;
    if (characters22) std::memcpy(characters22, pointer<void>(kText_STENCILREF), u32(length23 + 1));
    exe::ShaderStateDefinitions_Register(shaderStateDefinitions, &string, 57, 0);
    if (characters22) {
        auto* singleton22 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton22, singleton22, characters22, length23 + 1, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 11, 1);
    auto* characters23 = string.characters.get();
    const s32 length24 = string.length;
    if (characters23) std::memcpy(characters23, pointer<void>(kText_STENCILMASK), u32(length24 + 1));
    exe::ShaderStateDefinitions_Register(shaderStateDefinitions, &string, 58, 0);
    if (characters23) {
        auto* singleton23 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton23, singleton23, characters23, length24 + 1, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 16, 1);
    auto* characters24 = string.characters.get();
    const s32 length25 = string.length;
    if (characters24) std::memcpy(characters24, pointer<void>(kText_STENCILWRITEMASK), u32(length25 + 1));
    exe::ShaderStateDefinitions_Register(shaderStateDefinitions, &string, 59, 0);
    if (characters24) {
        auto* singleton24 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton24, singleton24, characters24, length25 + 1, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 12, 1);
    auto* characters25 = string.characters.get();
    const s32 length26 = string.length;
    if (characters25) std::memcpy(characters25, pointer<void>(kText_STENCILZFAIL), u32(length26 + 1));
    exe::ShaderStateDefinitions_Register(shaderStateDefinitions, &string, 54, 0);
    if (characters25) {
        auto* singleton25 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton25, singleton25, characters25, length26 + 1, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 11, 1);
    auto* characters26 = string.characters.get();
    const s32 length27 = string.length;
    if (characters26) std::memcpy(characters26, pointer<void>(kText_STENCILFAIL), u32(length27 + 1));
    exe::ShaderStateDefinitions_Register(shaderStateDefinitions, &string, 53, 0);
    if (characters26) {
        auto* singleton26 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton26, singleton26, characters26, length27 + 1, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 11, 1);
    auto* characters27 = string.characters.get();
    const s32 length28 = string.length;
    if (characters27) std::memcpy(characters27, pointer<void>(kText_STENCILPASS), u32(length28 + 1));
    exe::ShaderStateDefinitions_Register(shaderStateDefinitions, &string, 55, 0);
    if (characters27) {
        auto* singleton27 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton27, singleton27, characters27, length28 + 1, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 11, 1);
    auto* characters28 = string.characters.get();
    const s32 length29 = string.length;
    if (characters28) std::memcpy(characters28, pointer<void>(kText_STENCILFUNC), u32(length29 + 1));
    exe::ShaderStateDefinitions_Register(shaderStateDefinitions, &string, 56, 0);
    if (characters28) {
        auto* singleton28 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton28, singleton28, characters28, length29 + 1, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 8, 1);
    auto* characters29 = string.characters.get();
    const s32 length30 = string.length;
    if (characters29) std::memcpy(characters29, pointer<void>(kText_FILLMODE), u32(length30 + 1));
    exe::ShaderStateDefinitions_Register(shaderStateDefinitions, &string, 8, 0);
    if (characters29) {
        auto* singleton29 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton29, singleton29, characters29, length30 + 1, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 9, 1);
    auto* characters30 = string.characters.get();
    const s32 length31 = string.length;
    if (characters30) std::memcpy(characters30, pointer<void>(kText_DEPTHBIAS), u32(length31 + 1));
    exe::ShaderStateDefinitions_Register(shaderStateDefinitions, &string, 195, 1);
    if (characters30) {
        auto* singleton30 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton30, singleton30, characters30, length31 + 1, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 19, 1);
    auto* characters31 = string.characters.get();
    const s32 length32 = string.length;
    if (characters31) std::memcpy(characters31, pointer<void>(kText_SLOPESCALEDEPTHBIAS), u32(length32 + 1));
    exe::ShaderStateDefinitions_Register(shaderStateDefinitions, &string, 175, 1);
    if (characters31) {
        auto* singleton31 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton31, singleton31, characters31, length32 + 1, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 5, 1);
    auto* characters32 = string.characters.get();
    const s32 length33 = string.length;
    if (characters32) std::memcpy(characters32, pointer<void>(kText_ADDRU), u32(length33 + 1));
    auto* shaderStateDefinitions3 = as<ShaderStateDefinitions>(&self->field_10);
    exe::ShaderStateDefinitions_Register(shaderStateDefinitions3, &string, 1, 0);
    if (characters32) {
        auto* singleton32 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton32, singleton32, characters32, length33 + 1, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 5, 1);
    auto* characters33 = string.characters.get();
    const s32 length34 = string.length;
    if (characters33) std::memcpy(characters33, pointer<void>(kText_ADDRV), u32(length34 + 1));
    exe::ShaderStateDefinitions_Register(shaderStateDefinitions3, &string, 2, 0);
    if (characters33) {
        auto* singleton33 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton33, singleton33, characters33, length34 + 1, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 5, 1);
    auto* characters34 = string.characters.get();
    const s32 length35 = string.length;
    if (characters34) std::memcpy(characters34, pointer<void>(kText_ADDRW), u32(length35 + 1));
    exe::ShaderStateDefinitions_Register(shaderStateDefinitions3, &string, 3, 0);
    if (characters34) {
        auto* singleton34 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton34, singleton34, characters34, length35 + 1, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 11, 1);
    auto* characters35 = string.characters.get();
    const s32 length36 = string.length;
    if (characters35) std::memcpy(characters35, pointer<void>(kText_BORDERCOLOR), u32(length36 + 1));
    exe::ShaderStateDefinitions_Register(shaderStateDefinitions3, &string, 4, 0);
    if (characters35) {
        auto* singleton35 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton35, singleton35, characters35, length36 + 1, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 9, 1);
    auto* characters36 = string.characters.get();
    const s32 length37 = string.length;
    if (characters36) std::memcpy(characters36, pointer<void>(kText_MAGFILTER), u32(length37 + 1));
    exe::ShaderStateDefinitions_Register(shaderStateDefinitions3, &string, 5, 0);
    if (characters36) {
        auto* singleton36 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton36, singleton36, characters36, length37 + 1, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 9, 1);
    auto* characters37 = string.characters.get();
    const s32 length38 = string.length;
    if (characters37) std::memcpy(characters37, pointer<void>(kText_MINFILTER), u32(length38 + 1));
    exe::ShaderStateDefinitions_Register(shaderStateDefinitions3, &string, 6, 0);
    if (characters37) {
        auto* singleton37 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton37, singleton37, characters37, length38 + 1, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 9, 1);
    auto* characters38 = string.characters.get();
    const s32 length39 = string.length;
    if (characters38) std::memcpy(characters38, pointer<void>(kText_MIPFILTER), u32(length39 + 1));
    exe::ShaderStateDefinitions_Register(shaderStateDefinitions3, &string, 7, 0);
    if (characters38) {
        auto* singleton38 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton38, singleton38, characters38, length39 + 1, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 13, 1);
    auto* characters39 = string.characters.get();
    const s32 length40 = string.length;
    if (characters39) std::memcpy(characters39, pointer<void>(kText_MIPMAPLODBIAS), u32(length40 + 1));
    exe::ShaderStateDefinitions_Register(shaderStateDefinitions3, &string, 8, 1);
    if (characters39) {
        auto* singleton39 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton39, singleton39, characters39, length40 + 1, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 14, 1);
    auto* characters40 = string.characters.get();
    const s32 length41 = string.length;
    if (characters40) std::memcpy(characters40, pointer<void>(kText_MAXMIPMAPLEVEL), u32(length41 + 1));
    exe::ShaderStateDefinitions_Register(shaderStateDefinitions3, &string, 9, 0);
    if (characters40) {
        auto* singleton40 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton40, singleton40, characters40, length41 + 1, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 13, 1);
    auto* characters41 = string.characters.get();
    const s32 length42 = string.length;
    if (characters41) std::memcpy(characters41, pointer<void>(kText_MAXANISOTROPY), u32(length42 + 1));
    exe::ShaderStateDefinitions_Register(shaderStateDefinitions3, &string, 10, 0);
    if (characters41) {
        auto* singleton41 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton41, singleton41, characters41, length42 + 1, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 11, 1);
    auto* characters42 = string.characters.get();
    const s32 length43 = string.length;
    if (characters42) std::memcpy(characters42, pointer<void>(kText_SRGBTEXTURE), u32(length43 + 1));
    exe::ShaderStateDefinitions_Register(shaderStateDefinitions3, &string, 11, 0);
    if (characters42) {
        auto* singleton42 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton42, singleton42, characters42, length43 + 1, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 12, 1);
    auto* characters43 = string.characters.get();
    const s32 length44 = string.length;
    if (characters43) std::memcpy(characters43, pointer<void>(kText_ELEMENTINDEX), u32(length44 + 1));
    exe::ShaderStateDefinitions_Register(shaderStateDefinitions3, &string, 12, 0);
    if (characters43) {
        auto* singleton43 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton43, singleton43, characters43, length44 + 1, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 10, 1);
    auto* characters44 = string.characters.get();
    const s32 length45 = string.length;
    if (characters44) std::memcpy(characters44, pointer<void>(kText_DMAPOFFSET), u32(length45 + 1));
    exe::ShaderStateDefinitions_Register(shaderStateDefinitions3, &string, 13, 0);
    if (characters44) {
        auto* singleton44 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton44, singleton44, characters44, length45 + 1, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 7, 1);
    auto* characters45 = string.characters.get();
    const s32 length46 = string.length;
    if (characters45) std::memcpy(characters45, pointer<void>(kText_COLOROP), u32(length46 + 1));
    auto* shaderStateDefinitions4 = advance(self, 28);
    exe::ShaderStateDefinitions_Register(shaderStateDefinitions4, &string, 1, 0);
    if (characters45) {
        auto* singleton45 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton45, singleton45, characters45, length46 + 1, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 9, 1);
    auto* characters46 = string.characters.get();
    const s32 length47 = string.length;
    if (characters46) std::memcpy(characters46, pointer<void>(kText_COLORARG1), u32(length47 + 1));
    exe::ShaderStateDefinitions_Register(shaderStateDefinitions4, &string, 2, 0);
    if (characters46) {
        auto* singleton46 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton46, singleton46, characters46, length47 + 1, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 9, 1);
    auto* characters47 = string.characters.get();
    const s32 length48 = string.length;
    if (characters47) std::memcpy(characters47, pointer<void>(kText_COLORARG2), u32(length48 + 1));
    exe::ShaderStateDefinitions_Register(shaderStateDefinitions4, &string, 3, 0);
    if (characters47) {
        auto* singleton47 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton47, singleton47, characters47, length48 + 1, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 7, 1);
    auto* characters48 = string.characters.get();
    const s32 length49 = string.length;
    if (characters48) std::memcpy(characters48, pointer<void>(kText_ALPHAOP), u32(length49 + 1));
    exe::ShaderStateDefinitions_Register(shaderStateDefinitions4, &string, 4, 0);
    if (characters48) {
        auto* singleton48 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton48, singleton48, characters48, length49 + 1, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 9, 1);
    auto* characters49 = string.characters.get();
    const s32 length50 = string.length;
    if (characters49) std::memcpy(characters49, pointer<void>(kText_ALPHAARG1), u32(length50 + 1));
    exe::ShaderStateDefinitions_Register(shaderStateDefinitions4, &string, 5, 0);
    if (characters49) {
        auto* singleton49 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton49, singleton49, characters49, length50 + 1, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 9, 1);
    auto* characters50 = string.characters.get();
    const s32 length51 = string.length;
    if (characters50) std::memcpy(characters50, pointer<void>(kText_ALPHAARG2), u32(length51 + 1));
    exe::ShaderStateDefinitions_Register(shaderStateDefinitions4, &string, 6, 0);
    if (characters50) {
        auto* singleton50 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton50, singleton50, characters50, length51 + 1, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 12, 1);
    auto* characters51 = string.characters.get();
    const s32 length52 = string.length;
    if (characters51) std::memcpy(characters51, pointer<void>(kText_BUMPENVMAT00), u32(length52 + 1));
    exe::ShaderStateDefinitions_Register(shaderStateDefinitions4, &string, 7, 1);
    if (characters51) {
        auto* singleton51 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton51, singleton51, characters51, length52 + 1, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 12, 1);
    auto* characters52 = string.characters.get();
    const s32 length53 = string.length;
    if (characters52) std::memcpy(characters52, pointer<void>(kText_BUMPENVMAT01), u32(length53 + 1));
    exe::ShaderStateDefinitions_Register(shaderStateDefinitions4, &string, 8, 1);
    if (characters52) {
        auto* singleton52 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton52, singleton52, characters52, length53 + 1, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 12, 1);
    auto* characters53 = string.characters.get();
    const s32 length54 = string.length;
    if (characters53) std::memcpy(characters53, pointer<void>(kText_BUMPENVMAT10), u32(length54 + 1));
    exe::ShaderStateDefinitions_Register(shaderStateDefinitions4, &string, 9, 1);
    if (characters53) {
        auto* singleton53 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton53, singleton53, characters53, length54 + 1, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 12, 1);
    auto* characters54 = string.characters.get();
    const s32 length55 = string.length;
    if (characters54) std::memcpy(characters54, pointer<void>(kText_BUMPENVMAT11), u32(length55 + 1));
    exe::ShaderStateDefinitions_Register(shaderStateDefinitions4, &string, 10, 1);
    if (characters54) {
        auto* singleton54 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton54, singleton54, characters54, length55 + 1, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 13, 1);
    auto* characters55 = string.characters.get();
    const s32 length56 = string.length;
    if (characters55) std::memcpy(characters55, pointer<void>(kText_TEXCOORDINDEX), u32(length56 + 1));
    exe::ShaderStateDefinitions_Register(shaderStateDefinitions4, &string, 11, 0);
    if (characters55) {
        auto* singleton55 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton55, singleton55, characters55, length56 + 1, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 13, 1);
    auto* characters56 = string.characters.get();
    const s32 length57 = string.length;
    if (characters56) std::memcpy(characters56, pointer<void>(kText_BUMPENVLSCALE), u32(length57 + 1));
    exe::ShaderStateDefinitions_Register(shaderStateDefinitions4, &string, 22, 1);
    if (characters56) {
        auto* singleton56 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton56, singleton56, characters56, length57 + 1, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 14, 1);
    auto* characters57 = string.characters.get();
    const s32 length58 = string.length;
    if (characters57) std::memcpy(characters57, pointer<void>(kText_BUMPENVLOFFSET), u32(length58 + 1));
    exe::ShaderStateDefinitions_Register(shaderStateDefinitions4, &string, 23, 1);
    if (characters57) {
        auto* singleton57 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton57, singleton57, characters57, length58 + 1, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 21, 1);
    auto* characters58 = string.characters.get();
    const s32 length59 = string.length;
    if (characters58) std::memcpy(characters58, pointer<void>(kText_TEXTURETRANSFORMFLAGS), u32(length59 + 1));
    exe::ShaderStateDefinitions_Register(shaderStateDefinitions4, &string, 24, 0);
    if (characters58) {
        auto* singleton58 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton58, singleton58, characters58, length59 + 1, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 16, 1);
    auto* characters59 = string.characters.get();
    const s32 length60 = string.length;
    if (characters59) std::memcpy(characters59, pointer<void>(kText_D3DTSS_COLORARG0), u32(length60 + 1));
    exe::ShaderStateDefinitions_Register(shaderStateDefinitions4, &string, 26, 0);
    if (characters59) {
        auto* singleton59 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton59, singleton59, characters59, length60 + 1, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 16, 1);
    auto* characters60 = string.characters.get();
    const s32 length61 = string.length;
    if (characters60) std::memcpy(characters60, pointer<void>(kText_D3DTSS_ALPHAARG0), u32(length61 + 1));
    exe::ShaderStateDefinitions_Register(shaderStateDefinitions4, &string, 27, 0);
    if (characters60) {
        auto* singleton60 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton60, singleton60, characters60, length61 + 1, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 16, 1);
    auto* characters61 = string.characters.get();
    const s32 length62 = string.length;
    if (characters61) std::memcpy(characters61, pointer<void>(kText_D3DTSS_RESULTARG), u32(length62 + 1));
    exe::ShaderStateDefinitions_Register(shaderStateDefinitions4, &string, 28, 0);
    if (characters61) {
        auto* singleton61 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton61, singleton61, characters61, length62 + 1, 1);
    }
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 15, 1);
    auto* characters62 = string.characters.get();
    const s32 length63 = string.length;
    if (characters62) std::memcpy(characters62, pointer<void>(kText_D3DTSS_CONSTANT), u32(length63 + 1));
    exe::ShaderStateDefinitions_Register(shaderStateDefinitions4, &string, 32, 0);
    if (characters62) {
        auto* singleton62 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton62, singleton62, characters62, length63 + 1, 1);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_ShaderStateDefinitions_Initialize), "auto_render", "ShaderStateDefinitions_Initialize", GAME_MEMBER(ShaderStateDefinitions_Initialize)},
};
extern "C" const x32::Fn k3a_00B585A0 = GAME_MEMBER(ShaderStateDefinitions_Initialize); extern "C" void k3_00B585A0(x32::Cpu& c) { k3a_00B585A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
