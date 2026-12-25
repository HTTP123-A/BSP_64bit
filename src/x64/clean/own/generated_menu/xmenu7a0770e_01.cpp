// xmenu7a0770e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu7a0770e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu7a0770e {
namespace {
// 7A0770
void MovieCameraTrack_Append(MovieCameraTrack* self, MovieCameraKeyframe* movieCameraKeyframe) {
    Ref<MovieCameraKeyframe> local{};
    local.address = addressOf(movieCameraKeyframe);
    auto* local2 = local.get();
    const float x = self->field_74->field_3B0 + local2->field_F0;
    local2->field_F8 = 0;
    local2->field_F0 = x;
    const u32 value_70 = self->field_70;
    if (value_70 <= 1u) {
        if (value_70 == 0u) {
            local2->field_F0 = 0.0f;
            local2->field_F4 = 0.0f;
        }
    }
    else {
        auto* child_4 = self->field_68.field_4->field_4.get();
        auto* length_error_std = &self->field_68;
        if (addressOf(child_4) == at<u32>(length_error_std, 4)) {
            checked::checkIterator(false);
            checked::checkIterator(addressOf(child_4) != at<u32>(length_error_std, 4));
        }
        if (child_4->field_8->field_F0 == local2->field_F0) {
            const float x2 = local2->field_F0 + 0.001f;
            local2->field_F0 = x2;
            if (0.0f > x2) local2->field_F0 = 0.0f;
        }
    }
    auto* child_42 = self->field_68.field_4.get();
    auto* result = exe::function_796980(child_42, child_42->field_4, &local);
    exe::function_79DFC0(&self->field_68, 1);
    child_42->field_4.address = addressOf(result);
    (*result->field_4.get()).address = addressOf(result);
}

// 7A0860
void HudMovieCamera_SeedFromMatrix(HudMovieCamera* self, s32 arg1) {
    exe::Matrix_Copy4x4X87(&self->field_528, arg1);
    if (self->field_498.field_70 != 0u) return;
    auto* allocate2 = as<MovieCameraKeyframe>(allocate(260u));
    MovieCameraKeyframe* construct{};
    if (!allocate2) {
        construct = nullptr;
    }
    else {
        construct = exe::MovieCameraKeyframe_Construct(allocate2);
    }
    auto* object = &construct->startF0;
    construct->field_28 = 1;
    auto* observer_14 = object->observer_14.get();
    if (observer_14) {
        exe::Observer_UnregisterPair(observer_14, object);
        object->observer_14.address = 0;
    }
    construct->field_24 = 0;
    construct->field_D8 = 1;
    construct->field_F4 = 0.0f;
    construct->field_F0 = 0.0f;
    exe::MovieCameraTrack_Append(&self->field_498, construct);
    auto* allocate3 = as<MovieCameraKeyframe>(allocate(260u));
    MovieCameraKeyframe* construct2{};
    if (!allocate3) {
        construct2 = nullptr;
    }
    else {
        construct2 = exe::MovieCameraKeyframe_Construct(allocate3);
    }
    auto* object2 = &construct2->startF0;
    construct2->field_28 = 0;
    auto* observer_142 = object2->observer_14.get();
    if (observer_142) {
        exe::Observer_UnregisterPair(observer_142, object2);
        object2->observer_14.address = 0;
    }
    construct2->field_24 = 0;
    construct2->field_D8 = 1;
    construct2->field_F4 = 0.0f;
    construct2->field_F0 = 0.0f;
    exe::MovieCameraTrack_Append(&self->field_414, construct2);
}

// 7A2370
// to polish: 4 places without a name, block left with break
void MovieKeyframe_ReadBits(MovieKeyframe* self, s32 arg1) {
    BitCursor* bitCursor = pointer<BitCursor>(arg1 + 4);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_D9);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_CC, 0, 0, 8.0f, 16);
    auto* p = &self->field_34;
    exe::BitCursor_ReadNumericFloatArray(bitCursor, p, 3, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_ReadNumericFloatArray(bitCursor, &self->zoomC4, 3, 0, 1, 0x7f7fffff, 32);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_C4, 0, 0, 64.0f, 16);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_F4, 0, 1, 256.0f, 16);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_F0, 0, 1, 256.0f, 16);
    exe::BitCursor_ReadNumericFloat(bitCursor, &self->field_D4, 1, 0, 8.0f, 10);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_28);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_25);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_26);
    Object_13 local{};
    exe::BitCursor_ReadUnsignedDword(bitCursor, &local.field_4, 4);
    self->field_2C = local.field_4;
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_D8);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_27);
    exe::BitCursor_ReadBoolean(bitCursor, &self->up58);
    exe::BitCursor_ReadBoolean(bitCursor, &self->field_DC);
    auto* p2 = &self->eval4c;
    exe::BitCursor_ReadBoolean(bitCursor, p2);
    if (*p2 != 0) {
        exe::BitCursor_ReadWordBits(bitCursor, &local, 12);
        const s32 value_0 = local.field_0;
        Observer* observer{};
        s32 unregisterPair{};
        if (value_0 >= g_F89A10) {
            unregisterPair = (value_0 - g_F89A60) * 16;
            observer = pointer<Observer>(at<s32>(g_F89AA8, unregisterPair + 12));
        }
        else {
            unregisterPair = (value_0 - g_F89A0C) * 16;
            observer = pointer<Observer>(at<s32>(g_F89A54, unregisterPair + 12));
        }
        auto* observer_14 = self->thenNone30.observer_14.get();
        auto* object = &self->thenNone30;
        if (observer_14 != observer) {
            if (observer_14) unregisterPair = exe::Observer_UnregisterPair(observer_14, object);
            auto* object2 = &self->thenNone30;
            object2->observer_14.address = addressOf(observer);
            if (observer) unregisterPair = exe::Observer_RegisterPair(observer, object2);
        }
        auto* observer_142 = self->thenNone30.observer_14.get();
        if (observer_142 && observer_142->field_5E != 0) {
            if (observer_142->field_C8 == 0) exe::EntityPose_RefreshWorld(observer_142, unregisterPair);
            auto* object3 = &self->thenNone30;
            p->x = observer_142->field_FC + p->x;
            p->y = observer_142->field_100 + p->y;
            p->z = observer_142->field_104 + p->z;
            auto* observer_143 = object3->observer_14.get();
            if (observer_143) {
                exe::Observer_UnregisterPair(observer_143, object3);
                self->thenNone30.observer_14.address = 0;
            }
            self->eval4c = 0;
        }
    }
    Object_17* construct{};
    do {
        exe::BitCursor_ReadUnsignedDword(bitCursor, &local.field_4, 4);
        const s32 value_4 = local.field_4;
        const s32 value = value_4 - 1;
        if (value_4 == 1) {
            auto* allocate2 = as<OrbitInputModifier>(allocate(44u));
            if (allocate2) {
                construct = exe::OrbitInputModifier_Construct(allocate2);
                break;
            }
        }
        else {
            const s32 value2 = value - 1;
            if (value == 1) {
                auto* allocate3 = as<GoAroundModifier>(allocate(100u));
                local.goAroundModifier_8.address = addressOf(allocate3);
                if (allocate3) {
                    construct = exe::GoAroundModifier_Construct(allocate3);
                    break;
                }
            }
            else {
                if (value2 != 1) return;
                auto* allocate4 = as<GoAroundModifier>(allocate(124u));
                local.goAroundModifier_8.address = addressOf(allocate4);
                if (allocate4) {
                    construct = exe::GameCameraModifier_Construct(allocate4, 0);
                    break;
                }
            }
        }
        construct = nullptr;
    } while (false);
    if (construct) {
        callVirtual(construct, 10, {arg1});
        exe::MovieKeyframe_SetModifier(self, construct);
    }
}

