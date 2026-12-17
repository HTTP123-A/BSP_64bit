// xsound7de760e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsound7de760e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xsound7de760e {
namespace {
// 7DE760
void PlaneSoundSet_ForEachSlot18(PlaneSoundSet* self, s32 arg1, float x2) {
    auto* child_C = self->field_C.get();
    auto* p = child_C + self->field_10;
    for (; child_C != p; ++child_C) {
        auto* child_C2 = (*child_C).get();
        if (child_C2) callVirtual(child_C2, 6, {arg1, x2});
    }
    auto* child_18 = self->field_18.get();
    auto* p2 = child_18 + self->field_1C;
    for (; child_18 != p2; ++child_18) callVirtual((*child_18).get(), 6, {arg1, x2});
}

// 7F7490
void PlayerRecord_StampVoiceTime(PlayerRecord* self, s32 arg1) {
    if (u8(arg1) != 0) self->field_8C = g_E188A8->field_64C;
}

// 869E10
bool EffectSound_AnySampleFlag15(EffectSound* self) {
    auto* child_0 = self->field_20.field_0.get();
    auto* object = advance(child_0, self->field_24 * 4);
    for (; child_0 != object; child_0 = advance(child_0, 4)) {
        auto* options = exe::SoundSample_GetOptions(child_0->soundSample_0);
        if (options->field_15 != 0) return true;
    }
    return false;
}

// 86A740
bool EffectSound_AdmitAtPosition(EffectSound* self, Vec3* to, Transform* transform) {
    if (self->field_2C != 0) return true;
    if (!(transform->flags & 2)) exe::Transform_RefreshWorldMatrix(transform);
    const float x_124 = transform->field_124;
    const float x_128 = transform->field_128;
    Vector3 vector3{};
    vector3.field_0 = to->x - transform->field_120;
    vector3.field_4 = to->y - x_124;
    vector3.field_8 = to->z - x_128;
    const float lengthFloatThreshold = exe::Vector3_LengthFloatThreshold(&vector3);
    auto* child_0 = self->field_20.field_0.get();
    auto* object = advance(child_0, self->field_24 * 4);
    for (; child_0 != object; child_0 = advance(child_0, 4)) {
        if (exe::SoundSample_HasResourceWord08_Provisional(child_0->soundSample_0)) return true;
        auto* options = exe::SoundSample_GetOptions(child_0->soundSample_0);
        if (options->field_15 != 0) return true;
        float x_10{};
        if (options->field_20 == 0) {
            x_10 = options->field_C * 128.0f;
        }
        else {
            x_10 = options->field_10;
        }
        if (x_10 > lengthFloatThreshold) return true;
    }
    return false;
}

// 86EF60
// to polish: 34 places without a name
s32 EffectSound_ReadLua(EffectSound* self, u32 extra, LuaObject* luaObject) {
    exe::EffectComponent_ReadLuaBase(self, luaObject);
    struct { String part; u8 rest[96]; } string_{};
    String& string = string_.part;
    exe::LuaObject_GetByName(luaObject, advance(&string, 24), kText_SampleTable);
    string.length = 0;
    string.characters.address = 0;
    Ref<Object_14> local{};
    if (!exe::LuaObject_IsTable(advance(&string, 24))) {
        const s32 string2 = exe::LuaObject_GetString(exe::LuaObject_GetByName(luaObject, advance(&string, 44), kText_Sample));
        s32 value{};
        if (string2 == 0) {
            value = 0;
        }
        else {
            value = s32(std::strlen(as<char>(pointer<void>(string2))));
        }
        exe::NativeString_Resize(&string, value, 0);
        auto* characters = string.characters.get();
        if (characters) characters = as<char>(std::memcpy(characters, pointer<void>(string2), u32(string.length)));
        exe::LuaObject_Destruct(advance(&string, 44), characters);
        exe::EffectSoundSamples_AppendRetained(&self->field_20, exe::SoundSampleCache_AcquireByName(g_F8BBE8, &local, &string));
        auto* local2 = local.get();
        if (local2 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&local2->field_4}) == 0) callVirtual(local2, 0);
    }
    else {
        const bool isNil = exe::LuaObject_IsNil(exe::LuaObject_GetByIndex(advance(&string, 24), advance(&string, 44), 1));
        extra = (extra & 0xFFFFFF00u) | isNil;
        exe::LuaObject_Destruct(advance(&string, 44), isNil);
        s32 value2 = 1;
        while (u8(extra) == 0) {
            const s32 string3 = exe::LuaObject_GetString(exe::LuaObject_GetByIndex(advance(&string, 24), advance(&string, 44), value2));
            s32 value3{};
            if (string3 == 0) {
                value3 = 0;
            }
            else {
                value3 = s32(std::strlen(as<char>(pointer<void>(string3))));
            }
            exe::NativeString_Resize(&string, value3, 0);
            auto* characters2 = string.characters.get();
            if (characters2) characters2 = as<char>(std::memcpy(characters2, pointer<void>(string3), u32(string.length)));
            exe::LuaObject_Destruct(advance(&string, 44), characters2);
            exe::EffectSoundSamples_AppendRetained(&self->field_20, exe::SoundSampleCache_AcquireByName(g_F8BBE8, &local, &string));
            auto* local3 = local.get();
            if (local3) {
                letGo(local3);
                local.address = 0;
            }
            ++value2;
            const bool isNil2 = exe::LuaObject_IsNil(exe::LuaObject_GetByIndex(advance(&string, 24), advance(&string, 44), value2));
            extra = (extra & 0xFFFFFF00u) | isNil2;
            exe::LuaObject_Destruct(advance(&string, 44), isNil2);
        }
    }
    self->field_38 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject, advance(&string, 44), kText_PitchRnd), 0);
    exe::LuaObject_Destruct(advance(&string, 44), 0);
    const s32 string4 = exe::LuaObject_GetString(exe::LuaObject_GetByName(luaObject, advance(&string, 44), kText_Category));
    advance(&string, 8)->construct(pointer<char>(string4));
    char* p = pointer<char>(at<s32>(&string, 12));
    exe::LuaObject_Destruct(advance(&string, 44), p);
    self->field_30 = exe::SoundManager_FindClassByName(g_F8BBD8, advance(&string, 8));
    exe::LuaObject_Destruct(advance(&string, 64), exe::LuaObject_ConstructStringOrDefault(exe::LuaObject_GetByName(luaObject, advance(&string, 64), kText_SoundType), extra, advance(&string, 16), kText_Normal));
    self->field_34 = exe::SoundManager_FindTypeByName(g_F8BBD8, advance(&string, 16));
    const bool boolean = exe::LuaObject_GetBoolean(exe::LuaObject_GetByName(luaObject, advance(&string, 84), kText_Persistent));
    self->field_2C = boolean;
    exe::LuaObject_Destruct(advance(&string, 84), boolean);
    char* returnBlock = pointer<char>(at<s32>(&string, 20));
    if (returnBlock) {
        SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(at<s32>(&string, 16) + 1);
        auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool);
        returnBlock = exe::SizedStoragePool_ReturnBlock(singleton, singleton, returnBlock, sizedStoragePool, 1);
    }
    advance(&string, 8)->destroy();
    string.destroy();
    return exe::LuaObject_Destruct(advance(&string, 24), returnBlock);
}

