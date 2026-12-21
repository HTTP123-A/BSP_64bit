#pragma once
#include "planes_types.h"
#include "airframe.h"
#include "own/shared/exe_frame.h"
#include "own/script/lua_handles.h"

namespace game::planes {
void* planeTick(Plane* plane);

// The pilot constructor builds two observer nodes after the task data.
struct PilotStorage {
    TaskStack tasks;
    u8 unknown60[0x84 - sizeof(TaskStack)];
    struct Observer { u8 data[28]; } observers[2];
};
static_assert(sizeof(PilotStorage) == 0xBC);

// The reader takes destinations. The writer takes values with the same tags.
template<bool loading> void transferPlane(Plane& p, void* archive) {
    namespace key = ::game::exe::var::text;
    namespace fn = ::game::exe::fn;
    auto begin = [&](u32 name) {
        if constexpr (loading) call(fn::saved::enterKey, archive, {0, name});
        else callVirtual(archive, 1, {0, name});
    };
    auto end = [&] {
        if constexpr (loading) call(fn::saved::leaveKey, archive);
        else callVirtual(archive, 2);
    };
    auto field = [&](u32 name, auto& value, u32 indexed = 0) {
        using T = std::remove_reference_t<decltype(value)>;
        constexpr int tag = std::is_same_v<T, float> ? 2 : sizeof(T) == 1 ? 3 : 1;
        if constexpr (loading) call(fn::saved::readField, archive, {indexed, name, tag, &value});
        else callVirtual(archive, 3, {indexed, name, tag, value});
    };
    auto scalar = [&](u32 name, auto& value) {
        if constexpr (loading) {
            ExeFrame temp(4);
            auto& result = frameWord<s32>(cpu().esp, 0);
            callVirtual(archive, 4, {0, name, 1, &result});
            value = result;
        } else field(name, value);
    };
    auto component = [&](u32 name, void* object, u32 method) {
        ExeFrame section(12);
        auto* words = &frameWord<u32>(cpu().esp, 0);
        call(loading ? fn::files::BSP_ArchiveReaderRef_Open : fn::files::BSP_ArchiveWriterRef_Open,
             archive, {words, 0, name});
        call(method, object, {words[0], words[1], words[2]});
    };

    auto& bay = bayOf(&p);
    auto& queue = bay.queue;
    auto saved = [&](u32 name, auto& owned, auto& slot) {
        if constexpr (loading) {
            slot = owned;
            field(name, slot);
            owned = slot;
        } else field(name, owned);
    };
    begin(key::plane);
    saved(key::originalEquipmentIndex, bay.loadout, p.loadout);
    saved(key::forcedDrop, queue.orders, p.roundsToDrop);
    begin(key::bulletBase);
    call(loading ? fn::weapons::BSP_BulletBase_ReadState : fn::saved::writeFlight, &p.controlMode, {archive});
    end();

    // Lua resolves unit handles at the archive boundary.
    if constexpr (loading) {
        p.squadron.address = 0;
        if (call<bool>(fn::script::BSP_LuaReader_HasKey, archive, {0, key::squadron})) {
            ExeFrame temp(4);
            auto& unit = frameWord<Ref<Squadron>>(cpu().esp, 0);
            unit.address = 0;
            callVirtual(archive, 4, {0, key::squadron, 4, &unit});
            setRef(p.squadron, script::unitOnly(unit.get()));
            field(key::formationIndex, p.formationIndex);
            field(key::squadronIndex, p.index);
        }
    } else if (auto* unit = script::unitOnly(p.squadron.get())) {
        callVirtual(archive, 3, {0, key::squadron, 4, unit});
        field(key::formationIndex, p.formationIndex);
        field(key::squadronIndex, p.index);
    }

    begin(key::control);
    field(key::pwrInput, p.input.power);
    field(key::yawInput, p.input.yaw);
    field(key::rollInput, p.input.roll);
    field(key::pitchInput, p.input.pitch);
    field(key::airBrakeInput, p.input.unknown10);
    field(key::gunFire, p.input.fires);
    field(key::turboInput, p.input.turbo);
    end();
    callVirtual(archive, 1, {0, key::dynamics});
    call(loading ? fn::render::BSP_PlaneFlightController_LoadFromArchive : fn::render::BSP_PlaneFlightController_SaveToArchive,
         &p.flight, {archive});
    callVirtual(archive, 2);
    begin(key::ctrlParams);
    field(key::rollF, p.kept.roll);
    field(key::yawF, p.kept.yaw);
    field(key::airBrakeF, p.kept.unknown10);
    field(key::pwrF, p.kept.power);
    field(key::pitchF, p.kept.pitch);
    end();
    begin(key::controlFactors);
    field(key::rollFactor, p.shares.roll);
    field(key::pitchFactor, p.shares.pitch);
    field(key::pwrFactor, p.shares.power);
    field(key::engFactor0, p.shares.engine[0]);
    field(key::engFactor1, p.shares.engine[1]);
    field(key::engFactor2, p.shares.engine[2]);
    field(key::engFactor3, p.shares.engine[3]);
    end();
    begin(key::controlShake);
    field(key::rollShake, p.unknownBE8.x);
    field(key::pitchShake, p.unknownBE8.y);
    field(key::pwrShake, p.unknownBE8.z);
    end();

    call(fn::planes::lookForSite, &p, {-1.0f});
    saved(key::bombing, queue.dropping, p.bombing);
    saved(key::bombDelay, queue.delay, p.bombDelay);
    field(key::playerControllable, p.engineIsOn);
    saved(key::numBombsTriggered, queue.pending, p.bombsTriggered);
    field(key::lastGunState, p.lastGunState);
    if constexpr (loading) {
        ExeFrame temp(4);
        auto& listed = frameWord<u8>(cpu().esp, 0);
        listed = 0;
        field(key::shootingListIn, listed);
        if (listed) call(fn::planes::beginFire, &p);
    } else field(key::shootingListIn, p.firingListed);
    begin(key::failures);
    for (u32 i = 0; i < 4; ++i) field(i, p.failures[i], 1);
    end();
    field(key::someFailure, p.hidesHits);
    auto& status = statusOf(&p);
    scalar(key::planestate, status.state);
    if constexpr (loading) p.state = status.state;
    if constexpr (loading) {
        p.isLanding = status.isLanding = p.unknown910 = 0;
        p.unknown90C = status.waterFill = 0;
        p.stateSeconds = status.stateSeconds = p.state == 7 ? 3600.0f : 0;
        call(fn::planes::stateChanged, &p, {1});
    }
    saved(key::planeflown, status.stateSeconds, p.stateSeconds);
    saved(key::planelanded, status.isLanding, p.isLanding);
    saved(key::planewaterfill, status.waterFill, p.unknown90C);

    const u32 storage = call(fn::crt::newMemory, 0, {sizeof(PilotStorage)});
    p.pilot.address = storage ? call(fn::planes::BSP_PilotBot_Construct, storage) : 0;
    callVirtual(p.pilot.get(), 1, {planeTick(&p)});
    call(fn::planes::updateAngles, &p, {0.0f});
    scalar(key::gearsState, status.gearMode);
    if constexpr (loading) p.gearMode = status.gearMode;
    component(key::partAnims, p.actuators.get(), loading ? fn::models::BSP_ActuatorBlock_LoadFromArchive : fn::models::BSP_ActuatorBlock_SaveToArchive);
    scalar(key::aiBayDoorState, queue.doorMode);
    if constexpr (loading) p.aiBayDoorState = queue.doorMode;
    saved(key::bayDoorTrgState, queue.selected, p.isSelected);
    component(key::rotorManager, &p.engines, loading ? fn::planes::BSP_PlaneStateBlock_LoadFromArchive : fn::planes::BSP_PlaneStateBlock_SaveToArchive);
    end();
}
}
