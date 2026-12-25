// by hand: fix_rest, 15.12.2026; the judge: weak
#include "own/auto/checked_iterators.h"
#include "own/scene/table_places.h"
#include "own/camera_input/camera_owner/view.h"
#include "h960230_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "own/planes/loadout_number.h"
#include "own/script/dead_unit.h"

namespace game::h960230 {
namespace {
// memreview: has DeviceClass[number] of the scripts a Type that 443090 makes a device of? 0 = nothing at this place of a loadout, which is allowed
bool isDevice(DeviceClass* number) {
    if (!number) return true;
    struct Value {                                                          // a value of the scripts
        LuaObject object{};
        ~Value() { exe::LuaObject_Destruct(&object); }
    } globals, table, row, type;                                            // each call makes the object it is given
    call(::game::exe::fn::lua::globals, x32::m32(::game::exe::var::theGame) + 0x1A0C, {&globals.object});
    exe::LuaObject_GetByName(&globals.object, &table.object, ::game::exe::var::text::DeviceClass);
    if (!exe::LuaObject_IsTable(&table.object)) return true;                // the classes of the devices are not read yet
    exe::LuaObject_GetByIndex(&table.object, &row.object, number);
    if (!exe::LuaObject_IsTable(&row.object)) return false;
    exe::LuaObject_GetByName(&row.object, &type.object, ::game::exe::var::planes::nameType);
    if (!exe::LuaObject_IsString(&type.object)) return false;
    const String* name = exe::LuaObject_GetString(&type.object);
    namespace t = ::game::exe::var::text;
    for (const u32 one : {t::Rapid_Fixed_Slave_Gun, t::Rapid_Turning_Gun, t::Single_Turning_Gun, t::BombPlatform, t::MultiBombPlatform, t::Depth_Charge_Launcher, t::Catapult})
        if (exe::stricmp(name, one) == 0) return true;
    return false;
}

// 960230
// to polish: 244 places without a name, block left with break, long
void VehicleClass_ReadLuaFields(VehicleClass* self, LuaObject* luaObject) {
    Frame frame{};
    VehicleClass* const owner = self;
    frame.owner.address = addressOf(self);
    LuaObject luaObject9{};
    LuaObject luaObject10{};
    LuaObject luaObject11{};
    LuaObject luaObject12{};
    LuaObject luaObject13{};
    LuaObject luaObject15{};
    String textureName{};
    AuthoredArc arc{};
    s32 node{};
    s32 pending{};
    exe::DamageableClass_ReadLuaFields(self, luaObject);
    LuaObject luaObject16{};
    exe::LuaObject_GetByName(luaObject, &luaObject16, kText_SMIcon);
    if (exe::LuaObject_IsNil(&luaObject16) == 0) {
        exe::NativeString_Assign(&frame.string, exe::LuaObject_GetString(&luaObject16));
        exe::GuiManager_GetOrCreate(0);
        self->picture = exe::GUI_PreloadTexture(&frame.string);
        frame.string.destroy();
    }
    else {
        auto* assign = exe::NativeString_Assign(&frame.string, kText_gui_units_b25_tga);
        exe::GuiManager_GetOrCreate(0);
        self->picture = exe::GUI_PreloadTexture(assign);
        frame.string.destroy();
    }
    self->field_A4 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject, &frame.luaObject2, kText_Width));
    exe::LuaObject_Destruct(&frame.luaObject2);
    self->field_A0 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject, &frame.luaObject2, kText_Length));
    exe::LuaObject_Destruct(&frame.luaObject2);
    self->width = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(luaObject, &frame.luaObject2, kText_Height));
    exe::LuaObject_Destruct(&frame.luaObject2);
    auto* byName = exe::LuaObject_GetByName(luaObject, &frame.luaObject2, kText_TotalHeight);
    self->field_AC = exe::LuaReference_GetFloatOrDefault(byName, self->width);
    exe::LuaObject_Destruct(&frame.luaObject2);
    self->field_B0 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject, &frame.luaObject2, kText_Mass), 1.0f);
    exe::LuaObject_Destruct(&frame.luaObject2);
    LuaObject luaObject14{};
    exe::LuaObject_GetByName(luaObject, &luaObject14, kText_Catapult);
    if (!exe::LuaObject_IsTable(&luaObject14)) {
        self->field_C0.address = addressOf(pointer<char>(0xFFFFFFFF));
        self->field_CC.address = 0;
        self->field_C8.address = 0;
    }
    else {
        self->field_C0.address = addressOf(exe::LuaReference_GetIntegerOrDefault(exe::LuaObject_GetByName(&luaObject14, &frame.luaObject2, kText_LaunchedClass), -1));
        exe::LuaObject_Destruct(&frame.luaObject2);
        self->field_C8.address = addressOf(exe::LuaReference_GetIntegerOrDefault(exe::LuaObject_GetByName(&luaObject14, &frame.luaObject2, kText_LaunchStock), 0));
        exe::LuaObject_Destruct(&frame.luaObject2);
        self->field_CC.address = addressOf(exe::LuaReference_GetIntegerOrDefault(exe::LuaObject_GetByName(&luaObject14, &frame.luaObject2, kText_MaxLaunchedPlanes), 0));
        exe::LuaObject_Destruct(&frame.luaObject2);
        self->field_C4.address = addressOf(exe::LuaReference_GetIntegerOrDefault(exe::LuaObject_GetByName(&luaObject14, &frame.luaObject2, kText_Equipment), 0));
        exe::LuaObject_Destruct(&frame.luaObject2);
    }
    LuaObject luaObject18{};
    exe::LuaObject_ConstructStringOrDefault(exe::LuaObject_GetByName(luaObject, &luaObject18, kText_CockpitMesh), 0, &frame.cockpitMesh, s32(game::exe::var::strings::empty));
    exe::LuaObject_Destruct(&luaObject18);
    if (frame.cockpitMesh.length != 0) {
        String* string3 = as<String>(frame.cockpitMesh.characters.get());
        if (!string3) string3 = pointer<String>(game::exe::var::data::data_F8A0BE);
        exe::NativeString_Assign(&frame.string, string3);
        self->field_80 = exe::Resource_LoadWithGameFactory(&frame.string);
        frame.string.destroy();
    }
    float cameraPlace[3]{};
    auto* vector3OrDefault = exe::LuaObject_GetVector3OrDefault(exe::LuaObject_GetByName(luaObject, &frame.luaObject2, kText_CockpitCameraPos), cameraPlace, game::exe::var::nowhere);
    self->field_84 = vector3OrDefault->x;
    self->field_88 = vector3OrDefault->y;
    self->field_8C = vector3OrDefault->z;
    exe::LuaObject_Destruct(&frame.luaObject2);
    self->field_90 = 0;
    LuaObject luaObject17{};
    exe::LuaObject_ConstructStringOrDefault(exe::LuaObject_GetByName(luaObject, &luaObject17, kText_SpecRole), 0, &frame.specRole, s32(game::exe::var::strings::empty));
    exe::LuaObject_Destruct(&luaObject17);
    const s32 value = s32(frame.specRole.characters.address);
    if (value != 0 && exe::stricmp(value, kText_FlyingControll) == 0) {
        self->field_90 = 0;
    }
    else if (exe::NativeString_EqualsCStringInsensitive(&frame.specRole, kText_BomberPilot)) self->field_90 = 34;
    exe::LuaObject_GetByName(luaObject, &frame.soundEfx, kText_SoundEfx);
    EffectHandle effectHandle{};
    if (exe::LuaObject_IsNil(&frame.soundEfx) == 0) {
        const bool isInteger = exe::LuaObject_IsInteger(exe::LuaObject_GetByName(&frame.soundEfx, &frame.luaObject2, kText_EngineSoundEfx));
        exe::LuaObject_Destruct(&frame.luaObject2);
        if (isInteger) {
            exe::function_440580(&self->field_E8, exe::EffectHandle_Acquire(&effectHandle, exe::LuaObject_GetInteger(exe::LuaObject_GetByName(&frame.soundEfx, &frame.luaObject2, kText_EngineSoundEfx)), 1));
            const s32 value_0 = effectHandle.field_0;
            if (value_0 != 0) {
                letGo(pointer<void>(value_0));
                effectHandle.field_0 = 0;
            }
            exe::LuaObject_Destruct(&frame.luaObject2);
        }
        const bool isInteger2 = exe::LuaObject_IsInteger(exe::LuaObject_GetByName(&frame.soundEfx, &frame.luaObject2, kText_ContFireEfx));
        exe::LuaObject_Destruct(&frame.luaObject2);
        if (isInteger2) {
            exe::function_440580(&self->field_EC, exe::EffectHandle_Acquire(&effectHandle, exe::LuaObject_GetInteger(exe::LuaObject_GetByName(&frame.soundEfx, &frame.luaObject2, kText_ContFireEfx)), 1));
            const s32 value_02 = effectHandle.field_0;
            if (value_02 != 0) {
                letGo(pointer<void>(value_02));
                effectHandle.field_0 = 0;
            }
            exe::LuaObject_Destruct(&frame.luaObject2);
        }
        const bool isInteger3 = exe::LuaObject_IsInteger(exe::LuaObject_GetByName(&frame.soundEfx, &frame.luaObject2, kText_DeadMeatEfx));
        exe::LuaObject_Destruct(&frame.luaObject2);
        if (isInteger3) {
            auto* acquire = exe::EffectHandle_Acquire(&effectHandle, exe::LuaObject_GetInteger(exe::LuaObject_GetByName(&frame.soundEfx, &frame.luaObject2, kText_DeadMeatEfx)), 1);
            auto* acquire2 = (*acquire).get();
            auto* child_F0 = self->field_F0.get();
            if (child_F0 != acquire2) {
                self->field_F0.address = addressOf(acquire2);
                hold(acquire2);
                if (child_F0 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_F0->field_4}) == 0) callVirtual(child_F0, 0);
            }
            const s32 value_03 = effectHandle.field_0;
            if (value_03 != 0) {
                letGo(pointer<void>(value_03));
                effectHandle.field_0 = 0;
            }
            exe::LuaObject_Destruct(&frame.luaObject2);
        }
        const bool isInteger4 = exe::LuaObject_IsInteger(exe::LuaObject_GetByName(&frame.soundEfx, &frame.luaObject2, kText_WindEfx));
        exe::LuaObject_Destruct(&frame.luaObject2);
        if (isInteger4) {
            auto* acquire3 = exe::EffectHandle_Acquire(&effectHandle, exe::LuaObject_GetInteger(exe::LuaObject_GetByName(&frame.soundEfx, &frame.luaObject2, kText_WindEfx)), 1);
            auto* acquire32 = (*acquire3).get();
            auto* child_F4 = self->field_F4.get();
            if (child_F4 != acquire32) {
                self->field_F4.address = addressOf(acquire32);
                hold(acquire32);
                if (child_F4 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_F4->field_4}) == 0) callVirtual(child_F4, 0);
            }
            const s32 value_04 = effectHandle.field_0;
            if (value_04 != 0) {
                letGo(pointer<void>(value_04));
                effectHandle.field_0 = 0;
            }
            exe::LuaObject_Destruct(&frame.luaObject2);
        }
        const bool isInteger5 = exe::LuaObject_IsInteger(exe::LuaObject_GetByName(&frame.soundEfx, &frame.luaObject2, kText_TooFastEfx));
        exe::LuaObject_Destruct(&frame.luaObject2);
        if (isInteger5) {
            auto* acquire4 = exe::EffectHandle_Acquire(&effectHandle, exe::LuaObject_GetInteger(exe::LuaObject_GetByName(&frame.soundEfx, &frame.luaObject2, kText_TooFastEfx)), 1);
            auto* acquire42 = (*acquire4).get();
            auto* child_F8 = self->field_F8.get();
            if (child_F8 != acquire42) {
                self->field_F8.address = addressOf(acquire42);
                hold(acquire42);
                if (child_F8 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_F8->field_4}) == 0) callVirtual(child_F8, 0);
            }
            const s32 value_05 = effectHandle.field_0;
            if (value_05 != 0) {
                letGo(pointer<void>(value_05));
                effectHandle.field_0 = 0;
            }
            exe::LuaObject_Destruct(&frame.luaObject2);
        }
        const bool isInteger6 = exe::LuaObject_IsInteger(exe::LuaObject_GetByName(&frame.soundEfx, &frame.luaObject2, kText_HajoCsavarEfx));
        exe::LuaObject_Destruct(&frame.luaObject2);
        if (isInteger6) {
            auto* acquire5 = exe::EffectHandle_Acquire(&effectHandle, exe::LuaObject_GetInteger(exe::LuaObject_GetByName(&frame.soundEfx, &frame.luaObject2, kText_HajoCsavarEfx)), 1);
            auto* acquire52 = (*acquire5).get();
            auto* child_FC = self->field_FC.get();
            if (child_FC != acquire52) {
                self->field_FC.address = addressOf(acquire52);
                hold(acquire52);
                if (child_FC && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_FC->field_4}) == 0) callVirtual(child_FC, 0);
            }
            const s32 value_06 = effectHandle.field_0;
            if (value_06 != 0) {
                letGo(pointer<void>(value_06));
                effectHandle.field_0 = 0;
            }
            exe::LuaObject_Destruct(&frame.luaObject2);
        }
        const bool isInteger7 = exe::LuaObject_IsInteger(exe::LuaObject_GetByName(&frame.soundEfx, &frame.luaObject2, kText_OrrHullamEfx));
        exe::LuaObject_Destruct(&frame.luaObject2);
        if (isInteger7) {
            auto* acquire6 = exe::EffectHandle_Acquire(&effectHandle, exe::LuaObject_GetInteger(exe::LuaObject_GetByName(&frame.soundEfx, &frame.luaObject2, kText_OrrHullamEfx)), 1);
            auto* acquire62 = (*acquire6).get();
            auto* child_100 = self->field_100.get();
            if (child_100 != acquire62) {
                self->field_100.address = addressOf(acquire62);
                hold(acquire62);
                if (child_100 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_100->field_4}) == 0) callVirtual(child_100, 0);
            }
            const s32 value_07 = effectHandle.field_0;
            if (value_07 != 0) {
                letGo(pointer<void>(value_07));
                effectHandle.field_0 = 0;
            }
            exe::LuaObject_Destruct(&frame.luaObject2);
        }
        const bool isInteger8 = exe::LuaObject_IsInteger(exe::LuaObject_GetByName(&frame.soundEfx, &frame.luaObject2, kText_ElevatorEfx));
        exe::LuaObject_Destruct(&frame.luaObject2);
        if (isInteger8) {
            auto* acquire7 = exe::EffectHandle_Acquire(&effectHandle, exe::LuaObject_GetInteger(exe::LuaObject_GetByName(&frame.soundEfx, &frame.luaObject2, kText_ElevatorEfx)), 1);
            auto* acquire72 = (*acquire7).get();
            auto* child_104 = self->field_104.get();
            if (child_104 != acquire72) {
                self->field_104.address = addressOf(acquire72);
                hold(acquire72);
                if (child_104 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_104->field_4}) == 0) callVirtual(child_104, 0);
            }
            const s32 value_08 = effectHandle.field_0;
            if (value_08 != 0) {
                letGo(pointer<void>(value_08));
                effectHandle.field_0 = 0;
            }
            exe::LuaObject_Destruct(&frame.luaObject2);
        }
        const bool isInteger9 = exe::LuaObject_IsInteger(exe::LuaObject_GetByName(&frame.soundEfx, &frame.luaObject2, kText_SonarPing));
        exe::LuaObject_Destruct(&frame.luaObject2);
        if (isInteger9) {
            auto* acquire8 = exe::EffectHandle_Acquire(&effectHandle, exe::LuaObject_GetInteger(exe::LuaObject_GetByName(&frame.soundEfx, &frame.luaObject2, kText_SonarPing)), 1);
            auto* acquire82 = (*acquire8).get();
            auto* child_108 = self->field_108.get();
            if (child_108 != acquire82) {
                self->field_108.address = addressOf(acquire82);
                hold(acquire82);
                if (child_108 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_108->field_4}) == 0) callVirtual(child_108, 0);
            }
            const s32 value_09 = effectHandle.field_0;
            if (value_09 != 0) {
                letGo(pointer<void>(value_09));
                effectHandle.field_0 = 0;
            }
            exe::LuaObject_Destruct(&frame.luaObject2);
        }
        const bool isString = exe::LuaObject_IsString(exe::LuaObject_GetByName(&frame.soundEfx, &frame.luaObject2, kText_Ambient));
        exe::LuaObject_Destruct(&frame.luaObject2);
        if (isString) {
            exe::NativeString_Assign(&frame.string, exe::LuaObject_GetString(exe::LuaObject_GetByName(&frame.soundEfx, &frame.luaObject2, kText_Ambient)));
            auto* acquireByName = exe::SoundSampleCache_AcquireByName(g_F8BBE8, &effectHandle, &frame.string);
            auto* acquireByName2 = (*acquireByName).get();
            auto* child_10C = self->field_10C.get();
            if (child_10C != acquireByName2) {
                self->field_10C.address = addressOf(acquireByName2);
                hold(acquireByName2);
                if (child_10C && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_10C->field_4}) == 0) callVirtual(child_10C, 0);
            }
            const s32 value_010 = effectHandle.field_0;
            if (value_010 != 0) {
                letGo(pointer<void>(value_010));
                effectHandle.field_0 = 0;
            }
            frame.string.destroy();
            exe::LuaObject_Destruct(&frame.luaObject2);
        }
    }
    exe::LuaObject_Destruct(&frame.soundEfx);
    self->field_110.field_C.field_8 = addressOf(exe::LuaReference_GetIntegerOrDefault(exe::LuaObject_GetByName(luaObject, &frame.luaObject2, kText_Cost), 0));
    exe::LuaObject_Destruct(&frame.luaObject2);
    exe::LuaObject_GetByName(luaObject, &luaObject12, kText_Platforms);
    if (exe::LuaObject_IsNil(&luaObject12) == 0) {
        exe::LuaObject_Construct(&frame.luaObject4);
        exe::LuaObject_Construct(&frame.luaObject6);
        exe::LuaObject_IterateFirst(&luaObject12, &frame.luaObject4, &frame.luaObject6);
        float x{};
        GunPlatform* gunPlatform{};
        char* characters{};
        Object_14* child_20{};
        u32 value2{};
        DeviceClass* integer{};
        char* child_8{};
        Object_15* child_82{};
        Object_16* object2{};
        Object_14* entry{};
        Object_16* result{};
        GunPlatform* gunPlatform2{};
        s32 value_011{};
        Object_15* child_83{};
        DeviceClass* integer2{};
        s32 value_012{};
        s32 value_4{};
        float x2{};
        while (!exe::LuaObject_IsUnbound(&frame.luaObject4)) {
            auto* allocate2 = as<GunPlatform>(allocate(152u));
            pending = addressOf(allocate2);
            GunPlatform* construct{};
            if (!allocate2) {
                frame.current = 0;
                construct = nullptr;
            }
            else {
                construct = exe::GunPlatform_Construct(allocate2);
                frame.current = addressOf(construct);
            }
            pending = addressOf(construct);
            construct->deviceClass_8.address = addressOf(exe::LuaObject_GetInteger(&frame.luaObject4));
            exe::LuaObject_GetByName(&frame.luaObject6, &frame.luaObject2, kText_PilotFires);
            if (exe::LuaObject_IsNil(&frame.luaObject2) == 0) {
                construct->field_C.field_0 = exe::LuaObject_GetBoolean(&frame.luaObject2);
            }
            else {
                construct->field_C.field_0 = 0;
            }
            if (construct->field_C.field_0 != 0) {
                construct->field_48 = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(&frame.luaObject6, &luaObject15, kText_ForwardAim));
                exe::LuaObject_Destruct(&luaObject15);
            }
            exe::LuaObject_GetByName(&frame.luaObject6, &luaObject9, kText_UseBayDoor);
            if (exe::LuaObject_IsNil(&luaObject9) == 0) {
                construct->field_C.field_1 = exe::LuaObject_GetBoolean(&luaObject9);
            }
            else {
                construct->field_C.field_1 = 0;
            }
            exe::LuaObject_GetByName(&frame.luaObject6, &luaObject10, kText_MainPlatform);
            if (exe::LuaObject_IsNil(&luaObject10) == 0) {
                construct->field_C.field_2 = exe::LuaObject_GetBoolean(&luaObject10);
            }
            else {
                construct->field_C.field_2 = 0;
            }
            exe::LuaObject_GetByName(&frame.luaObject6, &frame.entryObject, kText_Name);
            String* string4{};
            if (exe::LuaObject_IsNil(&frame.entryObject) == 0) {
                string4 = exe::LuaObject_GetString(&frame.entryObject);
            }
            else {
                string4 = pointer<String>(game::exe::var::strings::empty);
            }
            construct->field_8C = exe::NativeString_Duplicate(string4);
            exe::LuaObject_Destruct(&frame.entryObject);
            exe::LuaObject_GetByName(&frame.luaObject6, &frame.luaObject8, kText_Gun);
            if (exe::LuaObject_IsNil(&frame.luaObject8) == 0) {
                exe::LuaObject_Construct(&frame.luaObject7);
                exe::LuaObject_Construct(&frame.entryObject);
                exe::LuaObject_IterateFirst(&frame.luaObject8, &frame.luaObject7, &frame.entryObject);
                while (!exe::LuaObject_IsUnbound(&frame.luaObject7)) {
                    integer = exe::LuaObject_GetInteger(&frame.entryObject);
                    child_8 = pointer<char>(construct->field_C.field_8);
                    object2 = pointer<Object_16>(at<s32>(child_8, 4));
                    frame.number = addressOf(integer);
                    result = exe::function_4857F0(child_8, object2, &frame.number);
                    exe::function_48FC80(&construct->field_C.field_4, 1);
                    at<s32>(child_8, 4) = addressOf(result);
                    (*result->field_4.get()).address = addressOf(result);
                    exe::LuaObject_IterateNext(&frame.luaObject8, &frame.luaObject7, &frame.entryObject);
                }
                exe::LuaObject_Destruct(&frame.entryObject);
                exe::LuaObject_Destruct(&frame.luaObject7);
            }
            exe::LuaObject_Destruct(&frame.luaObject8);
            exe::LuaObject_GetByName(&frame.luaObject6, &luaObject11, kText_DefaultGun);
            if (exe::LuaObject_IsNil(&luaObject11) == 0) {
                construct->deviceClass_38.address = addressOf(exe::LuaObject_GetInteger(&luaObject11));
            }
            else if (construct->field_18 == 0) {
                construct->deviceClass_38.address = addressOf(pointer<DeviceClass>(0xFFFFFFFF));
            }
            else {
                char* child_84 = pointer<char>(construct->field_C.field_8);
                char* p = pointer<char>(at<s32>(child_84, 0));
                checked::checkIterator(p != child_84);
                construct->deviceClass_38.address = at<s32>(p, 8);
            }
            char* p2 = pointer<char>(at<s32>(pointer<u8>(construct->field_C.field_8), 0));
            node = addressOf(p2);
            for (;;) {
                const u32 listOwner = addressOf(construct) + 16u;
                const u32 listEnd = u32(construct->field_C.field_8);
                checked::checkIterator(listOwner == addressOf(construct) + 16u);
                if (addressOf(p2) == listEnd) break;
                checked::checkIterator(addressOf(p2) != at<u32>(pointer<char>(listOwner), 4));
                effectHandle.field_0 = exe::DeviceClass_ResolveFromLua(at<s32>(pointer<char>(node), 8), 1);
                if (::script::gone(pointer<void>(effectHandle.field_0), "gun platform", "the Type of its device class is none")) {   // memreview: 7F6E50 reads the class of every entry
                    p2 = pointer<char>(at<s32>(pointer<char>(node), 0));
                    node = addressOf(p2);
                    continue;
                }
                gunPlatform = pointer<GunPlatform>(frame.current);
                child_20 = gunPlatform->field_20.get();
                entry = exe::new_class_entry(child_20, child_20->field_4, &effectHandle);
                exe::function_95A5E0(&gunPlatform->field_1C, 1);
                value_011 = effectHandle.field_0;
                child_20->field_4.address = addressOf(entry);
                entry->field_4->field_0.address = addressOf(entry);
                if (value_011 != 0) {
                    value_012 = effectHandle.field_0;
                    letGo(pointer<void>(value_012));
                }
                characters = pointer<char>(node);
                checked::checkIterator(addressOf(characters) != at<u32>(pointer<char>(frame.current), 20));
                p2 = pointer<char>(at<s32>(characters, 0));
                construct = pointer<GunPlatform>(frame.current);
                node = addressOf(p2);
            }
            auto* deviceClass_38 = construct->deviceClass_38.get();
            if (s32(addressOf(deviceClass_38)) > -1) {
                effectHandle.field_0 = exe::DeviceClass_ResolveFromLua(deviceClass_38, 1);
                if (!::script::gone(pointer<void>(effectHandle.field_0), "gun platform", "the Type of its DefaultGun is none")) {
                GunPlatform* gunPlatform3 = pointer<GunPlatform>(frame.current);
                auto* child_202 = gunPlatform3->field_20.get();
                auto* entry2 = exe::new_class_entry(child_202, child_202->field_4, &effectHandle);
                exe::function_95A5E0(&gunPlatform3->field_1C, 1);
                const s32 value_013 = effectHandle.field_0;
                child_202->field_4.address = addressOf(entry2);
                entry2->field_4->field_0.address = addressOf(entry2);
                if (value_013 != 0) {
                    const s32 value_014 = effectHandle.field_0;
                    letGo(pointer<void>(value_014));
                }
                }
            }
            exe::LuaObject_GetByName(&frame.luaObject6, &frame.luaObject7, kText_Windows);
            exe::LuaObject_Construct(&frame.entryObject);
            exe::LuaObject_Construct(&frame.luaObject8);
            bool leave = false;
            if (exe::LuaObject_IsNil(&frame.luaObject7) == 0) {
                exe::LuaObject_IterateFirst(&frame.luaObject7, &frame.entryObject, &frame.luaObject8);
                if (!exe::LuaObject_IsUnbound(&frame.entryObject)) {
                    gunPlatform2 = pointer<GunPlatform>(frame.current);
                    for (;;) {
                        arc.flags = 3;
                        exe::LuaObject_GetByName(&frame.luaObject8, &luaObject15, kText_Nofire);
                        if (exe::LuaObject_IsNil(&luaObject15) == 0 && exe::LuaObject_GetBoolean(&luaObject15) == 1) {
                            arc.flags = u8(arc.flags & 0xFDu);
                        }
                        arc.minHorizontal = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(&frame.luaObject8, &frame.luaObject5, kText_MinHorzAngle));
                        exe::LuaObject_Destruct(&frame.luaObject5);
                        arc.maxHorizontal = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(&frame.luaObject8, &frame.luaObject5, kText_MaxHorzAngle));
                        exe::LuaObject_Destruct(&frame.luaObject5);
                        arc.minVertical = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(&frame.luaObject8, &frame.luaObject5, kText_MinVertAngle));
                        exe::LuaObject_Destruct(&frame.luaObject5);
                        arc.maxVertical = exe::LuaObject_GetNumber(exe::LuaObject_GetByName(&frame.luaObject8, &frame.luaObject5, kText_MaxVertAngle));
                        exe::LuaObject_Destruct(&frame.luaObject5);
                        if (0.7853982f > arc.maxVertical && arc.maxVertical > 0.34906587f) arc.maxVertical = 0.78714347f;
                        x2 = arc.maxHorizontal;
                        x = x2 - arc.minHorizontal;
                        if (x > 3.1415927f && 3.1425927f > x) arc.maxHorizontal = x2 - 0.001f;
                        exe::GunPlatform_AddAuthoredArc(gunPlatform2, &arc);
                        exe::LuaObject_Destruct(&luaObject15);
                        exe::LuaObject_IterateNext(&frame.luaObject7, &frame.entryObject, &frame.luaObject8);
                        if (exe::LuaObject_IsUnbound(&frame.entryObject)) {
                            leave = true;
                            break;
                        }
                    }
                }
            }
            if (!leave) gunPlatform2 = pointer<GunPlatform>(frame.current);
            exe::LuaObject_Destruct(&frame.luaObject8);
            exe::LuaObject_Destruct(&frame.entryObject);
            exe::LuaObject_Destruct(&frame.luaObject7);
            exe::LuaObject_GetByName(&frame.luaObject6, &frame.listObject, kText_DirectorFollowPlatforms);
            if (exe::LuaObject_IsNil(&frame.listObject) == 0) {
                exe::LuaObject_Construct(&frame.entryObject);
                exe::LuaObject_Construct(&frame.luaObject7);
                exe::LuaObject_IterateFirst(&frame.listObject, &frame.entryObject, &frame.luaObject7);
                auto* object = &gunPlatform2->field_28;
                while (!exe::LuaObject_IsUnbound(&frame.entryObject)) {
                    integer2 = exe::LuaObject_GetInteger(&frame.luaObject7);
                    value_4 = object->field_4;
                    frame.number = addressOf(integer2);
                    value2 = value_4 != 0 ? u32(s32(object->field_8.address) - value_4 >> 2) : 0u;
                    if (value_4 != 0 && value2 < u32(object->field_C - value_4 >> 2)) {
                        child_83 = object->field_8.get();
                        child_83->deviceClass_0.address = addressOf(integer2);
                        object->field_8.address = addressOf(&child_83->field_4);
                    }
                    else {
                        child_82 = object->field_8.get();
                        checked::checkIteratorRange(u32(value_4), addressOf(child_82));
                        u32 inserted[2]{};
                        exe::function_441F30(object, inserted, object, child_82, &frame.number);
                    }
                    exe::LuaObject_IterateNext(&frame.listObject, &frame.entryObject, &frame.luaObject7);
                }
                exe::LuaObject_Destruct(&frame.luaObject7);
                exe::LuaObject_Destruct(&frame.entryObject);
            }
            gunPlatform2->field_94 = 3.4028235e+38f;
            gunPlatform2->field_90 = 0.0f;
            exe::LuaObject_GetByName(&frame.luaObject6, &frame.entryObject, kText_RestAngles);
            if (exe::LuaObject_IsNil(&frame.entryObject) == 0) {
                exe::LuaObject_Construct(&frame.luaObject7);
                exe::LuaObject_Assign(&frame.luaObject7, exe::LuaObject_GetByIndex(&frame.entryObject, &frame.luaObject5, 1));
                exe::LuaObject_Destruct(&frame.luaObject5);
                gunPlatform2->field_94 = exe::LuaObject_GetNumber(&frame.luaObject7);
                exe::LuaObject_Assign(&frame.luaObject7, exe::LuaObject_GetByIndex(&frame.entryObject, &frame.luaObject5, 2));
                exe::LuaObject_Destruct(&frame.luaObject5);
                if (exe::LuaObject_IsNil(&frame.luaObject7) == 0) gunPlatform2->field_90 = exe::LuaObject_GetNumber(&frame.luaObject7);
                exe::LuaObject_Destruct(&frame.luaObject7);
            }
            exe::LuaObject_Destruct(&frame.entryObject);
            auto* deviceClass_8 = gunPlatform2->deviceClass_8.get();
            RefCountedPointerArray* refCountedPointerArray = pointer<RefCountedPointerArray>(s32(addressOf(owner)) + 148);
            if (s32(addressOf(deviceClass_8)) >= refCountedPointerArray->field_4) {
                exe::RefCountedPointerArray_Resize(refCountedPointerArray, advance(deviceClass_8, 1));
            }
            Ref<GunPlatform>* p3 = pointer<Ref<GunPlatform>>(refCountedPointerArray->field_0 + s32(addressOf(deviceClass_8)) * 4);
            auto* p32 = (*p3).get();
            if (p32 != gunPlatform2) {
                (*p3).address = addressOf(gunPlatform2);
                hold(gunPlatform2);
                if (p32 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&p32->field_4}) == 0) {
                    callVirtual(p32, 0 /* InvokeDeletingDestructor */);
                }
            }
            exe::LuaObject_Destruct(&frame.listObject);
            exe::LuaObject_Destruct(&luaObject11);
            exe::LuaObject_Destruct(&luaObject10);
            exe::LuaObject_Destruct(&luaObject9);
            exe::LuaObject_Destruct(&frame.luaObject2);
            letGo(gunPlatform2);
            exe::LuaObject_IterateNext(&luaObject12, &frame.luaObject4, &frame.luaObject6);
        }
        exe::LuaObject_Destruct(&frame.luaObject6);
        exe::LuaObject_Destruct(&frame.luaObject4);
        self = owner;
    }
    exe::LuaObject_GetByName(luaObject, &frame.luaObject4, kText_GunDelayGroups);
    if (exe::LuaObject_IsNil(&frame.luaObject4) == 0) {
        exe::LuaObject_Construct(&frame.listObject);
        exe::LuaObject_Construct(&frame.luaObject8);
        exe::LuaObject_IterateFirst(&frame.luaObject4, &frame.listObject, &frame.luaObject8);
        auto* object3 = &self->field_D8;
        Object_18* child_85{};
        Object_18* child_86{};
        DeviceClass* integer3{};
        u32 value3{};
        s32 value_42{};
        while (!exe::LuaObject_IsUnbound(&frame.listObject)) {
            const s32 value_43 = object3->field_4;
            const s32 value4 = value_43 != 0 ? object3->field_8 - value_43 >> 4 : 0;
            exe::STL_CheckedDwordVectorVector_Resize(object3, value4 + 1, 0, 0, 0, 0);
            const s32 value_44 = object3->field_4;
            const s32 value5 = value_44 != 0 ? object3->field_8 - value_44 >> 4 : 0;
            const s32 value6 = value5 - 1;
            checked::checkIndexShift<4>(object3, u32(value6));
            Object_19* object4 = pointer<Object_19>(u32(value6) * 16u + u32(object3->field_4));
            exe::LuaObject_Construct(&frame.entryObject);
            exe::LuaObject_Construct(&frame.luaObject7);
            exe::LuaObject_IterateFirst(&frame.luaObject8, &frame.entryObject, &frame.luaObject7);
            if (!exe::LuaObject_IsUnbound(&frame.entryObject)) {
                do {
                    integer3 = exe::LuaObject_GetInteger(&frame.luaObject7);
                    value_42 = object4->field_4;
                    frame.number = addressOf(integer3);
                    value3 = value_42 != 0 ? u32(s32(object4->field_8.address) - value_42 >> 2) : 0u;
                    if (value_42 != 0 && value3 < u32(object4->field_C - value_42 >> 2)) {
                        child_86 = object4->field_8.get();
                        child_86->deviceClass_0.address = addressOf(integer3);
                        object4->field_8.address = addressOf(&child_86->field_4);
                    }
                    else {
                        child_85 = object4->field_8.get();
                        checked::checkIteratorRange(u32(value_42), addressOf(child_85));
                        u32 inserted[2]{};
                        exe::function_441F30(object4, inserted, object4, child_85, &frame.number);
                    }
                    exe::LuaObject_IterateNext(&frame.luaObject8, &frame.entryObject, &frame.luaObject7);
                } while (!exe::LuaObject_IsUnbound(&frame.entryObject));
                self = owner;
            }
            exe::LuaObject_Destruct(&frame.luaObject7);
            exe::LuaObject_Destruct(&frame.entryObject);
            exe::LuaObject_IterateNext(&frame.luaObject4, &frame.listObject, &frame.luaObject8);
        }
        exe::LuaObject_Destruct(&frame.luaObject8);
        exe::LuaObject_Destruct(&frame.listObject);
    }
    exe::LuaObject_Destruct(&frame.luaObject4);
    exe::LuaObject_GetByName(luaObject, &frame.luaObject2, kText_DefaultEquipment);
    if (exe::LuaObject_IsNil(&frame.luaObject2) == 0) {
        self->field_110.deviceClass_24.address = addressOf(exe::LuaObject_GetInteger(&frame.luaObject2));
    }
    else {
        self->field_110.deviceClass_24.address = 0;
    }
    exe::LuaObject_GetByName(luaObject, &frame.entryObject, kText_Equipments);
    if (exe::LuaObject_IsNil(&frame.entryObject) == 0) {
        frame.number = 1;
        exe::LuaObject_GetByIndex(&frame.entryObject, &frame.itemObject, 1);
        DeviceClass* integer4{};
        DeviceClass* allocate3{};
        LuaObject* byIndex{};
        GunPlatform* gunPlatform4{};
        float x_0{};
        Object_20* allocate4{};
        GunPlatform* gunPlatform5{};
        DeviceClass* integer5{};
        while (exe::LuaObject_IsNil(&frame.itemObject) == 0) {
            bool leftOut = false;                                           // memreview: a device of this loadout that is no device
            auto* allocate5 = as<GunPlatform>(allocate(12u));
            if (!allocate5) {
                frame.current = 0;
            }
            else {
                allocate5->table = 0u;
                allocate5->field_4.address = 0;
                allocate5->deviceClass_8.address = 0;
                frame.current = addressOf(allocate5);
            }
            exe::LuaObject_Construct(&frame.luaObject4);
            exe::LuaObject_Construct(&frame.luaObject6);
            exe::LuaObject_IterateFirst(&frame.itemObject, &frame.luaObject4, &frame.luaObject6);
            while (!exe::LuaObject_IsUnbound(&frame.luaObject4)) {
                pending = addressOf(exe::LuaObject_GetInteger(&frame.luaObject4));
                effectHandle.field_0 = bitsOf(3e+01f);
                if (!exe::LuaObject_IsNumber(&frame.luaObject6)) {
                    const bool noPair = exe::LuaObject_IsNil(exe::LuaObject_GetByIndex(&frame.luaObject6, &frame.luaObject5, 1));
                    exe::LuaObject_Destruct(&frame.luaObject5);
                    if (!noPair) {
                        integer5 = exe::LuaObject_GetInteger(exe::LuaObject_GetByIndex(&frame.luaObject6, &frame.luaObject5, 1));
                        exe::LuaObject_Destruct(&frame.luaObject5);
                        integer4 = exe::LuaObject_GetInteger(exe::LuaObject_GetByIndex(&frame.luaObject6, &frame.luaObject5, 2));
                        exe::LuaObject_Destruct(&frame.luaObject5);
                        byIndex = exe::LuaObject_GetByIndex(&frame.luaObject6, &frame.luaObject5, 3);
                    }
                    else {
                        integer5 = exe::LuaObject_GetInteger(exe::LuaObject_GetByName(&frame.luaObject6, &frame.luaObject5, kText_Platform));
                        exe::LuaObject_Destruct(&frame.luaObject5);
                        integer4 = exe::LuaObject_GetInteger(exe::LuaObject_GetByName(&frame.luaObject6, &frame.luaObject5, kText_Ammo));
                        exe::LuaObject_Destruct(&frame.luaObject5);
                        byIndex = exe::LuaObject_GetByName(&frame.luaObject6, &frame.luaObject5, kText_ReloadTime);
                    }
                    effectHandle.field_0 = bitsOf(exe::LuaReference_GetFloatOrDefault(byIndex, 3e+01f));
                    exe::LuaObject_Destruct(&frame.luaObject5);
                }
                else {
                    integer5 = exe::LuaObject_GetInteger(&frame.luaObject6);
                    integer4 = pointer<DeviceClass>(0x1);
                }
                if (!isDevice(integer5)) {                                  // the pages of the hangar and the support ask every loadout for the picture of its first device
                    x32::glog("scripts: loadout %d of a unit class has the device %d, which has no DeviceClass of a known Type: it is left out", s32(frame.number), s32(addressOf(integer5)));
                    leftOut = true;
                    exe::LuaObject_IterateNext(&frame.itemObject, &frame.luaObject4, &frame.luaObject6);
                    continue;
                }
                allocate4 = as<Object_20>(allocate(16u));
                if (!allocate4) {
                    allocate4 = nullptr;
                }
                else {
                    gunPlatform4 = pointer<GunPlatform>(pending);
                    x_0 = floatOf(effectHandle.field_0);
                    allocate4->deviceClass_4.address = addressOf(integer5);
                    allocate4->deviceClass_8.address = addressOf(integer4);
                    allocate4->gunPlatform_0.address = addressOf(gunPlatform4);
                    allocate4->field_C = x_0;
                }
                allocate3 = as<DeviceClass>(allocate(12u));
                if (!allocate3) {
                    allocate3 = nullptr;
                }
                else {
                    at<s32>(allocate3, 0) = 0;
                    allocate3->deviceClass_4.address = 0;
                    allocate3->field_8.address = 0;
                }
                gunPlatform5 = pointer<GunPlatform>(frame.current);
                allocate3->field_8.address = addressOf(allocate4);
                at<s32>(allocate3, 0) = gunPlatform5->deviceClass_8.address;
                if (gunPlatform5->table == 0u) {
                    gunPlatform5->field_4.address = addressOf(allocate3);
                }
                else {
                    gunPlatform5->deviceClass_8->deviceClass_4.address = addressOf(allocate3);
                }
                gunPlatform5->deviceClass_8.address = addressOf(allocate3);
                allocate3->deviceClass_4.address = 0;
                ++gunPlatform5->table;
                exe::LuaObject_IterateNext(&frame.itemObject, &frame.luaObject4, &frame.luaObject6);
            }
            if (leftOut && pointer<GunPlatform>(frame.current)->table == 0u) {
                x32::glog("scripts: loadout %d of a unit class has no device left: the class ends with the loadout before it", s32(frame.number));   // the numbers of the others stay
                release(pointer<void>(frame.current));
                exe::LuaObject_Destruct(&frame.luaObject6);
                exe::LuaObject_Destruct(&frame.luaObject4);
                break;
            }
            auto* allocate6 = as<Object_14>(allocate(12u));
            if (!allocate6) {
                allocate6 = nullptr;
            }
            else {
                allocate6->field_0.address = 0;
                allocate6->field_4.address = 0;
                allocate6->gunPlatform_8.address = 0;
            }
            allocate6->gunPlatform_8.address = frame.current;
            VehicleClass* vehicleClass = owner;
            allocate6->field_0.address = vehicleClass->field_110.field_20.address;
            if (vehicleClass->field_110.field_18 == 0) {
                vehicleClass->field_110.field_1C.field_0.address = addressOf(allocate6);
            }
            else {
                vehicleClass->field_110.field_20->field_4.address = addressOf(allocate6);
            }
            vehicleClass->field_110.field_20.address = addressOf(allocate6);
            allocate6->field_4.address = 0;
            ++vehicleClass->field_110.field_18;
            exe::LuaObject_Destruct(&frame.luaObject6);
            exe::LuaObject_Destruct(&frame.luaObject4);
            exe::LuaObject_Destruct(&frame.itemObject);
            DeviceClass* deviceClass = pointer<DeviceClass>(frame.number + 1);
            frame.number = addressOf(deviceClass);
            exe::LuaObject_GetByIndex(&frame.entryObject, &frame.itemObject, deviceClass);
        }
        exe::LuaObject_Destruct(&frame.itemObject);
        self = owner;
    }
    self->field_110.deviceClass_24.address = planes_loadout::held(self, self->field_110.deviceClass_24.address);   // memreview: a DefaultEquipment that is not in Equipments
    exe::LuaObject_Destruct(&frame.entryObject);
    exe::LuaObject_Destruct(&frame.luaObject2);
    const float x3 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(luaObject, &frame.luaObject5, kText_ReconModifier), 1.0f);
    self->field_B8 = x3 * x3;
    exe::LuaObject_Destruct(&frame.luaObject5);
    exe::LuaObject_GetByName(luaObject, &frame.luaObject2, kText_ReconClass);
    if (exe::LuaObject_IsNil(&frame.luaObject2) == 0) {
        s32 sensorClass{};
        auto* resolve = exe::SensorClassTable_Resolve(&sensorClass, exe::LuaObject_GetInteger(&frame.luaObject2));
        auto* resolve2 = (*resolve).get();
        auto* child_B4 = self->field_B4.get();
        if (child_B4 != resolve2) {
            self->field_B4.address = addressOf(resolve2);
            hold(resolve2);
            if (child_B4 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_B4->field_4}) == 0) callVirtual(child_B4, 0);
        }
        GunPlatform* gunPlatform6 = pointer<GunPlatform>(sensorClass);
        if (gunPlatform6 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&gunPlatform6->field_4}) == 0) {
            callVirtual(gunPlatform6, 0 /* InvokeDeletingDestructor */);
        }
    }
    exe::LuaObject_Destruct(&frame.luaObject2);
    exe::LuaObject_GetByName(luaObject, &frame.itemObject, kText_MovieCameraPositions);
    if (!exe::LuaObject_IsTable(&frame.itemObject)) {
        self->gunPlatform_BC.address = 0;
    }
    else {
        auto* allocate7 = as<GunPlatform>(allocate(24u));
        pending = addressOf(allocate7);
        if (!allocate7) {
            allocate7 = nullptr;
        }
        else {
            allocate7->table = 0u;
            allocate7->field_4.address = 0;
            allocate7->deviceClass_8.address = 0;
            auto* object5 = &allocate7->field_C;
            auto* result2 = exe::function_955BE0();
            object5->field_4.address = addressOf(result2);
            result2->field_21 = 1;
            auto* child_4 = object5->field_4.get();
            child_4->field_4.address = addressOf(child_4);
            auto* child_42 = object5->field_4.get();
            child_42->field_0.address = addressOf(child_42);
            auto* child_43 = object5->field_4.get();
            child_43->field_8.address = addressOf(child_43);
            object5->field_8 = 0;
        }
        at<s32>(as<u8>(owner), 188) = addressOf(allocate7);
        exe::LuaObject_GetByName(&frame.itemObject, &frame.entryObject, kText_Positions);
        exe::LuaObject_Construct(&frame.luaObject4);
        exe::LuaObject_Construct(&frame.luaObject6);
        exe::LuaObject_IterateFirst(&frame.entryObject, &frame.luaObject4, &frame.luaObject6);
        while (!exe::LuaObject_IsUnbound(&frame.luaObject4)) {
            const s32 cameraPlace = ::scene::cameraPlace(s32(addressOf(exe::LuaObject_GetInteger(&frame.luaObject4))));   // memreview: a key below 1, or one that would make a list of any size
            auto* object6 = pointer<Object_22>(cameraPlace);
            if (cameraPlace < 0) {
                exe::LuaObject_IterateNext(&frame.entryObject, &frame.luaObject4, &frame.luaObject6);
                continue;
            }
            frame.camera.name = String{};
            ::camera_input::VehicleCameraLimits limits;
            frame.camera.pureCut = exe::LuaReference_GetBooleanOrDefault(exe::LuaObject_GetByName(&frame.luaObject6, &frame.luaObject5, kText_PureSnitt), 0);
            exe::LuaObject_Destruct(&frame.luaObject5);
            if (frame.camera.pureCut == 0) {
                auto* result3 = exe::LuaObject_ConstructStringOrDefault(exe::LuaObject_GetByName(&frame.luaObject6, &frame.luaObject5, kText_Name), 0, &frame.string, s32(game::exe::var::strings::empty));
                frame.camera.name.assign(*result3);
                frame.string.destroy();
                exe::LuaObject_Destruct(&frame.luaObject5);
                exe::LuaObject_GetByName(&frame.luaObject6, &luaObject11, kText_MinHorzAngle);
                exe::LuaObject_GetByName(&frame.luaObject6, &luaObject10, kText_MaxHorzAngle);
                if (exe::LuaObject_IsNil(&luaObject11) == 0 || exe::LuaObject_IsNil(&luaObject10) == 0) {
                    limits.leftmost = exe::LuaObject_GetNumber(&luaObject11);
                    limits.rightmost = exe::LuaObject_GetNumber(&luaObject10);
                }
                exe::LuaObject_GetByName(&frame.luaObject6, &luaObject9, kText_MinVertAngle);
                exe::LuaObject_GetByName(&frame.luaObject6, &frame.luaObject2, kText_MaxVertAngle);
                if (exe::LuaObject_IsNil(&luaObject9) == 0 || exe::LuaObject_IsNil(&frame.luaObject2) == 0) {
                    limits.lowest = exe::LuaObject_GetNumber(&luaObject9);
                    limits.highest = exe::LuaObject_GetNumber(&frame.luaObject2);
                }
                exe::LuaObject_Destruct(&frame.luaObject2);
                exe::LuaObject_Destruct(&luaObject9);
                exe::LuaObject_Destruct(&luaObject10);
                exe::LuaObject_Destruct(&luaObject11);
            }
            GunPlatform* gunPlatform7 = pointer<GunPlatform>(at<s32>(as<u8>(owner), 188));
            if (s32(addressOf(object6)) >= s32(gunPlatform7->field_4.address)) {
                exe::VehicleCameraArray_Resize(gunPlatform7, 0, &object6->field_1);
            }
            String* string5 = pointer<String>(s32(addressOf(object6)) * 92 + s32(gunPlatform7->table));
            string5->assign(frame.camera.name);
            at<float>(string5, 8) = frame.camera.values[0];
            at<float>(string5, 12) = frame.camera.values[1];
            at<float>(string5, 16) = frame.camera.values[2];
            at<float>(string5, 20) = frame.camera.values[3];
            at<float>(string5, 24) = frame.camera.values[4];
            at<float>(string5, 28) = frame.camera.values[5];
            at<float>(string5, 32) = frame.camera.values[6];
            at<float>(string5, 36) = frame.camera.values[7];
            at<float>(string5, 40) = frame.camera.values[8];
            at<float>(string5, 44) = frame.camera.values[9];
            at<float>(string5, 48) = frame.camera.values[10];
            at<float>(string5, 52) = frame.camera.values[11];
            at<float>(string5, 56) = frame.camera.values[12];
            at<float>(string5, 60) = frame.camera.values[13];
            at<float>(string5, 64) = frame.camera.values[14];
            at<float>(string5, 68) = frame.camera.values[15];
            at<float>(string5, 72) = limits.leftmost;
            at<float>(string5, 76) = limits.rightmost;
            at<float>(string5, 80) = limits.lowest;
            at<float>(string5, 84) = limits.highest;
            at<u8>(string5, 88) = frame.camera.pureCut;
            frame.camera.name.destroy();
            exe::LuaObject_IterateNext(&frame.entryObject, &frame.luaObject4, &frame.luaObject6);
        }
        exe::LuaObject_Destruct(&frame.luaObject6);
        exe::LuaObject_Destruct(&frame.luaObject4);
        exe::LuaObject_Destruct(&frame.entryObject);
        exe::LuaObject_GetByName(&frame.itemObject, &frame.luaObject7, kText_SnittPositions);
        exe::LuaObject_Construct(&frame.listObject);
        exe::LuaObject_Construct(&frame.luaObject8);
        exe::LuaObject_IterateFirst(&frame.luaObject7, &frame.listObject, &frame.luaObject8);
        Object_22* object9 = nullptr;
        bool yes{};
        Object_23* object10{};
        DeviceClass* integer6{};
        s32 value7{};
        Object_27* object11{};
        s32 value8{};
        s32 value9{};
        Object_23* object12{};
        while (!exe::LuaObject_IsUnbound(&frame.listObject)) {
            auto* string6 = exe::LuaObject_GetString(&frame.listObject);
            frame.positionName.construct(as<char>(string6));
            PointerArray indices{};
            exe::LuaObject_Construct(&frame.luaObject4);
            exe::LuaObject_Construct(&frame.entryObject);
            exe::LuaObject_IterateFirst(&frame.luaObject8, &frame.luaObject4, &frame.entryObject);
            Object_23* kind{};
            if (!exe::LuaObject_IsUnbound(&frame.luaObject4)) {
                kind = nullptr;
                do {
                    object9 = as<Object_22>(advance(exe::LuaObject_GetInteger(&frame.luaObject4), -1));
                    if (s32(addressOf(object9)) >= s32(addressOf(kind))) {
                        object10 = &object9->field_1;
                        if (s32(addressOf(object10)) > indices.index) {
                            exe::PodPointerArray_Reserve(&indices, object10);
                            kind = indices.kind.get();
                        }
                        yes = s32(addressOf(object10)) >= s32(addressOf(kind));
                        if (s32(addressOf(object10)) > s32(addressOf(kind))) {
                            object11 = as<Object_27>(advance(indices.words.get(), s32(addressOf(kind)) * 4));
                            value8 = s32(addressOf(object10) - addressOf(kind));
                            for (;;) {
                                if (object11) object11->field_0 = 0;
                                object11 = advance(object11, 4);
                                value9 = value8 - 1;
                                if (value8 == 1) break;
                                value8 = value9;
                            }
                            yes = s32(addressOf(object10)) >= s32(addressOf(kind));
                        }
                        if (!yes) {
                            do {
                                kind = advance(kind, -1);
                            } while (s32(addressOf(object10)) < s32(addressOf(kind)));
                        }
                        indices.kind.address = addressOf(object10);
                        kind = object10;
                    }
                    integer6 = exe::LuaObject_GetInteger(&frame.entryObject);
                    at<s32>(indices.words, s32(addressOf(object9)) * 4) = addressOf(advance(integer6, -1));
                    exe::LuaObject_IterateNext(&frame.luaObject8, &frame.luaObject4, &frame.entryObject);
                } while (!exe::LuaObject_IsUnbound(&frame.luaObject4));
            }
            else {
                kind = nullptr;
            }
            exe::PodPointerArray_Assign(exe::function_7A4590(at<s32>(as<u8>(owner), 188) + 12, &frame.positionName), object9, &indices);
            exe::LuaObject_Destruct(&frame.entryObject);
            exe::LuaObject_Destruct(&frame.luaObject4);
            const s32 index = indices.index;
            if (index < 0 && index < 1) {
                auto* new_ = exe::operator_new(4);
                if (s32(addressOf(kind)) > 0) {
                    Object_24* object7 = pointer<Object_24>(s32(indices.words.address - addressOf(new_)));
                    auto* object8 = new_;
                    auto* object13 = kind;
                    for (;;) {
                        if (object8) {
                            object9 = pointer<Object_22>(at<s32>(object7, s32(addressOf(object8))));
                            part<s32>(object8->items_0, 0) = addressOf(object9);
                        }
                        object8 = advance(object8, 4);
                        object12 = advance(object13, -1);
                        if (object13 == pointer<Object_23>(0x1)) break;
                        object13 = object12;
                    }
                }
                exe::free(indices.words);
                indices.words.address = addressOf(new_);
                indices.index = 1;
            }
            bool yes2 = s32(addressOf(kind)) <= 0;
            if (s32(addressOf(kind)) < 0) {
                auto* object14 = as<Object_26>(advance(indices.words.get(), s32(addressOf(kind)) * 4));
                s32 value10 = -s32(addressOf(kind));
                for (;;) {
                    if (object14) object14->field_0 = 0;
                    object14 = advance(object14, 4);
                    value7 = value10 - 1;
                    if (value10 == 1) break;
                    value10 = value7;
                }
                yes2 = s32(addressOf(kind)) <= 0;
            }
            if (!yes2) {
                do {
                    kind = advance(kind, -1);
                } while (s32(addressOf(kind)) > 0);
            }
            indices.kind.address = 0;
            exe::free(indices.words);
            frame.positionName.destroy();
            exe::LuaObject_IterateNext(&frame.luaObject7, &frame.listObject, &frame.luaObject8);
        }
        exe::LuaObject_Destruct(&frame.luaObject8);
        exe::LuaObject_Destruct(&frame.listObject);
        exe::LuaObject_Destruct(&frame.luaObject7);
    }
    exe::LuaObject_Destruct(&frame.itemObject);
    s32 boolean{};
    if (exe::LuaObject_IsNil(exe::LuaObject_GetByName(luaObject, &frame.luaObject2, kText_Repair)) == 0) {
        auto* byName2 = exe::LuaObject_GetByName(luaObject, &frame.luaObject5, kText_Repair);
        frame.state = 1;
        boolean = exe::LuaObject_GetBoolean(byName2);
    }
    else {
        boolean = 1;
    }
    const s32 value11 = frame.state & 1;
    VehicleClass* vehicleClass2 = owner;
    vehicleClass2->hasDepthCharges = u8(boolean);
    if (value11 != 0) exe::LuaObject_Destruct(&frame.luaObject5);
    exe::LuaObject_Destruct(&frame.luaObject2);
    exe::LuaObject_GetByName(luaObject, &luaObject13, kText_Flags);
    if (exe::LuaObject_IsTable(&luaObject13)) {
        exe::LuaObject_Construct(&frame.listObject);
        exe::LuaObject_Construct(&frame.luaObject4);
        exe::LuaObject_IterateFirst(&luaObject13, &frame.listObject, &frame.luaObject4);
        if (!exe::LuaObject_IsUnbound(&frame.listObject)) {
            frame.state = addressOf(&vehicleClass2->field_110);
            DeviceClass* integer7{};
            GunPlatform* gunPlatform8{};
            DeviceClass* child_44{};
            Object_22* object15{};
            u32 value12{};
            do {
                do {
                    integer7 = exe::LuaObject_GetInteger(&frame.listObject);
                    gunPlatform8 = pointer<GunPlatform>(frame.state);
                    child_44 = gunPlatform8->field_4.get();
                    object15 = as<Object_22>(advance(integer7, -1));
                    if (child_44) {
                        value12 = s32(gunPlatform8->deviceClass_8.address - addressOf(child_44)) / 20;
                        if (value12 > addressOf(object15)) break;
                    }
                    exe::function_95D850(gunPlatform8, advance(object15, 1), 0, 0, 0, 0, 0);
                } while (false);
                checked::checkIndex<20>(gunPlatform8, addressOf(object15));
                auto* object16 = as<Object_29>(advance(gunPlatform8->field_4.get(), s32(addressOf(object15) * 20u)));
                object16->field_0 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(&frame.luaObject4, &frame.luaObject5, kText_SizeHorizontal), 2.5f);
                exe::LuaObject_Destruct(&frame.luaObject5);
                object16->field_4 = exe::LuaReference_GetFloatOrDefault(exe::LuaObject_GetByName(&frame.luaObject4, &frame.luaObject5, kText_SizeVertical), 1.5f);
                exe::LuaObject_Destruct(&frame.luaObject5);
                auto* result4 = exe::LuaObject_ConstructStringOrDefault(exe::LuaObject_GetByName(&frame.luaObject4, &frame.luaObject5, kText_ForcedTexture), 0, &textureName, s32(game::exe::var::strings::empty));
                auto* string7 = &object16->field_8;
                string7->assign(*result4);
                textureName.destroy();
                exe::LuaObject_Destruct(&frame.luaObject5);
                exe::NativeString_Assign(&frame.string, s32(game::exe::var::strings::empty));
                auto* characters2 = frame.string.characters.get();
                s32 stricmp{};
                if (string7->length == 0) {
                    stricmp = frame.string.length != 0 ? -1 : 0;
                }
                else if (frame.string.length == 0) {
                    stricmp = 1;
                }
                else {
                    stricmp = exe::stricmp(string7->characters, characters2);
                }
                const bool textureGiven = stricmp != 0;
                if (characters2) {
                    DeviceClass* deviceClass2 = pointer<DeviceClass>(frame.string.length + 1);
                    exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(0), characters2, deviceClass2, 1);
                }
                if (textureGiven) object16->field_10 = callVirtual<s32>(g_F8D394.get(), 25, {string7, 0});
                exe::LuaObject_IterateNext(&luaObject13, &frame.listObject, &frame.luaObject4);
            } while (!exe::LuaObject_IsUnbound(&frame.listObject));
        }
        exe::LuaObject_Destruct(&frame.luaObject4);
        exe::LuaObject_Destruct(&frame.listObject);
    }
    exe::LuaObject_Destruct(&luaObject13);
    exe::LuaObject_Destruct(&luaObject12);
    frame.specRole.destroy();
    frame.cockpitMesh.destroy();
    exe::LuaObject_Destruct(&luaObject14);
    exe::LuaObject_Destruct(&luaObject16);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_VehicleClass_ReadLuaFields), "auto_script", "VehicleClass_ReadLuaFields", GAME_MEMBER(VehicleClass_ReadLuaFields)},
};
extern "C" const x32::Fn k3a_00960230 = GAME_MEMBER(VehicleClass_ReadLuaFields); extern "C" void k3_00960230(x32::Cpu& c) { k3a_00960230(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
