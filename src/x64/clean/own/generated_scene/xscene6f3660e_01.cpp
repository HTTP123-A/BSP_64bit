// xscene6f3660e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xscene6f3660e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscene6f3660e {
namespace {
// 6F3660
// to polish: 13 places without a name, block left with break
void CommandBuilding_RespawnGarrison(CommandBuilding* self, SpawnSpec* find) {
    u32 value{};
    if (self->field_77C <= 0) {
        value = 0u;
    }
    else {
        s32 value2 = 0;
        s32 value3 = 0;
        value = 0u;
        Object_6* child_778{};
        SpawnSpec* spawnSpec{};
        Observer* result{};
        Recon* recon_54{};
        Object_9* object{};
        SpawnSpec* spawnSpec2{};
        Observer* observer{};
        Observer* observer_14{};
        SpawnSpec* find2{};
        GameSingleton* gameSingleton_770{};
        s32 construct{};
        Object_11* orCreate{};
        ScenePropertyBagRef* allocate2{};
        do {
            bool leave = false;
            do {
                gameSingleton_770 = self->gameSingleton_770.get();
                object = as<Object_9>(advance(self->field_778.get(), value2));
                if (object->field_5C > s32(addressOf(gameSingleton_770))) {
                    if (object->missionEntity_14) {
                        if (g_E188A8->field_1FE4 != 2) exe::MissionEntity_Kill(object->missionEntity_14, 2);
                        child_778 = self->field_778.get();
                        observer = pointer<Observer>(at<s32>(child_778, value2 + 20));
                        find = as<SpawnSpec>(advance(child_778, value2));
                        if (observer) {
                            exe::Observer_UnregisterPair(observer, find);
                            find->observer_14.address = 0;
                        }
                        value = (value & 0xFFFFFFu) | 0x1000000u;
                        leave = true;
                        break;
                    }
                    if (object->field_5C > s32(addressOf(gameSingleton_770))) {
                        if (object->missionEntity_14) break;
                        leave = true;
                        break;
                    }
                }
                if (!object->missionEntity_14) {
                    if (g_E188A8->field_1FE4 == 2) {
                        leave = true;
                        break;
                    }
                    find2 = exe::ScenePropertyBag_Find(object->scenePropertyBag_58, kText_Type);
                    orCreate = exe::VehicleClass_GetOrCreate(find2->vehicleClass_C, 1, find);
                    spawnSpec = as<SpawnSpec>(advance(self->field_778.get(), value2));
                    result = callVirtual<Observer*>(orCreate, 10, {0});
                    observer_14 = spawnSpec->observer_14.get();
                    if (observer_14 != result) {
                        if (observer_14) exe::Observer_UnregisterPair(observer_14, spawnSpec);
                        spawnSpec->observer_14.address = addressOf(result);
                        if (result) exe::Observer_RegisterPair(result, spawnSpec);
                    }
                    spawnSpec2 = as<SpawnSpec>(advance(self->field_778.get(), value2));
                    callVirtual(spawnSpec2->observer_14.get(), 38, {0, g_E188A8->field_19CC, &spawnSpec2->field_18});
                    recon_54 = self->recon_54.get();
                    exe::SpawnSpec_SetField0C_Provisional(exe::ScenePropertyBag_Find(at<s32>(self->field_778, value2 + 88), kText_Party), recon_54);
                    find = exe::ScenePropertyBag_Find(at<s32>(self->field_778, value2 + 88), kText_Skill);
                    exe::SpawnSpec_SetField0C_Provisional(find, callVirtual<Recon*>(self, 75 /* GetBot390 */));
                    allocate2 = as<ScenePropertyBagRef>(allocate(12u));
                    if (!allocate2) {
                        construct = 0;
                    }
                    else {
                        construct = exe::ScenePropertyBagRef_Construct(allocate2, exe::ScenePropertyBag_Clone(at<s32>(self->field_778, value2 + 88)));
                    }
                    at<s32>(pointer<u8>(at<s32>(self->field_778, value2 + 20)), 192) = construct;
                    at<s32>(pointer<u8>(at<s32>(self->field_778, value2 + 20)), 1820) = addressOf(self);
                    self->field_7D4 = 1;
                    leave = true;
                    break;
                }
            } while (false);
            if (!leave) {
                auto* missionEntity_14 = object->missionEntity_14.get();
                find = pointer<SpawnSpec>(missionEntity_14->field_0 + 296);
                const s32 result2 = callVirtual<s32>(self, 75 /* GetBot390 */);
                call(u32(find->field_0), missionEntity_14, {result2});
            }
            ++value3;
            value2 += 100;
        } while (value3 < self->field_77C);
    }
    callVirtual(self, 74 /* Forward */, {callVirtual<s32>(self, 75 /* GetBot390 */)});
    if (value >> 24 != 0u) {
        auto* frontEndManager = g_E198C4.get();
        if (frontEndManager && exe::InGameHudRootScreen_GetSelectedListUnit(frontEndManager->screens) == self) {
            exe::HudWeaponGroupScreen_RebindFirstUnit(g_E198C4->hudWeaponGroupScreen_50);
        }
    }
}

// 6F38E0
void CommandBuilding_RescaleGarrisonArmour(CommandBuilding* self, GameSingleton* gameSingleton, s32 arg2) {
    if (gameSingleton == pointer<GameSingleton>(0x4)) {
        const s32 value = 0;
        for (s32 i = 0; i < self->field_77C; ++i) {
            auto* spawnSpec = as<SpawnSpec>(advance(self->field_778.get(), i * 100));
            if (spawnSpec->gameSingleton_5C.get() == pointer<GameSingleton>(0x4) && spawnSpec->field_60 <= arg2 && !spawnSpec->observer_14) {
                spawnSpec->gameSingleton_5C.address = self->gameSingleton_770.address;
            }
        }
        exe::CommandBuilding_RespawnGarrison(self);
        return;
    }
    if (gameSingleton == self->gameSingleton_770.get()) return;
    self->gameSingleton_770.address = addressOf(gameSingleton);
    self->field_774 = 0.0f;
    const float x_4C = self->field_538->field_4C;
    auto* orCreate = exe::GameSingleton_00e19a64_GetOrCreate(self);
    auto* gameSingleton_770 = self->gameSingleton_770.get();
    self->field_368 = orCreate->items_18[s32(addressOf(gameSingleton_770))] * x_4C;
    const float x_48 = self->field_538->field_48;
    auto* orCreate2 = exe::GameSingleton_00e19a64_GetOrCreate(gameSingleton_770);
    const float x = at<float>(orCreate2, s32(self->gameSingleton_770.address) * 4 + 4) * x_48;
    self->field_36C = x;
    exe::CommandBuilding_RespawnGarrison(self);
}

// 6F39B0
void CommandBuilding_AddGarrisonParatrooper(CommandBuilding* self, s32 arg1) {
    auto* child_764 = self->field_764.get();
    call(imported(kImport_EnterCriticalSection), 0, {child_764});
    ++child_764->field_18;
    const s32 value_7E4 = self->field_7E4;
    auto* pointerVector = &self->field_7DC;
    if (self->field_7DC.field_4 == value_7E4) {
        s32 value = value_7E4 * 2;
        if (value <= 1) value = 1;
        exe::PointerVector_Reserve(pointerVector, value);
    }
    s32* p = pointer<s32>(pointerVector->field_0 + pointerVector->field_4 * 4);
    if (p) *p = arg1;
    ++pointerVector->field_4;
    auto* child_7642 = self->field_764.get();
    --child_7642->field_18;
    call(imported(kImport_LeaveCriticalSection), 0, {child_7642});
}

// 6F3A20
bool CommandBuilding_AnyPadOccupied(CommandBuilding* self) {
    s32 value{};
    Object_19* child_4{};
    s32 value_0{};
    Object_21* child_8{};
    for (auto* avoidZoneManager_794 = self->avoidZoneManager_794.get(); avoidZoneManager_794 != advance(self->avoidZoneManager_794.get(), s32(self->avoidZoneManager_798.address) * 4); avoidZoneManager_794 = advance(avoidZoneManager_794, 4)) {
        Object_20* object = pointer<Object_20>(avoidZoneManager_794->vtable + 508);
        auto* child_0 = object->field_4->field_0.get();
        for (;;) {
            child_4 = object->field_4.get();
            ::game::checked::checkIterator(addressOf(object) == addressOf(object));
            if (child_0 == child_4) break;
            ::game::checked::checkIterator(child_0 != object->field_4.get());
            child_8 = child_0->field_8.get();
            value_0 = child_8->field_0;
            if (value_0 == 0) value_0 = child_8->field_8;
            value = value_0 == 0 ? 0 : value_0 + 484;
            if (exe::Manager21D0_IsEntryActiveAndSet(g_E188A8->manager21D0_21D0, value)) return true;
            ::game::checked::checkIterator(child_0 != object->field_4.get());
            child_0 = child_0->field_0.get();
        }
    }
    return false;
}

// 6F3AF0
Vec3* CommandBuilding_NearestPadStandoffPoint(CommandBuilding* self, AvoidZoneManager* avoidZoneManager, Vec3* to, AvoidZoneManager* avoidZoneManager2, s32 arg3) {
    if (self->field_C8 == 0) exe::EntityPose_RefreshWorld(self, avoidZoneManager);
    auto* avoidZoneManager_798 = self->avoidZoneManager_798.get();
    auto* avoidZoneManager_794 = self->avoidZoneManager_794.get();
    auto* avoidZoneManager_7942 = self->avoidZoneManager_794.get();
    Object_24 local2{};
    local2.field_14 = self->field_FC;
    local2.field_1C = self->field_104;
    u32 local3[16]{};
    if (avoidZoneManager_7942 != advance(avoidZoneManager_794, s32(addressOf(avoidZoneManager_798)) * 4)) {
        float x = 3.4028235e+38f;
        do {
            const s32 vtable = avoidZoneManager_7942->vtable;
            if (pointer<EntityPose>(vtable)->worldValid == 0) {
                const s32 parent = pointer<EntityPose>(vtable)->parent;
                if (parent != 0) exe::EntityPose_RefreshWorld(parent, avoidZoneManager_798);
                const s32 parent2 = pointer<EntityPose>(vtable)->parent;
                Matrix* multiply4x4{};
                if (parent2 == 0) {
                    multiply4x4 = pointer<Matrix>(vtable + 116);
                }
                else {
                    multiply4x4 = exe::Matrix_Multiply4x4(vtable + 116, local3, parent2 + 204);
                }
                exe::Matrix_Copy4x4X87(vtable + 204, multiply4x4);
                pointer<EntityPose>(vtable)->worldValid = 1;
                pointer<EntityPose>(vtable)->clearedOnRefresh = 0;
            }
            local2.field_8 = pointer<EntityPose>(vtable)->field_FC - floatOf(avoidZoneManager2->vtable);
            local2.field_C = pointer<EntityPose>(vtable)->field_100 - avoidZoneManager2->criticalSection;
            local2.field_10 = pointer<EntityPose>(vtable)->field_104 - avoidZoneManager2->groupSlots;
            const float x_C = local2.field_C;
            const float x_8 = local2.field_8;
            const float x_10 = local2.field_10;
            const float x2 = x_C * x_C + x_8 * x_8 + x_10 * x_10;
            if (x > x2) {
                if (pointer<EntityPose>(vtable)->worldValid == 0) exe::EntityPose_RefreshWorld(vtable, avoidZoneManager2);
                local2.field_14 = pointer<EntityPose>(vtable)->field_FC;
                local2.field_1C = pointer<EntityPose>(vtable)->field_104;
                x = x2;
            }
            avoidZoneManager_794 = self->avoidZoneManager_798.get();
            avoidZoneManager_7942 = advance(avoidZoneManager_7942, 4);
            avoidZoneManager_798 = advance(self->avoidZoneManager_794.get(), s32(addressOf(avoidZoneManager_794)) * 4);
        } while (avoidZoneManager_7942 != avoidZoneManager_798);
    }
    Object_23 local{};
    local.field_0 = local2.field_14;
    local.field_4 = local2.field_1C;
    auto* pushOutForLayer = exe::AvoidZoneManager_PushOutForLayer(exe::AvoidZoneManager_GetSingleton(avoidZoneManager_794), &local2, &local, 1e+01f, arg3);
    const float x_0 = pushOutForLayer->field_0;
    local.field_0 = x_0;
    const float x_4 = pushOutForLayer->field_4;
    to->x = x_0;
    to->y = 0.0f;
    to->z = x_4;
    return to;
}

// 6F4A00
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list); moved to tools/_retired/laneF_gen
void enter_6F4A00(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool zero = false, less = false;
    push(c, ebp);
    ebp = esp;
    esp &= 0xFFFFFFF8u;
    push(c, 0xFFFFFFFFu);
    push(c, game::exe::fn::eh::hasFailedPart);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x18u;
    push(c, ebx);
    push(c, esi);
    push(c, edi);
    ebx = 0;
    edi = ecx;
    { const u32 left = memory<u32>(edi + 0x77C), right = ebx, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esp + 0x14) = ebx;
    if (less || zero) goto at6F4AF9;
at6F4A35:
    eax = memory<u32>(edi + 0x778);
    esi = memory<u32>(ebx + eax + 0x14);
    if (esi == 0) goto at6F4ADF;
    edx = memory<u32>(esi);
    eax = memory<u32>(ebp + 8);
    edx = memory<u32>(edx + 0x5C);
    push(c, eax);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::units::hasFailedPart + 0x54);
    if (u8(eax) == 0) goto at6F4ADF;
    eax = 0;
    push(c, 1);
    push(c, 0xFu);
    ecx = esp + 0x20;
    memory<u32>(esp + 0x20) = eax;
    memory<u32>(esp + 0x24) = eax;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::units::hasFailedPart + 0x73);  // NativeString_Resize
    eax = memory<u32>(esp + 0x1C);
    if (eax == 0) goto at6F4A91;
    ecx = memory<u32>(esp + 0x18);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::InferiorFailure);  // "InferiorFailure"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::units::hasFailedPart + 0x8E);  // _memcpy
    esp += 0xCu;
