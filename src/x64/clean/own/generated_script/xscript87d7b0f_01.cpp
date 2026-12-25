// xscript87d7b0f_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscript87d7b0f_calls.h"

namespace game::xscript87d7b0f {
namespace {
// 87D7B0
// to polish: 439 places without a name, long
void GlobalConfig_LoadFromLuaGlobals(GlobalConfig* self) {
    struct { LuaStateOwner part; u8 rest[1224]; } luaStateOwner_{};
    LuaStateOwner& luaStateOwner = luaStateOwner_.part;
    exe::LuaStateOwner_Construct(&luaStateOwner);
    exe::LuaStateOwner_Open(&luaStateOwner, 1);
    struct { String part; u8 rest[592]; } string_{};
    String& string = string_.part;
    string.construct(pointer<char>(kText_Scripts_datatables_Globals_lua));
    exe::LuaStateOwner_RunScriptWithOverrides(&luaStateOwner, &string, 0);
    string.destroy();
    exe::LuaObject_Destruct(advance(&string, 580), exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(&luaStateOwner, advance(&string, 580)), advance(&string, 76), kText_Globals));
    self->lookSensitivity = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 76), advance(&string, 36), kText_UnitCameraSpeedMul));
    exe::LuaObject_Destruct(advance(&string, 36), 0);
    self->field_8 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 76), advance(&string, 36), kText_LimboMinTime));
    exe::LuaObject_Destruct(advance(&string, 36), 0);
    exe::LuaObject_GetByName(advance(&string, 76), advance(&string, 56), kText_ExtraEffects);
    exe::LuaObject_Construct(advance(&string, 116));
    exe::LuaObject_Construct(advance(&string, 136));
    exe::LuaObject_IterateFirst(advance(&string, 56), advance(&string, 116), advance(&string, 136));
    while (!exe::LuaObject_IsUnbound(advance(&string, 116))) {
        const s32 string2 = exe::LuaObject_GetString(advance(&string, 136));
        string.length = 0;
        string.characters.address = 0;
        exe::NativeString_Resize(&string, s32(std::strlen(as<char>(pointer<void>(string2)))), 1);
        const s32 characters = string.characters.address;
        const s32 length2 = string.length;
        if (characters != 0) std::memcpy(pointer<void>(characters), pointer<void>(string2), u32(length2 + 1));
        exe::STL_CheckedNativeStringVector_Append(&self->field_C, &string);
        if (characters != 0) {
            auto* singleton = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
        }
        exe::LuaObject_IterateNext(advance(&string, 56), advance(&string, 116), advance(&string, 136));
    }
    exe::LuaObject_Destruct(advance(&string, 36), exe::LuaObject_Assign(advance(&string, 56), exe::LuaObject_GetByName(advance(&string, 76), advance(&string, 36), kText_Difficulty)));
    exe::LuaObject_GetByName(advance(&string, 56), advance(&string, 156), kText_HPMultipliers);
    exe::LuaObject_GetByName(advance(&string, 56), advance(&string, 256), kText_ScoreMultipliers);
    exe::LuaObject_GetByName(advance(&string, 56), advance(&string, 296), kText_LockRadiusMultipliers);
    exe::LuaObject_GetByName(advance(&string, 56), advance(&string, 276), kText_PlayerCheatMultipliers);
    const bool isNil = exe::LuaObject_IsNil(exe::LuaObject_GetByIndex(advance(&string, 156), advance(&string, 36), 1));
    at<u8>(&string, 35) = !isNil;
    exe::LuaObject_Destruct(advance(&string, 36), isNil);
    s32 value = 1;
    while (at<u8>(&string, 35) != 0) {
        const float number = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(advance(&string, 156), advance(&string, 36), value));
        const u32 value_4 = self->field_1C.field_4;
        auto* object = &self->field_1C;
        at<float>(&string, 8) = 1.0f / number;
        const u32 value2 = value_4 != 0u ? u32(object->field_8 - s32(value_4) >> 2) : 0u;
        s32 insertOne{};
        if (value_4 != 0u && value2 < u32(object->field_C - s32(value_4) >> 2)) {
            const s32 value_8 = object->field_8;
            at<float>(pointer<char>(value_8), 0) = at<float>(&string, 8);
            insertOne = value_8 + 4;
            object->field_8 = insertOne;
        }
        else {
            s32 value_82 = object->field_8;
            string.length = value_82;
            checked::checkIteratorRange(u32(value_4), u32(value_82));
            insertOne = exe::STL_CheckedFloatVector_InsertOne(object, advance(&string, 316), object, value_82, advance(&string, 8));
        }
        exe::LuaObject_Destruct(advance(&string, 36), insertOne);
        at<float>(&string, 8) = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(advance(&string, 256), advance(&string, 36), value));
        const s32 value_42 = self->field_2C.field_4;
        auto* object2 = &self->field_2C;
        const u32 value3 = value_42 != 0 ? u32(object2->field_8 - value_42 >> 2) : 0u;
        s32 insertOne2{};
        if (value_42 != 0 && value3 < u32(object2->field_C - value_42 >> 2)) {
            const s32 value_83 = object2->field_8;
            at<float>(pointer<char>(value_83), 0) = at<float>(&string, 8);
            insertOne2 = value_83 + 4;
            object2->field_8 = insertOne2;
        }
        else {
            const s32 value_84 = object2->field_8;
            string.length = value_84;
            checked::checkIteratorRange(u32(value_42), u32(value_84));
            insertOne2 = exe::STL_CheckedFloatVector_InsertOne(object2, advance(&string, 332), object2, string.length, advance(&string, 8));
        }
        exe::LuaObject_Destruct(advance(&string, 36), insertOne2);
        at<float>(&string, 8) = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(advance(&string, 296), advance(&string, 36), value));
        const u32 value_43 = self->field_3C.field_4;
        auto* object3 = &self->field_3C;
        const u32 value4 = value_43 != 0u ? u32(object3->field_8 - s32(value_43) >> 2) : 0u;
        s32 insertOne3{};
        if (value_43 != 0u && value4 < u32(object3->field_C - s32(value_43) >> 2)) {
            const s32 value_85 = object3->field_8;
            at<float>(pointer<char>(value_85), 0) = at<float>(&string, 8);
            insertOne3 = value_85 + 4;
            object3->field_8 = insertOne3;
        }
        else {
            s32 value_86 = object3->field_8;
            string.length = value_86;
            checked::checkIteratorRange(u32(value_43), u32(value_86));
            insertOne3 = exe::STL_CheckedFloatVector_InsertOne(object3, advance(&string, 324), object3, value_86, advance(&string, 8));
        }
        exe::LuaObject_Destruct(advance(&string, 36), insertOne3);
        const float number2 = exe::LuaObject_GetNumber(exe::LuaObject_GetByIndex(advance(&string, 276), advance(&string, 36), value));
        const s32 value_50 = self->field_50;
        at<float>(&string, 8) = 1.0f / number2;
        const u32 value5 = value_50 != 0 ? u32(self->field_54 - value_50 >> 2) : 0u;
        s32 insertOne4{};
        if (value_50 != 0 && value5 < u32(self->field_58 - value_50 >> 2)) {
            const s32 value_54 = self->field_54;
            at<float>(pointer<char>(value_54), 0) = at<float>(&string, 8);
            insertOne4 = value_54 + 4;
            self->field_54 = insertOne4;
        }
        else {
            const s32 value_542 = self->field_54;
            void* p = &self->field_4C;
            checked::checkIteratorRange(u32(value_50), u32(value_542));
            insertOne4 = exe::STL_CheckedFloatVector_InsertOne(p, advance(&string, 12), p, value_542, advance(&string, 8));
        }
        exe::LuaObject_Destruct(advance(&string, 36), insertOne4);
        ++value;
        const bool isNil2 = exe::LuaObject_IsNil(exe::LuaObject_GetByIndex(advance(&string, 156), advance(&string, 36), value));
        at<u8>(&string, 35) = !isNil2;
        exe::LuaObject_Destruct(advance(&string, 36), isNil2);
    }
    for (void* list : {static_cast<void*>(&self->field_1C), static_cast<void*>(&self->field_2C), static_cast<void*>(&self->field_3C), static_cast<void*>(&self->field_4C)}) {   // memreview: one number for each difficulty
        while (s32(at<s32>(list, 8) - at<s32>(list, 4)) / 4 < 3) {
            x32::glog("Globals.Difficulty: a list of multipliers has fewer than 3 numbers, 1 is taken");
            at<float>(&string, 8) = 1.0f;
            exe::STL_CheckedFloatVector_InsertOne(list, advance(&string, 332), list, at<s32>(list, 8), advance(&string, 8));
        }
    }
    self->field_5C = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(advance(&string, 56), advance(&string, 36), kText_LockRadiusZoomModifier), s32(floatBits(0.8f)));
    exe::LuaObject_Destruct(advance(&string, 36), 0);
    exe::LuaObject_Destruct(advance(&string, 36), exe::LuaObject_Assign(advance(&string, 56), exe::LuaObject_GetByName(advance(&string, 76), advance(&string, 36), kText_Damage)));
    self->field_60 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 56), advance(&string, 36), kText_Yellow));
    exe::LuaObject_Destruct(advance(&string, 36), 0);
    self->field_64 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 56), advance(&string, 36), kText_Red));
    exe::LuaObject_Destruct(advance(&string, 36), 0);
    self->field_68 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 56), advance(&string, 36), kText_MalfunctionRepairTreshold));
    exe::LuaObject_Destruct(advance(&string, 36), 0);
    exe::LuaObject_Destruct(advance(&string, 36), exe::LuaObject_Assign(advance(&string, 56), exe::LuaObject_GetByName(advance(&string, 76), advance(&string, 36), kText_Minimap)));
    self->field_6C = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 56), advance(&string, 36), kText_MinimapRange));
    exe::LuaObject_Destruct(advance(&string, 36), 0);
    self->field_70 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 56), advance(&string, 36), kText_VisibilityRange));
    exe::LuaObject_Destruct(advance(&string, 36), 0);
    exe::LuaObject_Destruct(advance(&string, 36), exe::LuaObject_Assign(advance(&string, 56), exe::LuaObject_GetByName(advance(&string, 76), advance(&string, 36), kText_CameraShake)));
    self->field_74 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 56), advance(&string, 36), kText_GlobalMultiplier));
    exe::LuaObject_Destruct(advance(&string, 36), 0);
    self->field_78 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 56), advance(&string, 36), kText_StrengthMax));
    exe::LuaObject_Destruct(advance(&string, 36), 0);
    self->field_7C = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 56), advance(&string, 36), kText_Decay));
    exe::LuaObject_Destruct(advance(&string, 36), 0);
    exe::LuaObject_Destruct(advance(&string, 36), exe::LuaObject_Assign(advance(&string, 56), exe::LuaObject_GetByName(advance(&string, 76), advance(&string, 36), kText_WarningScrollSpeeds)));
    self->field_80 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 56), advance(&string, 36), kText_actual));
    exe::LuaObject_Destruct(advance(&string, 36), 0);
    self->field_84 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 56), advance(&string, 36), kText_history));
    exe::LuaObject_Destruct(advance(&string, 36), 0);
    exe::LuaObject_Destruct(advance(&string, 36), exe::LuaObject_Assign(advance(&string, 56), exe::LuaObject_GetByName(advance(&string, 76), advance(&string, 36), kText_WeaponSystems)));
    self->field_88 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 56), advance(&string, 36), kText_WeaponDirectorThinkTime));
    exe::LuaObject_Destruct(advance(&string, 36), 0);
    self->field_8C = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 56), advance(&string, 36), kText_SafeToFireCacheTimeOut));
    exe::LuaObject_Destruct(advance(&string, 36), 0);
    exe::LuaObject_Destruct(advance(&string, 36), exe::LuaObject_Assign(advance(&string, 56), exe::LuaObject_GetByName(advance(&string, 76), advance(&string, 36), kText_LineOfSight)));
    self->field_A0 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 56), advance(&string, 36), kText_VisibleTimeOut));
    exe::LuaObject_Destruct(advance(&string, 36), 0);
    self->field_A4 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 56), advance(&string, 36), kText_InvisibleTimeOut));
    exe::LuaObject_Destruct(advance(&string, 36), 0);
    self->field_90 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(advance(&string, 56), advance(&string, 36), kText_TargetHeightAdd), 5.0f);
    exe::LuaObject_Destruct(advance(&string, 36), 0);
    self->field_94 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(advance(&string, 56), advance(&string, 36), kText_ViewerHeightAdd), 5.0f);
    exe::LuaObject_Destruct(advance(&string, 36), 0);
    self->field_98 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(advance(&string, 56), advance(&string, 36), kText_TargetHeightMul), 0);
    exe::LuaObject_Destruct(advance(&string, 36), 0);
    self->field_9C = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(advance(&string, 56), advance(&string, 36), kText_ViewerHeightMul), 0);
    exe::LuaObject_Destruct(advance(&string, 36), 0);
    exe::LuaObject_Destruct(advance(&string, 36), exe::LuaObject_Assign(advance(&string, 56), exe::LuaObject_GetByName(advance(&string, 76), advance(&string, 36), kText_KillReasonMessages)));
    const s32 string3 = exe::LuaObject_GetString(exe::LuaObject_GetByName(advance(&string, 56), advance(&string, 36), kText_harm));
    SizedStoragePool* sizedStoragePool{};
    if (string3 == 0) {
        sizedStoragePool = nullptr;
    }
    else {
        sizedStoragePool = pointer<SizedStoragePool>(s32(std::strlen(as<char>(pointer<void>(string3)))));
    }
    auto* limboTexts = self->limboTexts.get();
    if (sizedStoragePool != limboTexts) {
        if (!sizedStoragePool) {
            const s32 value_AC = self->field_AC;
            if (value_AC != 0) {
                auto* sizedStoragePool2 = advance(limboTexts, 1);
                auto* singleton2 = exe::SizedStoragePool_GetSingleton(sizedStoragePool2);
                exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, value_AC, sizedStoragePool2, 1);
            }
            self->field_AC = 0;
            self->limboTexts.address = 0;
        }
        else {
            const s32 allocateBlock = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(limboTexts), advance(sizedStoragePool, 1), 1);
            auto* limboTexts2 = self->limboTexts.get();
            string.length = allocateBlock;
            const s32 value_AC2 = self->field_AC;
            if (value_AC2 != 0) {
                auto* sizedStoragePool3 = advance(limboTexts2, 1);
                auto* singleton3 = exe::SizedStoragePool_GetSingleton(sizedStoragePool3);
                exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, value_AC2, sizedStoragePool3, 1);
            }
            const s32 length3 = string.length;
            self->field_AC = length3;
            self->limboTexts.address = addressOf(sizedStoragePool);
            pointer<char>(length3)[s32(addressOf(sizedStoragePool))] = 0;
        }
    }
    s32 value_AC3 = self->field_AC;
    if (value_AC3 != 0) {
        value_AC3 = addressOf(std::memcpy(pointer<void>(value_AC3), pointer<void>(string3), self->limboTexts.address));
    }
    exe::LuaObject_Destruct(advance(&string, 36), value_AC3);
    s32 string4 = exe::LuaObject_GetString(exe::LuaObject_GetByName(advance(&string, 56), advance(&string, 12), kText_soft));
    string.length = string4;
    SizedStoragePool* sizedStoragePool4{};
    if (string4 == 0) {
        sizedStoragePool4 = nullptr;
    }
    else {
        sizedStoragePool4 = pointer<SizedStoragePool>(s32(std::strlen(as<char>(pointer<void>(string4)))));
    }
    auto* sizedStoragePool_B8 = self->sizedStoragePool_B8.get();
    if (sizedStoragePool4 != sizedStoragePool_B8) {
        if (!sizedStoragePool4) {
            const s32 value_BC = self->field_BC;
            if (value_BC != 0) {
                auto* sizedStoragePool5 = advance(sizedStoragePool_B8, 1);
                auto* singleton4 = exe::SizedStoragePool_GetSingleton(sizedStoragePool5);
                exe::SizedStoragePool_ReturnBlock(singleton4, singleton4, value_BC, sizedStoragePool5, 1);
            }
            self->field_BC = 0;
            self->sizedStoragePool_B8.address = 0;
        }
        else {
            const s32 allocateBlock2 = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(sizedStoragePool_B8), advance(sizedStoragePool4, 1), 1);
            auto* sizedStoragePool_B82 = self->sizedStoragePool_B8.get();
            const s32 value_BC2 = self->field_BC;
            if (value_BC2 != 0) {
                auto* sizedStoragePool6 = advance(sizedStoragePool_B82, 1);
                auto* singleton5 = exe::SizedStoragePool_GetSingleton(sizedStoragePool6);
                exe::SizedStoragePool_ReturnBlock(singleton5, singleton5, value_BC2, sizedStoragePool6, 1);
            }
            self->field_BC = allocateBlock2;
            self->sizedStoragePool_B8.address = addressOf(sizedStoragePool4);
            sizedStoragePool4->config[allocateBlock2] = 0;
            string4 = string.length;
        }
    }
    s32 value_BC3 = self->field_BC;
    if (value_BC3 != 0) {
        value_BC3 = addressOf(std::memcpy(pointer<void>(value_BC3), pointer<void>(string4), self->sizedStoragePool_B8.address));
    }
    exe::LuaObject_Destruct(advance(&string, 12), value_BC3);
    s32 string5 = exe::LuaObject_GetString(exe::LuaObject_GetByName(advance(&string, 56), advance(&string, 36), kText_landed));
    string.length = string5;
    SizedStoragePool* sizedStoragePool7{};
    if (string5 == 0) {
        sizedStoragePool7 = nullptr;
    }
    else {
        sizedStoragePool7 = pointer<SizedStoragePool>(s32(std::strlen(as<char>(pointer<void>(string5)))));
    }
    auto* sizedStoragePool_B0 = self->sizedStoragePool_B0.get();
    if (sizedStoragePool7 != sizedStoragePool_B0) {
        if (!sizedStoragePool7) {
            const s32 value_B4 = self->field_B4;
            if (value_B4 != 0) {
                auto* sizedStoragePool8 = advance(sizedStoragePool_B0, 1);
                auto* singleton6 = exe::SizedStoragePool_GetSingleton(sizedStoragePool8);
                exe::SizedStoragePool_ReturnBlock(singleton6, singleton6, value_B4, sizedStoragePool8, 1);
            }
            self->field_B4 = 0;
            self->sizedStoragePool_B0.address = 0;
        }
        else {
            const s32 allocateBlock3 = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(sizedStoragePool_B0), advance(sizedStoragePool7, 1), 1);
            auto* sizedStoragePool_B02 = self->sizedStoragePool_B0.get();
            const s32 value_B42 = self->field_B4;
            if (value_B42 != 0) {
                auto* sizedStoragePool9 = advance(sizedStoragePool_B02, 1);
                auto* singleton7 = exe::SizedStoragePool_GetSingleton(sizedStoragePool9);
                exe::SizedStoragePool_ReturnBlock(singleton7, singleton7, value_B42, sizedStoragePool9, 1);
            }
            self->field_B4 = allocateBlock3;
            self->sizedStoragePool_B0.address = addressOf(sizedStoragePool7);
            sizedStoragePool7->config[allocateBlock3] = 0;
            string5 = string.length;
        }
    }
    s32 value_B43 = self->field_B4;
    if (value_B43 != 0) {
        value_B43 = addressOf(std::memcpy(pointer<void>(value_B43), pointer<void>(string5), self->sizedStoragePool_B0.address));
    }
    exe::LuaObject_Destruct(advance(&string, 36), value_B43);
    s32 string6 = exe::LuaObject_GetString(exe::LuaObject_GetByName(advance(&string, 56), advance(&string, 12), kText_exited));
    string.length = string6;
    SizedStoragePool* sizedStoragePool10{};
    if (string6 == 0) {
        sizedStoragePool10 = nullptr;
    }
    else {
        sizedStoragePool10 = pointer<SizedStoragePool>(s32(std::strlen(as<char>(pointer<void>(string6)))));
    }
    auto* sizedStoragePool_C0 = self->sizedStoragePool_C0.get();
    if (sizedStoragePool10 != sizedStoragePool_C0) {
        if (!sizedStoragePool10) {
            const s32 value_C4 = self->field_C4;
            if (value_C4 != 0) {
                auto* sizedStoragePool11 = advance(sizedStoragePool_C0, 1);
                auto* singleton8 = exe::SizedStoragePool_GetSingleton(sizedStoragePool11);
                exe::SizedStoragePool_ReturnBlock(singleton8, singleton8, value_C4, sizedStoragePool11, 1);
            }
            self->field_C4 = 0;
            self->sizedStoragePool_C0.address = 0;
        }
        else {
            const s32 allocateBlock4 = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(sizedStoragePool_C0), advance(sizedStoragePool10, 1), 1);
            auto* sizedStoragePool_C02 = self->sizedStoragePool_C0.get();
            const s32 value_C42 = self->field_C4;
            if (value_C42 != 0) {
                auto* sizedStoragePool12 = advance(sizedStoragePool_C02, 1);
                auto* singleton9 = exe::SizedStoragePool_GetSingleton(sizedStoragePool12);
                exe::SizedStoragePool_ReturnBlock(singleton9, singleton9, value_C42, sizedStoragePool12, 1);
            }
            self->field_C4 = allocateBlock4;
            self->sizedStoragePool_C0.address = addressOf(sizedStoragePool10);
            sizedStoragePool10->config[allocateBlock4] = 0;
            string6 = string.length;
        }
    }
    s32 value_C43 = self->field_C4;
    if (value_C43 != 0) {
        value_C43 = addressOf(std::memcpy(pointer<void>(value_C43), pointer<void>(string6), self->sizedStoragePool_C0.address));
    }
    exe::LuaObject_Destruct(advance(&string, 12), value_C43);
    s32 string7 = exe::LuaObject_GetString(exe::LuaObject_GetByName(advance(&string, 56), advance(&string, 36), kText_captured));
    string.length = string7;
    SizedStoragePool* sizedStoragePool13{};
    if (string7 == 0) {
        sizedStoragePool13 = nullptr;
    }
    else {
        sizedStoragePool13 = pointer<SizedStoragePool>(s32(std::strlen(as<char>(pointer<void>(string7)))));
    }
    auto* sizedStoragePool_C8 = self->sizedStoragePool_C8.get();
    if (sizedStoragePool13 != sizedStoragePool_C8) {
        if (!sizedStoragePool13) {
            const s32 value_CC = self->field_CC;
            if (value_CC != 0) {
                auto* sizedStoragePool14 = advance(sizedStoragePool_C8, 1);
                auto* singleton10 = exe::SizedStoragePool_GetSingleton(sizedStoragePool14);
                exe::SizedStoragePool_ReturnBlock(singleton10, singleton10, value_CC, sizedStoragePool14, 1);
            }
            self->field_CC = 0;
            self->sizedStoragePool_C8.address = 0;
        }
        else {
            const s32 allocateBlock5 = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(sizedStoragePool_C8), advance(sizedStoragePool13, 1), 1);
            auto* sizedStoragePool_C82 = self->sizedStoragePool_C8.get();
            const s32 value_CC2 = self->field_CC;
            if (value_CC2 != 0) {
                auto* sizedStoragePool15 = advance(sizedStoragePool_C82, 1);
                auto* singleton11 = exe::SizedStoragePool_GetSingleton(sizedStoragePool15);
                exe::SizedStoragePool_ReturnBlock(singleton11, singleton11, value_CC2, sizedStoragePool15, 1);
            }
            self->field_CC = allocateBlock5;
            self->sizedStoragePool_C8.address = addressOf(sizedStoragePool13);
            sizedStoragePool13->config[allocateBlock5] = 0;
            string7 = string.length;
        }
    }
    s32 value_CC3 = self->field_CC;
    if (value_CC3 != 0) {
        value_CC3 = addressOf(std::memcpy(pointer<void>(value_CC3), pointer<void>(string7), self->sizedStoragePool_C8.address));
    }
    exe::LuaObject_Destruct(advance(&string, 36), value_CC3);
    s32 string8 = exe::LuaObject_GetString(exe::LuaObject_GetByName(advance(&string, 56), advance(&string, 12), kText_sold));
    string.length = string8;
    SizedStoragePool* sizedStoragePool16{};
    if (string8 == 0) {
        sizedStoragePool16 = nullptr;
    }
    else {
        sizedStoragePool16 = pointer<SizedStoragePool>(s32(std::strlen(as<char>(pointer<void>(string8)))));
    }
    auto* sizedStoragePool_D0 = self->sizedStoragePool_D0.get();
    if (sizedStoragePool16 != sizedStoragePool_D0) {
        if (!sizedStoragePool16) {
            const s32 value_D4 = self->field_D4;
            if (value_D4 != 0) {
                auto* sizedStoragePool17 = advance(sizedStoragePool_D0, 1);
                auto* singleton12 = exe::SizedStoragePool_GetSingleton(sizedStoragePool17);
                exe::SizedStoragePool_ReturnBlock(singleton12, singleton12, value_D4, sizedStoragePool17, 1);
            }
            self->field_D4 = 0;
            self->sizedStoragePool_D0.address = 0;
        }
        else {
            const s32 allocateBlock6 = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(sizedStoragePool_D0), advance(sizedStoragePool16, 1), 1);
            auto* sizedStoragePool_D02 = self->sizedStoragePool_D0.get();
            const s32 value_D42 = self->field_D4;
            if (value_D42 != 0) {
                auto* sizedStoragePool18 = advance(sizedStoragePool_D02, 1);
                auto* singleton13 = exe::SizedStoragePool_GetSingleton(sizedStoragePool18);
                exe::SizedStoragePool_ReturnBlock(singleton13, singleton13, value_D42, sizedStoragePool18, 1);
            }
            self->field_D4 = allocateBlock6;
            self->sizedStoragePool_D0.address = addressOf(sizedStoragePool16);
            sizedStoragePool16->config[allocateBlock6] = 0;
            string8 = string.length;
        }
    }
    s32 value_D43 = self->field_D4;
    if (value_D43 != 0) {
        value_D43 = addressOf(std::memcpy(pointer<void>(value_D43), pointer<void>(string8), self->sizedStoragePool_D0.address));
    }
    exe::LuaObject_Destruct(advance(&string, 12), value_D43);
    s32 string9 = exe::LuaObject_GetString(exe::LuaObject_GetByName(advance(&string, 56), advance(&string, 36), kText_other));
    string.length = string9;
    SizedStoragePool* sizedStoragePool19{};
    if (string9 == 0) {
        sizedStoragePool19 = nullptr;
    }
    else {
        sizedStoragePool19 = pointer<SizedStoragePool>(s32(std::strlen(as<char>(pointer<void>(string9)))));
    }
    auto* sizedStoragePool_D8 = self->sizedStoragePool_D8.get();
    if (sizedStoragePool19 != sizedStoragePool_D8) {
        if (!sizedStoragePool19) {
            const s32 value_DC = self->field_DC;
            if (value_DC != 0) {
                auto* sizedStoragePool20 = advance(sizedStoragePool_D8, 1);
                auto* singleton14 = exe::SizedStoragePool_GetSingleton(sizedStoragePool20);
                exe::SizedStoragePool_ReturnBlock(singleton14, singleton14, value_DC, sizedStoragePool20, 1);
            }
            self->field_DC = 0;
            self->sizedStoragePool_D8.address = 0;
        }
        else {
            const s32 allocateBlock7 = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(sizedStoragePool_D8), advance(sizedStoragePool19, 1), 1);
            auto* sizedStoragePool_D82 = self->sizedStoragePool_D8.get();
            const s32 value_DC2 = self->field_DC;
            if (value_DC2 != 0) {
                auto* sizedStoragePool21 = advance(sizedStoragePool_D82, 1);
                auto* singleton15 = exe::SizedStoragePool_GetSingleton(sizedStoragePool21);
                exe::SizedStoragePool_ReturnBlock(singleton15, singleton15, value_DC2, sizedStoragePool21, 1);
            }
            self->field_DC = allocateBlock7;
            self->sizedStoragePool_D8.address = addressOf(sizedStoragePool19);
            sizedStoragePool19->config[allocateBlock7] = 0;
            string9 = string.length;
        }
    }
    s32 value_DC3 = self->field_DC;
    if (value_DC3 != 0) {
        value_DC3 = addressOf(std::memcpy(pointer<void>(value_DC3), pointer<void>(string9), self->sizedStoragePool_D8.address));
    }
    exe::LuaObject_Destruct(advance(&string, 36), value_DC3);
    self->field_E0 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 76), advance(&string, 12), kText_BlackoutDefaultTime));
    exe::LuaObject_Destruct(advance(&string, 12), 0);
    exe::LuaObject_Destruct(advance(&string, 500), exe::LuaObject_Assign(advance(&string, 56), exe::LuaObject_GetByName(advance(&string, 76), advance(&string, 500), kText_TargetMarkers)));
    string.length = bitsOf(exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 56), advance(&string, 540), kText_MarkTargetsRadius)));
    const float length4 = floatOf(string.length);
    self->field_E4 = length4 * length4;
    exe::LuaObject_Destruct(advance(&string, 540), 0);
    self->field_E8 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 56), advance(&string, 340), kText_NormalSizeDist));
    exe::LuaObject_Destruct(advance(&string, 340), 0);
    char local2[20]{};
    self->field_EC = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 56), local2, kText_MinIconZoom));
    exe::LuaObject_Destruct(local2, 0);
    char local4[20]{};
    self->field_F0 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 56), local4, kText_MaxIconZoom));
    exe::LuaObject_Destruct(local4, 0);
    char local5[20]{};
    exe::LuaObject_Destruct(local5, exe::LuaObject_Assign(advance(&string, 56), exe::LuaObject_GetByName(advance(&string, 76), local5, kText_FOVs)));
    self->field_F4 = 1.0f;
    const float number3 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 56), advance(&string, 400), kText_Ship));
    self->field_F8 = number3 * 3.1415927f / 1.8e+02f / g_F889B4;
    exe::LuaObject_Destruct(advance(&string, 400), 0);
    const float number4 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 56), advance(&string, 560), kText_Plane));
    self->field_FC = number4 * 3.1415927f / 1.8e+02f / g_F889B4;
    exe::LuaObject_Destruct(advance(&string, 560), 0);
    self->field_100 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 76), advance(&string, 440), kText_UnitSellTime));
    exe::LuaObject_Destruct(advance(&string, 440), 0);
    char local3[20]{};
    self->field_104 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 76), local3, kText_UnitSellTimeSingle));
    exe::LuaObject_Destruct(local3, 0);
    exe::LuaObject_Destruct(advance(&string, 480), exe::LuaObject_Assign(advance(&string, 56), exe::LuaObject_GetByName(advance(&string, 76), advance(&string, 480), kText_MapUnitColors)));
    char local[20]{};
    auto* packedBgra = exe::LuaObject_ReadPackedBgra(exe::LuaObject_GetByName(advance(&string, 56), local, kText_us), advance(&string, 8));
    string.length = packedBgra->field_2;
    const float x = float(string.length);
    string.length = packedBgra->field_1;
    const s32 value_0 = packedBgra->field_0;
    const s32 value_3 = packedBgra->field_3;
    at<float>(&string, 12) = x / 255.0f;
    const float x2 = float(string.length);
    string.length = value_0;
    self->field_108 = at<s32>(&string, 12);
    at<float>(&string, 16) = x2 / 255.0f;
    const float x3 = float(string.length);
    string.length = value_3;
    self->field_10C = at<s32>(&string, 16);
    at<float>(&string, 20) = x3 / 255.0f;
    const float x4 = float(string.length);
    self->field_110 = at<s32>(&string, 20);
    at<float>(&string, 24) = x4 / 255.0f;
    const s32 value6 = at<s32>(&string, 24);
    self->field_114 = value6;
    exe::LuaObject_Destruct(local, value6);
    auto* packedBgra2 = exe::LuaObject_ReadPackedBgra(exe::LuaObject_GetByName(advance(&string, 56), advance(&string, 520), kText_usAI), advance(&string, 8));
    string.length = packedBgra2->field_2;
    const float x5 = float(string.length);
    string.length = packedBgra2->field_1;
    const s32 value_02 = packedBgra2->field_0;
    const s32 value_32 = packedBgra2->field_3;
    at<float>(&string, 12) = x5 / 255.0f;
    const float x6 = float(string.length);
    string.length = value_02;
    at<float>(&string, 16) = x6 / 255.0f;
    at<float>(&string, 20) = float(string.length) / 255.0f;
    string.length = value_32;
    const s32 value7 = at<s32>(&string, 16);
    const float x7 = float(string.length) / 255.0f;
    const s32 value8 = at<s32>(&string, 20);
    self->field_118 = at<s32>(&string, 12);
    self->field_11C = value7;
    self->field_120 = value8;
    at<float>(&string, 24) = x7;
    const s32 value9 = at<s32>(&string, 24);
    self->field_124 = value9;
    exe::LuaObject_Destruct(advance(&string, 520), value9);
    auto* packedBgra3 = exe::LuaObject_ReadPackedBgra(exe::LuaObject_GetByName(advance(&string, 56), advance(&string, 360), kText_jap), advance(&string, 8));
    string.length = packedBgra3->field_2;
    const float x8 = float(string.length);
    string.length = packedBgra3->field_1;
    const s32 value_03 = packedBgra3->field_0;
    const s32 value_33 = packedBgra3->field_3;
    at<float>(&string, 12) = x8 / 255.0f;
    const float x9 = float(string.length);
    string.length = value_03;
    self->field_128 = at<s32>(&string, 12);
    at<float>(&string, 16) = x9 / 255.0f;
    const float x10 = float(string.length);
    string.length = value_33;
    self->field_12C = at<s32>(&string, 16);
    at<float>(&string, 20) = x10 / 255.0f;
    const float x11 = float(string.length);
    self->field_130 = at<s32>(&string, 20);
    at<float>(&string, 24) = x11 / 255.0f;
    const s32 value10 = at<s32>(&string, 24);
    self->field_134 = value10;
    exe::LuaObject_Destruct(advance(&string, 360), value10);
    auto* packedBgra4 = exe::LuaObject_ReadPackedBgra(exe::LuaObject_GetByName(advance(&string, 56), advance(&string, 380), kText_japAI), advance(&string, 8));
    string.length = packedBgra4->field_2;
    const float x12 = float(string.length);
    string.length = packedBgra4->field_1;
    at<float>(&string, 12) = x12 / 255.0f;
    const s32 value_04 = packedBgra4->field_0;
    at<float>(&string, 16) = float(string.length) / 255.0f;
    string.length = value_04;
    const float x13 = float(string.length);
    string.length = packedBgra4->field_3;
    const s32 value11 = at<s32>(&string, 16);
    self->field_138 = at<s32>(&string, 12);
    self->field_13C = value11;
    at<float>(&string, 20) = x13 / 255.0f;
    const float x14 = float(string.length);
    self->field_140 = at<s32>(&string, 20);
    at<float>(&string, 24) = x14 / 255.0f;
    const s32 value12 = at<s32>(&string, 24);
    self->field_144 = value12;
    exe::LuaObject_Destruct(advance(&string, 380), value12);
    auto* packedBgra5 = exe::LuaObject_ReadPackedBgra(exe::LuaObject_GetByName(advance(&string, 56), advance(&string, 420), kText_neutral), advance(&string, 8));
    string.length = packedBgra5->field_2;
    const float x15 = float(string.length);
    string.length = packedBgra5->field_1;
    const s32 value_05 = packedBgra5->field_0;
    const s32 value_34 = packedBgra5->field_3;
    at<float>(&string, 12) = x15 / 255.0f;
    const float x16 = float(string.length);
    string.length = value_05;
    self->field_148 = at<s32>(&string, 12);
    at<float>(&string, 16) = x16 / 255.0f;
    const float x17 = float(string.length);
    string.length = value_34;
    self->field_14C = at<s32>(&string, 16);
    at<float>(&string, 20) = x17 / 255.0f;
    const float x18 = float(string.length);
    self->field_150 = at<s32>(&string, 20);
    at<float>(&string, 24) = x18 / 255.0f;
    const s32 value13 = at<s32>(&string, 24);
    self->field_154 = value13;
    exe::LuaObject_Destruct(advance(&string, 420), value13);
    auto* packedBgra6 = exe::LuaObject_ReadPackedBgra(exe::LuaObject_GetByName(advance(&string, 56), advance(&string, 460), kText_selected), advance(&string, 8));
    string.length = packedBgra6->field_2;
    const float x19 = float(string.length) / 255.0f;
    string.length = packedBgra6->field_1;
    const s32 value_06 = packedBgra6->field_0;
    const s32 value_35 = packedBgra6->field_3;
    at<float>(&string, 12) = x19;
    const float x20 = float(string.length);
    string.length = value_06;
    self->field_158 = at<s32>(&string, 12);
    at<float>(&string, 16) = x20 / 255.0f;
    const float x21 = float(string.length);
    string.length = value_35;
    self->field_15C = at<s32>(&string, 16);
    at<float>(&string, 20) = x21 / 255.0f;
    const float x22 = float(string.length);
    self->field_160 = at<s32>(&string, 20);
    at<float>(&string, 24) = x22 / 255.0f;
    const s32 value14 = at<s32>(&string, 24);
    self->field_164 = value14;
    exe::LuaObject_Destruct(advance(&string, 460), value14);
    auto* packedBgra7 = exe::LuaObject_ReadPackedBgra(exe::LuaObject_GetByName(advance(&string, 56), advance(&string, 176), kText_target), advance(&string, 8));
    string.length = packedBgra7->field_2;
    const float x23 = float(string.length);
    string.length = packedBgra7->field_1;
    const s32 value_07 = packedBgra7->field_0;
    const s32 value_36 = packedBgra7->field_3;
    at<float>(&string, 12) = x23 / 255.0f;
    const float x24 = float(string.length);
    string.length = value_07;
    self->field_168 = at<s32>(&string, 12);
    at<float>(&string, 16) = x24 / 255.0f;
    const float x25 = float(string.length);
    string.length = value_36;
    self->field_16C = at<s32>(&string, 16);
    at<float>(&string, 20) = x25 / 255.0f;
    const float x26 = float(string.length);
    self->field_170 = at<s32>(&string, 20);
    at<float>(&string, 24) = x26 / 255.0f;
    const s32 value15 = at<s32>(&string, 24);
    self->field_174 = value15;
    exe::LuaObject_Destruct(advance(&string, 176), value15);
    auto* packedBgra8 = exe::LuaObject_ReadPackedBgra(exe::LuaObject_GetByName(advance(&string, 56), advance(&string, 196), kText_usTarget), advance(&string, 8));
    string.length = packedBgra8->field_2;
    const float x27 = float(string.length);
    string.length = packedBgra8->field_1;
    const s32 value_08 = packedBgra8->field_0;
    const s32 value_37 = packedBgra8->field_3;
    at<float>(&string, 12) = x27 / 255.0f;
    const float x28 = float(string.length);
    string.length = value_08;
    self->field_178 = at<s32>(&string, 12);
    at<float>(&string, 16) = x28 / 255.0f;
    const float x29 = float(string.length);
    string.length = value_37;
    self->field_17C = at<s32>(&string, 16);
    at<float>(&string, 20) = x29 / 255.0f;
    const float x30 = float(string.length);
    self->field_180 = at<s32>(&string, 20);
    at<float>(&string, 24) = x30 / 255.0f;
    const s32 value16 = at<s32>(&string, 24);
    self->field_184 = value16;
    exe::LuaObject_Destruct(advance(&string, 196), value16);
    auto* packedBgra9 = exe::LuaObject_ReadPackedBgra(exe::LuaObject_GetByName(advance(&string, 56), advance(&string, 236), kText_japTarget), advance(&string, 8));
    string.length = packedBgra9->field_2;
    const float x31 = float(string.length);
    string.length = packedBgra9->field_1;
    const s32 value_09 = packedBgra9->field_0;
    const s32 value_38 = packedBgra9->field_3;
    at<float>(&string, 12) = x31 / 255.0f;
    const float x33 = float(string.length);
    string.length = value_09;
    self->field_188 = at<s32>(&string, 12);
    at<float>(&string, 16) = x33 / 255.0f;
    const float x34 = float(string.length);
    string.length = value_38;
    self->field_18C = at<s32>(&string, 16);
    at<float>(&string, 20) = x34 / 255.0f;
    const float x35 = float(string.length);
    self->field_190 = at<s32>(&string, 20);
    at<float>(&string, 24) = x35 / 255.0f;
    const s32 value17 = at<s32>(&string, 24);
    self->field_194 = value17;
    exe::LuaObject_Destruct(advance(&string, 236), value17);
    auto* packedBgra10 = exe::LuaObject_ReadPackedBgra(exe::LuaObject_GetByName(advance(&string, 56), advance(&string, 216), kText_dead), advance(&string, 8));
    string.length = packedBgra10->field_2;
    const float x36 = float(string.length);
    string.length = packedBgra10->field_1;
    const s32 value_010 = packedBgra10->field_0;
    const s32 value_39 = packedBgra10->field_3;
    at<float>(&string, 12) = x36 / 255.0f;
    const float x37 = float(string.length);
    string.length = value_010;
    self->field_198 = at<s32>(&string, 12);
    at<float>(&string, 16) = x37 / 255.0f;
    const float x38 = float(string.length);
    string.length = value_39;
    self->field_19C = at<s32>(&string, 16);
    at<float>(&string, 20) = x38 / 255.0f;
    const float x39 = float(string.length);
    self->field_1A0 = at<s32>(&string, 20);
    at<float>(&string, 24) = x39 / 255.0f;
    const s32 value18 = at<s32>(&string, 24);
    self->field_1A4 = value18;
    exe::LuaObject_Destruct(advance(&string, 216), value18);
    exe::LuaObject_Destruct(advance(&string, 96), exe::LuaObject_Assign(advance(&string, 56), exe::LuaObject_GetByName(advance(&string, 76), advance(&string, 96), kText_MapMarkerColors)));
    auto* object4 = &self->field_1A8;
    s32 value19 = 0;
    do {
        auto* packedBgra11 = exe::LuaObject_ReadPackedBgra(exe::LuaObject_GetByIndex(advance(&string, 56), advance(&string, 96), value19), advance(&string, 8));
        string.length = packedBgra11->field_2;
        const float x40 = float(string.length);
        string.length = packedBgra11->field_1;
        const s32 value_011 = packedBgra11->field_0;
        const s32 value_310 = packedBgra11->field_3;
        at<float>(&string, 12) = x40 / 255.0f;
        const float x41 = float(string.length);
        string.length = value_011;
        object4->field_0 = at<s32>(&string, 12);
        at<float>(&string, 16) = x41 / 255.0f;
        const float x42 = float(string.length);
        string.length = value_310;
        object4->field_4 = at<s32>(&string, 16);
        at<float>(&string, 20) = x42 / 255.0f;
        const float x43 = float(string.length);
        const s32 value20 = at<s32>(&string, 20);
        object4->field_8 = value20;
        at<float>(&string, 24) = x43 / 255.0f;
        object4->field_C = at<s32>(&string, 24);
        exe::LuaObject_Destruct(advance(&string, 96), value20);
        ++value19;
        object4 = advance(object4, 16);
    } while (value19 < 6);
    exe::LuaObject_Destruct(advance(&string, 96), exe::LuaObject_Assign(advance(&string, 56), exe::LuaObject_GetByName(advance(&string, 76), advance(&string, 96), kText_ChatColors)));
    auto* object5 = &self->field_208;
    s32 value21 = 0;
    do {
        auto* packedBgra12 = exe::LuaObject_ReadPackedBgra(exe::LuaObject_GetByIndex(advance(&string, 56), advance(&string, 96), value21), advance(&string, 8));
        string.length = packedBgra12->field_2;
        const float x44 = float(string.length);
        string.length = packedBgra12->field_1;
        const s32 value_012 = packedBgra12->field_0;
        const s32 value_311 = packedBgra12->field_3;
        at<float>(&string, 12) = x44 / 255.0f;
        const float x45 = float(string.length);
        string.length = value_012;
        object5->field_0 = at<s32>(&string, 12);
        at<float>(&string, 16) = x45 / 255.0f;
        const float x46 = float(string.length);
        string.length = value_311;
        object5->field_4 = at<s32>(&string, 16);
        at<float>(&string, 20) = x46 / 255.0f;
        const float x47 = float(string.length);
        const s32 value22 = at<s32>(&string, 20);
        object5->field_8 = value22;
        at<float>(&string, 24) = x47 / 255.0f;
        object5->field_C = at<s32>(&string, 24);
        exe::LuaObject_Destruct(advance(&string, 96), value22);
        ++value21;
        object5 = advance(object5, 16);
    } while (value21 < 11);
    exe::LuaObject_Destruct(advance(&string, 96), exe::LuaObject_Assign(advance(&string, 56), exe::LuaObject_GetByName(advance(&string, 76), advance(&string, 96), kText_ObjectiveSounds)));
    at<s32>(&string, 8) = 0;
    exe::LuaObject_IterateFirst(advance(&string, 56), advance(&string, 116), advance(&string, 136));
    while (!exe::LuaObject_IsUnbound(advance(&string, 116))) {
        const s32 string10 = exe::LuaObject_GetString(advance(&string, 136));
        string.construct(pointer<char>(string10));
        exe::GlobalConfig_AssignObjectiveSound(advance(self, 704), at<s32>(&string, 8), &string);
        string.destroy();
        exe::LuaObject_IterateNext(advance(&string, 56), advance(&string, 116), advance(&string, 136));
        ++at<s32>(&string, 8);
    }
    self->field_2B8 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 76), advance(&string, 96), kText_MapZoomTime));
    exe::LuaObject_Destruct(advance(&string, 96), 0);
    self->field_2BC = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(advance(&string, 76), advance(&string, 216), kText_MapGlobalScale));
    exe::LuaObject_Destruct(advance(&string, 216), 0);
    self->field_2DC = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(advance(&string, 76), advance(&string, 236), kText_SpawnAttemptDelay), s32(floatBits(0.8f)));
    exe::LuaObject_Destruct(advance(&string, 236), 0);
    self->field_2E0 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(advance(&string, 76), advance(&string, 196), kText_SpawnPlaneDelayRange), 3e+02f);
    exe::LuaObject_Destruct(advance(&string, 196), 0);
    self->field_2E4 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(advance(&string, 76), advance(&string, 176), kText_SpawnPlaneDelayDistance), 3e+02f);
    exe::LuaObject_Destruct(advance(&string, 76), exe::LuaObject_Destruct(advance(&string, 56), exe::LuaObject_Destruct(advance(&string, 116), exe::LuaObject_Destruct(advance(&string, 136), exe::LuaObject_Destruct(advance(&string, 156), exe::LuaObject_Destruct(advance(&string, 256), exe::LuaObject_Destruct(advance(&string, 296), exe::LuaObject_Destruct(advance(&string, 276), exe::LuaObject_Destruct(advance(&string, 176), 0)))))))));
    exe::LuaStateOwner_Close(&luaStateOwner);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::GlobalConfig_LoadFromLuaGlobals), "auto_script", "GlobalConfig_LoadFromLuaGlobals", GAME_MEMBER(GlobalConfig_LoadFromLuaGlobals)},
};
const bool installed = install(rows);
}  // namespace
}
