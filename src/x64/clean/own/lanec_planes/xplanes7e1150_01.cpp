// xplanes7e1150_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xplanes7e1150_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xplanes7e1150 {
namespace {
// 7E1150
PlaneNeighbours* function_7E1150(PlaneNeighbours* self, u32 arg1) {
    const s32 value_14 = self->field_14;
    if (value_14 != 0) exe::free(value_14);
    exe::CallbackOwner_Destroy(self);
    if (arg1 & 1) exe::free_BF65AC(self);
    return self;
}

// 7E1D30
Object_2* function_7E1D30(Object_2* self, Object_2* last, Ref<Observer>* value) {
    if (self == last) return self;
    auto* value2 = (*value).get();
    while (part<s32>(self->items_0, 0) != s32(addressOf(value2))) {
        ++self;
        if (self == last) return self;
    }
    if (self == last) return self;
    auto* object = advance(self, 4);
    if (object == last) return self;
    for (;;) {
        Observer* observer = pointer<Observer>(part<s32>(object->items_0, 0));
        if (observer != (*value).get()) {
            part<s32>(self->items_0, 0) = addressOf(observer);
            ++self;
        }
        ++object;
        if (object == last) return self;
    }
}

// 7E23B0
void engine_step_rpm_noop(u32, u32) {

}

// 7E23C0
void engine_apply_spin_noop(u32) {

}

// 7E23D0
void engine_blur_blend_noop() {

}

// 7E29A0
Object_2* ObserverSet_Remove(ObserverSet* self, Observer* observer) {
    Ref<Observer> local{};
    local.address = addressOf(observer);
    auto* result = callVirtual<Observer*>(local.get(), 1);
    exe::Observer_UnregisterPair(result, self);
    auto* child_14 = self->field_14.get();
    auto* object = child_14 + self->field_18;
    local.address = addressOf(result);
    auto* result2 = exe::function_7E1D30(child_14, object, &local);
    auto* object2 = as<Object_3>(self->field_14.get() + self->field_18);
    const s32 value = s32(addressOf(result2) - addressOf(object2));
    for (auto* object3 = object2; addressOf(object3) != addressOf(self->field_14.get() + self->field_18); object3 = advance(object3, 4)) {
        at<s32>(object3, value) = object3->field_0;
    }
    self->field_18 = self->field_18 - (s32(addressOf(object2) - addressOf(result2)) >> 2);
    return result2;
}

// 7EB0D0
Object_2* function_7EB0D0(PlaneNeighbours* self, Observer* observer) {
    return exe::ObserverSet_Remove(self, observer);
}

// 7ED450
s32 plane_squadron_leader_position(PlaneSquadron* self, s32 arg1) {
    callVirtual(pointer<void>(part<s32>(self->carrier, 0)), 13, {arg1});
    return arg1;
}

// 7ED500
s32 PlaneSquadron_LeaderFirstOrdnance(PlaneSquadron* self) {
    WeaponController* weaponController = pointer<WeaponController>(part<s32>(self->carrier, 0));
    if (!weaponController) return 0;
    return exe::WeaponController_FirstSlotOrdnance(weaponController);
}

// 7EE150
// to polish: 5 places without a name
float PlaneSquadron_MaxMember908(PlaneSquadron* self) {
    const s32 value_3CC = self->field_3CC;
    s32 value{};
    float x_908{};
    if (value_3CC < 4) {
        value = 0;
        x_908 = 0.0f;
    }
    else {
        s32 value2 = (u32(value_3CC - 4) >> 2) + 1;
        auto* object = &self->field_3D4;
        value = value2 * 4;
        x_908 = 0.0f;
        for (;;) {
            float x = at<float>(pointer<u8>(at<s32>(object, -4)), 2312);
            if (x_908 > x) x = x_908;
            float x_9082 = object->field_0->field_908;
            if (x > x_9082) x_9082 = x;
            float x_9083 = object->field_4->field_908;
            if (x_9082 > x_9083) x_9083 = x_9082;
            x_908 = object->field_8->field_908;
            if (x_9083 > x_908) x_908 = x_9083;
            object = advance(object, 16);
            const s32 value3 = value2 - 1;
            if (value2 == 1) break;
            value2 = value3;
        }
    }
    if (value < value_3CC) {
        auto* object2 = as<Object_8>(advance(self, value * 4 + 976));
        s32 value4 = value_3CC - value;
        for (;;) {
            const float x_9084 = object2->field_0->field_908;
            if (!(x_908 > x_9084)) x_908 = x_9084;
            object2 = advance(object2, 4);
            const s32 value5 = value4 - 1;
            if (value4 == 1) break;
            value4 = value5;
        }
    }
    return x_908;
}

// 7EF690
void SessionMessage_PLANESQUADRON_ATTACKRUN_Write(HudOrder* self, BitCursor* bitCursor) {
    exe::SessionMessage_WriteExtendedHeader(self, bitCursor);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_1C);
    exe::BitCursor_WriteBoolean(bitCursor, self->field_20);
}

