// xscene882ac0f_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/scene/map_edge.h"
#include "own/auto/checked_iterators.h"
#include "xscene882ac0f_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene882ac0f {
namespace {
// 882AC0
// to polish: 282 places without a name, long
void Landscape_LoadTerrain(Landscape* self, String* string) {
    struct { String part; u8 rest[464]; } string3_{};
    String& string3 = string3_.part;
    at<s32>(&string3, 12) = addressOf(self);
    exe::Landscape_ReleaseTerrain(self);
    self->field_3E1 = 0;
    advance(&string3, 16)->construct(pointer<char>(game::exe::var::rdata::rdata_CE7894));
    char* p = pointer<char>(at<s32>(&string3, 20));
    const s32 reverseFindHeader = exe::NativeString_ReverseFindHeader(string, advance(&string3, 16), 0x7fffffff);
    string3.construct(pointer<char>(game::exe::var::rdata::rdata_CE7898));
    auto* characters = string3.characters.get();
    s32 reverseFindHeader2 = exe::NativeString_ReverseFindHeader(string, &string3, 0x7fffffff);
    if (reverseFindHeader2 <= reverseFindHeader) reverseFindHeader2 = reverseFindHeader;
    if (characters) {
        Object_4* object = pointer<Object_4>(string3.length + 1);
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, object, 1);
    }
    if (p) {
        Object_4* object2 = pointer<Object_4>(at<s32>(&string3, 16) + 1);
        auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, p, object2, 1);
    }
    exe::NativeString_Substring(string, advance(&string3, 304), reverseFindHeader2 + 1, 0x7fffffff);
    string3.length = 0;
    string3.characters.address = 0;
    exe::NativeString_Resize(&string3, 14, 1);
    auto* characters2 = string3.characters.get();
    const s32 length2 = string3.length;
    if (characters2) std::memcpy(characters2, pointer<void>(kText_heightmap_tdt), u32(length2 + 1));
    exe::NativeString_Concat(exe::NativeString_ConstructPrefixedHeader(advance(&string3, 312), kText_terrain, 0, string), advance(&string3, 208), &string3);
    advance(&string3, 312)->destroy();
    if (characters2) {
        auto* singleton3 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, characters2, length2 + 1, 1);
    }
    advance(&string3, 48)->construct(pointer<char>(kText_NULL));
    string3.length = 0;
    string3.characters.address = 0;
    exe::NativeString_Resize(&string3, 13, 1);
    auto* characters3 = string3.characters.get();
    const s32 length3 = string3.length;
    if (characters3) std::memcpy(characters3, pointer<void>(kText_colormap_dds), u32(length3 + 1));
    exe::NativeString_Concat(exe::NativeString_ConstructPrefixedHeader(advance(&string3, 320), kText_terrain, 0, string), advance(&string3, 224), &string3);
    advance(&string3, 320)->destroy();
    if (characters3) {
        auto* singleton4 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton4, singleton4, characters3, length3 + 1, 1);
    }
    const s32 allocate2 = addressOf(allocate(212u));
    string3.length = allocate2;
    String string2{};
    TerrainHeightField* construct{};
    if (allocate2 == 0) {
        construct = nullptr;
    }
    else {
        string2.length = 0;
        string2.characters.address = 0;
        string2.assign(*string);
        construct = exe::TerrainHeightField_Construct(allocate2, g_E188A8->field_19EC, string2.length, string2.characters);
    }
    Landscape* landscape = pointer<Landscape>(at<s32>(&string3, 12));
    landscape->terrainHeightField_3D0.address = addressOf(construct);
    string3.length = 0;
    string3.characters.address = 0;
    exe::NativeString_Resize(&string3, 5, 1);
    auto* characters4 = string3.characters.get();
    const s32 length4 = string3.length;
    if (characters4) std::memcpy(characters4, pointer<void>(kText_mmod), u32(length4 + 1));
    exe::NativeString_Concat(exe::NativeString_ConstructPrefixedHeader(advance(&string3, 336), kText_models_terrain, 0, string), advance(&string3, 200), &string3);
    advance(&string3, 336)->destroy();
    if (characters4) {
        auto* singleton5 = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton5, singleton5, characters4, length4 + 1, 1);
    }
    if (!callVirtual<bool>(g_109CEEC.get(), 2, {advance(&string3, 200)})) {
        auto* object_7 = g_E188A8.get();
        string3.length = bitsOf(::map::edgeOf(object_7).east - ::map::edgeOf(object_7).west);
        const s32 length5 = string3.length;
        string3.length = bitsOf(::map::edgeOf(object_7).north - ::map::edgeOf(object_7).south);
        exe::TerrainHeightField_LoadTdt(landscape->terrainHeightField_3D0, advance(&string3, 208), advance(&string3, 48), advance(&string3, 224), string3.length, length5, 0, 255.0f);
    }
    else {
        exe::NativeString_Assign(&string3, kText_mmod);
        exe::NativeString_Concat(exe::NativeString_ConstructPrefixedHeader(advance(&string3, 328), kText_models_terrain, 0, string), advance(&string3, 216), &string3);
        advance(&string3, 328)->destroy();
        string3.destroy();
        s32 value = at<s32>(&string3, 220);
        if (value == 0) value = game::exe::var::data::data_F878E8;
        exe::NativeString_Assign(&string3, value);
        landscape->field_41C.address = addressOf(exe::Resource_LoadWithGameFactory(&string3));
        string3.destroy();
        auto* result = callVirtual<Object_9*>(landscape->field_41C.get(), 2, {0, 1.0f});
        landscape->field_420.address = addressOf(result);
        auto* object_72 = g_E188A8.get();
        at<float>(&string3, 8) = ::map::edgeOf(object_72).east - ::map::edgeOf(object_72).west;
        const s32 value2 = at<s32>(&string3, 8);
        auto* terrainHeightField_3D0 = landscape->terrainHeightField_3D0.get();
        at<float>(&string3, 8) = ::map::edgeOf(object_72).north - ::map::edgeOf(object_72).south;
        exe::TerrainHeightField_AttachModel(terrainHeightField_3D0, string, result, at<s32>(&string3, 8), value2, &landscape->field_74);
        if (g_E188A8->field_19F0) {
            auto* result2 = callVirtual<Node*>(callVirtual<Object_11*>(landscape->terrainHeightField_3D0.get(), 16), 4, {6, 0});
            landscape->node_3CC.address = addressOf(result2);
            exe::Node_PropagateRootRegistration(result2, result2, 0);
            exe::OceanWaveField_AddTerrainCoverage(g_E188A8->field_19F0->oceanWaveField_A8, landscape->node_3CC);
            exe::Landscape_ApplyOceanWaveDamp(callVirtual<Landscape*>(landscape->terrainHeightField_3D0.get(), 16));
        }
        landscape->field_3E1 = 1;
        const s32 allocate3 = addressOf(allocate(428u));
        string3.length = allocate3;
        s32 construct2{};
        if (allocate3 == 0) {
            construct2 = 0;
        }
        else {
            construct2 = exe::UnitPartInstance_Construct(allocate3, landscape, landscape->field_420);
        }
        const s32 value3 = addressOf(advance(landscape->field_420.get(), 76));
        landscape->field_418 = construct2;
        char* p2 = pointer<char>(part<s32>(pointer<TerrainHeightField>(value3)->items_1, 3));
        ::game::checked::checkIteratorRange(addressOf(p2), at<u32>(u32(value3), 8));
        string3.length = value3;
        string3.characters.address = addressOf(p2);
        u32 i{};
        for (;;) {
            auto* child_420 = landscape->field_420.get();
            auto* child_54 = child_420->field_54.get();
            ::game::checked::checkIteratorRange(at<u32>(child_420, 0x50), addressOf(child_54));
            ::game::checked::checkIteratorOwner(string3.length, addressOf(child_420) + 0x4C);
            if (string3.characters.get() == child_54) break;
            ::game::checked::checkIterator(string3.length != 0);
            const s32 length6 = string3.length;
            ::game::checked::checkIterator(string3.characters.address < at<u32>(u32(string3.length), 8));
            Object_13* object3 = pointer<Object_13>(at<s32>(string3.characters.get(), 0));
            at<s32>(&string3, 248) = 4;
            at<float>(&string3, 232) = 0.0f;
            at<float>(&string3, 236) = 0.0f;
            at<s32>(&string3, 240) = 0;
            at<s32>(&string3, 244) = 0;
            at<s32>(&string3, 252) = 0;
            at<float>(&string3, 288) = 1.0f;
            at<float>(&string3, 272) = 1.0f;
            at<float>(&string3, 256) = 1.0f;
            at<float>(&string3, 284) = 0.0f;
            at<float>(&string3, 280) = 0.0f;
            at<float>(&string3, 276) = 0.0f;
            at<float>(&string3, 268) = 0.0f;
            at<float>(&string3, 264) = 0.0f;
            at<float>(&string3, 260) = 0.0f;
            at<float>(&string3, 300) = 0.0f;
            at<float>(&string3, 296) = 0.0f;
            at<float>(&string3, 292) = 0.0f;
            if (object3->field_8 == 0) {
                at<float>(&string3, 104) = 0.0f;
                at<float>(&string3, 100) = 0.0f;
                at<float>(&string3, 96) = 0.0f;
                at<float>(&string3, 88) = 0.0f;
                at<float>(&string3, 84) = 0.0f;
                at<float>(&string3, 80) = 0.0f;
                at<float>(&string3, 120) = 0.0f;
                at<float>(&string3, 116) = 0.0f;
                at<float>(&string3, 112) = 0.0f;
                at<float>(&string3, 132) = 0.0f;
                at<float>(&string3, 128) = 0.0f;
                at<float>(&string3, 124) = 0.0f;
                at<float>(&string3, 144) = 0.0f;
                at<float>(&string3, 140) = 0.0f;
                at<float>(&string3, 136) = 0.0f;
                at<float>(&string3, 152) = 0.0f;
                at<float>(&string3, 156) = 0.0f;
                at<s32>(&string3, 240) = 1;
                at<s32>(&string3, 252) = addressOf(&object3->field_C);
                at<s32>(&string3, 176) = 0;
                at<s32>(&string3, 180) = 0;
                at<s32>(&string3, 184) = 0;
                at<u8>(&string3, 56) = 0;
                at<float>(&string3, 60) = 1.0f;
                at<float>(&string3, 64) = 1.0f;
                at<float>(&string3, 68) = 1.0f;
                at<float>(&string3, 72) = 1.0f;
                at<float>(&string3, 108) = 1.0f;
                at<float>(&string3, 92) = 1.0f;
                at<float>(&string3, 76) = 1.0f;
                at<s32>(&string3, 148) = 0;
                at<float>(&string3, 160) = 1e+03f;
                at<float>(&string3, 164) = 1e+03f;
                at<s32>(&string3, 172) = 0;
                at<s32>(&string3, 168) = 0;
                if (landscape->field_C8 == 0) exe::EntityPose_RefreshWorld(landscape, length6);
                exe::function_C336C0(advance(&string3, 76), &landscape->field_CC);
                at<float>(&string3, 188) = object3->field_14;
                const u32 value4 = at<s32>(&string3, 184);
                at<float>(&string3, 192) = object3->field_18;
                at<float>(&string3, 196) = object3->field_1C;
                at<float>(&string3, 112) = at<float>(&string3, 188) + at<float>(&string3, 112);
                at<float>(&string3, 116) = at<float>(&string3, 192) + at<float>(&string3, 116);
                at<float>(&string3, 120) = at<float>(&string3, 196) + at<float>(&string3, 120);
                if (at<s32>(&string3, 180) == s32(value4)) {
                    const u32 value5 = value4 * 2 + 2;
                    at<s32>(&string3, 184) = value5;
                    auto* new_ = exe::operator_new(value5 * 4);
                    auto* p3 = new_;
                    for (i = 0u; i < u32(at<s32>(&string3, 180)); ++i) {
                        if (p3) p3[i] = at<s32>(pointer<u8>(at<s32>(&string3, 176)), s32(i) * 4);
                    }
                    s32* p4 = pointer<s32>(at<s32>(&string3, 176));
                    if (p4) exe::free(p4);
                    at<s32>(&string3, 176) = addressOf(new_);
                }
                Ref<void>* p5 = pointer<Ref<void>>(at<s32>(&string3, 176) + at<s32>(&string3, 180) * 4);
                if (p5) (*p5).address = addressOf(advance(&string3, 232));
                ++at<s32>(&string3, 180);
                at<s32>(&string3, 148) |= 1;
                at<s32>(&string3, 172) = addressOf(landscape);
                at<s32>(&string3, 8) = exe::Dyn_World_CreateBody(g_E188A8->dyn_18, advance(&string3, 56));
                exe::function_4216B0(&landscape->field_364, advance(&string3, 8));
                s32* p6 = pointer<s32>(at<s32>(&string3, 176));
                if (p6) exe::free(p6);
            }
            ::game::checked::checkIterator(string3.characters.address < at<u32>(u32(string3.length), 8));
            string3.characters.address = addressOf(advance(string3.characters.get(), 8));
        }
        TerrainHeightField* terrainHeightField = pointer<TerrainHeightField>(at<s32>(pointer<u8>(at<s32>(&string3, 12)), 976));
        s32 result3 = exe::function_ADAC30(terrainHeightField);
        string3.length = result3;
        s32 result4 = exe::function_ADAC40(terrainHeightField);
        at<s32>(&string3, 16) = result4;
        at<s32>(&string3, 28) = 0;
        if (result3 > 0) {
            at<s32>(&string3, 32) = 0;
            Object_14* child_8{};
            s32 value7{};
            Ref<void>* p7{};
            s32 body{};
            s32* new_2{};
            Landscape* landscape2{};
            Object_15* result5{};
            s32 value_4{};
            s32 value_C{};
            s32 value8{};
            Object_14* child_82{};
            s32* p8{};
            Object_2* object4{};
            Object_15* result6{};
            float x{};
            s32* p9{};
            u32 j{};
            Object_15* result7{};
            float x2{};
            u32 value_34{};
            s32* p10{};
            u32 value9{};
            do {
                at<s32>(&string3, 8) = 0;
                if (result4 > 0) {
                    at<s32>(&string3, 44) = 0;
                    s32 value6 = 0;
                    do {
                        value7 = terrainHeightField->field_40.get()[terrainHeightField->field_38 * value6 + at<s32>(&string3, 28)];
                        if (value7 != 0 && (result5 = exe::function_ADEA70(value7))) {   // memreview: a tile without heights in the file has no ground
                            at<float>(&string3, 132) = 1e+01f;
                            at<float>(&string3, 136) = 1e+01f;
                            at<s32>(&string3, 72) = 5;
                            at<float>(&string3, 56) = 0.0f;
                            at<float>(&string3, 60) = 0.0f;
                            at<s32>(&string3, 64) = 0;
                            at<s32>(&string3, 68) = 0;
                            at<s32>(&string3, 124) = 0;
                            at<s32>(&string3, 128) = 0;
                            at<s32>(&string3, 148) = 0;
                            at<s32>(&string3, 152) = 0;
                            at<float>(&string3, 108) = 1.0f;
                            at<float>(&string3, 92) = 1.0f;
                            at<float>(&string3, 76) = 1.0f;
                            at<float>(&string3, 104) = 0.0f;
                            at<float>(&string3, 100) = 0.0f;
                            at<float>(&string3, 96) = 0.0f;
                            at<float>(&string3, 88) = 0.0f;
                            at<float>(&string3, 84) = 0.0f;
                            at<float>(&string3, 80) = 0.0f;
                            at<float>(&string3, 120) = 0.0f;
                            at<float>(&string3, 116) = 0.0f;
                            at<float>(&string3, 112) = 0.0f;
                            value_C = result5->field_C;
                            if (value_C == 0) {
                                result6 = exe::function_ADEA70(value7);
                                value_34 = result6->field_34;
                                at<s32>(&string3, 152) = 0;
                            }
                            else if (value_C == 2) {
                                result7 = exe::function_ADEA70(value7);
                                value_34 = result7->field_40;
                                at<s32>(&string3, 152) = 1;
                                at<float>(&string3, 140) = result7->field_2C;
                                at<float>(&string3, 144) = result7->field_30;
                            }
                            else {
                                value_34 = 0u;
                            }
                            at<float>(&string3, 60) = 0.0f;
                            at<float>(&string3, 392) = 0.0f;
                            at<float>(&string3, 388) = 0.0f;
                            at<float>(&string3, 384) = 0.0f;
                            at<float>(&string3, 376) = 0.0f;
                            at<float>(&string3, 372) = 0.0f;
                            at<float>(&string3, 368) = 0.0f;
                            at<float>(&string3, 408) = 0.0f;
                            at<float>(&string3, 404) = 0.0f;
                            at<float>(&string3, 400) = 0.0f;
                            at<float>(&string3, 420) = 0.0f;
                            at<float>(&string3, 416) = 0.0f;
                            at<float>(&string3, 412) = 0.0f;
                            at<float>(&string3, 432) = 0.0f;
                            at<float>(&string3, 428) = 0.0f;
                            at<float>(&string3, 424) = 0.0f;
                            at<float>(&string3, 440) = 0.0f;
                            at<float>(&string3, 444) = 0.0f;
                            at<s32>(&string3, 148) = value_34;
                            at<float>(&string3, 132) = 9.375f;
                            at<float>(&string3, 136) = 9.375f;
                            at<s32>(&string3, 124) = 33;
                            at<s32>(&string3, 128) = 33;
                            at<s32>(&string3, 64) = 8;
                            at<s32>(&string3, 464) = 0;
                            at<s32>(&string3, 468) = 0;
                            at<u8>(&string3, 344) = 0;
                            at<float>(&string3, 348) = 1.0f;
                            at<float>(&string3, 352) = 1.0f;
                            at<float>(&string3, 356) = 1.0f;
                            at<float>(&string3, 360) = 1.0f;
                            at<float>(&string3, 396) = 1.0f;
                            at<float>(&string3, 380) = 1.0f;
                            at<float>(&string3, 364) = 1.0f;
                            at<s32>(&string3, 436) = 0;
                            at<float>(&string3, 448) = 1e+03f;
                            at<float>(&string3, 452) = 1e+03f;
                            at<s32>(&string3, 460) = 0;
                            at<s32>(&string3, 456) = 0;
                            new_2 = exe::operator_new(8);
                            p8 = new_2;
                            for (j = 0u; j < u32(at<s32>(&string3, 468)); ++j) {
                                if (p8) p8[j] = at<s32>(pointer<u8>(at<s32>(&string3, 464)), s32(j) * 4);
                            }
                            p10 = pointer<s32>(at<s32>(&string3, 464));
                            if (p10) exe::free(p10);
                            p7 = as<Ref<void>>(new_2 + at<s32>(&string3, 468));
                            at<s32>(&string3, 464) = addressOf(new_2);
                            if (p7) (*p7).address = addressOf(advance(&string3, 56));
                            x = float(at<s32>(&string3, 32));
                            x2 = float(at<s32>(&string3, 44));
                            std::memcpy(advance(&string3, 232), pointer<void>(at<s32>(&string3, 12) + 116), 64u);
                            at<float>(&string3, 36) = terrainHeightField->field_80;
                            at<float>(&string3, 24) = terrainHeightField->field_84;
                            at<float>(&string3, 36) += x;
                            ++at<s32>(&string3, 468);
                            at<s32>(&string3, 436) |= 1;
                            at<float>(&string3, 40) = 0.0f + 0.0f;
                            at<float>(&string3, 24) = x2 + at<float>(&string3, 24);
                            at<float>(&string3, 280) = at<float>(&string3, 36) + at<float>(&string3, 280);
                            at<float>(&string3, 284) = at<float>(&string3, 40) + at<float>(&string3, 284);
                            at<float>(&string3, 288) = at<float>(&string3, 24) + at<float>(&string3, 288);
                            exe::function_C336C0(advance(&string3, 364), advance(&string3, 232));
                            body = exe::Dyn_World_CreateBody(g_E188A8->dyn_18, advance(&string3, 344));
                            landscape2 = pointer<Landscape>(at<s32>(&string3, 12));
                            value_4 = landscape2->field_374.field_4;
                            object4 = &landscape2->field_374;
                            at<s32>(&string3, 40) = body;
                            value9 = value_4 != 0 ? u32(s32(object4->field_8.address) - value_4 >> 2) : 0u;
                            if (value_4 != 0 && value9 < u32(object4->field_C - value_4 >> 2)) {
                                child_82 = object4->field_8.get();
                                child_82->field_0 = body;
                                object4->field_8.address = addressOf(&child_82->field_4);
                            }
                            else {
                                child_8 = object4->field_8.get();
                                ::game::checked::checkIteratorRange(value_4, addressOf(child_8));
                                exe::function_420830(object4, advance(&string3, 188), object4, child_8, advance(&string3, 40));
                            }
                            p9 = pointer<s32>(at<s32>(&string3, 464));
                            if (p9) exe::free(p9);
                        }
                        result4 = at<s32>(&string3, 16);
                        at<s32>(&string3, 44) += 300;
                        value6 = at<s32>(&string3, 8) + 1;
                        at<s32>(&string3, 8) = value6;
                    } while (value6 < result4);
                    result3 = string3.length;
                }
                at<s32>(&string3, 32) += 300;
                value8 = at<s32>(&string3, 28) + 1;
                at<s32>(&string3, 28) = value8;
            } while (value8 < result3);
        }
        advance(&string3, 216)->destroy();
    }
    Landscape* landscape3 = pointer<Landscape>(at<s32>(&string3, 12));
    exe::TerrainRenderObject_LoadFoliageDefault(landscape3->terrainHeightField_3D0, string);
    exe::Landscape_BindTerrainMaterialParams(callVirtual<Landscape*>(landscape3->terrainHeightField_3D0.get(), 16));
    advance(&string3, 200)->destroy();
    advance(&string3, 224)->destroy();
    advance(&string3, 48)->destroy();
    advance(&string3, 208)->destroy();
    advance(&string3, 304)->destroy();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ocean::BSP_Landscape_LoadTerrain), "auto_scene", "Landscape_LoadTerrain", GAME_MEMBER(Landscape_LoadTerrain)},
};
extern "C" const x32::Fn k3a_00882AC0 = GAME_MEMBER(Landscape_LoadTerrain); extern "C" void k3_00882AC0(x32::Cpu& c) { k3a_00882AC0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
