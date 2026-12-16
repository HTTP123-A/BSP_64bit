// xships7ab230e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships7ab230e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships7ab230e {
namespace {
// 7AB230
void MParatrooper_SetLandingPos(MParatrooper* self, float x1) {
    float local{};
    local = x1;
    const float local2 = local;
    self->field_47C.x = pointer<Vec3>(bitsOf(local2))->x;
    auto* p = &self->field_47C;
    p->y = pointer<Vec3>(bitsOf(local2))->y;
    p->z = pointer<Vec3>(bitsOf(local2))->z;
    exe::World_GroundHeightAt(g_E188A8->world_19CC, p, &local);
    self->field_47C.y = local;
    auto* object_3 = g_E188A8.get();
    if (object_3->field_1FE4 == 1 && object_3->field_218C == 0) {
        SessionMessage sessionMessage{};
        exe::SessionMessage_ConstructBase(&sessionMessage, 113);
        sessionMessage.entries = p->x;
        sessionMessage.field_24 = p->y;
        const float z = p->z;
        sessionMessage.name = 0;
        sessionMessage.field_1A = 0;
        sessionMessage.field_4 = 1;
        sessionMessage.direction = 0;
        sessionMessage.vtable = kTable_SessionMessage;
        sessionMessage.field_28 = z;
        exe::Session_RouteMessage(self, &sessionMessage, 4, 0);
        auto* child_3BC = self->field_3BC.get();
        if (child_3BC) self->field_4B8 = child_3BC->field_180;
    }
}

// 7AB330
bool handle_message(MParatrooper* self, Object_5* object) {
    if (object->field_10 != 113) return exe::BombProjectile_HandleMessage(self, object);
    exe::MParatrooper_SetLandingPos(self, &object->field_20);
    return true;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::BSP_MParatrooper_SetLandingPos), "auto_ships", "MParatrooper_SetLandingPos", GAME_MEMBER(MParatrooper_SetLandingPos)},
    {EXE_ROW(fn::ships::handle_message), "auto_ships", "handle_message", GAME_MEMBER(handle_message)},
};
extern "C" const x32::Fn k3a_007AB230 = GAME_MEMBER(MParatrooper_SetLandingPos); extern "C" void k3_007AB230(x32::Cpu& c) { k3a_007AB230(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