// 7EF6C0
void SessionMessage_PLANESQUADRON_ATTACKRUN_Read(HudOrder* self, s32 arg1) {
    exe::SessionMessage_ReadExtendedHeader(self, arg1);
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_1C);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_20);
}

// 7EFA70
void function_7EFA70(Landscape* self, s32 arg1, s32 arg2, s32 arg3) {
    exe::GameEntity_PlaceInWorld(self, arg1, arg2, arg3);
}

// 7EFA80
void* PlaneSquadron_GetSubobject310(PlaneSquadron* self) {
    if (!self) return nullptr;
    return &self->field_310;
}

// 7EFAA0
bool plane_squadron_true() {
    return true;
}

// 7EFAB0
void plane_squadron_noop(u32) {

}

// 7EFAC0
void PlaneSquadron_Slot18C_Noop(u32) {

}

// 7F0BF0
void PilotBotSettings_SaveToArchive(PilotBotSettings* self, Object_18* object) {
    callVirtual(object, 1, {0, kText_PilotBotSettings});
    callVirtual(object, 3, {0, kText_maxattackalt, 2, self->field_1C});
    callVirtual(object, 3, {0, kText_maxtravelalt, 2, self->field_18});
    callVirtual(object, 3, {0, kText_maxreleasealt, 2, self->field_20});
    callVirtual(object, 3, {0, kText_travelspeed, 2, self->field_24});
    callVirtual(object, 3, {0, kText_newtravelalt, 3, self->field_2D});
    callVirtual(object, 3, {0, kText_newattackalt, 3, self->field_2E});
    callVirtual(object, 3, {0, kText_newreleasealt, 3, self->field_2F});
    callVirtual(object, 3, {0, kText_newtravelspd, 3, self->field_30});
    callVirtual(object, 3, {0, kText_enablealtrnd, 3, self->field_31});
    callVirtual(object, 2);
}

// 7F22E0
void plane_squadron_follow_leader_pose(BSP* self, s32 extra, u32) {
    if (self->field_3CC != 0) {
        auto* object = &self->field_3D0;
        auto* entityPose_0 = object->entityPose_0.get();
        if (entityPose_0->worldValid == 0) exe::EntityPose_RefreshWorld(entityPose_0, extra);
        exe::Matrix_Copy4x4X87(&self->field_74, &entityPose_0->world);
        auto* sceneNode_48 = self->sceneNode_48.get();
        self->field_C8 = 0;
        self->field_10C = 0;
        while (sceneNode_48) {
            exe::SceneNode_InvalidateSubtreePose(sceneNode_48);
            sceneNode_48 = sceneNode_48->sceneNode_44.get();
        }
        const float x_308 = self->field_308;
        if (x_308 != 0.0f && g_F876A4 + 2.0f > x_308 && self->field_3CC > 0) {
            s32 value = 0;
            do {
                ++value;
                object->entityPose_0->field_2F4 = 0.0f;
                object = advance(object, 4);
            } while (value < self->field_3CC);
        }
    }
}

// 7F35C0
char* PlaneSquadron_GetDisplayName(PlaneSquadron* self) {
    if (self->field_358 == 0) {
        if (!(g_F87450 & 1)) {
            global<u32>(game::exe::var::data::data_F87450) |= 1;
            g_F87448.length = 0;
            g_F87448.characters.address = 0;
            exe::function_BF6FF5(kFunction_CDDE70);
        }
        char* child_54{};
        if (self->field_15C == 0) {
            child_54 = self->field_35C->field_54.get();
        }
        else {
            child_54 = self->field_160.get();
            if (!child_54) child_54 = pointer<char>(game::exe::var::data::data_F87445);
        }
        String string2{};
        exe::NativeString_Assign(&string2, child_54);
        String string{};
        exe::NativeString_Assign(&string, kText_x);
        String string6{};
        auto* assign = exe::NativeString_Assign(&string6, s32(game::exe::var::strings::dot));
        String string3{};
        String string4{};
        String string5{};
        auto* concat = exe::NativeString_Concat(exe::NativeString_Concat(exe::NativeString_ConcatInt(assign, &string5, self->field_3CC), &string4, &string), &string3, &string2);
        as<String>(&g_F87448)->assign(*concat);
        string3.destroy();
        string4.destroy();
        string5.destroy();
        string6.destroy();
        string.destroy();
        string2.destroy();
        auto* characters = g_F87448.characters.get();
        if (characters) return characters;
    }
    else {
        auto* p = self->field_15C == 0 ? self->field_158.get() : self->field_160.get();
        if (p) return p;
    }
    return pointer<char>(game::exe::var::data::data_F87445);
}