// 7A2CD0
void HudMovieCamera_InsertKeyframe(HudMovieCamera* self, MovieCameraKeyframe* host) {
    MovieCameraTrack* movieCameraTrack{};
    if (host->field_28 == 0) {
        exe::MovieCameraTrack_Append(&self->field_414, host);
        movieCameraTrack = &self->field_498;
    }
    else {
        exe::MovieCameraTrack_Append(&self->field_498, host);
        movieCameraTrack = &self->field_414;
    }
    exe::MovieCameraTrack_PairKeyframe(movieCameraTrack, host);
    auto* object_20 = g_E188A8.get();
    if (object_20->field_1FE4 != 0) exe::Session_BroadcastMovCamNewAddPosition(&object_20->field_1EF0, host);
}

// 7A2D30
void MovieCameraKeyframe_ShiftStartTime(MovieCameraKeyframe* self, MovieCameraKeyframe* movieCameraKeyframe, float x2) {
    const float x = x2 + movieCameraKeyframe->field_F0;
    movieCameraKeyframe->field_F0 = x;
    if (0.0f > x) movieCameraKeyframe->field_F0 = 0.0f;
    if (movieCameraKeyframe->field_28 == 0) {
        exe::MovieCameraTrack_Append(&self->field_414, movieCameraKeyframe);
        exe::MovieCameraTrack_PairKeyframe(&self->field_498, movieCameraKeyframe);
        return;
    }
    exe::MovieCameraTrack_Append(&self->field_498, movieCameraKeyframe);
    exe::MovieCameraTrack_PairKeyframe(&self->field_414, movieCameraKeyframe);
}

