// xscene412010e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene412010e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xlayout412010e {
namespace {
// 43B9C0
u8 SurfaceProbe_Kind6AboveWater(SurfaceProbe* self) {
    struct { Object_9 part; u8 rest[80]; } local_{};
    Object_9& local = local_.part;
    exe::HitRecord_Reset(&local.field_C);
    const float x_8 = self->field_8;
    const float x_0 = self->field_0;
    const float x_4 = self->field_4;
    Vec3 place{};
    place.x = x_0;
    place.y = x_4;
    place.z = x_8;
    local.field_0 = x_0;
    local.field_4 = x_4;
    local.field_8 = x_8;
    const float sampleWaterHeight = exe::GameWorld_SampleWaterHeight(g_E188A8->gameWorld_19F0, x_0, x_8);
    place.y = 1e+02f;
    local.field_4 = sampleWaterHeight + 0.1f;
    s32 value{};
    if (exe::SpatialIndex_QuerySegment(exe::SpatialIndex_GetSingleton(0), &local, &place, 0, &local.field_C, 0) && callVirtual<bool>(local.field_C.unit.get(), 23, {6})) {
        value = 1;
    }
    else {
        value = 0;
    }
    exe::HitRecord_Destroy(&local.field_C);
    return u8(value);
}

// 445B10
WeatherConfig* WeatherConfig_Construct(WeatherConfig* self) {
    self->nativeVtable00 = kTable_WeatherConfig;
    self->field_2C = 0;
    self->field_30 = 0;
    auto* object = &self->field_38;
    auto* allocateBlankNode = exe::STL_StringFloatMap_AllocateBlankNode();
    object->field_4.address = addressOf(allocateBlankNode);
    allocateBlankNode->field_19 = 1;
    auto* child_4 = object->field_4.get();
    child_4->field_4.address = addressOf(child_4);
    auto* child_42 = object->field_4.get();
    child_42->field_0.address = addressOf(child_42);
    auto* child_43 = object->field_4.get();
    child_43->field_8.address = addressOf(child_43);
    object->field_8 = 0;
    auto* object2 = &self->field_5C;
    auto* allocateBlankNode2 = as<Object_18>(exe::STL_StringFloatMap_AllocateBlankNode());
    object2->field_4.address = addressOf(allocateBlankNode2);
    allocateBlankNode2->field_19 = 1;
    auto* child_44 = object2->field_4.get();
    child_44->field_4.address = addressOf(child_44);
    auto* child_45 = object2->field_4.get();
    child_45->field_0.address = addressOf(child_45);
    auto* child_46 = object2->field_4.get();
    child_46->field_8.address = addressOf(child_46);
    object2->field_8 = 0;
    auto* object3 = &self->field_68;
    auto* allocateBlankNode3 = as<Object_19>(exe::STL_StringFloatMap_AllocateBlankNode());
    object3->field_4.address = addressOf(allocateBlankNode3);
    allocateBlankNode3->field_19 = 1;
    auto* child_47 = object3->field_4.get();
    child_47->field_4.address = addressOf(child_47);
    auto* child_48 = object3->field_4.get();
    child_48->field_0.address = addressOf(child_48);
    auto* child_49 = object3->field_4.get();
    child_49->field_8.address = addressOf(child_49);
    object3->field_8 = 0;
    return self;
}

// 4E9F80
void letGoOfBag(BulletClass& argument) {                                    // the bag is an argument by value: this function ends it
    if (auto* bag = argument.scenePropertyBag_0.get()) letGo(bag);
    argument.scenePropertyBag_0.address = 0;
}
s32 SceneWaterMine_Instantiate(s32 extra, u32, s32 arg2, ScenePropertyBag* scenePropertyBag, s32 arg4) {
    BulletClass& bulletClass = argumentObject<BulletClass>(3);
    auto* scenePropertyBag_0 = bulletClass.scenePropertyBag_0.get();
    auto* find = exe::ScenePropertyBag_Find(scenePropertyBag_0, kText_Type);
    auto* find2 = exe::ScenePropertyBag_Find(scenePropertyBag_0, kText_Party);
    if (!find || !find2) {                                                   // memreview
        x32::glog("scene: a water mine without Type or Party is left out");
        letGoOfBag(bulletClass);
        return 0;
    }
    auto* acquireAndFinalise = exe::BulletClass_AcquireAndFinalise(&bulletClass, find->field_C);
    auto* acquireAndFinalise2 = (*acquireAndFinalise).get();
    if (!acquireAndFinalise2) {
        x32::glog("scene: a water mine of class %d, which does not exist, is left out", find->field_C);
        letGoOfBag(bulletClass);
        return 0;
    }
    auto* result = callVirtual<Object_24*>(acquireAndFinalise2, 8, {0, find2->field_C, arg2 + 48, arg2 + 32, 0, 0, 0});
    const s32 value_CC = result->field_CC;
    auto* scenePropertyBag_02 = bulletClass.scenePropertyBag_0.get();
    if (scenePropertyBag_02) {
        letGo(scenePropertyBag_02);
        bulletClass.scenePropertyBag_0.address = 0;
    }
    String* string = pointer<String>(value_CC + 340);
    s32 value{};
    if (extra == 0) {
        value = 0;
    }
    else {
        value = s32(std::strlen(as<char>(pointer<void>(extra))));
    }
    exe::NativeString_Resize(string, value, 0);
    auto* characters = string->characters.get();
    if (characters) std::memcpy(characters, pointer<void>(extra), u32(string->length));
    return value_CC;
}

// 4EB5A0
Object_28* SceneRecord_ReadWaterBeamParticles(SceneRecord* self, Object_27* object) {
    auto* find = exe::ScenePropertyBag_Find(self, kText_NumBeams);
    object->field_C1C->field_0 = find->field_C;
    auto* find2 = exe::ScenePropertyBag_Find(self, kText_Speed);
    const float x = find2->type != 0 ? floatOf(find2->field_C) : float(find2->field_C);
    object->field_C1C->field_4 = x;
    const s32 stringValue = exe::SceneProperty_GetStringValue(exe::ScenePropertyBag_Find(self, kText_TextureFile));
    auto* string = &object->field_C1C->field_8;
    s32 value{};
    if (stringValue == 0) {
        value = 0;
    }
    else {
        value = s32(std::strlen(as<char>(pointer<void>(stringValue))));
    }
    exe::NativeString_Resize(string, value, 0);
    auto* characters = string->characters.get();
    if (characters) std::memcpy(characters, pointer<void>(stringValue), u32(string->length));
    auto* result = exe::ScenePropertyBag_FindByCString_B(self, kText_Color);
    auto* scenePropertyBag_C = result->scenePropertyBag_C.get();
    auto* find3 = exe::ScenePropertyBag_Find(scenePropertyBag_C, s32(game::exe::var::rdata::rdata_CE60EC));
    const float x2 = find3->type != 0 ? floatOf(find3->field_C) : float(find3->field_C);
    object->field_C1C->field_10.field_0 = x2;
    auto* find4 = exe::ScenePropertyBag_Find(scenePropertyBag_C, s32(game::exe::var::rdata::rdata_CE60E8));
    const float x3 = find4->type != 0 ? floatOf(find4->field_C) : float(find4->field_C);
    object->field_C1C->field_14 = x3;
    auto* find5 = exe::ScenePropertyBag_Find(scenePropertyBag_C, s32(game::exe::var::rdata::rdata_CE60E4));
    const float x4 = find5->type != 0 ? floatOf(find5->field_C) : float(find5->field_C);
    object->field_C1C->field_18 = x4;
    auto* find6 = exe::ScenePropertyBag_Find(scenePropertyBag_C, s32(game::exe::var::rdata::rdata_CE608C));
    const float x5 = find6->type != 0 ? floatOf(find6->field_C) : float(find6->field_C);
    object->field_C1C->field_1C = x5;
    if (g_F88A0C != 0) exe::Color_LinearizeRgbGamma22(&object->field_C1C->field_10);
    auto* find7 = exe::ScenePropertyBag_Find(self, kText_Tex00);
    const float x6 = find7->type != 0 ? floatOf(find7->field_C) : float(find7->field_C);
    object->field_C1C->field_20 = x6;
    auto* find8 = exe::ScenePropertyBag_Find(self, kText_Tex01);
    const float x7 = find8->type != 0 ? floatOf(find8->field_C) : float(find8->field_C);
    object->field_C1C->field_24 = x7;
    auto* find9 = exe::ScenePropertyBag_Find(self, kText_Tex02);
    const float x8 = find9->type != 0 ? floatOf(find9->field_C) : float(find9->field_C);
    object->field_C1C->field_28 = x8;
    auto* find10 = exe::ScenePropertyBag_Find(self, kText_Tex03);
    const float x9 = find10->type != 0 ? floatOf(find10->field_C) : float(find10->field_C);
    object->field_C1C->field_2C = x9;
    auto* find11 = exe::ScenePropertyBag_Find(self, kText_Tex04);
    const float x10 = find11->type != 0 ? floatOf(find11->field_C) : float(find11->field_C);
    object->field_C1C->field_30 = x10;
    auto* find12 = exe::ScenePropertyBag_Find(self, kText_Tex05);
    const float x11 = find12->type != 0 ? floatOf(find12->field_C) : float(find12->field_C);
    object->field_C1C->field_34 = x11;
    auto* find13 = exe::ScenePropertyBag_Find(self, kText_Tex06);
    const float x12 = find13->type != 0 ? floatOf(find13->field_C) : float(find13->field_C);
    object->field_C1C->field_38 = x12;
    auto* find14 = exe::ScenePropertyBag_Find(self, kText_Tex07);
    const float x13 = find14->type != 0 ? floatOf(find14->field_C) : float(find14->field_C);
    object->field_C1C->field_3C = x13;
    auto* find15 = exe::ScenePropertyBag_Find(self, kText_Tex08);
    const float x14 = find15->type != 0 ? floatOf(find15->field_C) : float(find15->field_C);
    object->field_C1C->field_40 = x14;
    auto* find16 = exe::ScenePropertyBag_Find(self, kText_Tex09);
    const float x15 = find16->type != 0 ? floatOf(find16->field_C) : float(find16->field_C);
    object->field_C1C->field_44 = x15;
    auto* find17 = exe::ScenePropertyBag_Find(self, kText_Tex10);
    const float x16 = find17->type != 0 ? floatOf(find17->field_C) : float(find17->field_C);
    object->field_C1C->field_48 = x16;
    auto* find18 = exe::ScenePropertyBag_Find(self, kText_Tex11);
    const float x17 = find18->type != 0 ? floatOf(find18->field_C) : float(find18->field_C);
    object->field_C1C->field_4C = x17;
    auto* find19 = exe::ScenePropertyBag_Find(self, kText_Tex12);
    const float x18 = find19->type != 0 ? floatOf(find19->field_C) : float(find19->field_C);
    object->field_C1C->field_50 = x18;
    auto* find20 = exe::ScenePropertyBag_Find(self, kText_Tex13);
    const float x19 = find20->type != 0 ? floatOf(find20->field_C) : float(find20->field_C);
    object->field_C1C->field_54 = x19;
    auto* find21 = exe::ScenePropertyBag_Find(self, kText_Tex14);
    const float x20 = find21->type != 0 ? floatOf(find21->field_C) : float(find21->field_C);
    object->field_C1C->field_58 = x20;
    auto* find22 = exe::ScenePropertyBag_Find(self, kText_Tex15);
    if (find22->type != 0) {
        auto* child_C1C = object->field_C1C.get();
        child_C1C->field_5C = floatOf(find22->field_C);
        return child_C1C;
    }
    auto* child_C1C2 = object->field_C1C.get();
    child_C1C2->field_5C = float(find22->field_C);
    return child_C1C2;
}

void enter_4E9F80(Cpu& c) { enterPrivate(c, 4, [&] { return SceneWaterMine_Instantiate(incoming<s32>(c.edx), incomingArgument<u32>(c, 0), incomingArgument<s32>(c, 1), incomingArgument<ScenePropertyBag*>(c, 2), incomingArgument<s32>(c, 3)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::render::BSP_SurfaceProbe_Kind6AboveWater), "auto_shared_scene", "SurfaceProbe_Kind6AboveWater", GAME_MEMBER(SurfaceProbe_Kind6AboveWater)},
    {EXE_ROW(fn::network::WeatherConfig_Construct), "auto_shared_scene", "WeatherConfig_Construct", GAME_MEMBER(WeatherConfig_Construct)},
    {s32(game::exe::fn::ocean::BSP_SceneWaterMine_Instantiate), "auto_shared_scene", "SceneWaterMine_Instantiate", enter_4E9F80},
    {EXE_ROW(fn::ocean::BSP_SceneRecord_ReadWaterBeamParticles), "auto_shared_scene", "SceneRecord_ReadWaterBeamParticles", GAME_REGISTERS(SceneRecord_ReadWaterBeamParticles)},
};
extern "C" const x32::Fn k3a_0043B9C0 = GAME_MEMBER(SurfaceProbe_Kind6AboveWater); extern "C" void k3_0043B9C0(x32::Cpu& c) { k3a_0043B9C0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004EB5A0 = GAME_REGISTERS(SceneRecord_ReadWaterBeamParticles); extern "C" void k3_004EB5A0(x32::Cpu& c) { k3a_004EB5A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