// 7F3D40
LegacySboString* DebugString_AppendLabel(LegacySboString* out, Object_27* left, DebugString* right) {
    CharacterString characterString{};
    characterString.field_18 = 15u;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, left, s32(std::strlen(as<char>(left))));
    const s32 appendSubstr = exe::STL_String_AppendSubstr(&characterString, right, 0, -1);
    out->field_18 = 15;
    out->field_14 = 0;
    out->field_4 = 0;
    exe::LegacySboString_AssignSubstring(out, appendSubstr, 0, -1);
    if (characterString.field_18 >= 16u) exe::free_BF65AC(at<s32>(&characterString, 4));
    return out;
}

// 7F3DF0
// to polish: 2 places without a name
DebugString* DebugString_FromInt(DebugString* self, s32 extra) {
    struct { Object_27 part; u8 rest[31]; } local_{};
    Object_27& local = local_.part;
    exe::FormatToBuffer32(&local, kText_d, extra);
    self->field_18 = 15u;
    self->field_14 = 0;
    part<u8>(self->field_4, 0) = 0;
    auto* object = &local;
    for (;;) {
        auto* object2 = advance(object, 1);
        if (object->field_0 == 0) {
            exe::CharacterString_AssignCounted(self, &local, s32(addressOf(object2) - addressOf(advance(&local, 1))));
            return self;
        }
        object = object2;
    }
}

