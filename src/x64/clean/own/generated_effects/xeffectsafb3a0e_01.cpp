// xeffectsafb3a0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xeffectsafb3a0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xeffectsafb3a0e {
namespace {
// AFB3A0
void ParticleKey_ComputeHermiteCoefficients(ParticleKey* self, Object_2* object) {
    const float x_4 = self->field_4;
    const float x_0 = self->field_0;
    float x{};
    float x2{};
    if (self->field_18 == 2) {
        x2 = 0.0f;
        x = 0.0f;
    }
    else {
        x2 = self->field_10 * 0.33333334f + x_0;
        x = self->field_14 * 0.33333334f + x_4;
    }
    const float x_02 = object->field_0;
    const float x_42 = object->field_4;
    float x3{};
    float x4{};
    if (object->field_18 == 0) {
        x3 = 0.0f;
        x4 = 0.0f;
    }
    else {
        x3 = x_02 - object->field_8 * 0.33333334f;
        x4 = x_42 - 0.33333334f * object->field_C;
    }
    const float x5 = x_02 - x_0;
    const float x6 = x_42 - x_4;
    const float x7 = x2 - x_0;
    const float x8 = x7 == 0.0f ? 5729578.0f : (x - x_4) / x7;
    const float x9 = x_02 - x3;
    const float x10 = x9 == 0.0f ? 5729578.0f : (x_42 - x4) / x9;
    self->field_24 = x8;
    self->field_28 = x_4;
    const float x11 = x10 * x5;
    const float x12 = x8 * x5;
    const float x13 = 1.0f / (x5 * x5);
    self->field_1C = (x11 + x12 - x6 - x6) * x13 / x5;
    const float x14 = x13 * (x6 + x6 + x6 - x12 - x12 - x11);
    self->field_20 = x14;
}

// AFCD90
u8* NativeParticleArrayByte_Construct(u8* self) {
    *self = 0;
    return self;
}

// AFE1A0
void InitializeNativeParticleRecord(BSP* self, s32 arg1, s32 arg2, float x3, Vec3* to) {
    self->field_B8 = 0;
    self->field_BC = 0;
    self->field_C0 = 0;
    self->field_C4 = 0;
    self->field_C8 = 0;
    self->field_CC = 0;
    self->field_D0 = 0;
    self->field_D4 = 0;
    self->field_D8 = 0;
    self->field_DC = 0;
    self->field_E0 = 0;
    self->field_E4 = 0;
    self->field_E8 = 0.0f;
    self->field_EC = 0.0f;
    self->field_F0 = 0.0f;
    self->field_F4 = 0.0f;
    self->field_F8 = 0.0f;
    self->field_FC = 0.0f;
    self->field_100 = 0.0f;
    self->field_104 = 0.0f;
    self->field_A4 = arg1;
    self->field_30 = x3;
    self->field_40 = 0;
    self->field_44 = 0;
    self->field_A0 = arg2;
    self->field_34 = 0.0f;
    self->field_B4 = 1.0f;
    self->field_54 = to->x;
    self->field_58 = to->y;
    self->field_5C = to->z;
    self->field_24 = 0.0f;
    self->field_28 = 0.0f;
    self->field_2C = 0.0f;
}

// AFECE0
Object_4* TMPL_PointerArray_Assign(Object_4* self, Object_4* source) {
    exe::TMPL_PointerArray_Resize(self, 0);
    exe::TMPL_PointerArray_Reserve(self, source->field_4);
    for (s32 i = 0; i < source->field_4; ++i) {
        const s32 value_8 = self->field_8;
        auto* p = &source->sizedStoragePool_0->config[i];
        if (self->field_4 == value_8) {
            s32 value = value_8 + 1;
            if (value <= 1) value = 1;
            exe::TMPL_PointerArray_Reserve(self, value);
        }
        auto* p2 = &self->sizedStoragePool_0->config[self->field_4];
        if (p2) *p2 = *p;
        ++self->field_4;
    }
    return self;
}

// AFEE90
void NamedPointerList_Destroy(NamedPointerList* self) {
    auto* object = &self->field_8;
    exe::TMPL_PointerArray_Resize(object, 0);
    exe::TMPL_PointerArray_Resize(object, 0);
    exe::free(object->sizedStoragePool_0);
    as<String>(self)->destroy();
}

// AFEF30
String* NativeString_ConstructFromBuffer(String* self, s32 arg1, char* to, s32 arg3) {
    String& string = argumentObject<String>(1);
    self->length = 0;
    self->characters.address = 0;
    auto* object = as<Object_4>(advance(self, 8));
    object->sizedStoragePool_0.address = 0;
    object->field_4 = 0;
    object->field_8 = 0;
    auto* characters = string.characters.get();
    if (self != &string) {
        exe::NativeString_Resize(self, string.length, 1);
        if (string.length != 0) std::memcpy(self->characters.get(), characters, u32(self->length));
    }
    const s32 value_8 = object->field_8;
    if (object->field_4 == value_8) {
        s32 value = value_8 + 1;
        if (value <= 1) value = 1;
        exe::TMPL_PointerArray_Reserve(object, value);
    }
    auto* sizedStoragePool_0 = object->sizedStoragePool_0.get();
    auto* p = &sizedStoragePool_0->config[object->field_4];
    if (p) *p = at<float>(&string, 8);
    ++object->field_4;
    if (characters) {
        const s32 value2 = string.length + 1;
        auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool_0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value2, 1);
    }
    return self;
}

