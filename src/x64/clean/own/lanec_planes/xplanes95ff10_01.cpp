// xplanes95ff10_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xplanes95ff10_calls.h"

namespace game::xplanes95ff10 {
namespace {
// 95FF10
s32 function_95FF10() {
    return 16;
}

// 95FF70
s32 function_95FF70() {
    return 70;
}

// 95FF80
s32 function_95FF80() {
    return 17;
}

// 960000
s32 function_960000() {
    return 25;
}

// 960010
s32 function_960010() {
    return 14;
}

// 960080
s32 function_960080() {
    return 53;
}

// 960090
s32 function_960090() {
    return kText_MDummyTarget;
}

// 9635C0
s32 function_9635C0() {
    return 6;
}

// 963B40
s32 function_963B40() {
    return 7;
}

// 963B50
s32 function_963B50() {
    return 1;
}

// 963BC0
s32 function_963BC0() {
    return 10;
}

// 963BD0
s32 function_963BD0() {
    return 4;
}

// 963C40
s32 function_963C40() {
    return 12;
}

// 963C50
s32 function_963C50() {
    return 6;
}

// 963CD0
s32 function_963CD0() {
    return 11;
}

// 963CE0
s32 function_963CE0() {
    return 5;
}

// 963D50
s32 function_963D50() {
    return 13;
}

// 963D60
s32 function_963D60() {
    return 3;
}

// 963DE0
s32 function_963DE0() {
    return 8;
}

// 963DF0
s32 function_963DF0() {
    return 13;
}

// 963E60
s32 function_963E60() {
    return 14;
}

// 963E70
s32 function_963E70() {
    return 2;
}

// 963EE0
s32 function_963EE0() {
    return 9;
}

// 963EF0
s32 function_963EF0() {
    return 0;
}

// 964020
// to polish: 8 places without a name, block left with break, long
bool VehicleClass_CreateFromLuaType_Unreferenced() {
    struct { LuaObject part; u8 rest[56]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    exe::LuaObject_Destruct(advance(&luaObject2, 40), exe::LuaObject_GetByName(exe::LuaStateOwner_GetGlobals(g_E188A8 + 6668, advance(&luaObject2, 40)), advance(&luaObject2, 20), kText_VehicleClass));
    struct { LuaObject part; u8 rest[16]; } luaObject_{};
    LuaObject& luaObject = luaObject_.part;
    exe::LuaObject_Construct(&luaObject);
    exe::LuaObject_Construct(&luaObject2);
    exe::LuaObject_IterateFirst(advance(&luaObject2, 20), &luaObject, &luaObject2);
    LuaObject* isUnbound = pointer<LuaObject>(exe::LuaObject_IsUnbound(&luaObject));
    String string{};
    struct { LuaObject part; u8 rest[20]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    VehicleClass* new_{};
    VehicleClass* allocZeroed{};
    VehicleClass* allocZeroed2{};
    VehicleClass* allocZeroed3{};
    VehicleClass* allocZeroed4{};
    ShipClass* new_2{};
    VehicleClass* allocZeroed5{};
    VehicleClass* allocZeroed6{};
    VehicleClass* allocZeroed7{};
    VehicleClass* allocZeroed8{};
    VehicleClass* allocZeroed9{};
    VehicleClass* new_3{};
    VehicleClass* allocZeroed10{};
    VehicleClass* allocZeroed11{};
    VehicleClass* allocZeroed12{};
    while (u8(addressOf(isUnbound)) == 0) {
        const s32 string2 = exe::LuaObject_GetString(exe::LuaObject_GetByName(&luaObject2, &luaObject3, kText_Type));
        string.length = 0;
        string.characters.address = 0;
        auto* resize = exe::NativeString_Resize(&string, s32(std::strlen(as<char>(pointer<void>(string2)))), 1);
        auto* characters = string.characters.get();
        if (characters) resize = as<LuaObject>(std::memcpy(characters, pointer<void>(string2), u32(string.length + 1)));
        do {
            exe::LuaObject_Destruct(&luaObject3, resize);
            if (characters) {
                if (exe::stricmp(characters, kText_Destroyer) == 0) {
                    new_2 = exe::operator_new(2056);
                    std::memset(new_2, 0, 2056u);
                    if (!new_2) {
                        new_2 = nullptr;
                        break;
                    }
                    exe::ShipClass_ConstructBase(new_2);
                    new_2->table = kTable_VehicleClass;
                    new_2->rotorParticle = kTable_VehicleClass_;
                    break;
                }
                if (exe::stricmp(characters, kText_Cruiser) == 0) {
                    new_2 = exe::operator_new(2060);
                    std::memset(new_2, 0, 2060u);
                    if (!new_2) {
                        new_2 = nullptr;
                        break;
                    }
                    exe::ShipClass_ConstructBase(new_2);
                    new_2->table = kTable_VehicleClass__;
                    new_2->rotorParticle = kTable_VehicleClass___;
                    break;
                }
                if (exe::stricmp(characters, kText_Cargo) == 0) {
                    new_2 = exe::operator_new(2060);
                    std::memset(new_2, 0, 2060u);
                    if (!new_2) {
                        new_2 = nullptr;
                        break;
                    }
                    exe::ShipClass_ConstructBase(new_2);
                    new_2->table = kTable_VehicleClass____;
                    new_2->rotorParticle = kTable_VehicleClass_____;
                    break;
                }
                if (exe::stricmp(characters, kText_BattleShip) == 0) {
                    new_2 = exe::operator_new(2060);
                    std::memset(new_2, 0, 2060u);
                    if (!new_2) {
                        new_2 = nullptr;
                        break;
                    }
                    exe::ShipClass_ConstructBase(new_2);
                    new_2->table = kTable_VehicleClass______;
                    new_2->rotorParticle = kTable_VehicleClass_______;
                    break;
                }
            }
            if (!exe::NativeString_EqualsCStringInsensitive(&string, kText_Submarine)) {
                if (!exe::NativeString_EqualsCStringInsensitive(&string, kText_TorpedoBoat)) {
                    if (!exe::NativeString_EqualsCStringInsensitive(&string, kText_MotherShip)) {
                        if (!exe::NativeString_EqualsCStringInsensitive(&string, kText_ReconPlane)) {
                            if (!exe::NativeString_EqualsCStringInsensitive(&string, kText_Fighter)) {
                                if (!exe::NativeString_EqualsCStringInsensitive(&string, kText_DiveBomber)) {
                                    if (!exe::NativeString_EqualsCStringInsensitive(&string, kText_TorpedoBomber)) {
                                        if (!exe::NativeString_EqualsCStringInsensitive(&string, kText_Kamikaze)) {
                                            if (!exe::NativeString_EqualsCStringInsensitive(&string, kText_Bomber)) {
                                                if (!exe::NativeString_EqualsCStringInsensitive(&string, kText_AirField)) {
                                                    if (!exe::NativeString_EqualsCStringInsensitive(&string, kText_Shipyard)) {
                                                        if (!exe::NativeString_EqualsCStringInsensitive(&string, kText_LandVehicle)) {
                                                            if (!exe::NativeString_EqualsCStringInsensitive(&string, kText_LandFort)) {
                                                                if (!exe::NativeString_EqualsCStringInsensitive(&string, kText_CommandBuilding)) {
                                                                    exe::LuaObject_Destruct(advance(&luaObject2, 20), exe::LuaObject_Destruct(&luaObject, exe::LuaObject_Destruct(&luaObject2, exe::NativeString_DestroyStorage(&string))));
                                                                    return false;
                                                                }
                                                                allocZeroed9 = exe::Memory_AllocZeroed(428);
                                                                if (!allocZeroed9) {
                                                                    new_2 = nullptr;
                                                                }
                                                                else {
                                                                    new_2 = exe::VehicleClass_ConstructCommandBuilding(allocZeroed9);
                                                                }
                                                            }
                                                            else {
                                                                allocZeroed12 = exe::Memory_AllocZeroed(384);
                                                                if (!allocZeroed12) {
                                                                    new_2 = nullptr;
                                                                }
                                                                else {
                                                                    new_2 = exe::VehicleClass_ConstructLandFort(allocZeroed12);
                                                                }
                                                            }
                                                        }
                                                        else {
                                                            allocZeroed2 = exe::Memory_AllocZeroed(336);
                                                            if (!allocZeroed2) {
                                                                new_2 = nullptr;
                                                            }
                                                            else {
                                                                new_2 = exe::VehicleClass_ConstructLandVehicle(allocZeroed2);
                                                            }
                                                        }
                                                    }
                                                    else {
                                                        allocZeroed4 = exe::Memory_AllocZeroed(312);
                                                        if (!allocZeroed4) {
                                                            new_2 = nullptr;
                                                        }
                                                        else {
                                                            new_2 = exe::VehicleClass_ConstructShipyard(allocZeroed4);
                                                        }
                                                    }
                                                }
                                                else {
                                                    allocZeroed6 = exe::Memory_AllocZeroed(320);
                                                    if (!allocZeroed6) {
                                                        new_2 = nullptr;
                                                    }
                                                    else {
                                                        new_2 = exe::VehicleClass_ConstructAirField(allocZeroed6);
                                                    }
                                                }
                                            }
                                            else {
                                                allocZeroed8 = exe::Memory_AllocZeroed(1548);
                                                if (!allocZeroed8) {
                                                    new_2 = nullptr;
                                                }
                                                else {
                                                    new_2 = exe::VehicleClass_ConstructLevelBomber(allocZeroed8);
                                                }
                                            }
                                        }
                                        else {
                                            allocZeroed10 = exe::Memory_AllocZeroed(1548);
                                            if (!allocZeroed10) {
                                                new_2 = nullptr;
                                            }
                                            else {
                                                new_2 = exe::VehicleClass_ConstructKamikaze(allocZeroed10);
                                            }
                                        }
                                    }
                                    else {
                                        allocZeroed11 = exe::Memory_AllocZeroed(1548);
                                        if (!allocZeroed11) {
                                            new_2 = nullptr;
                                        }
                                        else {
                                            new_2 = exe::VehicleClass_ConstructTorpedoBomber(allocZeroed11);
                                        }
                                    }
                                }
                                else {
                                    allocZeroed = exe::Memory_AllocZeroed(1548);
                                    if (!allocZeroed) {
                                        new_2 = nullptr;
                                    }
                                    else {
                                        new_2 = exe::VehicleClass_ConstructDiveBomber(allocZeroed);
                                    }
                                }
                            }
                            else {
                                allocZeroed3 = exe::Memory_AllocZeroed(1548);
                                if (!allocZeroed3) {
                                    new_2 = nullptr;
                                }
                                else {
                                    new_2 = exe::VehicleClass_ConstructFighter(allocZeroed3);
                                }
                            }
                        }
                        else {
                            allocZeroed5 = exe::Memory_AllocZeroed(1548);
                            if (!allocZeroed5) {
                                new_2 = nullptr;
                            }
                            else {
                                new_2 = exe::VehicleClass_ConstructReconPlane(allocZeroed5);
                            }
                        }
                    }
                    else {
                        allocZeroed7 = exe::Memory_AllocZeroed(2160);
                        if (!allocZeroed7) {
                            new_2 = nullptr;
                        }
                        else {
                            new_2 = exe::VehicleClass_ConstructMotherShip(allocZeroed7);
                        }
                    }
                }
                else {
                    new_3 = as<VehicleClass>(exe::operator_new(2068));
                    std::memset(new_3, 0, 2068u);
                    if (!new_3) {
                        new_2 = nullptr;
                    }
                    else {
                        new_2 = exe::VehicleClass_ConstructTorpedoBoat(new_3);
                    }
                }
            }
            else {
                new_ = as<VehicleClass>(exe::operator_new(2112));
                std::memset(new_, 0, 2112u);
                if (!new_) {
                    new_2 = nullptr;
                }
                else {
                    new_2 = exe::VehicleClass_ConstructSubmarine(new_);
                }
            }
        } while (false);
        new_2->damageSmokeMaxNumber = exe::LuaObject_GetInteger(&luaObject);
        callVirtual(new_2, 2 /* ReadLuaFields */, {&luaObject2});
        auto* singleton = exe::VehicleClassRegistry_GetSingleton(0);
        const s32 damageSmokeMaxNumber = new_2->damageSmokeMaxNumber;
        auto* vehicleClassRegistry = as<VehicleClassRegistry>(advance(singleton, 4));
        if (damageSmokeMaxNumber >= singleton->field_8) {
            exe::VehicleClassRegistry_ResizeCache(vehicleClassRegistry, damageSmokeMaxNumber + 1);
        }
        auto* slots = vehicleClassRegistry->slots.get();
        auto* slots2 = slots[damageSmokeMaxNumber].get();
        auto* p = as<Ref<ShipClass>>(slots + damageSmokeMaxNumber);
        if (slots2) {
            letGo(slots2);
            (*p).address = 0;
        }
        auto* characters2 = string.characters.get();
        (*p).address = addressOf(new_2);
        if (characters2) {
            const s32 value = string.length + 1;
            auto* characters3 = string.characters.get();
            auto* singleton2 = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters3, value, 1);
        }
        exe::LuaObject_IterateNext(advance(&luaObject2, 20), &luaObject, &luaObject2);
        isUnbound = pointer<LuaObject>(exe::LuaObject_IsUnbound(&luaObject));
    }
    exe::LuaObject_Destruct(advance(&luaObject2, 20), exe::LuaObject_Destruct(&luaObject, exe::LuaObject_Destruct(&luaObject2, isUnbound)));
    return true;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::function_95FF10), "lanec_planes", "function_95FF10", GAME_STDCALL(function_95FF10)},
    {EXE_ROW(fn::planes::function_95FF70), "lanec_planes", "function_95FF70", GAME_STDCALL(function_95FF70)},
    {EXE_ROW(fn::planes::function_95FF80), "lanec_planes", "function_95FF80", GAME_STDCALL(function_95FF80)},
    {EXE_ROW(fn::planes::function_960000), "lanec_planes", "function_960000", GAME_STDCALL(function_960000)},
    {EXE_ROW(fn::planes::function_960010), "lanec_planes", "function_960010", GAME_STDCALL(function_960010)},
    {EXE_ROW(fn::planes::function_960080), "lanec_planes", "function_960080", GAME_STDCALL(function_960080)},
    {EXE_ROW(fn::planes::function_960090), "lanec_planes", "function_960090", GAME_STDCALL(function_960090)},
    {EXE_ROW(fn::planes::function_9635C0), "lanec_planes", "function_9635C0", GAME_STDCALL(function_9635C0)},
    {EXE_ROW(fn::planes::function_963B40), "lanec_planes", "function_963B40", GAME_STDCALL(function_963B40)},
    {EXE_ROW(fn::planes::function_963B50), "lanec_planes", "function_963B50", GAME_STDCALL(function_963B50)},
    {EXE_ROW(fn::planes::function_963BC0), "lanec_planes", "function_963BC0", GAME_STDCALL(function_963BC0)},
    {EXE_ROW(fn::planes::function_963BD0), "lanec_planes", "function_963BD0", GAME_STDCALL(function_963BD0)},
    {EXE_ROW(fn::planes::function_963C40), "lanec_planes", "function_963C40", GAME_STDCALL(function_963C40)},
    {EXE_ROW(fn::planes::function_963C50), "lanec_planes", "function_963C50", GAME_STDCALL(function_963C50)},
    {EXE_ROW(fn::planes::function_963CD0), "lanec_planes", "function_963CD0", GAME_STDCALL(function_963CD0)},
    {EXE_ROW(fn::planes::function_963CE0), "lanec_planes", "function_963CE0", GAME_STDCALL(function_963CE0)},
    {EXE_ROW(fn::planes::function_963D50), "lanec_planes", "function_963D50", GAME_STDCALL(function_963D50)},
    {EXE_ROW(fn::planes::function_963D60), "lanec_planes", "function_963D60", GAME_STDCALL(function_963D60)},
    {EXE_ROW(fn::planes::function_963DE0), "lanec_planes", "function_963DE0", GAME_STDCALL(function_963DE0)},
    {EXE_ROW(fn::planes::function_963DF0), "lanec_planes", "function_963DF0", GAME_STDCALL(function_963DF0)},
    {EXE_ROW(fn::planes::function_963E60), "lanec_planes", "function_963E60", GAME_STDCALL(function_963E60)},
    {EXE_ROW(fn::planes::function_963E70), "lanec_planes", "function_963E70", GAME_STDCALL(function_963E70)},
    {EXE_ROW(fn::planes::function_963EE0), "lanec_planes", "function_963EE0", GAME_STDCALL(function_963EE0)},
    {EXE_ROW(fn::planes::function_963EF0), "lanec_planes", "function_963EF0", GAME_STDCALL(function_963EF0)},
    {EXE_ROW(fn::planes::VehicleClass_CreateFromLuaType_Unreferenced), "lanec_planes", "VehicleClass_CreateFromLuaType_Unreferenced", GAME_STDCALL(VehicleClass_CreateFromLuaType_Unreferenced)},
};
const bool installed = install(rows);
}  // namespace
}
