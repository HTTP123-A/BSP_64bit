// xsceneb879d0_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsceneb879d0_calls.h"

namespace game::xsceneb879d0 {
namespace {
// B879D0
void STL_PairRange_UninitializedFillN(Object_1* self, s32 i, Object_2* object, u32, u32, u32) {
    for (; i != 0; --i) {
        if (self) {
            self->field_0 = object->field_0;
            self->field_4 = object->field_4;
        }
        self = advance(self, 8);
    }
}

// B87C40
// to polish: 4 places without a name
void STL_PairRange_CopyBackward(Object_3* object, Object_3* object2, s32 arg3) {
    if (object != object2) {
        Object_4* object3 = pointer<Object_4>(arg3 - s32(addressOf(object2)));
        for (;;) {
            auto* object4 = advance(object2, -8);
            at<s32>(object3, s32(addressOf(object4))) = at<s32>(object2, -8);
            at<s32>(object3, s32(addressOf(object4)) + 4) = object4->field_4;
            if (object4 == object) break;
            object2 = object4;
        }
    }
}

// B8A060
s32 AnimationChannelsItem_CurrentTypeToken() {
    return g_1090268;
}

// B8A080
s32 AnimationChannelsItem_AttachToInstance(AnimationChannelsItem* self, Object_6* object, u32, s32 arg3, u32) {
    return callVirtual<s32>(object, 2, {self, arg3});
}

// B8A140
s32 BoneItem_CurrentTypeToken() {
    return g_1090278;
}

// B8A160
s32 BoneItem_AttachToInstance(ResourceItem* self, Object_8* object, u32, s32 arg3, u32) {
    return callVirtual<s32>(object, 2, {self, arg3});
}

// B8A1E0
s32 function_B8A1E0() {
    return g_1090288;
}

// B8A2F0
ResourceInstance* function_B8A2F0(ResourceInstance* self, u32 arg1) {
    self->table = kTable_ResourceInterface;
    if (arg1 & 1) exe::free(self);
    return self;
}

// B8D850
PointerVector* PointerVector_Assign(PointerVector* self, Object_11* object) {
    exe::NativeDwordVector_ResizeZeroFill(self, 0);
    exe::NativeDwordVector_Reserve(self, object->field_4);
    for (s32 i = 0; i < object->field_4; ++i) {
        const s32 value_8 = self->field_8;
        s32* p = pointer<s32>(object->field_0 + i * 4);
        if (self->field_4 == value_8) {
            s32 value = value_8 * 2;
            if (value <= 1) value = 1;
            exe::NativeDwordVector_Reserve(self, value);
        }
        s32* p2 = pointer<s32>(self->field_0 + self->field_4 * 4);
        if (p2) *p2 = *p;
        ++self->field_4;
    }
    return self;
}

// B8E620
s32 Group_GetTypeId() {
    return g_109032C;
}

// B8E730
Object_13* AnimationTrack_GetRange(Group* self, Object_13* object) {
    object->field_0 = self->bounds;
    object->field_4 = self->key;
    object->field_8 = self->x;
    object->field_C = self->constructor;
    return object;
}

// B8E750
Object_14* AnimationTrack_GetKeyBlock(Group* self, Object_14* object) {
    object->field_0 = self->box;
    object->field_4 = self->nextSibling;
    object->field_8 = self->word50;
    object->field_C = self->field_24;
    object->field_10 = self->allocationCleanup;
    object->field_14 = self->placementCleanup;
    return object;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::STL_PairRange_UninitializedFillN), "lanec_scene", "STL_PairRange_UninitializedFillN", GAME_REGISTERS(STL_PairRange_UninitializedFillN)},
    {EXE_ROW(fn::scene::STL_PairRange_CopyBackward), "lanec_scene", "STL_PairRange_CopyBackward", GAME_CDECL(STL_PairRange_CopyBackward)},
    {EXE_ROW(fn::scene::AnimationChannelsItem_CurrentTypeToken), "lanec_scene", "AnimationChannelsItem_CurrentTypeToken", GAME_STDCALL(AnimationChannelsItem_CurrentTypeToken)},
    {EXE_ROW(fn::scene::AnimationChannelsItem_AttachToInstance), "lanec_scene", "AnimationChannelsItem_AttachToInstance", GAME_MEMBER(AnimationChannelsItem_AttachToInstance)},
    {EXE_ROW(fn::scene::BoneItem_CurrentTypeToken), "lanec_scene", "BoneItem_CurrentTypeToken", GAME_STDCALL(BoneItem_CurrentTypeToken)},
    {EXE_ROW(fn::scene::BoneItem_AttachToInstance), "lanec_scene", "BoneItem_AttachToInstance", GAME_MEMBER(BoneItem_AttachToInstance)},
    {EXE_ROW(fn::scene::function_B8A1E0), "lanec_scene", "function_B8A1E0", GAME_STDCALL(function_B8A1E0)},
    {EXE_ROW(fn::scene::function_B8A2F0), "lanec_scene", "function_B8A2F0", GAME_MEMBER(function_B8A2F0)},
    {EXE_ROW(fn::scene::PointerVector_Assign), "lanec_scene", "PointerVector_Assign", GAME_MEMBER(PointerVector_Assign)},
    {EXE_ROW(fn::scene::Group_GetTypeId), "lanec_scene", "Group_GetTypeId", GAME_STDCALL(Group_GetTypeId)},
    {EXE_ROW(fn::scene::AnimationTrack_GetRange), "lanec_scene", "AnimationTrack_GetRange", GAME_MEMBER(AnimationTrack_GetRange)},
    {EXE_ROW(fn::scene::AnimationTrack_GetKeyBlock), "lanec_scene", "AnimationTrack_GetKeyBlock", GAME_MEMBER(AnimationTrack_GetKeyBlock)},
};
const bool installed = install(rows);
}  // namespace
}
