// xrender860be0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xrender860be0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xrender860be0e {
namespace {
// 860BE0
void DebugDraw_WireSphereMarker(DebugDraw* self, Object_2* object, float x1, s32 arg2, s32 arg3) {
    const float x = x1 + x1;
    const s32 value_0 = object->field_0;
    DebugDraw debugDraw{};
    debugDraw.field_10 = x;
    const s32 value_4 = object->field_4;
    const float x_0 = self->field_0;
    const s32 value_8 = object->field_8;
    const s32 value_C = object->field_C;
    const s32 value_02 = object->field_0;
    debugDraw.field_0 = x_0 + 0.0f;
    const s32 value_42 = object->field_4;
    const float x_4 = self->field_4;
    const s32 value_82 = object->field_8;
    const s32 value_C2 = object->field_C;
    debugDraw.field_4 = x_4 + debugDraw.field_10;
    const float x_8 = self->field_8;
    debugDraw.field_8 = x_8 + 0.0f;
    debugDraw.field_1C = x;
    debugDraw.field_C = x_0 - 0.0f;
    debugDraw.field_10 = x_4 - debugDraw.field_1C;
    debugDraw.field_14 = x_8 - 0.0f;
    exe::DebugDraw_LineRgbaFloats(&debugDraw.field_C, &debugDraw, value_02, value_42, value_82, value_C2, value_0, value_4, value_8, value_C);
    debugDraw.field_18 = x;
    const float x_02 = self->field_0;
    debugDraw.field_C = x_02 + debugDraw.field_18;
    const float x_42 = self->field_4;
    debugDraw.field_10 = x_42 + 0.0f;
    const s32 value_03 = object->field_0;
    const float x_82 = self->field_8;
    const s32 value_43 = object->field_4;
    const s32 value_83 = object->field_8;
    debugDraw.field_14 = x_82 + 0.0f;
    const s32 value_C3 = object->field_C;
    debugDraw.field_18 = x;
    const s32 value_04 = object->field_0;
    const s32 value_44 = object->field_4;
    debugDraw.field_0 = x_02 - debugDraw.field_18;
    const s32 value_84 = object->field_8;
    const s32 value_C4 = object->field_C;
    debugDraw.field_4 = x_42 - 0.0f;
    debugDraw.field_8 = x_82 - 0.0f;
    exe::DebugDraw_LineRgbaFloats(&debugDraw, &debugDraw.field_C, value_04, value_44, value_84, value_C4, value_03, value_43, value_83, value_C3);
    const s32 value_05 = object->field_0;
    debugDraw.field_20 = x;
    const s32 value_45 = object->field_4;
    const float x_03 = self->field_0;
    const s32 value_85 = object->field_8;
    const s32 value_C5 = object->field_C;
    debugDraw.field_C = x_03 + 0.0f;
    const float x_43 = self->field_4;
    debugDraw.field_10 = x_43 + 0.0f;
    const float x_83 = self->field_8;
    debugDraw.field_14 = x_83 + debugDraw.field_20;
    debugDraw.field_20 = x;
    debugDraw.field_0 = x_03 - 0.0f;
    debugDraw.field_4 = x_43 - 0.0f;
    debugDraw.field_8 = x_83 - debugDraw.field_20;
    const s32 value_86 = object->field_8;
    const s32 value_C6 = object->field_C;
    exe::DebugDraw_LineRgbaFloats(&debugDraw, &debugDraw.field_C, object->field_0, object->field_4, value_86, value_C6, value_05, value_45, value_85, value_C5);
    debugDraw.field_C = 1.0f;
    debugDraw.field_10 = 0.0f;
    debugDraw.field_14 = 0.0f;
    const s32 value = (u8(arg3) != 0 ? 60 : 0) + 4;
    exe::DebugDraw_ArcAroundAxis(self, &debugDraw.field_C, x1, 0, 0x40c90fdb, arg2, value);
    debugDraw.field_C = 0.0f;
    debugDraw.field_10 = 1.0f;
    debugDraw.field_14 = 0.0f;
    exe::DebugDraw_ArcAroundAxis(self, &debugDraw.field_C, x1, 0, 0x40c90fdb, arg2, value);
    debugDraw.field_C = 0.0f;
    debugDraw.field_10 = 0.0f;
    debugDraw.field_14 = 1.0f;
    exe::DebugDraw_ArcAroundAxis(self, &debugDraw.field_C, x1, 0, 0x40c90fdb, arg2, value);
}

// 881600
// to polish: 21 places without a name
void Landscape_BindTerrainMaterialParams(Landscape* self) {
    s32* p = pointer<s32>(self->vptr00 + 12);
    const s32 currentType = exe::GeneratedModel_GetCurrentType();
    if (call<bool>(u32(*p), self, {currentType})) {
        const s32 hasGeometry = exe::GeneratedModel_HasGeometry(self);
        struct { String part; u8 rest[60]; } string_{};
        String& string = string_.part;
        Material* material_20{};
        s32 i{};
        Object_6* element{};
        for (s32 j = 0; j < hasGeometry; ++j) {
            auto* geometry = exe::GeneratedModel_GetGeometry(self, j);
            const s32 count58 = exe::MeshObject_GetCount58(geometry);
            for (i = 0; i < count58; ++i) {
                element = exe::MeshObject_GetElement(geometry, i);
                material_20 = element->material_20.get();
                string.construct(pointer<char>(kText_cStaticShot_Size_OffsetX_OffsetY));
                exe::Material_RegisterFloat3Parameter(material_20, &string, game::exe::var::ocean::shadowLook);
                string.destroy();
                advance(&string, 8)->construct(pointer<char>(kText_cBasic___ShoreH_DirtH_SimpleDist_SimpleF));
                exe::Material_RegisterFloat4ArrayParameter(material_20, advance(&string, 8), game::exe::var::data::data_E18928, 1);
                advance(&string, 8)->destroy();
                advance(&string, 16)->construct(pointer<char>(kText_cSnoise___Div_Max_UV));
                exe::Material_RegisterFloat3Parameter(material_20, advance(&string, 16), game::exe::var::data::data_E18938);
                advance(&string, 16)->destroy();
                advance(&string, 24)->construct(pointer<char>(kText_cHnoise___Div_Max));
                exe::Material_RegisterFloat2Parameter(material_20, advance(&string, 24), game::exe::var::data::data_E18944);
                advance(&string, 24)->destroy();
                advance(&string, 32)->construct(pointer<char>(kText_cGround___slope_UV_maskUV));
                exe::Material_RegisterFloat3Parameter(material_20, advance(&string, 32), game::exe::var::data::data_E1894C);
                advance(&string, 32)->destroy();
                advance(&string, 40)->construct(pointer<char>(kText_cUW___slope_UV));
                exe::Material_RegisterFloat2Parameter(material_20, advance(&string, 40), game::exe::var::data::data_E18958);
                advance(&string, 40)->destroy();
                advance(&string, 48)->construct(pointer<char>(kText_cUWColor0));
                exe::Material_RegisterFloat4Parameter(material_20, advance(&string, 48), game::exe::var::data::data_E18960);
                advance(&string, 48)->destroy();
                advance(&string, 56)->construct(pointer<char>(kText_cUWColor1));
                exe::Material_RegisterFloat4Parameter(material_20, advance(&string, 56), game::exe::var::data::data_E18970);
                advance(&string, 56)->destroy();
            }
        }
    }
    auto* landscape_34 = self->landscape_34.get();
    while (landscape_34) {
        exe::Landscape_BindTerrainMaterialParams(landscape_34);
        landscape_34 = landscape_34->landscape_3C.get();
    }
}

// 8D4750
// to polish: 5 places without a name
void IntPairVector_Reserve(IntPairVector* self, s32 arg1) {
    if (arg1 < 1) arg1 = 1;
    if (self->field_8 >= arg1) return;
    auto* new_ = exe::operator_new(arg1 * 8);
    auto* object = new_;
    for (s32 i = 0; i < self->field_4; ++i) {
        if (object) {
            auto* child_0 = self->field_0.get();
            at<s32>(object, i * 8) = at<s32>(child_0, i * 8);
            at<s32>(object, i * 8 + 4) = at<s32>(child_0, i * 8 + 4);
        }
    }
    exe::free(self->field_0);
    self->field_0.address = addressOf(new_);
    self->field_8 = arg1;
}

// 8D4E60
void RendererResolutionPairs_Destroy(RendererResolutionPairs* self) {
    if (self->field_8 < 0) exe::IntPairVector_Reserve(self, 0);
    while (self->field_4 > 0) --self->field_4;
    self->field_4 = 0;
    exe::free(self->field_0);
}

// 93D250
void Simple3dScene_SubmitRender(Simple3dScene* self) {
    String string{};
    exe::NativeString_Assign(&string, s32(game::exe::var::rdata::passName));
    const s32 global_F8D39C = g_F8D39C;
    auto* singleton = exe::RenderCommandQueue_GetSingleton(0);
    const s32 result = exe::function_B0D0D0(global_F8D39C);
    exe::RenderCommandQueue_SubmitScene(singleton, self->field_4, self->field_8, result, string.length, string.characters);
}

// 9574D0
// to polish: block left with break
void Flag_SelectNationTexture(Flag* self, s32 arg1) {
    String* string{};
    do {
        string = pointer<String>(arg1 + 8);
        s32 length2{};
        s32 value{};
        char* characters{};
        if (self->field_58 == 6) {
            exe::NativeString_Resize(string, 13, 0);
            characters = string->characters.get();
            if (!characters) break;
            length2 = string->length;
            value = kText_australia_tga;
        }
        else {
            exe::NativeString_Resize(string, 11, 0);
            characters = string->characters.get();
            if (!characters) break;
            length2 = string->length;
            value = kText_Zaszlok_tga;
        }
        std::memcpy(characters, pointer<void>(value), u32(length2));
    } while (false);
    const s32 value2 = self->field_58 - 1;
    switch (value2) {
    case 0: {
        exe::NativeString_AssignCString(string, kText_japanflag_tga);
        return;
    }
    case 1: {
        exe::NativeString_AssignCString(string, kText_usaflag_tga);
        return;
    }
    case 2: {
        exe::NativeString_AssignCString(string, kText_englishflag_tga);
        return;
    }
    case 4: {
        exe::NativeString_AssignCString(string, kText_dutchflag_tga);
        return;
    }
    case 5: {
        exe::NativeString_AssignCString(string, kText_australianflag_tga);
        return;
    }
    default: {
        exe::NativeString_Resize(string, 18, 0);
        auto* characters2 = string->characters.get();
        if (characters2) std::memcpy(characters2, pointer<void>(kText_newzealandflag_tga), u32(string->length));
        return;
    }
    }
}

// 96EAD0
void SurrenderSubscription_Save(SurrenderSubscription* self, ArchiveWriter* archiveWriter) {
    Object_17 local{};
    local.field_0 = 0;
    auto* characters = self->values.characters.get();
    if (!characters) characters = pointer<char>(game::exe::var::data::data_F8A0C8);
    local.field_4.address = addressOf(characters);
    callVirtual(archiveWriter, 3, {0, kText_callback, local.field_0, local.field_4});
    exe::ArchiveWriter_SaveIntSet(archiveWriter, &self->party, 0, kText_party);
}

// 9727B0
void SurrenderSubscription_Load(SurrenderSubscription* self, ArchiveReader* archiveReader) {
    callVirtual(archiveReader, 4, {0, kText_callback, 0, &self->values});
    exe::ArchiveReader_LoadIntSet(archiveReader, &self->party, 0, kText_party);
}

// 97A8B0
SurrenderSubscription* SurrenderSubscription_Construct(SurrenderSubscription* self) {
    self->values.length = 0;
    self->values.characters.address = 0;
    auto* object = &self->field_10;
    self->vtable = kTable_SurrenderSubscription;
    self->party = kTable_KillSubscription;
    auto* result = exe::function_96BA50();
    object->field_4.address = addressOf(result);
    result->field_11 = 1;
    auto* child_4 = object->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = object->field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    object->field_8 = 0;
    return self;
}

// 97A930
void SurrenderSubscription_Destruct(SurrenderSubscription* self) {
    auto* child_4 = self->field_10.field_4.get();
    auto* object = &self->field_10;
    u32 local[2]{};
    exe::function_971910(object, local, object, child_4->field_0, object, child_4);
    exe::free_BF65AC(object->field_4);
    object->field_4.address = 0;
    object->field_8 = 0;
    self->vtable = kTable_KillSubscription_;
    self->values.destroy();
}

// 98D9C0
void function_98D9C0(Object_20* self) {
    u32 local{};
    exe::function_BF5993(&local, 0);
    const s32 value_4 = self->field_4;
    if (u32(value_4) < 0xFFFFFFFFu) self->field_4 = value_4 + 1;
    exe::function_BF59B4(&local);
}

// 98DAF0
void function_98DAF0(Ref<Object_21>* self) {
    auto* object = (*self).get();
    if (object) {
        u32 local{};
        exe::function_BF5993(&local, 0);
        const s32 value_4 = object->field_4;
        if (value_4 != 0 && u32(value_4) < 0xFFFFFFFFu) object->field_4 = value_4 - 1;
        Object_22* object2 = pointer<Object_22>(~(object->field_4 != 0 ? -1 : 0) & addressOf(object));
        exe::function_BF59B4(&local);
        if (object2) callVirtual(object2, 0, {1});
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_DebugDraw_WireSphereMarker), "auto_render", "DebugDraw_WireSphereMarker", GAME_REGISTERS(DebugDraw_WireSphereMarker)},
    {EXE_ROW(fn::render::BSP_Landscape_BindTerrainMaterialParams), "auto_render", "Landscape_BindTerrainMaterialParams", GAME_MEMBER(Landscape_BindTerrainMaterialParams)},
    {EXE_ROW(fn::other::BSP_IntPairVector_Reserve), "auto_render", "IntPairVector_Reserve", GAME_MEMBER(IntPairVector_Reserve)},
    {EXE_ROW(fn::render::RendererResolutionPairs_Destroy), "auto_render", "RendererResolutionPairs_Destroy", GAME_MEMBER(RendererResolutionPairs_Destroy)},
    {EXE_ROW(fn::render::BSP_Simple3dScene_SubmitRender), "auto_render", "Simple3dScene_SubmitRender", GAME_MEMBER(Simple3dScene_SubmitRender)},
    {EXE_ROW(fn::render::Flag_SelectNationTexture), "auto_render", "Flag_SelectNationTexture", GAME_MEMBER(Flag_SelectNationTexture)},
    {EXE_ROW(fn::render::SurrenderSubscription_Save), "auto_render", "SurrenderSubscription_Save", GAME_MEMBER(SurrenderSubscription_Save)},
    {EXE_ROW(fn::render::SurrenderSubscription_Load), "auto_render", "SurrenderSubscription_Load", GAME_MEMBER(SurrenderSubscription_Load)},
    {EXE_ROW(fn::render::SurrenderSubscription_Construct), "auto_render", "SurrenderSubscription_Construct", GAME_MEMBER(SurrenderSubscription_Construct)},
    {EXE_ROW(fn::render::SurrenderSubscription_Destruct), "auto_render", "SurrenderSubscription_Destruct", GAME_MEMBER(SurrenderSubscription_Destruct)},
    {EXE_ROW(fn::render::fn_98D9C0), "auto_render", "function_98D9C0", GAME_MEMBER(function_98D9C0)},
    {EXE_ROW(fn::render::fn_98DAF0), "auto_render", "function_98DAF0", GAME_MEMBER(function_98DAF0)},
};
extern "C" const x32::Fn k3a_00860BE0 = GAME_REGISTERS(DebugDraw_WireSphereMarker); extern "C" void k3_00860BE0(x32::Cpu& c) { k3a_00860BE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00881600 = GAME_MEMBER(Landscape_BindTerrainMaterialParams); extern "C" void k3_00881600(x32::Cpu& c) { k3a_00881600(c); }   // K3 direct target
extern "C" const x32::Fn k3a_008D4750 = GAME_MEMBER(IntPairVector_Reserve); extern "C" void k3_008D4750(x32::Cpu& c) { k3a_008D4750(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0098D9C0 = GAME_MEMBER(function_98D9C0); extern "C" void k3_0098D9C0(x32::Cpu& c) { k3a_0098D9C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0098DAF0 = GAME_MEMBER(function_98DAF0); extern "C" void k3_0098DAF0(x32::Cpu& c) { k3a_0098DAF0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
