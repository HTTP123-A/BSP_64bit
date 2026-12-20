// by hand: fix_network, 15.12.2026; the judge: weak
#include "h50e3c0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h50e3c0 {
namespace {
// The exe's checked iterators (_invalid_parameter_noinfo, 00BF6713): a range whose first is past its last, or an index outside its vector,
// stops the game there, before the vector is erased, read or written; a made-up vector must not reach the erase and frees below.
void checkedIteratorFailed() { call(::game::exe::fn::crt::invalidParameter, 0); }
template <class T> void checkIndex(const T* first, u32 index, u32 size) { if (!first || index >= size) checkedIteratorFailed(); }

// 50E3C0
// to polish: 61 places without a name, block left with break, long
void TacticalLibraryScreen_OpenEntryAsUnlocks(TacticalLibraryScreen* self, s32 arg1, s32 arg2, u32) {
    StringVector stringVector{};
    stringVector.tacticalLibraryScreen_20.address = addressOf(self);
    stringVector.field_38.address = 0;
    stringVector.field_3C = 0;
    stringVector.field_40 = 0;
    stringVector.sizedStoragePool_48.address = 0;
    stringVector.sizedStoragePool_4C.address = 0;
    stringVector.field_50 = 0;
    stringVector.field_58.address = 0;
    stringVector.field_5C = 0;
    stringVector.field_60 = 0;
    stringVector.field_C0 = 0;
    stringVector.field_C4 = 0;
    stringVector.field_C8 = 0;
    at<s32>(&stringVector.field_2C, 0) = 0;
    at<s32>(&stringVector.field_2C, 4) = 0;
    const s32 value_474 = self->field_474;
    auto* object = &self->unlockGroups;
    stringVector.field_90.address = addressOf(object);
    const s32 value_4 = object->field_4;
    if (u32(value_4) > u32(value_474)) checkedIteratorFailed();                    // 50E450 / 50E45D
    exe::function_50A110(object, &stringVector.field_24, object, value_4, object, value_474);
    exe::TacticalLibrary_ReadVehicleClassRow(object, &stringVector.field_34, &stringVector.field_44, &stringVector.field_54, &stringVector.field_BC);
    at<s32>(&stringVector.field_74, 0) = 0;
    at<s32>(&stringVector.field_74, 4) = 0;
    stringVector.field_80 = 0;
    stringVector.field_84.address = 0;
    stringVector.field_88 = 0;
    stringVector.field_8C = 0;
    stringVector.field_71 = 1;
    stringVector.field_70 = 1;
    stringVector.field_64 = -10;
    stringVector.field_6C = -1;
    exe::NativeString_Resize(&stringVector.field_74, 0, 0);
    SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(at<s32>(&stringVector.field_74, 4));
    if (sizedStoragePool) std::memcpy(sizedStoragePool, pointer<void>(game::exe::var::strings::empty), u32(at<s32>(&stringVector.field_74, 0)));
    stringVector.field_4.address = 0;
    stringVector.field_8.address = 0;
    stringVector.field_C = 0;
    const s32 effectiveGameMode = exe::Game_GetEffectiveGameMode(g_E188A8);
    bool leave = false;
    s32 value{};
    switch (effectiveGameMode) {
    case 0: {
        value = arg2 * 340 + arg1 + 460;
        break;
    }
    case 1: {
        value = arg2 * 340 + arg1 + 476;
        break;
    }
    case 2: {
        value = arg2 * 340 + arg1 + 492;
        break;
    }
    case 3: {
        value = arg2 * 340 + arg1 + 508;
        break;
    }
    case 4: {
        value = arg2 * 340 + arg1 + 396;
        break;
    }
    case 5: {
        value = arg2 * 340 + arg1 + 428;
        break;
    }
    case 6: {
        value = arg2 * 340 + arg1 + 412;
        break;
    }
    case 7: {
        value = arg2 * 340 + arg1 + 444;
        break;
    }
    default: {
        leave = true;
        break;
    }
    }
    if (!leave) exe::StringVector_Assign(&stringVector, value);
    u32 value2{};
    if (exe::Game_GetEffectiveGameMode(g_E188A8) == 4) {
        at<s32>(&stringVector.field_10, 0) = 0;
        at<s32>(&stringVector.field_10, 4) = 0;
        const s32 global_E1956C = g_E1956C;
        bool leave2 = false;
        s32 value3{};
        s32 value4{};
        switch (global_E1956C) {
        case 0: {
            value4 = kText_Destroyer;
            break;
        }
        case 1: {
            exe::NativeString_AssignCString(&stringVector.field_10, kText_Cruiser);
            value2 = 0u;
            value3 = 0;
            leave2 = true;
            break;
        }
        case 2: {
            value4 = kText_Cruiser;
            break;
        }
        case 3: {
            value4 = kText_BattleShip;
            break;
        }
        case 4: {
            value4 = kText_TorpedoBoat;
            break;
        }
        case 5: {
            value4 = kText_Submarine;
            break;
        }
        case 6: {
            value4 = kText_Fighter;
            break;
        }
        default: {
            value2 = 0x1000000u;
            value3 = 0;
            leave2 = true;
            break;
        }
        }
        if (!leave2) {
            exe::NativeString_AssignCString(&stringVector.field_10, value4);
            value2 = 0x1000000u;
            value3 = 0;
        }
        bool leave3 = false;
        bool boolean{};
        s32 value5{};
        for (;;) {
            auto* child_4 = stringVector.field_4.get();
            at<s32>(&stringVector.field_18, 0) = value3;
            if (!child_4 || u32(value3) >= u32(s32(stringVector.field_8.address - addressOf(child_4)) >> 3)) {
                leave3 = true;
                break;
            }
            exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(&g_E188A8->lua, &stringVector.field_FC), &stringVector.field_CC, kText_VehicleClass);
            exe::LuaObject_Destruct(&stringVector.field_FC);
            exe::LuaObject_Construct(&stringVector.field_94);
            auto* child_42 = stringVector.field_4.get();
            checkIndex(child_42, u32(value3), u32(s32(stringVector.field_8.address - addressOf(child_42)) >> 3));   // 50E723
            s32 value6 = at<s32>(child_42, value3 * 8 + 4);
            if (value6 == 0) value6 = game::exe::var::data::emptyText;
            exe::LuaObject_Assign(&stringVector.field_94, exe::LuaObject_GetByIndex(&stringVector.field_CC, &stringVector.field_A8, exe::function_BF8417(value6)));
            exe::LuaObject_Destruct(&stringVector.field_A8);
            const s32 string = exe::LuaObject_GetString(exe::LuaObject_GetByName(&stringVector.field_94, &stringVector.field_E8, kText_Type));
            at<s32>(&stringVector.field_24, 0) = 0;
            at<s32>(&stringVector.field_24, 4) = 0;
            exe::NativeString_Resize(&stringVector.field_24, s32(std::strlen(as<char>(pointer<void>(string)))), 1);
            char* p = pointer<char>(at<s32>(&stringVector.field_24, 4));
            const s32 value7 = at<s32>(&stringVector.field_24, 0);
            if (p) std::memcpy(p, pointer<void>(string), u32(value7 + 1));
            exe::LuaObject_Destruct(&stringVector.field_E8);
            if (value7 == at<s32>(&stringVector.field_10, 0)) {
                s32 stricmp{};
                if (value7 == 0) {
                    stricmp = at<s32>(&stringVector.field_10, 0) != 0 ? -1 : 0;
                }
                else if (at<s32>(&stringVector.field_10, 0) == 0) {
                    stricmp = 1;
                }
                else {
                    stricmp = exe::stricmp(p, at<s32>(&stringVector.field_10, 4));
                }
                if (stricmp == 0) {
                    if (at<s32>(&stringVector.field_10, 4) == 0 || exe::stricmp(at<s32>(&stringVector.field_10, 4), kText_Cruiser) != 0) break;
                    do {
                        value2 &= 0xFF00FFFFu;
                        exe::LuaObject_GetByName(&stringVector.field_94, &stringVector.field_A8, kText_HeavyCruiser);
                        if (exe::LuaObject_IsBoolean(&stringVector.field_A8)) {
                            boolean = exe::LuaObject_GetBoolean(&stringVector.field_A8);
                            if (boolean) {
                                value5 = boolean;
                                break;
                            }
                        }
                        value5 = 0;
                    } while (false);
                    const s32 value8 = value2 >> 24 == u8(value5) ? 1 : u8(value2 >> 16);
                    exe::LuaObject_Destruct(&stringVector.field_A8);
                    value3 = at<s32>(&stringVector.field_18, 0);
                    if (u8(value8) != 0) break;
                }
            }
            if (p) exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(0), p, value7 + 1, 1);
            exe::LuaObject_Destruct(&stringVector.field_94);
            exe::LuaObject_Destruct(&stringVector.field_CC);
            ++value3;
        }
        if (!leave3) {
            auto* child_43 = stringVector.field_4.get();
            checkIndex(child_43, u32(value3), u32(s32(stringVector.field_8.address - addressOf(child_43)) >> 3));   // 50E93D
            s32 value9 = at<s32>(child_43, value3 * 8 + 4);
            if (value9 == 0) value9 = game::exe::var::data::emptyText;
            const s32 result = exe::function_BF8417(value9);
            auto* child_44 = stringVector.field_4.get();
            auto* child_8 = stringVector.field_8.get();
            if (child_44 > child_8) checkedIteratorFailed();                         // 50E96C / 50E981
            exe::STL_CheckedNativeStringVector_EraseRange(&stringVector, &stringVector.field_18, &stringVector, child_44, &stringVector, child_8);
            exe::STL_CheckedNativeStringVector_Append(&stringVector, exe::NativeString_FromInt(&stringVector.field_18, result));
            as<String>(&stringVector.field_18)->destroy();
            as<String>(&stringVector.field_24)->destroy();
            exe::LuaObject_Destruct(&stringVector.field_94);
            exe::LuaObject_Destruct(&stringVector.field_CC);
        }
        as<String>(&stringVector.field_10)->destroy();
    }
    const s32 value_80 = stringVector.field_80;
    auto* child_84 = stringVector.field_84.get();
    at<s32>(&stringVector.field_18, 0) = -1;
    if (value_80 != 0 && u32(s32(addressOf(child_84)) - value_80 >> 2) < u32(stringVector.field_88 - value_80 >> 2)) {
        child_84->field_0 = -1;
        stringVector.field_84.address = addressOf(&child_84->field_4);
    }
    else {
        if (u32(value_80) > addressOf(child_84)) checkedIteratorFailed();            // 50EA9E
        exe::function_441F30(&stringVector.field_7C, &stringVector.field_24, &stringVector.field_7C, child_84, &stringVector.field_18);
    }
    at<s32>(&stringVector.field_18, 0) = 0;
    s32 value10 = 0;
    SizedStoragePool* sizedStoragePool_48{};
    s32* p2{};
    s32* child_38{};
    char* p3{};
    s32* child_382{};
    char* allocateBlock{};
    s32 value12{};
    s32* child_383{};
    s32* child_58{};
    s32* child_582{};
    s32 value_802{};
    char* p4{};
    Object_8* child_842{};
    SizedStoragePool* sizedStoragePool_482{};
    s32 stricmp2{};
    s32* child_384{};
    for (;;) {
        auto* child_45 = stringVector.field_4.get();
        if (!child_45) break;
        auto* child_82 = stringVector.field_8.get();
        if (u32(s32(addressOf(child_82) - addressOf(child_45)) >> 3) <= u32(value10)) break;
        if (child_45 > child_82) checkedIteratorFailed();                            // 50EAE8
        at<s32>(&stringVector.field_24, 4) = addressOf(child_45);
        auto* object2 = as<Object_9>(advance(child_45, at<s32>(&stringVector.field_18, 0) * 8));
        if (addressOf(object2) > addressOf(child_82) || addressOf(object2) < addressOf(child_45)) checkedIteratorFailed();   // 50EB0E
        if (addressOf(object2) >= stringVector.field_8.address) checkedIteratorFailed();                                    // 50EB18
        s32 value_42 = object2->field_4;
        if (value_42 == 0) value_42 = game::exe::var::data::emptyText;
        const s32 result2 = exe::function_BF8417(value_42);
        auto* tacticalLibraryScreen_20 = stringVector.tacticalLibraryScreen_20.get();
        at<s32>(&stringVector.field_10, 0) = result2;
        exe::VehicleClassLua_GetType(result2, &stringVector.field_2C);
        u32 value11 = 0u;
        for (;;) {
            sizedStoragePool_482 = stringVector.sizedStoragePool_48.get();
            if (!sizedStoragePool_482 || value11 >= u32(s32(stringVector.sizedStoragePool_4C.address - addressOf(sizedStoragePool_482)) >> 3)) {
                break;
            }
            value12 = at<s32>(&sizedStoragePool_482->config, s32(value11) * 8);
            if (value12 == at<s32>(&stringVector.field_2C, 0)) {
                if (value12 == 0) {
                    stricmp2 = at<s32>(&stringVector.field_2C, 0) != 0 ? -1 : 0;
                }
                else if (at<s32>(&stringVector.field_2C, 0) == 0) {
                    stricmp2 = 1;
                }
                else {
                    stricmp2 = exe::stricmp(at<s32>(&sizedStoragePool_482->config, s32(value11) * 8 + 4), at<s32>(&stringVector.field_2C, 4));
                }
                if (stricmp2 == 0) {
                    child_383 = stringVector.field_38.get();
                    checkIndex(child_383, value11, u32(stringVector.field_3C - s32(addressOf(child_383)) >> 2));   // 50EBC9
                    value2 = (value2 & 0xFF00FFFFu) | exe::VehicleClassLua_IsHeavyCruiser(at<s32>(&stringVector.field_10, 0)) * 65536;
                    if (exe::VehicleClassLua_IsHeavyCruiser(child_383[s32(value11)]) == u8(value2 >> 16)) {
                        child_582 = stringVector.field_58.get();
                        checkIndex(child_582, value11, u32(stringVector.field_5C - s32(addressOf(child_582)) >> 2));   // 50EC10
                        if (arg2 == child_582[s32(value11)]) {
                            child_38 = stringVector.field_38.get();
                            checkIndex(child_38, value11, u32(stringVector.field_3C - s32(addressOf(child_38)) >> 2));   // 50EC3E
                            if (exe::TacticalLibrary_FindEntryById(tacticalLibraryScreen_20, child_38[s32(value11)]) != 0) {
                                child_384 = stringVector.field_38.get();
                                checkIndex(child_384, value11, u32(stringVector.field_3C - s32(addressOf(child_384)) >> 2));   // 50EC6F
                                value_802 = stringVector.field_80;
                                child_842 = stringVector.field_84.get();
                                p2 = child_384 + s32(value11);
                                if (value_802 != 0 && u32(s32(addressOf(child_842)) - value_802 >> 2) < u32(stringVector.field_88 - value_802 >> 2)) {
                                    child_842->field_0 = *p2;
                                    stringVector.field_84.address = addressOf(&child_842->field_4);
                                }
                                else {
                                    if (u32(value_802) > addressOf(child_842)) checkedIteratorFailed();   // 50ECBA
                                    exe::function_441F30(&stringVector.field_7C, &stringVector.field_E0, &stringVector.field_7C, child_842, p2);
                                }
                                child_382 = stringVector.field_38.get();
                                checkIndex(child_382, value11, u32(stringVector.field_3C - s32(addressOf(child_382)) >> 2));   // 50ECF2
                                child_382[s32(value11)] = -10;
                                child_58 = stringVector.field_58.get();
                                checkIndex(child_58, value11, u32(stringVector.field_5C - s32(addressOf(child_58)) >> 2));   // 50ED17
                                child_58[s32(value11)] = -10;
                                sizedStoragePool_48 = stringVector.sizedStoragePool_48.get();
                                checkIndex(sizedStoragePool_48, value11, u32(s32(stringVector.sizedStoragePool_4C.address - addressOf(sizedStoragePool_48)) >> 3));   // 50ED3C
                                p3 = as<char>(advance(sizedStoragePool_48, s32(value11) * 8));
                                if (at<s32>(&sizedStoragePool_48->config, s32(value11) * 8) != 5) {
                                    allocateBlock = exe::SizedStoragePool_AllocateBlock(exe::SizedStoragePool_GetSingleton(sizedStoragePool_48), 6, 1);
                                    as<String>(p3)->destroy();
                                    at<s32>(p3, 4) = addressOf(allocateBlock);
                                    at<s32>(p3, 0) = 5;
                                    allocateBlock[5] = 0;
                                }
                                p4 = pointer<char>(at<s32>(p3, 4));
                                if (p4) std::memcpy(p4, pointer<void>(kText__0_0_0), u32(at<s32>(p3, 0)));
                                tacticalLibraryScreen_20 = stringVector.tacticalLibraryScreen_20.get();
                            }
                        }
                    }
                }
            }
            ++value11;
        }
        ++at<s32>(&stringVector.field_18, 0);
        value10 = at<s32>(&stringVector.field_18, 0);
    }
    exe::function_50E110(stringVector.field_90, &stringVector.field_64);
    auto* child_46 = stringVector.field_4.get();
    if (child_46) {
        auto* child_83 = stringVector.field_8.get();
        if (child_46 != child_83) {
            do {
                child_46->destroy();
                ++child_46;
            } while (child_46 != child_83);
            child_46 = stringVector.field_4.get();
        }
        exe::free(child_46);
    }
    const s32 value_803 = stringVector.field_80;
    stringVector.field_4.address = 0;
    stringVector.field_8.address = 0;
    stringVector.field_C = 0;
    if (value_803 != 0) exe::free(value_803);
    SizedStoragePool* sizedStoragePool2 = pointer<SizedStoragePool>(at<s32>(&stringVector.field_74, 4));
    stringVector.field_80 = 0;
    stringVector.field_84.address = 0;
    stringVector.field_88 = 0;
    if (sizedStoragePool2) {
        const s32 value13 = at<s32>(&stringVector.field_74, 0) + 1;
        exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(sizedStoragePool2), sizedStoragePool2, value13, 1);
    }
    as<String>(&stringVector.field_2C)->destroy();
    auto* child_583 = stringVector.field_58.get();
    if (child_583) exe::free(child_583);
    auto* sizedStoragePool_483 = stringVector.sizedStoragePool_48.get();
    stringVector.field_58.address = 0;
    stringVector.field_5C = 0;
    stringVector.field_60 = 0;
    if (sizedStoragePool_483) {
        auto* sizedStoragePool_4C = stringVector.sizedStoragePool_4C.get();
        if (sizedStoragePool_483 != sizedStoragePool_4C) {
            do {
                as<String>(sizedStoragePool_483)->destroy();
                sizedStoragePool_483 = advance(sizedStoragePool_483, 8);
            } while (sizedStoragePool_483 != sizedStoragePool_4C);
            sizedStoragePool_483 = stringVector.sizedStoragePool_48.get();
        }
        exe::free(sizedStoragePool_483);
    }
    auto* child_385 = stringVector.field_38.get();
    stringVector.sizedStoragePool_48.address = 0;
    stringVector.sizedStoragePool_4C.address = 0;
    stringVector.field_50 = 0;
    if (child_385) exe::free(child_385);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_TacticalLibraryScreen_OpenEntryAsUnlocks), "auto_menu", "TacticalLibraryScreen_OpenEntryAsUnlocks", GAME_MEMBER(TacticalLibraryScreen_OpenEntryAsUnlocks)},
};
extern "C" const x32::Fn k3a_0050E3C0 = GAME_MEMBER(TacticalLibraryScreen_OpenEntryAsUnlocks); extern "C" void k3_0050E3C0(x32::Cpu& c) { k3a_0050E3C0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