// 7A42C0
// to polish: 4 places without a name, block left with break
void HudMovieCamera_AddPosition(HudMovieCamera* self, LuaObject* luaObject) {
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    exe::LuaObject_Construct(&luaObject2);
    struct { LuaObject part; u8 rest[16]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    exe::LuaObject_Destruct(&luaObject3, exe::LuaObject_Assign(&luaObject2, exe::LuaObject_GetByName(luaObject, &luaObject3, kText_postype)));
    s32 isString = exe::LuaObject_IsString(&luaObject2);
    String string{};
    if (u8(isString) != 0) {
        do {
            exe::NativeString_Assign(&string, exe::LuaObject_GetString(&luaObject2));
            isString = exe::NativeString_EqualsCStringInsensitive(&string, kText_camera);
            u32 value{};
            if (u8(isString) == 0) {
                isString = exe::NativeString_EqualsCStringInsensitive(&string, kText_target);
                if (u8(isString) == 0) {
                    isString = exe::NativeString_EqualsCStringInsensitive(&string, kText_cameraandtarget);
                    if (u8(isString) == 0) break;
                    value = 3u;
                }
                else {
                    value = 2u;
                }
            }
            else {
                value = 1u;
            }
            MovieCameraKeyframe* construct{};
            do {
                if (!(value & 1)) {
                    construct = nullptr;
                }
                else {
                    auto* allocate2 = as<MovieCameraKeyframe>(allocate(260u));
                    if (!allocate2) {
                        construct = nullptr;
                    }
                    else {
                        construct = exe::MovieCameraKeyframe_Construct(allocate2);
                    }
                    construct->field_28 = 1;
                    if (value & 2) construct->field_DA = self->field_3C0;
                    exe::MovieCameraKeyframe_ParseLua(construct, self, luaObject);
                    isString = exe::HudMovieCamera_InsertKeyframe(self, construct);
                    if (construct->field_28 != 0) {
                        if (construct->field_D8 == 0) {
                            auto* child_E4 = construct->field_E4.get();
                            if (!child_E4) break;
                            isString = callVirtual<s32>(child_E4, 12);
                            if (isString != 3) break;
                        }
                        value = u8(value) | 2;
                    }
                }
            } while (false);
            if (value & 2) {
                auto* allocate3 = as<MovieCameraKeyframe>(allocate(260u));
                MovieCameraKeyframe* construct2{};
                if (!allocate3) {
                    construct2 = nullptr;
                }
                else {
                    construct2 = exe::MovieCameraKeyframe_Construct(allocate3);
                }
                construct2->field_28 = 0;
                if (construct) {
                    construct2->field_DA = self->field_3C0;
                    ++at<s32>(self, 960);
                    construct->movieCameraKeyframe_20.address = addressOf(construct2);
                    construct2->movieCameraKeyframe_20.address = addressOf(construct);
                }
                exe::MovieCameraKeyframe_ParseLua(construct2, self, luaObject);
                isString = exe::HudMovieCamera_InsertKeyframe(self, construct2);
            }
        } while (false);
        auto* characters = string.characters.get();
        const bool yes = !characters;
        if (!yes) {
            const s32 value2 = string.length + 1;
            auto* singleton = exe::SizedStoragePool_GetSingleton(characters);
            isString = exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, value2, 1);
        }
    }
    exe::LuaObject_Destruct(&luaObject2, isString);
}

// 7A44D0
void HudMovieCamera_AddPositionChecked(HudMovieCamera* self, s32 extra, LuaObject* luaObject) {
    struct { LuaObject part; u8 rest[16]; } luaObject2_{};
    LuaObject& luaObject2 = luaObject2_.part;
    exe::LuaObject_Construct(&luaObject2);
    struct { LuaObject part; u8 rest[16]; } luaObject3_{};
    LuaObject& luaObject3 = luaObject3_.part;
    exe::LuaObject_Construct(&luaObject3);
    struct { LuaObject part; u8 rest[16]; } luaObject4_{};
    LuaObject& luaObject4 = luaObject4_.part;
    exe::LuaObject_Destruct(&luaObject4, exe::LuaObject_Assign(&luaObject2, exe::LuaObject_GetByName(luaObject, &luaObject4, kText_postype)));
    s32 isString = exe::LuaObject_IsString(&luaObject2);
    if (u8(isString) != 0) isString = exe::HudMovieCamera_AddPosition(self, extra, luaObject);
    exe::LuaObject_Destruct(&luaObject2, exe::LuaObject_Destruct(&luaObject3, isString));
}