// AFF010
NamedPointerList* NamedPointerList_CopyConstruct(NamedPointerList* self, String* string) {
    self->field_0 = 0;
    self->field_4 = 0;
    as<String>(self)->assign(*string);
    auto* object = &self->field_8;
    object->sizedStoragePool_0.address = 0;
    object->field_4 = 0;
    object->field_8 = 0;
    exe::TMPL_PointerArray_Assign(object, advance(string, 8));
    return self;
}

// AFF0B0
// to polish: 3 places without a name
void NamedPointerListArray_Reserve(NamedPointerListArray* self, s32 arg1) {
    if (arg1 < 1) arg1 = 1;
    if (self->field_8 >= arg1) return;
    auto* new_ = exe::operator_new(arg1 * 20);
    for (s32 i = 0; i < self->field_4; ++i) {
        const s32 value = i * 20;
        auto* namedPointerList = as<NamedPointerList>(advance(new_, value));
        if (namedPointerList) exe::NamedPointerList_CopyConstruct(namedPointerList, advance(self->field_0.get(), value));
    }
    const s32 value2 = 0;
    for (s32 j = 0; j < self->field_4; ++j) exe::NamedPointerList_Destroy(advance(self->field_0.get(), j * 20));
    exe::free(self->field_0);
    self->field_0.address = addressOf(new_);
    self->field_8 = arg1;
}

// AFF190
void NamedPointerListArray_PushBack(NamedPointerListArray* self, String* string) {
    const s32 value_8 = self->field_8;
    if (self->field_4 == value_8) {
        s32 value = value_8 + 1;
        if (value <= 1) value = 1;
        exe::NamedPointerListArray_Reserve(self, value);
    }
    auto* namedPointerList = as<NamedPointerList>(advance(self->field_0.get(), self->field_4 * 20));
    if (namedPointerList) exe::NamedPointerList_CopyConstruct(namedPointerList, string);
    ++self->field_4;
}

// AFF290
// to polish: 8 places without a name, block left with break
void NamedPointerListArray_AddUnderName(NamedPointerListArray* self, s32 arg1, char* to, s32 arg3) {
    String& string2 = argumentObject<String>(1);
    struct { String part; u8 rest[4]; } string_{};
    String& string = string_.part;
    s32 length2{};
    do {
        length2 = string2.length;
        String* constructFromBuffer{};
        String* allocate2{};
        if (self->field_4 <= 0) {
            allocate2 = as<String>(allocate(20u));
            if (!allocate2) {
                constructFromBuffer = nullptr;
                exe::NamedPointerListArray_PushBack(self, constructFromBuffer);
                break;
            }
        }
        else {
            s32 value = 0;
            s32 value2 = 0;
            bool leave = false;
            for (;;) {
                auto* child_0 = self->field_0.get();
                const s32 value3 = at<s32>(child_0, value);
                auto* object = as<Object_10>(advance(child_0, value));
                if (value3 == length2) {
                    s32 stricmp{};
                    if (value3 == 0) {
                        stricmp = length2 != 0 ? -1 : 0;
                    }
                    else if (length2 == 0) {
                        stricmp = length2 + 1;
                    }
                    else {
                        stricmp = exe::stricmp(object->field_4, string2.characters);
                    }
                    if (stricmp == 0) break;
                }
                ++value2;
                value += 20;
                if (value2 >= self->field_4) {
                    leave = true;
                    break;
                }
            }
            if (!leave) {
                auto* child_02 = self->field_0.get();
                auto* object2 = as<Object_4>(advance(child_02, value2 * 20 + 8));
                const s32 value_8 = object2->field_8;
                if (object2->field_4 == value_8) {
                    s32 value4 = value_8 + 1;
                    if (value4 <= 1) value4 = 1;
                    exe::TMPL_PointerArray_Reserve(object2, value4);
                }
                auto* p = &object2->sizedStoragePool_0->config[object2->field_4];
                if (p) *p = at<float>(&string2, 8);
                ++object2->field_4;
                break;
            }
            allocate2 = as<String>(allocate(20u));
            if (!allocate2) {
                constructFromBuffer = nullptr;
                exe::NamedPointerListArray_PushBack(self, constructFromBuffer);
                break;
            }
        }
        at<float>(&string, 8) = at<float>(&string2, 8);
        string.length = 0;
        string.characters.address = 0;
        if (&string != &string2) {
            exe::NativeString_Resize(&string, length2, 1);
            if (length2 != 0) std::memcpy(string.characters.get(), string2.characters.get(), u32(string.length));
        }
        constructFromBuffer = exe::NativeString_ConstructFromBuffer(allocate2, string.length, string.characters, at<s32>(&string, 8));
        exe::NamedPointerListArray_PushBack(self, constructFromBuffer);
    } while (false);
    auto* characters = string2.characters.get();
    if (characters) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
    }
}