at6F4A91:
    edx = memory<u32>(esi);
    edx = memory<u32>(edx + 0x198);
    eax = esp + 0x13;
    push(c, eax);
    push(c, 0);
    ecx = esp + 0x20;
    push(c, ecx);
    ecx = esi;
    memory<u32>(esp + 0x38) = 0;
    enter(c, esp, edx, game::exe::fn::units::hasFailedPart + 0xB1);
    ecx = memory<u32>(esp + 0x1C);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0x2C) = 0xFFFFFFFFu;
    if (zero) goto at6F4AD8;
    eax = memory<u32>(esp + 0x18);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::units::hasFailedPart + 0xD1);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::units::hasFailedPart + 0xD8);  // SizedStoragePool_ReturnBlock
at6F4AD8:
    if (memory<u8>(esp + 0x13) != 0) goto at6F4B0F;
at6F4ADF:
    eax = memory<u32>(esp + 0x14);
    eax += 1;
    ebx += 0x64u;
    { const u32 left = eax, right = memory<u32>(edi + 0x77C), result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esp + 0x14) = eax;
    if (less) goto at6F4A35;
at6F4AF9:
    setLow(eax, 0);
    ecx = memory<u32>(esp + 0x24);
    memory<u32>(x32::g_fs) = ecx;
    edi = pop(c);
    esi = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 8; return;
