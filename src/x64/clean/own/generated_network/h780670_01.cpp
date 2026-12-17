// by hand: read line by line against the exe, the judge cannot show it (15.12.2026)
#include "h780670_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h780670 {
namespace {
// 780670
void Session_DispatchQueuedMessage(Object_1* object, Object_1* object2) {
    Ref<Object_1> local{};
    local.address = addressOf(object2);
    if (g_E188A8->field_5D4 != 13) {
        local->table = 0u;
        return;
    }
    auto* local2 = local.get();
    local2->table = 2u;
    if (callVirtual<bool>(object, 3, {71})) {
        local2->table = 1u;
        auto* object_3 = g_F871A4.get();
        auto* child_4 = object_3->field_4.get();
        local.address = addressOf(object);
        auto* allocateMessageNode = exe::SessionDeferred_AllocateMessageNode(object_3, child_4, &local);
        exe::STL_xlen_throw(game::exe::var::data::data_F871A0, 1);
        object_3->field_4.address = addressOf(allocateMessageNode);
        (*allocateMessageNode->field_4.get()).address = addressOf(allocateMessageNode);
        return;
    }
    if (!callVirtual<bool>(object, 3, {97})) {
        const s32 value = object->field_C - g_F876B0;
        s32 value2{};
        if (!callVirtual<bool>(object, 3, {73})) {
            value2 = 60;
        }
        else {
            value2 = 6000;
        }
        if (value <= 0) {
            auto* resolve = exe::EntityHandleTable_Resolve(object->field_18);
            if (!resolve) {
                local2->table = ((value > -10) - 1) & 2;
            }
            else if (resolve->field_BD == 0) {
                local2->table = 0u;
            }
            else if (!callVirtual<bool>(object, 3, {72})) {
                exe::Session_DispatchEntityMessage(resolve, object, local2);
            }
            else {
                exe::Session_DeliverEntitySyncMessage(resolve, object);
                local2->table = 2u;
            }
        }
        else if (value <= value2) local2->table = 0u;
    }
    else {
        auto* resolve2 = exe::EntityHandleTable_Resolve(object->field_18);
        if (!resolve2) {
            if (object->field_C - g_F876B0 > -600) local2->table = 0u;
        }
        else {
            exe::ReconDetection_SetLevelAndDetector(&resolve2->items_1E8[object->field_24], object->field_20, 0);
        }
    }
}

// ---- functions whose arguments come in registers
void enter_780670(Cpu& c) { enterPrivate(c, 1, [&] { return Session_DispatchQueuedMessage(incoming<Object_1*>(c.edx), incomingArgument<Object_1*>(c, 0)); }); }

x32::Rep rows[] = {
    {s32(game::exe::fn::network::BSP_Session_DispatchQueuedMessage), "auto_network", "Session_DispatchQueuedMessage", enter_780670},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00780670 = &::game::h780670::enter_780670; extern "C" void k3_00780670(x32::Cpu& c) { k3a_00780670(c); }   // K3 direct target (batch 6: adapter of this module)