// 7F3E50
// to polish: 21 places without a name
void PlaneSquadron_BuildDebugText(PlaneSquadron* self, u32, CommandTarget* commandTarget) {
    auto* result = callVirtual<Object_27*>(self, 4 /* NamePointerOrFallback */);
    struct { CharacterString part; u8 rest[60]; } characterString_{};
    CharacterString& characterString = characterString_.part;
    characterString.field_B0 = 15u;
    characterString.field_AC = 0;
    characterString.field_9C = 0;
    exe::CharacterString_AssignCounted(advance(&characterString, 152), result, s32(std::strlen(as<char>(result))));
    auto* fromInt = exe::DebugString_FromInt(&characterString.field_28, self->number);
    characterString.field_18 = 15u;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    exe::CharacterString_AssignCounted(&characterString, kText_x_, 2);
    exe::STL_String_AppendSubstr(advance(&characterString, 152), exe::std__operator(advance(&characterString, 68), &characterString, fromInt), 0, -1);
    if (characterString.field_5C >= 16u) exe::free_BF65AC(characterString.field_48);
    characterString.field_5C = 15u;
    characterString.field_58 = 0;
    part<u8>(characterString.field_48, 0) = 0;
    if (characterString.field_18 >= 16u) exe::free_BF65AC(at<s32>(&characterString, 4));
    characterString.field_18 = 15u;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    if (characterString.field_28.field_18 >= 16u) exe::free_BF65AC(characterString.field_28.field_4);
    auto* buildDebugString = exe::BotTask_BuildDebugString(advance(&characterString, 96), exe::DebugString_AppendLabel(&characterString.field_28, kText_x__, exe::DebugString_FromInt(&characterString.field_B4, self->field_3CC)), kText_x___);
    exe::STL_String_AppendSubstr(advance(&characterString, 152), exe::BotTask_BuildDebugString(advance(&characterString, 68), exe::BotTask_BuildDebugString(&characterString, buildDebugString, at<s32>(pointer<u8>(at<s32>(pointer<u8>(part<s32>(self->carrier, 0)), 1336)), 84)), s32(game::exe::var::rdata::rdata_CE584C)), 0, -1);
    if (characterString.field_5C >= 16u) exe::free_BF65AC(characterString.field_48);
    characterString.field_5C = 15u;
    characterString.field_58 = 0;
    part<u8>(characterString.field_48, 0) = 0;
    if (characterString.field_18 >= 16u) exe::free_BF65AC(at<s32>(&characterString, 4));
    characterString.field_18 = 15u;
    characterString.field_14 = 0;
    characterString.field_4 = 0;
    if (characterString.field_78 >= 16u) exe::free_BF65AC(characterString.field_64);
    characterString.field_78 = 15u;
    characterString.field_74 = 0;
    part<u8>(characterString.field_64, 0) = 0;
    if (characterString.field_28.field_18 >= 16u) exe::free_BF65AC(characterString.field_28.field_4);
    characterString.field_28.field_18 = 15u;
    characterString.field_28.field_14 = 0;
    part<u8>(characterString.field_28.field_4, 0) = 0;
    if (characterString.field_B4.field_18 >= 16u) exe::free_BF65AC(characterString.field_B4.field_4);
    auto* child_404 = self->field_404.get();
    if (child_404) {
        auto* result2 = callVirtual<Object_27*>(child_404, 4);
        characterString.field_18 = 15u;
        characterString.field_14 = 0;
        characterString.field_4 = 0;
        exe::CharacterString_AssignCounted(&characterString, result2, s32(std::strlen(as<char>(result2))));
        exe::STL_String_AppendSubstr(advance(&characterString, 152), exe::DebugString_AppendLabel(&characterString.field_28, kText_from, &characterString), 0, -1);
        if (characterString.field_28.field_18 >= 16u) exe::free_BF65AC(characterString.field_28.field_4);
        characterString.field_28.field_18 = 15u;
        characterString.field_28.field_14 = 0;
        part<u8>(characterString.field_28.field_4, 0) = 0;
        if (characterString.field_18 >= 16u) exe::free_BF65AC(at<s32>(&characterString, 4));
    }
    characterString.field_94 = 15u;
    characterString.field_90 = 0;
    characterString.field_80 = 0;
    s32 assignCounted = exe::CharacterString_AssignCounted(advance(&characterString, 124), s32(game::exe::var::strings::empty), 0);
    if (commandTarget->isUnit != 0) {
        auto* resolveObject = exe::CommandTarget_ResolveObject(commandTarget);
        auto* fromInt2 = exe::DebugString_FromInt(&characterString.field_B4, resolveObject->field_174);
        auto* result3 = callVirtual<Object_27*>(resolveObject, 4);
        characterString.field_18 = 15u;
        characterString.field_14 = 0;
        characterString.field_4 = 0;
        exe::CharacterString_AssignCounted(&characterString, result3, s32(std::strlen(as<char>(result3))));
        assignCounted = exe::STL_String_AppendSubstr(advance(&characterString, 124), exe::std__operator(&characterString.field_28, exe::BotTask_BuildDebugString(advance(&characterString, 96), exe::DebugString_AppendLabel(advance(&characterString, 68), kText_unit, &characterString), kText_x_), fromInt2), 0, -1);
        if (characterString.field_28.field_18 >= 16u) assignCounted = exe::free_BF65AC(characterString.field_28.field_4);
        characterString.field_28.field_18 = 15u;
        characterString.field_28.field_14 = 0;
        part<u8>(characterString.field_28.field_4, 0) = 0;
        if (characterString.field_78 >= 16u) assignCounted = exe::free_BF65AC(characterString.field_64);
        characterString.field_78 = 15u;
        characterString.field_74 = 0;
        part<u8>(characterString.field_64, 0) = 0;
        if (characterString.field_5C >= 16u) assignCounted = exe::free_BF65AC(characterString.field_48);
        characterString.field_5C = 15u;
        characterString.field_58 = 0;
        part<u8>(characterString.field_48, 0) = 0;
        if (characterString.field_18 >= 16u) assignCounted = exe::free_BF65AC(at<s32>(&characterString, 4));
        characterString.field_18 = 15u;
        characterString.field_14 = 0;
        characterString.field_4 = 0;
        if (characterString.field_B4.field_18 >= 16u) assignCounted = exe::free_BF65AC(characterString.field_B4.field_4);
    }
    if (commandTarget->isPlace != 0) {
        characterString.field_1C = commandTarget->place;
        characterString.field_20 = commandTarget->field_C;
        characterString.field_24 = commandTarget->field_10;
        const float x_24 = characterString.field_24;
        const float x_20 = characterString.field_20;
        const float x_1C = characterString.field_1C;
        exe::FormatString64(&characterString.field_DC, kText_pos_x_0f_y_0f_z_0f, lowWord(x_1C), highWord(x_1C), lowWord(x_20), highWord(x_20), lowWord(x_24), highWord(x_24));
        assignCounted = exe::STL_String_AppendPtrCount(advance(&characterString, 124), &characterString.field_DC, s32(std::strlen(as<char>(&characterString.field_DC))));
    }
    if (self->poseIsFresh == 0) exe::EntityPose_RefreshWorld(self, assignCounted);
    auto* resolvePosition = exe::TargetDescriptor_ResolvePosition(commandTarget, &characterString.field_D0);
    characterString.field_1C = resolvePosition->x - self->worldPosition;
    characterString.field_20 = resolvePosition->y - self->field_100;
    characterString.field_24 = resolvePosition->z - self->field_104;
    const float x_202 = characterString.field_20;
    const float x_1C2 = characterString.field_1C;
    const float x_242 = characterString.field_24;
    const float x = x_202 * x_202 + x_1C2 * x_1C2 + x_242 * x_242;
    const float x2 = !(x > 1e-10) ? 0.0f : std::sqrt(x);
    u32 local[16]{};
    exe::FormatString64(local, kText_dist_2f, lowWord(x2), highWord(x2));
    if (characterString.field_94 >= 16u) exe::free_BF65AC(at<s32>(&characterString, 128));
    characterString.field_90 = 0;
    characterString.field_80 = 0;
    characterString.field_94 = 15u;
    if (characterString.field_B0 >= 16u) exe::free_BF65AC(at<s32>(&characterString, 156));
}