at6F4B0F:
    ecx = memory<u32>(esp + 0x24);
    edi = pop(c);
    esi = pop(c);
    setLow(eax, 1);
    memory<u32>(x32::g_fs) = ecx;
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 8; return;
}

// 6F4B30
void GarrisonVector_PushBack(GarrisonVector* self, s32 arg1) {
    const s32 value_8 = self->field_8;
    if (self->field_4 == value_8) {
        s32 value = value_8 * 2;
        if (value <= 1) value = 1;
        exe::GarrisonVector_Reserve(self, value);
    }
    GarrisonEntry* garrisonEntry = pointer<GarrisonEntry>(self->field_4 * 100 + self->field_0);
    if (garrisonEntry) exe::GarrisonEntry_CopyConstruct(garrisonEntry, arg1);
    ++self->field_4;
}

// 6F4BA0
void GarrisonVector_Resize(GarrisonVector* self, s32 arg1) {
    if (arg1 > self->field_8) exe::GarrisonVector_Reserve(self, arg1);
    const s32 value_4 = self->field_4;
    if (value_4 < arg1) {
        s32 value = value_4 * 100;
        s32 value2 = arg1 - value_4;
        for (;;) {
            Object_33* object = pointer<Object_33>(self->field_0 + value);
            if (object) {
                object->field_4 = 0;
                object->field_8 = 0;
                object->field_C = 0;
                object->field_14 = 0;
                object->field_10 = 1;
                object->field_0 = kTable_HudWeaponGroupArray;
                object->field_58 = 0;
            }
            value += 100;
            const s32 value3 = value2 - 1;
            if (value2 == 1) break;
            value2 = value3;
        }
    }
    while (arg1 < self->field_4) {
        --self->field_4;
        SpawnSpec* spawnSpec = pointer<SpawnSpec>(self->field_4 * 100 + self->field_0);
        auto* child_58 = spawnSpec->field_58.get();
        if (child_58) callVirtual(child_58, 0, {1});
        spawnSpec->field_0 = kTable_GarrisonVector;
        auto* observer_14 = spawnSpec->observer_14.get();
        if (observer_14) exe::Observer_UnregisterPair(observer_14, spawnSpec);
        exe::CallbackOwner_Destroy(spawnSpec);
    }
    self->field_4 = arg1;
}

