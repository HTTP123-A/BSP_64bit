// xrenderb18b60e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrenderb18b60e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xrenderb18b60e {
namespace {
// B18B60
Material* Material_CloneConstruct(Material* self, Object_3* object) {
    self->vtable = kTable_LogicalTextureBase;
    self->references = 1;
    self->vtable = kTable_Material;
    self->actualPhysicalTypeIds0109dc30.address = 0;
    part<u16>(self->firstTexture, 36) = 0;
    self->firstTexture[0].address = 0;
    self->firstTexture[1].address = 0;
    self->firstTexture[2].address = 0;
    self->firstTexture[3].address = 0;
    self->firstTexture[4].address = 0;
    self->firstTexture[5].address = 0;
    self->firstTexture[6].address = 0;
    self->firstTexture[7].address = 0;
    self->firstTexture[8].address = 0;
    exe::LightingRecord_Initialize(&self->colour);
    self->shader.address = 0;
    self->parameterCount = 0;
    self->field_10D = 0;
    self->field_10C = 0;
    self->field_8 = object->field_8;
    auto* child_C = object->field_C.get();
    self->actualPhysicalTypeIds0109dc30.address = addressOf(child_C);
    const s32 value_10D = object->field_10D;
    self->field_10D = u8(value_10D);
    if (u8(value_10D) != 0 && child_C) hold(child_C);
    auto* p = &object->field_10;
    for (s32 i = 0; i < s16(object->field_34); ++i) {
        auto* p2 = p[i].get();
        if (u32(i) >= u32(s16(part<u16>(self->firstTexture, 36)))) part<u16>(self->firstTexture, 36) = u16(i + 1);
        auto* firstTexture = self->firstTexture[i].get();
        if (firstTexture != p2) {
            self->firstTexture[i].address = addressOf(p2);
            hold(p2);
            if (firstTexture && call<s32>(imported(kImport_InterlockedDecrement), 0, {&firstTexture->field_4}) == 0) {
                callVirtual(firstTexture, 0);
            }
        }
    }
    self->field_10C = 1;
    std::memcpy(&self->colour, &object->field_38, 68u);
    auto* shader = self->shader.get();
    auto* child_7C = object->field_7C.get();
    if (shader != child_7C) {
        self->shader.address = addressOf(child_7C);
        hold(child_7C);
        if (shader && call<s32>(imported(kImport_InterlockedDecrement), 0, {&shader->field_4}) == 0) callVirtual(shader, 0);
    }
    self->field_104 = object->field_104;
    self->field_108 = object->field_108;
    return self;
}

// B18FB0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_B18FB0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    edx = u32(s32(s16(memory<u16>(ecx + 0x94))));
    eax = arg1;
    if (eax < edx) goto atB18FC9;
    edx = eax + 1;
    memory<u16>(ecx + 0x94) = u16(u16(edx));
atB18FC9:
    word4 = esi;
    word8 = edi;
    edi = arg2;
    esi = ecx + eax * 8 + 0x3C;
    if (esi == edi) goto atB18FFB;
    eax = memory<u32>(edi);
    wordC = 1;
    word10 = eax;
    ecx = esi;
    enter(c, entry - 0x10, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::render::BSP_MaterialEffect_SetTextureName + 0x33);  // NativeString_Resize
    if (memory<u32>(edi) == 0) goto atB18FFB;
    ecx = memory<u32>(esi);
    edx = memory<u32>(edi + 4);
    eax = memory<u32>(esi + 4);
    wordC = ecx;
    word10 = edx;
    word14 = eax;
    enter(c, entry - 0x14, game::exe::fn::other::memcpy, game::exe::fn::render::BSP_MaterialEffect_SetTextureName + 0x48);  // _memcpy
atB18FFB:
    edi = word8;
    esi = word4;
    c.esp = entry + 0xC; return;
}

// B19210
void Material_SetShaderAndClearParameters(Material* self, Object_6* shader) {
    auto* shader2 = self->shader.get();
    if (shader2 != shader) {
        self->shader.address = addressOf(shader);
        hold(shader);
        if (shader2 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&shader2->field_4}) == 0) callVirtual(shader2, 0);
    }
    auto* shader3 = self->shader.get();
    if (shader3) shader3->field_B4 = 1;
    auto* p = &self->parameters;
    for (s32 i = 0; i < self->parameterCount; ++i) {
        auto* p2 = p[i].get();
        if (p2) {
            p2->destroy();
            exe::ReturnNative88BytePoolSlot(game::exe::var::render::parameters, p2);
        }
    }
    self->parameterCount = 0;
}

// B19980
TextureResourceBase* TextureResourceBase_Construct(TextureResourceBase* self) {
    self->field_0 = kTable_LogicalTextureBase;
    self->field_4 = 1;
    self->field_0 = kTable_TextureResourceBase;
    return self;
}

// B19A60
void TextureSourceRegistry_ClearAllChildren(TextureSourceRegistry* self) {
    auto* child_8 = self->field_8.get();
    if (child_8 != advance(child_8, self->field_C * 44)) {
        do {
            callVirtual(child_8->field_28.get(), 10);
            child_8 = advance(child_8, 44);
        } while (child_8 != advance(self->field_8.get(), self->field_C * 44));
    }
}

