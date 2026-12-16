// xmission984800e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmission984800e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmission984800e {
namespace {
// 984800
// to polish: 55 places without a name
void MissionEvents_ReportTarget(MissionEvents* self, Object_3* object, Object_3* object2) {
    auto* child_24 = self->field_24.get();
    struct { String part; u8 rest[68]; } string_{};
    String& string = string_.part;
    at<s32>(&string, 8) = kTable_WarningManager;
    at<s32>(&string, 12) = addressOf(child_24);
    if (child_24) {
        call(imported(kImport_EnterCriticalSection), 0, {child_24});
        ++child_24->field_18;
    }
    self->items_F8[12] = 0;
    self->items_F8[13] = 0;
    string.length = 0;
    string.characters.address = 0;
    exe::NativeString_Resize(&string, 6, 1);
    auto* characters = string.characters.get();
    Object_6* length2 = pointer<Object_6>(string.length);
    if (characters) std::memcpy(characters, pointer<void>(kText_target), addressOf(advance(length2, 1)));
    auto* channelIndex = exe::WarningManager_ChannelIndex(as<WarningManager>(self->items_F8), &string);
    if (characters) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, advance(length2, 1), 1);
    }
    if (channelIndex->field_8 != 0) {
        at<s32>(&string, 36) = 0;
        at<s32>(&string, 40) = 0;
        at<s32>(&string, 44) = 0;
        auto* allocate2 = as<Object_6>(allocate(8u));
        if (!allocate2) {
            allocate2 = nullptr;
        }
        else {
            allocate2->field_0 = kTable_WarningManager_;
            if (!object) {
                allocate2->field_4 = 0;
            }
            else {
                allocate2->field_4 = object->field_174;
            }
        }
        string.length = addressOf(allocate2);
        exe::function_975EA0(advance(&string, 32), &string);
        auto* allocate3 = as<Object_6>(allocate(8u));
        string.length = addressOf(allocate3);
        u32 value{};
        if (!allocate3) {
            allocate3 = nullptr;
            value = 0u;
        }
        else {
            exe::ObserverMember9348_Construct(advance(&string, 48), object2);
            at<s32>(&string, 48) = kTable_WarningManager__;
            const s32 value2 = !object2 ? 0 : object2->field_174;
            at<u16>(&string, 72) = u16(value2);
            allocate3->field_0 = kTable_WarningManager_;
            allocate3->field_4 = at<u16>(&string, 72);
            value = 1u;
        }
        string.length = addressOf(allocate3);
        exe::function_975EA0(advance(&string, 32), &string);
        if (value & 1) exe::ObserverMember9348_Destruct(advance(&string, 48));
        at<s32>(&string, 20) = 0;
        at<s32>(&string, 24) = 0;
        at<s32>(&string, 28) = 0;
        exe::WarningChannel_Evaluate(channelIndex, advance(&string, 32), advance(&string, 16));
        Ref<Object_9>* p = pointer<Ref<Object_9>>(at<s32>(&string, 36));
        for (u32 i = 0u; p && i < u32(at<s32>(&string, 40) - s32(addressOf(p)) >> 2); ++i) {
            auto* p2 = p[i].get();
            auto* p3 = as<s32>(p + i);
            if (p2) {
                callVirtual(p2, 0, {1});
                *p3 = 0;
                p = pointer<Ref<Object_9>>(at<s32>(&string, 36));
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
            exe::variant_construct_entity(advance(&string, 48), object);
            exe::LuaVariantVector_PushBack(allocate4, advance(&string, 48));
            exe::variant_destruct(advance(&string, 48));
            exe::variant_construct_entity(advance(&string, 48), object2);
            exe::LuaVariantVector_PushBack(allocate4, advance(&string, 48));
            exe::variant_destruct(advance(&string, 48));
            u32 value3 = 0u;
            for (;;) {
                string2 = pointer<String>(at<s32>(&string, 20));
                if (!string2 || value3 >= u32(at<s32>(&string, 24) - s32(addressOf(string2)) >> 3)) break;
                exe::MissionLuaHost_CallNamedThreadSafe(g_E188A8->missionLuaHost_1A08, 0, string2 + s32(value3), allocate4, 0, -1);
                ++value3;
            }
            if (allocate4) {
                exe::LuaVariantVector_Resize(allocate4, 0);
                exe::free(allocate4->data);
                exe::free_BF65AC(allocate4);
                string2 = pointer<String>(at<s32>(&string, 20));
            }
            p = pointer<Ref<Object_9>>(at<s32>(&string, 36));
            self->items_F8[13] = 1;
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
            p = pointer<Ref<Object_9>>(at<s32>(&string, 36));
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

// 985590
void WarningManager_DispatchGenerateChannel(WarningManager* self, Object_12* entity) {
    auto* child_24 = self->field_24.get();
    struct { Object_13 part; u8 rest[16]; } local_{};
    Object_13& local = local_.part;
    local.field_14 = kTable_WarningManager;
    local.field_18.address = addressOf(child_24);
    if (child_24) {
        call(imported(kImport_EnterCriticalSection), 0, {child_24});
        ++child_24->field_18;
    }
    exe::NativeString_Assign(&local.field_C, callVirtual<s32>(entity, 4));
    const s32 value_C4 = entity->field_C4;
    self->field_104 = 0;
    self->field_105 = 0;
    local.field_4.length = 0;
    local.field_4.characters.address = 0;
    exe::NativeString_Resize(&local.field_4, 8, 1);
    auto* characters = local.field_4.characters.get();
    Object_6* length2 = pointer<Object_6>(local.field_4.length);
    if (characters) std::memcpy(characters, pointer<void>(kText_generate), addressOf(advance(length2, 1)));
    auto* channelIndex = exe::WarningManager_ChannelIndex(advance(self, 248), &local.field_4);
    if (characters) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, advance(length2, 1), 1);
    }
    if (channelIndex->field_8 != 0) {
        local.field_30.address = 0;
        local.field_34 = 0;
        local.field_38 = 0;
        auto* allocate2 = as<WarningEventRecord>(allocate(12u));
        local.warningEventRecord_0.address = addressOf(allocate2);
        String string{};
        WarningEventRecord* construct{};
        if (!allocate2) {
            construct = nullptr;
        }
        else {
            exe::NativeString_CopyConstruct(&string, &local.field_C);
            construct = exe::WarningEventRecord_Construct(allocate2, string.length, string.characters);
        }
        local.warningEventRecord_0.address = addressOf(construct);
        exe::function_975EA0(&local.field_2C, &local);
        auto* allocate3 = as<WarningEventRecord>(allocate(8u));
        if (!allocate3) {
            allocate3 = nullptr;
        }
        else {
            allocate3->field_0 = kTable_WarningManager___;
            allocate3->field_4 = value_C4;
        }
        local.warningEventRecord_0.address = addressOf(allocate3);
        exe::function_975EA0(&local.field_2C, &local);
        local.field_20.address = 0;
        local.field_24.address = 0;
        local.field_28 = 0;
        exe::WarningChannel_Evaluate(channelIndex, &local.field_2C, &local.field_1C);
        auto* child_30 = local.field_30.get();
        for (u32 i = 0u; child_30 && i < u32(local.field_34 - s32(addressOf(child_30)) >> 2); ++i) {
            auto* child_302 = child_30[i].get();
            auto* p = as<s32>(child_30 + i);
            if (child_302) {
                callVirtual(child_302, 0, {1});
                *p = 0;
                child_30 = local.field_30.get();
            }
        }
        auto* child_20 = local.field_20.get();
        if (child_20 && s32(local.field_24.address - addressOf(child_20)) >> 3 != 0) {
            auto* allocate4 = as<LuaVariantVector>(allocate(12u));
            if (!allocate4) {
                allocate4 = nullptr;
            }
            else {
                allocate4->data = 0;
                allocate4->size = 0;
                allocate4->capacity = 0;
            }
            exe::variant_construct_string(&local.field_3C, &local.field_C);
            exe::LuaVariantVector_PushBack(allocate4, &local.field_3C);
            exe::variant_destruct(&local.field_3C);
            exe::variant_construct_int(&local.field_3C, value_C4);
            exe::LuaVariantVector_PushBack(allocate4, &local.field_3C);
            exe::variant_destruct(&local.field_3C);
            u32 value = 0u;
            for (;;) {
                child_20 = local.field_20.get();
                if (!child_20 || value >= u32(s32(local.field_24.address - addressOf(child_20)) >> 3)) break;
                exe::MissionLuaHost_CallNamedThreadSafe(g_E188A8->missionLuaHost_1A08, 0, child_20 + s32(value), allocate4, 0, -1);
                ++value;
            }
            if (allocate4) {
                exe::LuaVariantVector_Resize(allocate4, 0);
                exe::free(allocate4->data);
                exe::free_BF65AC(allocate4);
                child_20 = local.field_20.get();
            }
            child_30 = local.field_30.get();
            self->field_105 = 1;
        }
        if (child_20) {
            auto* child_242 = local.field_24.get();
            if (child_20 != child_242) {
                do {
                    child_20->destroy();
                    ++child_20;
                } while (child_20 != child_242);
                child_20 = local.field_20.get();
            }
            exe::free_BF65AC(child_20);
            child_30 = local.field_30.get();
        }
        local.field_20.address = 0;
        local.field_24.address = 0;
        local.field_28 = 0;
        if (child_30) exe::free_BF65AC(child_30);
    }
    local.field_C.destroy();
    if (child_24) {
        --child_24->field_18;
        call(imported(kImport_LeaveCriticalSection), 0, {child_24});
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::missionScript::reportTarget), "auto_mission", "MissionEvents_ReportTarget", GAME_MEMBER(MissionEvents_ReportTarget)},
    {EXE_ROW(fn::mission::WarningManager_DispatchGenerateChannel), "auto_mission", "WarningManager_DispatchGenerateChannel", GAME_MEMBER(WarningManager_DispatchGenerateChannel)},
};
extern "C" const x32::Fn k3a_00984800 = GAME_MEMBER(MissionEvents_ReportTarget); extern "C" void k3_00984800(x32::Cpu& c) { k3a_00984800(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