// 6F4CC0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (B10.64 U3), kept below: still called in this file
void enter_6F4CC0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const Fpu fpu{c};
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word18 = memory<u32>(entry - 0x18);
    eax = memory<u32>(x32::g_fs);
    fpu.push(part<float>(arg1, 0));
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::CommandBuilding_Update;
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word18 = ecx;
    part<float>(word18, 0) = float(fpu.pop());
    enter(c, entry - 0x18, game::exe::fn::app::BSP_LandFort_FrameUpdate, game::exe::fn::scene::CommandBuilding_Update + 0x25);  // LandFort_FrameUpdate
    eax = memory<u32>(game::exe::var::theGame);
    if (memory<u8>(eax + 0x19C4) != 0) goto at6F4CFE;
    enter(c, entry - 0x14, game::exe::fn::app::BSP_DebugFeatureOwner_GetSingleton, game::exe::fn::scene::CommandBuilding_Update + 0x38);  // DebugFeatureOwner_GetSingleton
    if (memory<u8>(eax + 0x2C) == 0) goto at6F4CFE;
at6F4CFE:
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 8; return;
}


// 6F4D10
// to polish: 65 places without a name, block left with break, long
void CommandBuilding_HandleMessageD3(CommandBuilding* self, GameSingleton* gameSingleton, s32 arg2) {
    self->field_7A8 = 0.0f;
    if (self->gameSingleton_528.get() == pointer<GameSingleton>(0xFFFFFFFF)) {
        self->gameSingleton_528.address = addressOf(gameSingleton);
    }
    struct { String part; u8 rest[60]; } string_{};
    String& string = string_.part;
    if (u8(arg2) == 0) {
        auto* object_13 = g_E188A8.get();
        const s32 value_18EC = object_13->field_18EC;
        if (value_18EC >= 0 && value_18EC <= 7 && addressOf(self->recon_54.get()) == u32(at<s32>(pointer<u8>(at<s32>(object_13, value_18EC * 4 + 6348)), 40))) {
            exe::NativeString_Assign(advance(&string, 16), s32(game::exe::var::strings::empty));
            exe::NativeString_Assign(advance(&string, 24), kText_globals_cblost_you);
            exe::NarrativeList_Append(g_E188A8->narrativeList_21E8, advance(&string, 24), advance(&string, 16), 0);
            advance(&string, 24)->destroy();
            advance(&string, 16)->destroy();
        }
        auto* recon_54 = self->recon_54.get();
        if (recon_54 != pointer<Recon>(0x2)) {
            exe::Recon_EnsureSlot(recon_54);
            g_F874B8 = 0.0f;
            exe::NativeString_Assign(advance(&string, 16), s32(game::exe::var::strings::empty));
            exe::NativeString_Assign(advance(&string, 24), kText_globals_cblost_we);
            exe::WarningManager_PostLossChatLine(self->recon_54, advance(&string, 24), advance(&string, 16));
            advance(&string, 24)->destroy();
            advance(&string, 16)->destroy();
            exe::NativeString_Assign(advance(&string, 16), s32(game::exe::var::strings::empty));
            exe::NativeString_Assign(advance(&string, 24), kText_globals_cbneutralized_we);
            exe::WarningManager_PostLossChatLine(!self->recon_54, advance(&string, 24), advance(&string, 16));
            advance(&string, 24)->destroy();
            advance(&string, 16)->destroy();
        }
    }
    do {
        auto* recon_542 = self->recon_54.get();
        at<s32>(&string, 24) = self->field_180;
        at<s32>(&string, 16) = addressOf(recon_542);
        if (gameSingleton != pointer<GameSingleton>(0x8)) {
            if (gameSingleton != pointer<GameSingleton>(0x9)) {
                Recon* recon_58{};
                Recon* recon{};
                s32 value{};
                Recon* recon2{};
                do {
                    recon2 = pointer<Recon>(at<s32>(pointer<u8>(at<s32>(g_E188A8, s32(addressOf(gameSingleton)) * 4 + 6348)), 40));
                    string.length = addressOf(recon2);
                    if (!recon2) {
                        recon = nullptr;
                        recon_58 = pointer<Recon>(0x2);
                    }
                    else {
                        if (recon2 == pointer<Recon>(0x1)) {
                            value = at<s32>(pointer<u8>(self->table), 44);
                            recon = recon2;
                            recon_58 = recon2;
                            break;
                        }
                        recon_58 = self->recon_58.get();
                        recon = recon2;
                    }
                    value = at<s32>(pointer<u8>(self->table), 44);
                } while (false);
                s32 value2{};
                do {
                    at<s32>(&string, 8) = 0;
                    call(u32(value), self, {recon, recon_58, advance(&string, 8)});
                    const u32 value_7B4 = self->field_7B4;
                    if (value_7B4 <= 7u) {
                        auto* recon_7B0 = self->recon_7B0.get();
                        if (at<s32>(pointer<u8>(at<s32>(g_E188A8, s32(value_7B4) * 4 + 6348)), 40) == s32(addressOf(recon_7B0)) && recon_7B0 == recon2) {
                            auto* spawnSpec = &self->field_2B0;
                            self->field_2B0.field_28 = -1;
                            auto* observer_14 = spawnSpec->observer_14.get();
                            if (observer_14) {
                                exe::Observer_UnregisterPair(observer_14, spawnSpec);
                                spawnSpec->observer_14.address = 0;
                            }
                            spawnSpec->field_18 = 0;
                            value2 = 1;
                            break;
                        }
                    }
                    value2 = 0;
                } while (false);
                if (self->recon_7B0.get() == pointer<Recon>(0x2) || u8(value2) == 0) {
                    exe::CommandBuilding_Repair(self, self, 1.0f, 1.0f);
                    const s32 value3 = 0;
                    for (s32 i = 0; i < self->field_77C; ++i) {
                        auto* child_778 = self->field_778.get();
                        auto* p = as<Ref<CommandBuilding>>(advance(child_778, i * 100 + 20));
                        if (at<s32>(child_778, i * 100 + 20) != 0) exe::CommandBuilding_Repair(self, *p, 1.0f, 1.0f);
                    }
                }
                callVirtual(self, 133 /* RefreshPads */);
                break;
            }
            if (recon_542 != pointer<Recon>(0x2) && g_E188A8->field_1FE4 == 2) self->recon_7B0.address = addressOf(recon_542);
        }
        auto* recon_582 = self->recon_58.get();
        self->field_7D8 = self->field_538->field_190;
        string.length = 2;
        at<s32>(&string, 8) = 0;
        callVirtual(self, 11 /* SetPartyRaceLuaMirror */, {2, recon_582, advance(&string, 8)});
    } while (false);
    callVirtual(self, 81 /* AssignSingleDeviceRole */, {gameSingleton});
    const s32 value4 = 0;
    for (s32 j = 0; j < self->field_77C; ++j) {
        auto* child_7782 = self->field_778.get();
        auto* p2 = as<Ref<CommandBuilding>>(advance(child_7782, j * 100 + 20));
        if (at<s32>(child_7782, j * 100 + 20) != 0) {
            callVirtual((*p2).get(), 115);
            auto* p3 = as<Ref<CommandBuilding>>(advance(self->field_778.get(), j * 100 + 20));
            auto* p32 = (*p3).get();
            at<s32>(&string, 8) = 0;
            callVirtual(p32, 11 /* SetPartyRaceLuaMirror */, {string.length, (*p3)->recon_58, advance(&string, 8)});
            callVirtual(pointer<void>(at<s32>(self->field_778, j * 100 + 20)), 81, {gameSingleton});
        }
    }
    if (u8(arg2) == 0) {
        auto* object_132 = g_E188A8.get();
        const s32 value_18EC2 = object_132->field_18EC;
        if (value_18EC2 >= 0 && value_18EC2 <= 7 && addressOf(self->recon_54.get()) == u32(at<s32>(pointer<u8>(at<s32>(object_132, value_18EC2 * 4 + 6348)), 40))) {
            string.construct(pointer<char>(game::exe::var::strings::empty));
            advance(&string, 8)->construct(pointer<char>(kText_globals_cbcaptured_you));
            exe::NarrativeList_Append(g_E188A8->narrativeList_21E8, advance(&string, 8), &string, 0);
            advance(&string, 8)->destroy();
            string.destroy();
        }
        if (self->recon_54.get() != pointer<Recon>(0x2)) {
            string.construct(pointer<char>(game::exe::var::strings::empty));
            advance(&string, 8)->construct(pointer<char>(kText_globals_cbcaptured_we));
            exe::WarningManager_PostLossChatLine(self->recon_54, advance(&string, 8), &string);
            advance(&string, 8)->destroy();
            string.destroy();
        }
    }
    if (g_E188A8->field_1FE4 != 2) {
        exe::SessionMessage_ConstructBase(advance(&string, 32), 212);
        at<u16>(&string, 56) = 0;
        at<s32>(&string, 36) = 1;
        at<u8>(&string, 58) = 0;
        at<s32>(&string, 32) = kText__02o;
        at<s32>(&string, 60) = 0;
        at<s32>(&string, 64) = 0;
        exe::Session_RouteMessage(self, advance(&string, 32), 7, 0);
        at<s32>(&string, 32) = kTable_SessionMessageRoot;
    }
    if (exe::InGameHudRootScreen_GetSelectedListUnit(g_E198C4->screens) == self) {
        exe::LimboScreen_ShowConfigMessage(g_E198C4->limboScreen_E8);
        auto* frontEndManager = g_E198C4.get();
        if (frontEndManager->currentInterface == frontEndManager->requestedInterface && frontEndManager->currentArgument == frontEndManager->requestedArgument) {
            exe::FrontEndManager_PushInterfaceRequest(frontEndManager, 52, 0);
            frontEndManager = g_E198C4.get();
        }
        const s32 requestedInterface = frontEndManager->requestedInterface;
        if (frontEndManager->currentInterface != requestedInterface || frontEndManager->currentArgument != frontEndManager->requestedArgument) {
            callVirtual(frontEndManager, 4, {requestedInterface, frontEndManager->requestedArgument});
        }
    }
    exe::WarningManager_ReportCapturePoint(g_F8A0C4, self, at<s32>(&string, 24), at<s32>(&string, 16));
    exe::unit_clear_vector660(self);
    exe::Unit_AttachFlagNode(self);
}