// 86FA90
void EffectSound_Destruct(EffectSound* self) {
    self->field_0 = kTable_EffectSound;
    auto* effectSoundSamples = &self->field_20;
    exe::EffectSoundSamples_Resize(effectSoundSamples, 0);
    exe::free(effectSoundSamples->field_0);
    exe::EffectComponent_Destruct(self);
}

// ---- functions whose arguments come in registers
void enter_86EF60(Cpu& c) { enterPrivate(c, 1, [&] { return EffectSound_ReadLua(incoming<EffectSound*>(c.ecx), incoming<u32>(c.ebx), incomingArgument<LuaObject*>(c, 0)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::BSP_PlaneSoundSet_ForEachSlot18), "auto_sound", "PlaneSoundSet_ForEachSlot18", GAME_MEMBER(PlaneSoundSet_ForEachSlot18)},
    {EXE_ROW(fn::sound::BSP_PlayerRecord_StampVoiceTime), "auto_sound", "PlayerRecord_StampVoiceTime", GAME_MEMBER(PlayerRecord_StampVoiceTime)},
    {EXE_ROW(fn::sound::EffectSound_AnySampleFlag15), "auto_sound", "EffectSound_AnySampleFlag15", GAME_MEMBER(EffectSound_AnySampleFlag15)},
    {EXE_ROW(fn::sound::EffectSound_AdmitAtPosition), "auto_sound", "EffectSound_AdmitAtPosition", GAME_MEMBER(EffectSound_AdmitAtPosition)},
    {s32(game::exe::fn::script::BSP_EffectSound_ReadLua), "auto_sound", "EffectSound_ReadLua", enter_86EF60},
    {EXE_ROW(fn::sound::EffectSound_Destruct), "auto_sound", "EffectSound_Destruct", GAME_MEMBER(EffectSound_Destruct)},
};
extern "C" const x32::Fn k3a_007DE760 = GAME_MEMBER(PlaneSoundSet_ForEachSlot18); extern "C" void k3_007DE760(x32::Cpu& c) { k3a_007DE760(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007F7490 = GAME_MEMBER(PlayerRecord_StampVoiceTime); extern "C" void k3_007F7490(x32::Cpu& c) { k3a_007F7490(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
