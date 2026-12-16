// xships97f7e0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships97f7e0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships97f7e0e {
namespace {
// 97F7E0
void ReconWarning_Activate(ReconWarning* self) {
    self->field_C = 1;
    self->field_10 = g_F876A4;
    String string2{};
    Object_3 local{};
    String* concat{};
    u32 value{};
    if (self->field_98 == 0) {
        concat = &self->field_4;
        value = 0u;
    }
    else {
        exe::NativeString_Assign(&string2, kText_player);
        concat = exe::NativeString_Concat(&self->field_4, &local, &string2);
        value = 3u;
    }
    auto* warningMessageTable = g_F8A0C4.get();
    auto* pickVariant = exe::WarningMessageTable_PickVariant(warningMessageTable, exe::PowerupRandomNameMap_LookupOrInsert(&warningMessageTable->field_108, concat));
    String string{};
    string.length = 0;
    string.characters.address = 0;
    string.assign(*pickVariant);
    if (value & 2) {
        auto* sizedStoragePool_4 = local.sizedStoragePool_4.get();
        value &= 0xFDu;
        if (sizedStoragePool_4) {
            const s32 value2 = local.field_0 + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool_4);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, sizedStoragePool_4, value2, 1);
        }
    }
    if (value & 1) string2.destroy();
    exe::Warning_ResolveEntitySoundKeys(g_F8A0C4, &string, self->field_80);
    exe::Warning_AddMessage(self, &string);
    string.destroy();
}

// 983C10
// to polish: 52 places without a name
void WarningManager_DispatchRepairChannel(WarningManager* self, Object_7* entity, s32 setting) {
    auto* child_24 = self->field_24.get();
    struct { String part; u8 rest[60]; } string_{};
    String& string = string_.part;
    at<s32>(&string, 8) = kTable_WarningManager;
    at<s32>(&string, 12) = addressOf(child_24);
    if (child_24) {
        call(imported(kImport_EnterCriticalSection), 0, {child_24});
        ++child_24->field_18;
    }
    self->field_104 = 0;
    self->field_105 = 0;
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 6, 1);
    auto* characters = string.characters.get();
    Object_9* length2 = pointer<Object_9>(string.length);
    if (characters) std::memcpy(characters, pointer<void>(kText_repair), addressOf(advance(length2, 1)));
    auto* channelIndex = exe::WarningManager_ChannelIndex(advance(self, 248), &string);
    if (characters) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, advance(length2, 1), 1);
    }
    if (channelIndex->field_8 != 0) {
        at<s32>(&string, 36) = 0;
        at<s32>(&string, 40) = 0;
        at<s32>(&string, 44) = 0;
        auto* allocate2 = as<Object_9>(allocate(8u));
        if (!allocate2) {
            allocate2 = nullptr;
        }
        else {
            allocate2->field_0 = kTable_WarningManager_;
            if (!entity) {
                allocate2->field_4 = 0;
            }
            else {
                allocate2->field_4 = entity->field_174;
            }
        }
        string.length = addressOf(allocate2);
        exe::function_975EA0(advance(&string, 32), &string);
        auto* allocate3 = as<Object_9>(allocate(8u));
        if (!allocate3) {
            allocate3 = nullptr;
        }
        else {
            allocate3->field_0 = kTable_WarningManager__;
            at<s32>(allocate3, 4) = setting;
        }
        string.length = addressOf(allocate3);
        exe::function_975EA0(advance(&string, 32), &string);
        at<s32>(&string, 20) = 0;
        at<s32>(&string, 24) = 0;
        at<s32>(&string, 28) = 0;
        exe::WarningChannel_Evaluate(channelIndex, advance(&string, 32), advance(&string, 16));
        Ref<Object_11>* p = pointer<Ref<Object_11>>(at<s32>(&string, 36));
        for (u32 i = 0u; p && i < u32(at<s32>(&string, 40) - s32(addressOf(p)) >> 2); ++i) {
            auto* p2 = p[i].get();
            auto* p3 = as<s32>(p + i);
            if (p2) {
                callVirtual(p2, 0, {1});
                *p3 = 0;
                p = pointer<Ref<Object_11>>(at<s32>(&string, 36));
            }
        }
        String* string2 = pointer<String>(at<s32>(&string, 20));
        if (string2 && at<s32>(&string, 24) - s32(addressOf(string2)) >> 3 != 0) {
            auto* allocate4 = as<LuaVariantVector>(allocate(12u));
            if (!allocate4) {
                allocate4 = nullptr;
            }
            else {
                allocate4->data = 0;
                allocate4->size = 0;
                allocate4->capacity = 0;
            }
            exe::variant_construct_entity(advance(&string, 48), entity);
            exe::LuaVariantVector_PushBack(allocate4, advance(&string, 48));
            exe::variant_destruct(advance(&string, 48));
            exe::variant_construct_int(advance(&string, 48), setting);
            exe::LuaVariantVector_PushBack(allocate4, advance(&string, 48));
            exe::variant_destruct(advance(&string, 48));
            u32 value = 0u;
            for (;;) {
                string2 = pointer<String>(at<s32>(&string, 20));
                if (!string2 || value >= u32(at<s32>(&string, 24) - s32(addressOf(string2)) >> 3)) break;
                exe::MissionLuaHost_CallNamedThreadSafe(g_E188A8->missionLuaHost_1A08, 0, string2 + s32(value), allocate4, 0, -1);
                ++value;
            }
            if (allocate4) {
                exe::LuaVariantVector_Resize(allocate4, 0);
                exe::free(allocate4->data);
                exe::free_BF65AC(allocate4);
                string2 = pointer<String>(at<s32>(&string, 20));
            }
            p = pointer<Ref<Object_11>>(at<s32>(&string, 36));
            self->field_105 = 1;
        }
        if (string2) {
            String* string3 = pointer<String>(at<s32>(&string, 24));
            if (string2 != string3) {
                do {
                    string2->destroy();
                    ++string2;
                } while (string2 != string3);
                string2 = pointer<String>(at<s32>(&string, 20));
            }
            exe::free_BF65AC(string2);
            p = pointer<Ref<Object_11>>(at<s32>(&string, 36));
        }
        at<s32>(&string, 20) = 0;
        at<s32>(&string, 24) = 0;
        at<s32>(&string, 28) = 0;
        if (p) exe::free_BF65AC(p);
    }
    if (child_24) {
        --child_24->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_24});
    }
}