// 6F5460
// to polish: 6 places without a name
u8 CommandBuilding_HandleMessage(CommandBuilding* self, Object_35* object) {
    const s32 value = object->field_10 - 211;
    switch (value) {
    case 0: {
        exe::CommandBuilding_HandleMessageD3(self, object->gameSingleton_1C, part<u8>(object->field_20, 0));
        return 1;
    }
    case 1: {
        exe::CommandBuilding_RescaleGarrisonArmour(self, object->gameSingleton_1C, object->field_20);
        return 1;
    }
    case 2: {
        exe::CommandBuilding_HandleMessageD5(self, object->gameSingleton_1C, object->field_20, object->field_24);
        return 1;
    }
    case 3: {
        const s32 value2 = 0;
        for (s32 i = 0; i < self->field_77C; ++i) {
            auto* child_778 = self->field_778.get();
            auto* spawnSpec = as<SpawnSpec>(advance(child_778, i * 100));
            if (at<s32>(child_778, i * 100 + 20) == 0) {
                EntityHandleTable* child_0 = pointer<EntityHandleTable>(object->gameSingleton_1C->items_0[i]);
                if (u16(addressOf(child_0)) == 0) {
                    auto* observer_14 = spawnSpec->observer_14.get();
                    if (observer_14) {
                        exe::Observer_UnregisterPair(observer_14, spawnSpec);
                        spawnSpec->observer_14.address = 0;
                    }
                }
                else {
                    exe::ObserverMember_SetTarget(spawnSpec, exe::EntityHandleTable_Resolve(child_0));
                    auto* child_7782 = self->field_778.get();
                    auto* p = as<Ref<CommandBuilding>>(advance(child_7782, i * 100 + 20));
                    if (at<s32>(child_7782, i * 100 + 20) != 0) {
                        auto* p2 = (*p).get();
                        s32* p3 = pointer<s32>(p2->table + 296);
                        const s32 result = callVirtual<s32>(self, 75 /* GetBot390 */);
                        call(u32(*p3), p2, {result});
                        at<s32>(pointer<u8>(at<s32>(self->field_778, i * 100 + 20)), 1820) = addressOf(self);
                    }
                }
            }
        }
        auto* frontEndManager = g_E198C4.get();
        if (frontEndManager && exe::InGameHudRootScreen_GetSelectedListUnit(frontEndManager->screens) == self) {
            exe::HudWeaponGroupScreen_RebindFirstUnit(g_E198C4->hudWeaponGroupScreen_50);
        }
        return 1;
    }
    default: {
        return exe::LandFort_HandleMessage(self, object);
    }
    }
}