// 7AADB0
void MovieCamLookat_Activate(MovieCamLookat* self) {
    exe::Entity_InheritRaceAndActivateThunk(self);
    self->field_58 = 0;
}

// 7F7BF0
s32 Difficulty_IndexOfName(Difficulty* self) {
    s32 value = 0;
    u8* p{};
    for (;;) {
        const s32 value_4 = self->field_4;
        auto* entry_E0B074 = table_E0B074[value].get();
        if (value_4 == 0) {
            if (!entry_E0B074) break;
            auto* p2 = entry_E0B074 + 1;
            for (;;) {
                p = entry_E0B074 + 1;
                if (*entry_E0B074 == 0) break;
                entry_E0B074 = p;
            }
            if (p == p2) break;
        }
        else if (!entry_E0B074) {
            if (self->field_0.get() == entry_E0B074) break;
        }
        else if (exe::stricmp(value_4, entry_E0B074) == 0) break;
        ++value;
        if (value >= 3) return 0;
    }
    return value;
}

// 7FAE20
void AwardTracker_StoredHintList_PushBack(AwardTracker* self, s32 arg1) {
    auto* length_error_std = &self->blockCount;
    exe::function_5FE8B0(length_error_std, arg1);
    auto* child_4 = length_error_std->field_4.get();
    auto* allocateCopy = exe::NativeRenderResourceAliasNode_AllocateCopy(child_4, child_4->field_4, arg1);
    exe::NativeAliasList_GrowCount(length_error_std, 1);
    child_4->field_4.address = addressOf(allocateCopy);
    (*allocateCopy->field_4.get()).address = addressOf(allocateCopy);
}

// 7FAE60
void function_7FAE60(s32 value, String* string) {
    RenderAliasList* renderAliasList = pointer<RenderAliasList>(u32(value) + 8u);
    String string2{};
    string2.length = 0;
    string2.characters.address = 0;
    s32 length2{};
    if (&string2 == string) {
        length2 = 0;
    }
    else {
        exe::NativeString_Resize(&string2, string->length, 1);
        length2 = string2.length;
        if (string->length != 0) std::memcpy(string2.characters.get(), string->characters.get(), u32(length2));
    }
    auto* child_4 = renderAliasList->field_4.get();
    auto* child_0 = child_4->field_0.get();
    auto* renderAliasList_0 = renderAliasList;
    u32 local[2]{};
    for (;;) {
        checked::checkIterator(renderAliasList_0 && renderAliasList_0 == renderAliasList);
        if (child_0 == child_4) break;
        checked::checkIterator(renderAliasList_0 != nullptr);
        checked::checkIterator(child_0 != renderAliasList_0->field_4.get());
        const s32 value_8 = child_0->field_8;
        if (value_8 == length2) {
            s32 stricmp{};
            if (value_8 == 0) {
                stricmp = length2 != 0 ? -1 : 0;
            }
            else if (length2 == 0) {
                stricmp = length2 + 1;
            }
            else {
                stricmp = exe::stricmp(child_0->field_C, string2.characters);
            }
            if (stricmp == 0) {
                auto* eraseNode = exe::RenderAliasList_EraseNode(renderAliasList, local, renderAliasList_0, child_0);
                renderAliasList_0 = eraseNode->renderAliasList_0.get();
                child_0 = eraseNode->field_4.get();
                continue;
            }
        }
        checked::checkIterator(child_0 != renderAliasList_0->field_4.get());
        child_0 = child_0->field_0.get();
    }
    auto* characters = string2.characters.get();
    if (characters) {
        auto* singleton = exe::SizedStoragePool_GetSingleton(0);
        exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
    }
}