// 7F7A50
s32 function_7F7A50(Bad_alloc_std* self) {
    if (!self) {
        self = nullptr;
    }
    else if (0xFFFFFFFFu / addressOf(self) < 28u) {
        s32 local{};
        local = 0;
        struct { Exception_std part; u8 rest[8]; } exception_std_{};
        Exception_std& exception_std = exception_std_.part;
        exe::exception(&exception_std, &local);
        exception_std.field_0 = kTable_bad_alloc_std;
        exe::throwException(&exception_std, s32(game::exe::var::rdata::rdata_E03CC0));
        return {};
    }
    return addressOf(allocate(u32(s32(addressOf(self)) * 28)));
}

// 7F7D90
void function_7F7D90(SessionMessageRoot* self) {
    self->slots = kTable_SessionMessageRoot;
}

// ---- functions whose arguments come in registers
void enter_7F22E0(Cpu& c) { enterPrivate(c, 1, [&] { return plane_squadron_follow_leader_pose(incoming<BSP*>(c.ecx), incoming<s32>(c.eax), incomingArgument<u32>(c, 0)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::function_7E1150), "lanec_planes", "function_7E1150", GAME_MEMBER(function_7E1150)},
    {EXE_ROW(fn::planes::fn_7E1D30), "lanec_planes", "function_7E1D30", GAME_REGISTERS(function_7E1D30)},
    {EXE_ROW(fn::planes::engine_step_rpm_noop), "lanec_planes", "engine_step_rpm_noop", GAME_STDCALL(engine_step_rpm_noop)},
    {EXE_ROW(fn::planes::engine_apply_spin_noop), "lanec_planes", "engine_apply_spin_noop", GAME_STDCALL(engine_apply_spin_noop)},
    {EXE_ROW(fn::planes::engine_blur_blend_noop), "lanec_planes", "engine_blur_blend_noop", GAME_STDCALL(engine_blur_blend_noop)},
    {EXE_ROW(fn::other::BSP_ObserverSet_Remove_007e29a0), "lanec_planes", "ObserverSet_Remove", GAME_MEMBER(ObserverSet_Remove)},
    {EXE_ROW(fn::planes::function_7EB0D0), "lanec_planes", "function_7EB0D0", GAME_MEMBER(function_7EB0D0)},
    {EXE_ROW(fn::planes::plane_squadron_leader_position), "lanec_planes", "plane_squadron_leader_position", GAME_MEMBER(plane_squadron_leader_position)},
    {EXE_ROW(fn::planes::BSP_PlaneSquadron_LeaderFirstOrdnance), "lanec_planes", "PlaneSquadron_LeaderFirstOrdnance", GAME_MEMBER(PlaneSquadron_LeaderFirstOrdnance)},
    {EXE_ROW(fn::planeSquadron::maxMember908), "lanec_planes", "PlaneSquadron_MaxMember908", GAME_MEMBER(PlaneSquadron_MaxMember908)},
    {EXE_ROW(fn::planes::SessionMessage_PLANESQUADRON_ATTACKRUN_Write), "lanec_planes", "SessionMessage_PLANESQUADRON_ATTACKRUN_Write", GAME_MEMBER(SessionMessage_PLANESQUADRON_ATTACKRUN_Write)},
    {EXE_ROW(fn::planes::SessionMessage_PLANESQUADRON_ATTACKRUN_Read), "lanec_planes", "SessionMessage_PLANESQUADRON_ATTACKRUN_Read", GAME_MEMBER(SessionMessage_PLANESQUADRON_ATTACKRUN_Read)},
    {EXE_ROW(fn::planes::function_7EFA70), "lanec_planes", "function_7EFA70", GAME_MEMBER(function_7EFA70)},
    {EXE_ROW(fn::planes::PlaneSquadron_GetSubobject310), "lanec_planes", "PlaneSquadron_GetSubobject310", GAME_MEMBER(PlaneSquadron_GetSubobject310)},
    {EXE_ROW(fn::planes::plane_squadron_true), "lanec_planes", "plane_squadron_true", GAME_STDCALL(plane_squadron_true)},
    {EXE_ROW(fn::planes::plane_squadron_noop), "lanec_planes", "plane_squadron_noop", GAME_STDCALL(plane_squadron_noop)},
    {EXE_ROW(fn::planes::PlaneSquadron_Slot18C_Noop), "lanec_planes", "PlaneSquadron_Slot18C_Noop", GAME_STDCALL(PlaneSquadron_Slot18C_Noop)},
    {EXE_ROW(fn::planes::BSP_PilotBotSettings_SaveToArchive), "lanec_planes", "PilotBotSettings_SaveToArchive", GAME_MEMBER(PilotBotSettings_SaveToArchive)},
    {s32(game::exe::fn::planes::BSP_plane_squadron_follow_leader_pose_007f22e0), "lanec_planes", "plane_squadron_follow_leader_pose", enter_7F22E0},
    {EXE_ROW(fn::planes::PlaneSquadron_GetDisplayName), "lanec_planes", "PlaneSquadron_GetDisplayName", GAME_MEMBER(PlaneSquadron_GetDisplayName)},
    {EXE_ROW(fn::other::BSP_DebugString_AppendLabel), "lanec_planes", "DebugString_AppendLabel", GAME_CDECL(DebugString_AppendLabel)},
    {EXE_ROW(fn::other::BSP_DebugString_FromInt), "lanec_planes", "DebugString_FromInt", GAME_REGISTERS(DebugString_FromInt)},
    {EXE_ROW(fn::planes::PlaneSquadron_BuildDebugText), "lanec_planes", "PlaneSquadron_BuildDebugText", GAME_MEMBER(PlaneSquadron_BuildDebugText)},
    {EXE_ROW(fn::save::fn_7F7A50), "lanec_planes", "function_7F7A50", GAME_MEMBER(function_7F7A50)},
    {EXE_ROW(fn::network::fn_7F7D90), "lanec_planes", "function_7F7D90", GAME_MEMBER(function_7F7D90)},
};
extern "C" const x32::Fn k3a_007E1D30 = GAME_REGISTERS(function_7E1D30); extern "C" void k3_007E1D30(x32::Cpu& c) { k3a_007E1D30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007E29A0 = GAME_MEMBER(ObserverSet_Remove); extern "C" void k3_007E29A0(x32::Cpu& c) { k3a_007E29A0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007ED500 = GAME_MEMBER(PlaneSquadron_LeaderFirstOrdnance); extern "C" void k3_007ED500(x32::Cpu& c) { k3a_007ED500(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007F3D40 = GAME_CDECL(DebugString_AppendLabel); extern "C" void k3_007F3D40(x32::Cpu& c) { k3a_007F3D40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007F3DF0 = GAME_REGISTERS(DebugString_FromInt); extern "C" void k3_007F3DF0(x32::Cpu& c) { k3a_007F3DF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007F7A50 = GAME_MEMBER(function_7F7A50); extern "C" void k3_007F7A50(x32::Cpu& c) { k3a_007F7A50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007F7D90 = GAME_MEMBER(function_7F7D90); extern "C" void k3_007F7D90(x32::Cpu& c) { k3a_007F7D90(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