// 6F5610
CommandBuilding* CommandBuilding_Construct(CommandBuilding* self, s32 arg1) {
    exe::LandFort_Construct(self, arg1);
    auto* commandBuildingPowerupBinding = &self->field_758;
    exe::CommandBuildingPowerupBinding_Construct(commandBuildingPowerupBinding, self);
    self->table = kTable_CommandBuilding;
    self->byte20 = kText_PXo;
    self->field_24 = kTable_CommandBuilding_;
    self->field_170 = kText__0Xo;
    self->field_1E4 = kTable_CommandBuilding__;
    auto* fixedStepCallback = as<FixedStepCallback>(&self->field_2B0.field_60);
    fixedStepCallback->prev = kTable_CommandBuilding___;
    self->field_38C = kTable_CommandBuilding____;
    self->field_72C = kText_pXo;
    commandBuildingPowerupBinding->field_0 = kTable_CommandBuilding_____;
    self->field_778.address = 0;
    self->field_77C = 0;
    self->field_780 = 0;
    auto* object = &self->field_784;
    object->field_4 = exe::function_59FD60();
    object->field_8 = 0;
    self->avoidZoneManager_794.address = 0;
    self->avoidZoneManager_798.address = 0;
    self->field_79C = 0;
    self->field_7BC = 1.0f;
    self->field_7C0 = -exe::Random_UniformFloatRange(1, 0, 1.0f);
    self->field_7DC.field_0 = 0;
    self->field_7DC.field_4 = 0;
    self->field_7E4 = 0;
    self->field_C4 = 28;
    self->field_764.address = addressOf(exe::CriticalSection_Create());
    self->field_768 = 0;
    self->gameSingleton_770.address = 0;
    self->field_774 = 0.0f;
    self->field_7D4 = 0;
    self->field_7D8 = 0.0f;
    self->field_790 = 0;
    exe::FixedStepCallback_Register(fixedStepCallback, 1);
    return self;
}