// 7FBE20
void AwardTracker_RecordAtLeast(AwardTracker* self, s32 arg1, s32 arg2) {
    const s32 value_A4 = self->field_A4;
    void* p = &self->field_A0;
    u32 local[2]{};
    auto* result = exe::function_4C8B80(p, local, arg1);
    checked::checkIteratorOwner(at<u32>(result, 0), addressOf(p));
    if (result->field_4 == value_A4) {
        *exe::STL_CaseInsensitiveStringIntMap_Index(p, arg1) = arg2;
        return;
    }
    auto* index = exe::STL_CaseInsensitiveStringIntMap_Index(p, arg1);
    if (*index < arg2) *exe::STL_CaseInsensitiveStringIntMap_Index(p, arg1) = arg2;
}

// ---- functions whose arguments come in registers
void enter_7A44D0(Cpu& c) { enterPrivate(c, 1, [&] { return HudMovieCamera_AddPositionChecked(incoming<HudMovieCamera*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<LuaObject*>(c, 0)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::camera::MovieCameraTrack_Append), "auto_menu", "MovieCameraTrack_Append", GAME_MEMBER(MovieCameraTrack_Append)},
    {EXE_ROW(fn::camera::HudMovieCamera_SeedFromMatrix), "auto_menu", "HudMovieCamera_SeedFromMatrix", GAME_MEMBER(HudMovieCamera_SeedFromMatrix)},
    {EXE_ROW(fn::app::BSP_MovieKeyframe_ReadBits), "auto_menu", "MovieKeyframe_ReadBits", GAME_MEMBER(MovieKeyframe_ReadBits)},
    {EXE_ROW(fn::camera::HudMovieCamera_InsertKeyframe), "auto_menu", "HudMovieCamera_InsertKeyframe", GAME_MEMBER(HudMovieCamera_InsertKeyframe)},
    {EXE_ROW(fn::camera::MovieCameraKeyframe_ShiftStartTime), "auto_menu", "MovieCameraKeyframe_ShiftStartTime", GAME_MEMBER(MovieCameraKeyframe_ShiftStartTime)},
    {EXE_ROW(fn::camera::HudMovieCamera_AddPosition), "auto_menu", "HudMovieCamera_AddPosition", GAME_MEMBER(HudMovieCamera_AddPosition)},
    {s32(game::exe::fn::hudMovieCamera::addPositionChecked), "auto_menu", "HudMovieCamera_AddPositionChecked", enter_7A44D0},
    {EXE_ROW(fn::menu::MovieCamLookat_Activate), "auto_menu", "MovieCamLookat_Activate", GAME_MEMBER(MovieCamLookat_Activate)},
    {EXE_ROW(fn::menu::Difficulty_IndexOfName), "auto_menu", "Difficulty_IndexOfName", GAME_MEMBER(Difficulty_IndexOfName)},
    {EXE_ROW(fn::other::BSP_AwardTracker_StoredHintList_PushBack), "auto_menu", "AwardTracker_StoredHintList_PushBack", GAME_MEMBER(AwardTracker_StoredHintList_PushBack)},
    {EXE_ROW(fn::menu::fn_7FAE60), "auto_menu", "function_7FAE60", GAME_MEMBER(function_7FAE60)},
    {EXE_ROW(fn::other::BSP_AwardTracker_RecordAtLeast), "auto_menu", "AwardTracker_RecordAtLeast", GAME_MEMBER(AwardTracker_RecordAtLeast)},
};
extern "C" const x32::Fn k3a_007A0860 = GAME_MEMBER(HudMovieCamera_SeedFromMatrix); extern "C" void k3_007A0860(x32::Cpu& c) { k3a_007A0860(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007A2370 = GAME_MEMBER(MovieKeyframe_ReadBits); extern "C" void k3_007A2370(x32::Cpu& c) { k3a_007A2370(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007A2D30 = GAME_MEMBER(MovieCameraKeyframe_ShiftStartTime); extern "C" void k3_007A2D30(x32::Cpu& c) { k3a_007A2D30(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007A0770 = GAME_MEMBER(MovieCameraTrack_Append); extern "C" void k3_007A0770(x32::Cpu& c) { k3a_007A0770(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007A2CD0 = GAME_MEMBER(HudMovieCamera_InsertKeyframe); extern "C" void k3_007A2CD0(x32::Cpu& c) { k3a_007A2CD0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007FAE20 = GAME_MEMBER(AwardTracker_StoredHintList_PushBack); extern "C" void k3_007FAE20(x32::Cpu& c) { k3a_007FAE20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007FAE60 = GAME_MEMBER(function_7FAE60); extern "C" void k3_007FAE60(x32::Cpu& c) { k3a_007FAE60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_007FBE20 = GAME_MEMBER(AwardTracker_RecordAtLeast); extern "C" void k3_007FBE20(x32::Cpu& c) { k3a_007FBE20(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
