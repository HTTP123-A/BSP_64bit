// xmenu795d90e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu795d90e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu795d90e {
namespace {
// 795D90
void MovieCameraKeyframe_ConvertAnchorSpace(MovieCameraKeyframe* self, s32 arg1) {
    const s32 value_2C = self->field_2C;
    if (arg1 != value_2C && self->field_27 != 0) {
        auto* entityPose_1C = self->entityPose_1C.get();
        if (entityPose_1C) {
            bool leave = false;
            struct { Object_3 part; u8 rest[12]; } local_{};
            Object_3& local = local_.part;
            Object_3* object{};
            switch (value_2C) {
            case 0: {
                const s32 derivedAffineInverse = exe::EntityPose_GetDerivedAffineInverse(entityPose_1C);
                std::memcpy(&local.field_30, pointer<void>(derivedAffineInverse), 64u);
                auto* result = exe::Vector3f_TransformAffinePointViaScratch(&local.field_24, &self->field_4C, &local.field_30);
                self->field_40 = result->x;
                self->field_44 = result->y;
                self->field_48 = result->z;
                self->field_34 = self->field_40;
                self->field_38 = self->field_44;
                self->field_3C = self->field_48;
                leave = true;
                break;
            }
            case 1: {
                if (arg1 != 0) {
                    self->field_2C = arg1;
                    return;
                }
                const s32 worldMatrix = exe::EntityPose_GetWorldMatrix(entityPose_1C);
                std::memcpy(&local.field_30, pointer<void>(worldMatrix), 64u);
                object = advance(&local, 12);
                break;
            }
            case 2: {
                if (arg1 != 0) {
                    self->field_2C = arg1;
                    return;
                }
                const s32 worldMatrix2 = exe::EntityPose_GetWorldMatrix(entityPose_1C);
                std::memcpy(&local.field_30, pointer<void>(worldMatrix2), 64u);
                object = advance(&local, 24);
                break;
            }
            case 3: {
                if (arg1 != 0) {
                    self->field_2C = arg1;
                    return;
                }
                const s32 worldMatrix3 = exe::EntityPose_GetWorldMatrix(entityPose_1C);
                std::memcpy(&local.field_30, pointer<void>(worldMatrix3), 64u);
                object = &local;
                break;
            }
            default: {
                self->field_2C = arg1;
                return;
            }
            }
            if (!leave) {
                auto* subtractTo = exe::Vector3f_SubtractTo(&self->field_4C, object, &local.field_60);
                self->field_34 = subtractTo->x;
                self->field_38 = subtractTo->y;
                self->field_3C = subtractTo->z;
                self->field_40 = self->field_34;
                self->field_44 = self->field_38;
                self->field_48 = self->field_3C;
            }
            self->field_64 = self->field_58;
            self->field_68 = self->field_5C;
            self->field_6C = self->field_60;
            self->field_2C = arg1;
        }
    }
}

// 796EE0
s32 function_796EE0(Object_5* self) {
    auto* child_6C = self->field_6C.get();
    auto* child_6C2 = (*child_6C).get();
    checked::checkIterator(addressOf(child_6C2) != addressOf(child_6C));
    return child_6C2->field_8;
}

// 797980
bool MovieCameraTrack_HasActiveKeyForEntity(MovieCameraTrack* self, s32 arg1) {
    if (arg1 != 0) {
        auto* child_0 = self->field_68.field_4->field_0.get();
        auto* object = &self->field_68;
        for (;;) {
            auto* child_4 = object->field_4.get();
            checked::checkIterator(addressOf(object) == addressOf(object));
            if (child_0 == child_4) break;
            checked::checkIterator(addressOf(child_0) != at<u32>(object, 4));
            const s32 value_F8 = child_0->movieKeyframe_8->field_F8;
            if (value_F8 != 0 && value_F8 != 3) {
                checked::checkIterator(addressOf(child_0) != at<u32>(object, 4));
                if (child_0->movieKeyframe_8->field_1C == arg1) return true;
            }
            checked::checkIterator(addressOf(child_0) != at<u32>(object, 4));
            child_0 = child_0->field_0.get();
        }
    }
    return false;
}

// 797A00
void MovieCameraTrack_SyncTimeToCurrentKey(MovieCameraTrack* self, s32 arg1) {
    auto* movieKeyframe_7C = self->movieKeyframe_7C.get();
    if (!movieKeyframe_7C) return;
    if (u8(arg1) == 0) {
        self->field_74->field_3B0 = movieKeyframe_7C->field_F0;
        return;
    }
    auto* child_4 = self->field_68.field_4.get();
    auto* object = &self->field_68;
    auto* child_0 = child_4->field_0.get();
    checked::checkIterator(addressOf(child_0) != addressOf(child_4));
    auto* movieKeyframe_7C2 = self->movieKeyframe_7C.get();
    if (movieKeyframe_7C2 == child_0->movieKeyframe_8.get() || self->field_74->field_3B0 != movieKeyframe_7C2->field_F0) {
        self->field_74->field_3B0 = movieKeyframe_7C2->field_F0;
        return;
    }
    auto* child_02 = object->field_4->field_0.get();
    Object_11 local{};
    local.field_4.address = addressOf(child_02);
    local.field_0.address = addressOf(object);
    for (;;) {
        checked::checkIterator(addressOf(child_02) != at<u32>(object, 4));
        if (child_02->movieKeyframe_8.get() == self->movieKeyframe_7C.get()) break;
        checked::checkIterator(addressOf(child_02) != at<u32>(object, 4));
        child_02 = child_02->field_0.get();
    }
    local.field_4.address = addressOf(child_02);
    u32 local2[2]{};
    exe::function_796680(&local, local2, 0);
    auto* result = exe::function_796610(&local);
    auto* result2 = (*result).get();
    self->movieKeyframe_7C.address = addressOf(result2);
    self->field_74->field_3B0 = result2->field_F0;
}

// 797AF0
void MovieCameraTrack_AdvanceCurrentKey(MovieCameraTrack* self) {
    if (!self->movieKeyframe_7C) return;
    auto* object = &self->field_68;
    auto* child_0 = self->field_68.field_4->field_0.get();
    for (;;) {
        checked::checkIterator(addressOf(child_0) != at<u32>(object, 4));
        if (child_0->movieKeyframe_8.get() == self->movieKeyframe_7C.get()) break;
        checked::checkIterator(addressOf(child_0) != at<u32>(object, 4));
        child_0 = child_0->field_0.get();
    }
    checked::checkIterator(addressOf(child_0) != at<u32>(object, 4));
    auto* movieKeyframe_8 = child_0->movieKeyframe_8.get();
    const float x = movieKeyframe_8->field_F4 + movieKeyframe_8->field_F0;
    checked::checkIterator(addressOf(child_0) != at<u32>(object, 4));
    auto* child_02 = child_0->field_0.get();
    auto* child_4 = object->field_4.get();
    float x_F0{};
    checked::checkIterator(addressOf(object) == addressOf(object));
    if (child_02 == child_4) {
        child_02 = child_02->field_4.get();
        checked::checkIterator(addressOf(child_02) != at<u32>(object, 4));
        x_F0 = 999999.0f;
    }
    else {
        checked::checkIterator(addressOf(child_02) != at<u32>(object, 4));
        x_F0 = child_02->movieKeyframe_8->field_F0;
    }
    if (!(x > x_F0)) {
        auto* child_74 = self->field_74.get();
        if (!(child_74->field_3B0 >= x) || !(999998.0f > x_F0)) {
            child_74->field_3B0 = x;
            return;
        }
    }
    checked::checkIterator(addressOf(child_02) != at<u32>(object, 4));
    auto* movieKeyframe_82 = child_02->movieKeyframe_8.get();
    self->movieKeyframe_7C.address = addressOf(movieKeyframe_82);
    self->field_74->field_3B0 = movieKeyframe_82->field_F0;
}

// 797C60
MovieKeyframe* MovieCameraTrack_FindKeyById(MovieCameraTrack* self, s32 id) {
    auto* child_0 = self->field_68.field_4->field_0.get();
    auto* object = &self->field_68;
    for (;;) {
        auto* child_4 = object->field_4.get();
        checked::checkIterator(addressOf(object) == addressOf(object));
        if (child_0 == child_4) return nullptr;
        checked::checkIterator(addressOf(child_0) != at<u32>(object, 4));
        if (s16(child_0->movieKeyframe_8->field_DA) == id) {
            checked::checkIterator(addressOf(child_0) != at<u32>(object, 4));
            return child_0->movieKeyframe_8.get();
        }
        checked::checkIterator(addressOf(child_0) != at<u32>(object, 4));
        child_0 = child_0->field_0.get();
    }
}

// 797CD0
float function_797CD0(Object_13* self) {
    if (self->field_70 == 0) return 0.0f;
    auto* object = &self->field_68;
    auto* child_4 = object->field_4->field_4.get();
    if (addressOf(child_4) == at<u32>(object, 4)) {
        checked::checkIterator(false);
        checked::checkIterator(addressOf(child_4) != at<u32>(object, 4));
    }
    auto* child_8 = child_4->field_8.get();
    return child_8->field_F4 + child_8->field_F0;
}

// 797D20
s32 MovieCameraTrack_FirstActiveKeyEntity(MovieCameraTrack* self) {
    auto* child_0 = self->field_68.field_4->field_0.get();
    auto* object = &self->field_68;
    for (;;) {
        auto* child_4 = object->field_4.get();
        checked::checkIterator(addressOf(object) == addressOf(object));
        if (child_0 == child_4) return 0;
        checked::checkIterator(addressOf(child_0) != at<u32>(object, 4));
        const s32 value_F8 = child_0->movieKeyframe_8->field_F8;
        if (value_F8 != 0 && value_F8 != 3) {
            checked::checkIterator(addressOf(child_0) != at<u32>(object, 4));
            if (child_0->movieKeyframe_8->field_1C != 0) {
                checked::checkIterator(addressOf(child_0) != at<u32>(object, 4));
                return child_0->movieKeyframe_8->field_1C;
            }
        }
        checked::checkIterator(addressOf(child_0) != at<u32>(object, 4));
        child_0 = child_0->field_0.get();
    }
}

// 797DA0
void MovieCameraTrack_ResetCuesAfterRewind(MovieCameraTrack* self, float x1) {
    auto* child_0 = self->field_68.field_4->field_0.get();
    auto* object = &self->field_68;
    for (;;) {
        auto* child_4 = object->field_4.get();
        checked::checkIterator(addressOf(object) == addressOf(object));
        if (child_0 == child_4) return;
        checked::checkIterator(addressOf(child_0) != at<u32>(object, 4));
        if (child_0->movieKeyframe_8->field_F8 != 0) {
            checked::checkIterator(addressOf(child_0) != at<u32>(object, 4));
            if (child_0->movieKeyframe_8->field_F0 > x1) {
                checked::checkIterator(addressOf(child_0) != at<u32>(object, 4));
                auto* movieKeyframe_8 = child_0->movieKeyframe_8.get();
                movieKeyframe_8->field_F8 = 0;
                auto* child_E4 = movieKeyframe_8->field_E4.get();
                if (child_E4) callVirtual(child_E4, 11);
            }
        }
        checked::checkIterator(addressOf(child_0) != at<u32>(object, 4));
        child_0 = child_0->field_0.get();
    }
}

// 797E40
void MovieCameraTrack_ForwardToKeyModifiers(MovieCameraTrack* self, float value) {
    auto* child_0 = self->field_68.field_4->field_0.get();
    auto* object = &self->field_68;
    for (;;) {
        auto* child_4 = object->field_4.get();
        checked::checkIteratorOwner(addressOf(object), addressOf(object));
        if (child_0 == child_4) return;
        checked::checkIteratorNode(addressOf(object), addressOf(child_0));
        const s32 value_F8 = child_0->movieKeyframe_8->field_F8;
        if (value_F8 != 0 && value_F8 != 3) {
            checked::checkIterator(addressOf(child_0) != at<u32>(object, 4));
            auto* movieKeyframe_8 = child_0->movieKeyframe_8.get();
            if (movieKeyframe_8->field_E4) callVirtual(movieKeyframe_8->field_E4.get(), 4, {value});
        }
        checked::checkIterator(addressOf(child_0) != at<u32>(object, 4));
        child_0 = child_0->field_0.get();
    }
}

// 797ED0
void MovieCameraTrack_TickActiveKeys(MovieCameraTrack* self, float x1) {
    auto* child_0 = self->field_68.field_4->field_0.get();
    auto* object = &self->field_68;
    for (;;) {
        auto* child_4 = object->field_4.get();
        checked::checkIteratorOwner(addressOf(object), addressOf(object));
        if (child_0 == child_4) return;
        checked::checkIteratorNode(addressOf(object), addressOf(child_0));
        const s32 value_F8 = child_0->movieKeyframe_8->field_F8;
        if (value_F8 != 0 && value_F8 != 3) {
            checked::checkIterator(addressOf(child_0) != at<u32>(object, 4));
            exe::MovieKeyframe_Tick(child_0->movieKeyframe_8, x1);
        }
        checked::checkIterator(addressOf(child_0) != at<u32>(object, 4));
        child_0 = child_0->field_0.get();
    }
}

// 797F50
void MovieCameraTrack_GetKeyTimeSpan(MovieCameraTrack* self, float* to, float* to2, s32 arg3) {
    if (self->field_70 == 0) {
        *to2 = 0.0f;
        *to = 0.0f;
        return;
    }
    auto* child_0 = self->field_68.field_4->field_0.get();
    auto* object = &self->field_68;
    *to = 0.0f;
    *to2 = 999999.0f;
    for (;;) {
        auto* child_4 = object->field_4.get();
        checked::checkIteratorOwner(addressOf(object), addressOf(object));
        if (child_0 == child_4) return;
        bool yes{};
        if (arg3 < 0) {
            checked::checkIteratorNode(addressOf(object), addressOf(child_0));
            yes = child_0->movieKeyframe_8.get() == self->movieKeyframe_7C.get();
        }
        else {
            checked::checkIteratorNode(addressOf(object), addressOf(child_0));
            yes = s16(child_0->movieKeyframe_8->field_DA) == arg3;
        }
        if (yes) break;
        checked::checkIterator(addressOf(child_0) != at<u32>(object, 4));
        *to = child_0->movieKeyframe_8->field_F0;
        checked::checkIterator(addressOf(child_0) != at<u32>(object, 4));
        child_0 = child_0->field_0.get();
    }
    auto* child_42 = object->field_4.get();
    checked::checkIterator(addressOf(object) == addressOf(object));
    if (child_0 != child_42) {
        u32 local[2]{};
        auto* result = exe::function_793400(local, object, child_0);
        checked::checkIteratorNode(at<u32>(result, 0), at<u32>(result, 4));
        *to2 = result->field_4->field_8->field_F0;
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::MovieCameraKeyframe_ConvertAnchorSpace), "auto_menu", "MovieCameraKeyframe_ConvertAnchorSpace", GAME_MEMBER(MovieCameraKeyframe_ConvertAnchorSpace)},
    {EXE_ROW(fn::menu::function_796EE0), "auto_menu", "function_796EE0", GAME_MEMBER(function_796EE0)},
    {EXE_ROW(fn::camera::MovieCameraTrack_HasActiveKeyForEntity), "auto_menu", "MovieCameraTrack_HasActiveKeyForEntity", GAME_MEMBER(MovieCameraTrack_HasActiveKeyForEntity)},
    {EXE_ROW(fn::menu::MovieCameraTrack_SyncTimeToCurrentKey), "auto_menu", "MovieCameraTrack_SyncTimeToCurrentKey", GAME_MEMBER(MovieCameraTrack_SyncTimeToCurrentKey)},
    {EXE_ROW(fn::menu::MovieCameraTrack_AdvanceCurrentKey), "auto_menu", "MovieCameraTrack_AdvanceCurrentKey", GAME_MEMBER(MovieCameraTrack_AdvanceCurrentKey)},
    {EXE_ROW(fn::menu::MovieCameraTrack_FindKeyById), "auto_menu", "MovieCameraTrack_FindKeyById", GAME_MEMBER(MovieCameraTrack_FindKeyById)},
    {EXE_ROW(fn::menu::function_797CD0), "auto_menu", "function_797CD0", GAME_MEMBER(function_797CD0)},
    {EXE_ROW(fn::camera::MovieCameraTrack_FirstActiveKeyEntity), "auto_menu", "MovieCameraTrack_FirstActiveKeyEntity", GAME_MEMBER(MovieCameraTrack_FirstActiveKeyEntity)},
    {EXE_ROW(fn::menu::MovieCameraTrack_ResetCuesAfterRewind), "auto_menu", "MovieCameraTrack_ResetCuesAfterRewind", GAME_MEMBER(MovieCameraTrack_ResetCuesAfterRewind)},
    {EXE_ROW(fn::camera::MovieCameraTrack_ForwardToKeyModifiers), "auto_menu", "MovieCameraTrack_ForwardToKeyModifiers", GAME_MEMBER(MovieCameraTrack_ForwardToKeyModifiers)},
    {EXE_ROW(fn::camera::MovieCameraTrack_TickActiveKeys), "auto_menu", "MovieCameraTrack_TickActiveKeys", GAME_MEMBER(MovieCameraTrack_TickActiveKeys)},
    {EXE_ROW(fn::camera::MovieCameraTrack_GetKeyTimeSpan), "auto_menu", "MovieCameraTrack_GetKeyTimeSpan", GAME_MEMBER(MovieCameraTrack_GetKeyTimeSpan)},
};
extern "C" const x32::Fn k3a_00797F50 = GAME_MEMBER(MovieCameraTrack_GetKeyTimeSpan); extern "C" void k3_00797F50(x32::Cpu& c) { k3a_00797F50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00797980 = GAME_MEMBER(MovieCameraTrack_HasActiveKeyForEntity); extern "C" void k3_00797980(x32::Cpu& c) { k3a_00797980(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00797D20 = GAME_MEMBER(MovieCameraTrack_FirstActiveKeyEntity); extern "C" void k3_00797D20(x32::Cpu& c) { k3a_00797D20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00797E40 = GAME_MEMBER(MovieCameraTrack_ForwardToKeyModifiers); extern "C" void k3_00797E40(x32::Cpu& c) { k3a_00797E40(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00797ED0 = GAME_MEMBER(MovieCameraTrack_TickActiveKeys); extern "C" void k3_00797ED0(x32::Cpu& c) { k3a_00797ED0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