// ---- functions whose arguments come in registers
void enter_6F3660(Cpu& c) { enterPrivate(c, 0, [&] { return CommandBuilding_RespawnGarrison(incoming<CommandBuilding*>(c.ecx), incoming<SpawnSpec*>(c.ebx)); }); }
void enter_6F3AF0(Cpu& c) { enterPrivate(c, 3, [&] { return CommandBuilding_NearestPadStandoffPoint(incoming<CommandBuilding*>(c.ecx), incoming<AvoidZoneManager*>(c.eax), incomingArgument<Vec3*>(c, 0), incomingArgument<AvoidZoneManager*>(c, 1), incomingArgument<s32>(c, 2)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_CommandBuilding_RespawnGarrison), "auto_scene", "CommandBuilding_RespawnGarrison", enter_6F3660},
    {EXE_ROW(fn::other::BSP_CommandBuilding_RescaleGarrisonArmour), "auto_scene", "CommandBuilding_RescaleGarrisonArmour", GAME_MEMBER(CommandBuilding_RescaleGarrisonArmour)},
    {EXE_ROW(fn::other::BSP_CommandBuilding_AddGarrisonParatrooper), "auto_scene", "CommandBuilding_AddGarrisonParatrooper", GAME_MEMBER(CommandBuilding_AddGarrisonParatrooper)},
    {EXE_ROW(fn::scene::CommandBuilding_AnyPadOccupied), "auto_scene", "CommandBuilding_AnyPadOccupied", GAME_MEMBER(CommandBuilding_AnyPadOccupied)},
    {s32(game::exe::fn::other::BSP_CommandBuilding_NearestPadStandoffPoint), "auto_scene", "CommandBuilding_NearestPadStandoffPoint", enter_6F3AF0},
    {EXE_ROW(fn::units::hasFailedPart), "auto_scene", "CommandBuilding_AnyGarrisonOfKindInferiorFailure", enter_6F4A00},
    {EXE_ROW(fn::other::BSP_GarrisonVector_PushBack), "auto_scene", "GarrisonVector_PushBack", GAME_MEMBER(GarrisonVector_PushBack)},
    {EXE_ROW(fn::garrisonVector::resize), "auto_scene", "GarrisonVector_Resize", GAME_MEMBER(GarrisonVector_Resize)},
    {EXE_ROW(fn::scene::CommandBuilding_Update), "auto_scene", "CommandBuilding_Update", enter_6F4CC0},
    {EXE_ROW(fn::other::BSP_CommandBuilding_HandleMessageD3), "auto_scene", "CommandBuilding_HandleMessageD3", GAME_MEMBER(CommandBuilding_HandleMessageD3)},
    {EXE_ROW(fn::scene::CommandBuilding_HandleMessage), "auto_scene", "CommandBuilding_HandleMessage", GAME_MEMBER(CommandBuilding_HandleMessage)},
    {EXE_ROW(fn::other::BSP_CommandBuilding_Construct), "auto_scene", "CommandBuilding_Construct", GAME_MEMBER(CommandBuilding_Construct)},
};
extern "C" const x32::Fn k3a_006F4D10 = GAME_MEMBER(CommandBuilding_HandleMessageD3); extern "C" void k3_006F4D10(x32::Cpu& c) { k3a_006F4D10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006F38E0 = GAME_MEMBER(CommandBuilding_RescaleGarrisonArmour); extern "C" void k3_006F38E0(x32::Cpu& c) { k3a_006F38E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006F39B0 = GAME_MEMBER(CommandBuilding_AddGarrisonParatrooper); extern "C" void k3_006F39B0(x32::Cpu& c) { k3a_006F39B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006F4BA0 = GAME_MEMBER(GarrisonVector_Resize); extern "C" void k3_006F4BA0(x32::Cpu& c) { k3a_006F4BA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006F5610 = GAME_MEMBER(CommandBuilding_Construct); extern "C" void k3_006F5610(x32::Cpu& c) { k3a_006F5610(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_006F3660 = &::game::xscene6f3660e::enter_6F3660; extern "C" void k3_006F3660(x32::Cpu& c) { k3a_006F3660(c); }   // K3 direct target (batch 6: adapter of this module)