// 98B450
bool spatial_any_ship_in_box(s32 value, Aabb* aabb, Aabb* aabb2) {
    SpatialIndex spatialIndex2{};
    exe::SpatialIndex_CellOfPoint(&spatialIndex2, aabb);
    SpatialIndex spatialIndex{};
    exe::SpatialIndex_CellOfPoint(&spatialIndex, aabb2);
    s32 vtable = spatialIndex2.vtable;
    if (vtable <= spatialIndex.vtable) {
        s32 value_4 = spatialIndex2.field_4;
        Object_16* object = pointer<Object_16>(value + (vtable * 150 + value_4) * 4 + 132);
        Object_17* child_0{};
        Object_18* child_8{};
        do {
            if (value_4 <= spatialIndex.field_4) {
                auto* object2 = object;
                do {
                    child_0 = object2->field_0.get();
                    while (child_0) {
                        if (callVirtual<bool>(child_0->field_8->field_4C.get(), 23, {6})) {
                            child_8 = child_0->field_8.get();
                            if (exe::Aabb_Overlaps(aabb, aabb2, &child_8->field_13C, &child_8->field_148)) return true;
                        }
                        child_0 = child_0->field_4.get();
                    }
                    ++value_4;
                    object2 = advance(object2, 4);
                } while (value_4 <= spatialIndex.field_4);
                value_4 = spatialIndex2.field_4;
            }
            ++vtable;
            object = advance(object, 600);
        } while (vtable <= spatialIndex.vtable);
    }
    return false;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::ships::ReconWarning_Activate), "auto_ships", "ReconWarning_Activate", GAME_MEMBER(ReconWarning_Activate)},
    {EXE_ROW(fn::events::reportRepairChoice), "auto_ships", "WarningManager_DispatchRepairChannel", GAME_MEMBER(WarningManager_DispatchRepairChannel)},
    {EXE_ROW(fn::spatial::anyShipInBox), "auto_ships", "spatial_any_ship_in_box", GAME_MEMBER(spatial_any_ship_in_box)},
};
extern "C" const x32::Fn k3a_00983C10 = GAME_MEMBER(WarningManager_DispatchRepairChannel); extern "C" void k3_00983C10(x32::Cpu& c) { k3a_00983C10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0098B450 = GAME_MEMBER(spatial_any_ship_in_box); extern "C" void k3_0098B450(x32::Cpu& c) { k3a_0098B450(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