// AFF410
void named_list_array_clear(BSP* self) {
    exe::NamedPointerListArray_Resize(self, 0);
}

// AFF580
void emitter_collect_percentages(BSP* self, s32 arg1) {
    auto* capacity = self->capacity.get();
    if (capacity) exe::particle_group_collect_percentages(capacity, arg1);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::effects::ParticleKey_ComputeHermiteCoefficients), "auto_effects", "ParticleKey_ComputeHermiteCoefficients", GAME_MEMBER(ParticleKey_ComputeHermiteCoefficients)},
    {EXE_ROW(fn::effects::NativeParticleArrayByte_Construct), "auto_effects", "NativeParticleArrayByte_Construct", GAME_MEMBER(NativeParticleArrayByte_Construct)},
    {EXE_ROW(fn::effects::InitializeNativeParticleRecord), "auto_effects", "InitializeNativeParticleRecord", GAME_MEMBER(InitializeNativeParticleRecord)},
    {EXE_ROW(fn::other::TMPL_PointerArray_Assign_00afece0), "auto_effects", "TMPL_PointerArray_Assign", GAME_MEMBER(TMPL_PointerArray_Assign)},
    {EXE_ROW(fn::other::BSP_NamedPointerList_Destroy), "auto_effects", "NamedPointerList_Destroy", GAME_MEMBER(NamedPointerList_Destroy)},
    {EXE_ROW(fn::other::BSP_NativeString_ConstructFromBuffer_00afef30), "auto_effects", "NativeString_ConstructFromBuffer", GAME_MEMBER(NativeString_ConstructFromBuffer)},
    {EXE_ROW(fn::other::BSP_NamedPointerList_CopyConstruct), "auto_effects", "NamedPointerList_CopyConstruct", GAME_MEMBER(NamedPointerList_CopyConstruct)},
    {EXE_ROW(fn::other::BSP_NamedPointerListArray_Reserve), "auto_effects", "NamedPointerListArray_Reserve", GAME_MEMBER(NamedPointerListArray_Reserve)},
    {EXE_ROW(fn::other::BSP_NamedPointerListArray_PushBack), "auto_effects", "NamedPointerListArray_PushBack", GAME_MEMBER(NamedPointerListArray_PushBack)},
    {EXE_ROW(fn::other::BSP_NamedPointerListArray_AddUnderName), "auto_effects", "NamedPointerListArray_AddUnderName", GAME_MEMBER(NamedPointerListArray_AddUnderName)},
    {EXE_ROW(fn::effects::named_list_array_clear), "auto_effects", "named_list_array_clear", GAME_MEMBER(named_list_array_clear)},
    {EXE_ROW(fn::effects::emitter_collect_percentages), "auto_effects", "emitter_collect_percentages", GAME_MEMBER(emitter_collect_percentages)},
};
extern "C" const x32::Fn k3a_00AFECE0 = GAME_MEMBER(TMPL_PointerArray_Assign); extern "C" void k3_00AFECE0(x32::Cpu& c) { k3a_00AFECE0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AFEE90 = GAME_MEMBER(NamedPointerList_Destroy); extern "C" void k3_00AFEE90(x32::Cpu& c) { k3a_00AFEE90(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AFEF30 = GAME_MEMBER(NativeString_ConstructFromBuffer); extern "C" void k3_00AFEF30(x32::Cpu& c) { k3a_00AFEF30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AFF010 = GAME_MEMBER(NamedPointerList_CopyConstruct); extern "C" void k3_00AFF010(x32::Cpu& c) { k3a_00AFF010(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AFF0B0 = GAME_MEMBER(NamedPointerListArray_Reserve); extern "C" void k3_00AFF0B0(x32::Cpu& c) { k3a_00AFF0B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AFF190 = GAME_MEMBER(NamedPointerListArray_PushBack); extern "C" void k3_00AFF190(x32::Cpu& c) { k3a_00AFF190(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00AFF290 = GAME_MEMBER(NamedPointerListArray_AddUnderName); extern "C" void k3_00AFF290(x32::Cpu& c) { k3a_00AFF290(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