// B19C70
void TypeInfo_InitializeShaderDataSource(TypeInfo* self) {
    if (g_F8D424 != 0) return;
    g_F8D424 = 1;
    self->name = kText_cShaderDataSource;
    exe::TypeInfo_InitializeRoot(&g_109DB84);
    self->rootId = g_109DB84.id;
    auto* counterSingleton = exe::TypeId_GetCounterSingleton(0);
    const s32 value_4 = counterSingleton->field_4;
    counterSingleton->field_4 = value_4 + 1;
    self->id = value_4;
}

// B1B4D0
s32 load_native_sampler_with_default_options(s32 value, String* string) {
    String string2{};
    string2.length = 0;
    string2.characters.address = 0;
    String* resize{};
    char* characters{};
    if (&string2 == string) {
        resize = &string2;
        characters = nullptr;
    }
    else {
        resize = exe::NativeString_Resize(&string2, string->length, 1);
        characters = string2.characters.get();
        if (string->length != 0) resize = as<String>(std::memcpy(characters, string->characters.get(), u32(string2.length)));
    }
    exe::String_LowercaseAscii(&string2, resize);
    String string3{};
    string3.construct(pointer<char>(kText_Default));
    const s32 cache = exe::load_native_sampler_cache(value + 4, &string2, &string3, 1, 1);
    string3.destroy();
    if (characters) {
        SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(string2.length + 1);
        auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, sizedStoragePool, 1);
    }
    return cache;
}

// B1BF70
// to be polished: plain form, because: jump at the end, arguments unknown
void enter_B1BF70(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4);
    ecx = arg1;
    eax = memory<u32>(ecx);
    edx = memory<u32>(ecx + 8);
    eax = memory<u32>(eax + 0xC);
    arg1 = edx;
    { leaveTo(c, entry, eax); return; }
}

// B1C3A0
void RenderBatchLock_UnwindBase(RenderBatchLock* self) {
    g_109DBBC = 0;
    self->field_0 = kText_A;
}

// B1C3C0
void RenderCommandQueueBase_DestroyBody(RenderCommandQueueBase* self) {
    g_F8D440 = 0;
    self->field_0 = kText_A;
}

// B1C610
void RenderLabelLock_DestroyBase(RenderLabelLock* self) {
    g_F8D43C = 0;
    self->field_0 = kText_A;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::material::copyConstruct), "auto_render", "Material_CloneConstruct", GAME_MEMBER(Material_CloneConstruct)},
    {EXE_ROW(fn::render::BSP_MaterialEffect_SetTextureName), "auto_render", "MaterialEffect_SetTextureName", enter_B18FB0},
    {EXE_ROW(fn::material::setShaderAndClearParameters), "auto_render", "Material_SetShaderAndClearParameters", GAME_MEMBER(Material_SetShaderAndClearParameters)},
    {EXE_ROW(fn::render::TextureResourceBase_Construct), "auto_render", "TextureResourceBase_Construct", GAME_MEMBER(TextureResourceBase_Construct)},
    {EXE_ROW(fn::render::forgetSources), "auto_render", "TextureSourceRegistry_ClearAllChildren", GAME_MEMBER(TextureSourceRegistry_ClearAllChildren)},
    {EXE_ROW(fn::render::BSP_TypeInfo_InitializeShaderDataSource), "auto_render", "TypeInfo_InitializeShaderDataSource", GAME_MEMBER(TypeInfo_InitializeShaderDataSource)},
    {EXE_ROW(fn::other::load_native_sampler_with_default_options_00b1b4d), "auto_render", "load_native_sampler_with_default_options", GAME_MEMBER(load_native_sampler_with_default_options)},
    {s32(game::exe::fn::render::BSP_RenderBatchPreparationJob_Invoke), "auto_render", "RenderBatchPreparationJob_Invoke", enter_B1BF70},
    {EXE_ROW(fn::render::RenderBatchLock_UnwindBase), "auto_render", "RenderBatchLock_UnwindBase", GAME_MEMBER(RenderBatchLock_UnwindBase)},
    {EXE_ROW(fn::render::RenderCommandQueueBase_DestroyBody), "auto_render", "RenderCommandQueueBase_DestroyBody", GAME_MEMBER(RenderCommandQueueBase_DestroyBody)},
    {EXE_ROW(fn::render::RenderLabelLock_DestroyBase), "auto_render", "RenderLabelLock_DestroyBase", GAME_MEMBER(RenderLabelLock_DestroyBase)},
};
extern "C" const x32::Fn k3a_00B18B60 = GAME_MEMBER(Material_CloneConstruct); extern "C" void k3_00B18B60(x32::Cpu& c) { k3a_00B18B60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B18FB0 = enter_B18FB0; extern "C" void k3_00B18FB0(x32::Cpu& c) { k3a_00B18FB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B19210 = GAME_MEMBER(Material_SetShaderAndClearParameters); extern "C" void k3_00B19210(x32::Cpu& c) { k3a_00B19210(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B19C70 = GAME_MEMBER(TypeInfo_InitializeShaderDataSource); extern "C" void k3_00B19C70(x32::Cpu& c) { k3a_00B19C70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B1B4D0 = GAME_MEMBER(load_native_sampler_with_default_options); extern "C" void k3_00B1B4D0(x32::Cpu& c) { k3a_00B1B4D0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
