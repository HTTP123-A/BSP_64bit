// by hand: fix_network, 15.12.2026; the judge: weak
#include "own/scene/map_edge.h"
#include "h93d2d0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h93d2d0 {
namespace {
// 93D2D0
// to polish: 76 places without a name, block left with break, long
void MapScene_SetupOceanMaterials(MapScene* self, GeneratedModel* generatedModel, s32 arg2) {
    auto* vtable = generatedModel->vtable.get();
    struct { String part; u8 rest[124]; } string4_{};
    String& string4 = string4_.part;
    at<s32>(&string4, 76) = addressOf(self);
    const s32 currentType = exe::GeneratedModel_GetCurrentType();
    if (call<bool>(u32(vtable->field_C), generatedModel, {currentType})) {
        const s32 hasGeometry = exe::GeneratedModel_HasGeometry(generatedModel);
        at<s32>(&string4, 116) = hasGeometry;
        at<s32>(&string4, 88) = 0;
        if (hasGeometry > 0) {
            u32 value = 0u;
            String string{};
            String string2{};
            String string3{};
            Object_5* object_5{};
            Effect* shader{};
            char* characters{};
            s32 value2{};
            s32 stricmp{};
            float x{};
            Object_9* name{};
            s32 value3{};
            Object_10* result{};
            Effect* shader2{};
            char* characters2{};
            bool leave{};
            s32 stricmp2{};
            s32 value4{};
            Object_5* object_52{};
            Object_9* name2{};
            Effect* shader3{};
            char* characters3{};
            bool leave2{};
            float x2{};
            Object_7* element{};
            s32 stricmp3{};
            Object_9* name3{};
            s32 value5{};
            Material* material_20{};
            u32 value6{};
            do {
                auto* geometry = exe::GeneratedModel_GetGeometry(generatedModel, at<s32>(&string4, 88));
                at<s32>(&string4, 124) = addressOf(geometry);
                const s32 count58 = exe::MeshObject_GetCount58(geometry);
                at<s32>(&string4, 120) = count58;
                at<s32>(&string4, 48) = 0;
                if (count58 > 0) {
                    s32 value7 = 0;
                    do {
                        element = exe::MeshObject_GetElement(at<s32>(&string4, 124), value7);
                        material_20 = element->material_20.get();
                        string3.construct(pointer<char>(kText_shaderfx_ocean_oceanwavedamp_shfx));
                        characters = string3.characters.get();
                        do {
                            leave = false;
                            do {
                                shader2 = material_20->shader.get();
                                value = u8(value | 1);
                                name2 = exe::Effect_GetName(shader2);
                                if (name2->field_0 == 0) {
                                    stricmp = string3.length != 0 ? -1 : 0;
                                }
                                else {
                                    if (string3.length == 0) break;
                                    stricmp = exe::stricmp(name2->field_4, characters);
                                }
                                if (stricmp == 0) {
                                    characters3 = string.characters.get();
                                    value6 &= 0xFFFFFFu;
                                    leave = true;
                                    break;
                                }
                            } while (false);
                            if (leave) break;
                            string2.construct(pointer<char>(kText_shaderfx_ocean_oceancolor_shfx));
                            characters2 = string2.characters.get();
                            leave2 = false;
                            do {
                                shader3 = material_20->shader.get();
                                value = u8(value | 2);
                                name3 = exe::Effect_GetName(shader3);
                                if (name3->field_0 == 0) {
                                    stricmp2 = string2.length != 0 ? -1 : 0;
                                }
                                else {
                                    if (string2.length == 0) break;
                                    stricmp2 = exe::stricmp(name3->field_4, characters2);
                                }
                                if (stricmp2 == 0) {
                                    characters3 = string.characters.get();
                                    value6 &= 0xFFFFFFu;
                                    leave2 = true;
                                    break;
                                }
                            } while (false);
                            if (leave2) break;
                            string.construct(pointer<char>(kText_shaderfx_ocean_shore_shfx));
                            characters3 = string.characters.get();
                            shader = material_20->shader.get();
                            value = u8(value | 4);
                            name = exe::Effect_GetName(shader);
                            if (name->field_0 == 0) {
                                stricmp3 = string.length != 0 ? -1 : 0;
                            }
                            else {
                                if (string.length == 0) {
                                    value6 = (value6 & 0xFFFFFFu) | 0x1000000u;
                                    break;
                                }
                                stricmp3 = exe::stricmp(name->field_4, characters3);
                            }
                            value6 = stricmp3 == 0 ? value6 & 0xFFFFFFu : (value6 & 0xFFFFFFu) | 0x1000000u;
                        } while (false);
                        if (value & 4) {
                            value &= 0xFBu;
                            if (characters3) {
                                value5 = string.length + 1;
                                exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(0), characters3, value5, 1);
                            }
                        }
                        if (value & 2) {
                            value &= 0xFDu;
                            string2.destroy();
                        }
                        if (value & 1) {
                            value &= 0xFEu;
                            string3.destroy();
                        }
                        if (value6 >> 24 != 0u) {
                            if (u8(arg2) == 0) {
                                advance(&string4, 8)->construct(pointer<char>(kText_cStaticShot_Size_OffsetX_OffsetY));
                                exe::Material_RegisterFloat3Parameter(material_20, advance(&string4, 8), game::exe::var::ocean::shadowLook);
                                advance(&string4, 8)->destroy();
                                advance(&string4, 16)->construct(pointer<char>(kText_cBasic___ShoreH_DirtH_SimpleDist_SimpleF));
                                exe::Material_RegisterFloat4ArrayParameter(material_20, advance(&string4, 16), game::exe::var::data::data_E18928, 1);
                                advance(&string4, 16)->destroy();
                                advance(&string4, 24)->construct(pointer<char>(kText_cSnoise___Div_Max_UV));
                                exe::Material_RegisterFloat3Parameter(material_20, advance(&string4, 24), game::exe::var::data::data_E18938);
                                advance(&string4, 24)->destroy();
                                advance(&string4, 40)->construct(pointer<char>(kText_cHnoise___Div_Max));
                                exe::Material_RegisterFloat2Parameter(material_20, advance(&string4, 40), game::exe::var::data::data_E18944);
                                advance(&string4, 40)->destroy();
                                if (!(g_F89B20 & 2)) {
                                    global<u32>(game::exe::var::data::data_F89B20) |= 2;
                                    g_F89B04 = g_E1894C;
                                    g_F89B0C = g_E18954;
                                }
                                g_F89B0C *= 3.0f;
                                g_F89B08 = 1.0f;
                                advance(&string4, 52)->construct(pointer<char>(kText_cGround___slope_UV_maskUV));
                                exe::Material_RegisterFloat3Parameter(material_20, advance(&string4, 52), game::exe::var::data::data_F89B04);
                                advance(&string4, 52)->destroy();
                                advance(&string4, 68)->construct(pointer<char>(kText_cUW___slope_UV));
                                exe::Material_RegisterFloat2Parameter(material_20, advance(&string4, 68), game::exe::var::data::data_E18958);
                                advance(&string4, 68)->destroy();
                                advance(&string4, 80)->construct(pointer<char>(kText_cUWColor0));
                                exe::Material_RegisterFloat4Parameter(material_20, advance(&string4, 80), game::exe::var::data::data_E18960);
                                advance(&string4, 80)->destroy();
                                advance(&string4, 92)->construct(pointer<char>(kText_cUWColor1));
                                exe::Material_RegisterFloat4Parameter(material_20, advance(&string4, 92), game::exe::var::data::data_E18970);
                                advance(&string4, 92)->destroy();
                                advance(&string4, 108)->construct(pointer<char>(kText_cShadowFade));
                                exe::Material_RegisterFloatParameter(material_20, advance(&string4, 108), at<s32>(&string4, 76) + 24);
                                advance(&string4, 108)->destroy();
                                if (!(g_F89B20 & 4)) global<u32>(game::exe::var::data::data_F89B20) |= 4;
                                object_52 = g_E188A8.get();
                                x2 = ::map::edgeOf(object_52).east - ::map::edgeOf(object_52).west;
                                at<s32>(&string4, 32) = 0;
                                at<s32>(&string4, 36) = 0;
                                g_F89AF4 = x2 + 6e+03f;
                                g_F89AF8 = 6e+03f + ::map::edgeOf(object_52).north - ::map::edgeOf(object_52).south;
                                g_F89AFC = (::map::edgeOf(object_52).west + ::map::edgeOf(object_52).east) * 0.5f;
                                g_F89B00 = 0.5f * (::map::edgeOf(object_52).south + ::map::edgeOf(object_52).north);
                                exe::NativeString_Resize(advance(&string4, 32), 10, 1);
                                value2 = at<s32>(&string4, 36);
                                if (value2 != 0) std::memcpy(pointer<void>(value2), pointer<void>(kText_cOceanSize), u32(at<s32>(&string4, 32) + 1));
                                exe::Material_RegisterFloat4ArrayParameter(material_20, advance(&string4, 32), game::exe::var::data::data_F89AF4, 1);
                                advance(&string4, 32)->destroy();
                            }
                            else {
                                string4.construct(pointer<char>(kText_bterrain_underwater_test_mshd));
                                result = callVirtual<Object_10*>(g_F8D394.get(), 18, {&string4});
                                string4.destroy();
                                exe::Material_SetShaderAndClearParameters(material_20, result);
                                advance(&string4, 100)->construct(pointer<char>(kText_cSmoothMapZoomLevel));
                                exe::Material_RegisterFloatParameter(material_20, advance(&string4, 100), at<s32>(&string4, 76) + 20);
                                advance(&string4, 100)->destroy();
                                if (!(g_F89B20 & 1)) global<u32>(game::exe::var::data::data_F89B20) |= 1;
                                object_5 = g_E188A8.get();
                                x = ::map::edgeOf(object_5).east - ::map::edgeOf(object_5).west;
                                at<s32>(&string4, 60) = 0;
                                at<s32>(&string4, 64) = 0;
                                g_F89B10 = x + 6e+03f;
                                g_F89B14 = 6e+03f + ::map::edgeOf(object_5).north - ::map::edgeOf(object_5).south;
                                g_F89B18 = (::map::edgeOf(object_5).east + ::map::edgeOf(object_5).west) * 0.5f;
                                g_F89B1C = 0.5f * (::map::edgeOf(object_5).south + ::map::edgeOf(object_5).north);
                                exe::NativeString_Resize(advance(&string4, 60), 10, 1);
                                value4 = at<s32>(&string4, 64);
                                if (value4 != 0) std::memcpy(pointer<void>(value4), pointer<void>(kText_cOceanSize), u32(at<s32>(&string4, 60) + 1));
                                exe::Material_RegisterFloat4ArrayParameter(material_20, advance(&string4, 60), game::exe::var::data::data_F89B10, 1);
                                advance(&string4, 60)->destroy();
                                if (result && call<s32>(imported(kImport_InterlockedDecrement), 0, {advance(result, 4)}) == 0) callVirtual(result, 0);
                            }
                        }
                        value7 = at<s32>(&string4, 48) + 1;
                        at<s32>(&string4, 48) = value7;
                    } while (value7 < at<s32>(&string4, 120));
                }
                value3 = at<s32>(&string4, 88) + 1;
                at<s32>(&string4, 88) = value3;
            } while (value3 < at<s32>(&string4, 116));
        }
    }
    auto* firstChild = generatedModel->firstChild.get();
    while (firstChild) {
        exe::MapScene_SetupOceanMaterials(at<s32>(&string4, 76), firstChild, arg2);
        firstChild = firstChild->nextSibling.get();
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_MapScene_SetupOceanMaterials), "auto_ocean", "MapScene_SetupOceanMaterials", GAME_MEMBER(MapScene_SetupOceanMaterials)},
};
extern "C" const x32::Fn k3a_0093D2D0 = GAME_MEMBER(MapScene_SetupOceanMaterials); extern "C" void k3_0093D2D0(x32::Cpu& c) { k3a_0093D2D0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
