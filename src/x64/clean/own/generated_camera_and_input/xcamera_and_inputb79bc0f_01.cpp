// xcamera_and_inputb79bc0f_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcamera_and_inputb79bc0f_calls.h"

namespace game::xcamera_and_inputb79bc0f {
namespace {
// B79BC0
// to polish: 39 places without a name, block left with break, long
void ResourceInstance_BindAnimatorsSkinAndCameraTargets(ResourceInstance* self) {
    ResourceInstance resourceInstance{};
    exe::ResourceInstance_GetCompactTrackBindingRange(&resourceInstance, self);
    ResourceInstance resourceInstance4{};
    if (resourceInstance.unused != 0u) {
        auto* allocate2 = as<AnimationRegistry>(allocate(32u));
        Object_8* construct{};
        if (!allocate2) {
            construct = nullptr;
        }
        else {
            construct = exe::AnimationRegistry_Construct(allocate2);
        }
        const u32 unused = resourceInstance.unused;
        auto* resource = resourceInstance.resource.get();
        for (u32 i = 0u; i < unused; ++i) {
            exe::CompactTrackItem_RegisterAnimationNames(at<s32>(resource->field_14, s32(i) * 8 + 4), construct);
        }
        Object_8* child_2C{};
        bool leave{};
        u32 value{};
        for (s32 j = 0; j < exe::ResourceInstance_GetNodeCount(self); ++j) {
            const s32 value2 = at<s32>(pointer<u8>(self->field_14), j * 4);
            auto* allocate3 = as<Object_11>(allocate(56u));
            if (!allocate3) {
                allocate3 = nullptr;
            }
            else {
                s32 value3{};
                if (value2 != 0 && callVirtual<bool>(pointer<void>(value2), 3, {exe::SkinModel_GetCurrentType()})) {
                    value3 = value2;
                }
                else {
                    value3 = 0;
                }
                allocate3->table = kTable_LogicalTextureBase;
                allocate3->field_4 = 1;
                allocate3->field_20.field_0.address = 0;
                allocate3->field_20.field_4 = 0;
                allocate3->field_28 = 0;
                allocate3->field_2C.address = 0;
                allocate3->field_8 = 0.0f;
                allocate3->field_C = 0.0f;
                allocate3->field_10 = 0.0f;
                allocate3->field_14 = 0.0f;
                allocate3->field_18 = 0.0f;
                allocate3->field_1C = 0.0f;
                resourceInstance4.field_10 = bitsOf(0.0f);
                resourceInstance4.field_14 = bitsOf(0.0f);
                resourceInstance4.field_18 = bitsOf(0.0f);
                allocate3->table = kTable_Optimized3dNodeAnimator;
                allocate3->field_30 = value3 == 0;
                allocate3->compactTrackItem_34.address = 0;
            }
            do {
                if (resourceInstance.unused == 0u) {
                    exe::Node_AssignAnimator(value2, allocate3);
                    child_2C = allocate3->field_2C.get();
                    if (child_2C == construct) break;
                }
                else {
                    value = 0u;
                    leave = false;
                    do {
                        if (value2 == at<s32>(resource->field_14, s32(value) * 8)) {
                            leave = true;
                            break;
                        }
                        ++value;
                    } while (value < resourceInstance.unused);
                    if (!leave) {
                        exe::Node_AssignAnimator(value2, allocate3);
                        child_2C = allocate3->field_2C.get();
                        if (child_2C == construct) break;
                    }
                    else {
                        allocate3->compactTrackItem_34.address = at<s32>(resource->field_14, s32(value) * 8 + 4);
                        exe::Node_AssignAnimator(value2, allocate3);
                        child_2C = allocate3->field_2C.get();
                        if (child_2C == construct) break;
                    }
                }
                allocate3->field_2C.address = addressOf(construct);
                hold(construct);
                if (child_2C && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_2C->field_4}) == 0) callVirtual(child_2C, 0);
            } while (false);
            letGo(allocate3);
        }
        letGo(construct);
    }
    ResourceInstance resourceInstance3{};
    exe::ResourceInstance_GetTrackBindingRange(&resourceInstance3, self);
    if (resourceInstance3.unused != 0u) {
        auto* allocate4 = as<AnimationRegistry>(allocate(32u));
        Object_8* construct2{};
        if (!allocate4) {
            construct2 = nullptr;
        }
        else {
            construct2 = exe::AnimationRegistry_Construct(allocate4);
        }
        PostprocessNodeTracks postprocessNodeTracks{};
        postprocessNodeTracks.field_0.address = 0;
        postprocessNodeTracks.field_4 = 0;
        postprocessNodeTracks.field_8 = 0;
        const s32 value_14 = self->field_14;
        const s32 value4 = value_14 != 0 ? self->field_18 - value_14 >> 2 : 0;
        exe::PostprocessNodeTracks_Resize(&postprocessNodeTracks, value4);
        if (exe::ResourceInstance_GetNodeCount(self) > 0) {
            auto* child_0 = postprocessNodeTracks.field_0.get();
            s32 value5 = 0;
            do {
                child_0->field_0 = at<s32>(pointer<u8>(self->field_14), value5 * 4);
                ++value5;
                child_0 = advance(child_0, 16);
            } while (value5 < exe::ResourceInstance_GetNodeCount(self));
        }
        if (resourceInstance3.unused != 0u) {
            auto* resource2 = resourceInstance3.resource.get();
            u32 value6 = 0u;
            for (;;) {
                const s32 value7 = at<s32>(resource2->field_14, s32(value6) * 8);
                const s32 value_4 = postprocessNodeTracks.field_4;
                CompactTrackItem* compactTrackItem = pointer<CompactTrackItem>(at<s32>(resource2->field_14, s32(value6) * 8 + 4));
                if (value_4 <= 0) {
                    exe::TrackItem_RegisterAnimationNames(compactTrackItem, construct2);
                    ++value6;
                    if (value6 >= resourceInstance3.unused) break;
                }
                else {
                    auto* child_02 = postprocessNodeTracks.field_0.get();
                    s32 value8 = 0;
                    bool leave2 = false;
                    do {
                        if (child_02->field_0 == value7) {
                            leave2 = true;
                            break;
                        }
                        ++value8;
                        child_02 = advance(child_02, 16);
                    } while (value8 < value_4);
                    if (!leave2) {
                        exe::TrackItem_RegisterAnimationNames(compactTrackItem, construct2);
                        ++value6;
                        if (value6 >= resourceInstance3.unused) break;
                    }
                    else {
                        auto* postprocessItemPointers = as<PostprocessItemPointers>(advance(postprocessNodeTracks.field_0.get(), value8 * 16 + 4));
                        const s32 value_8 = postprocessItemPointers->field_8;
                        if (postprocessItemPointers->field_4 == value_8) {
                            s32 value9 = value_8 * 2;
                            if (value9 <= 1) value9 = 1;
                            exe::PostprocessItemPointers_Reserve(postprocessItemPointers, value9);
                        }
                        Ref<CompactTrackItem>* p = pointer<Ref<CompactTrackItem>>(postprocessItemPointers->field_0 + postprocessItemPointers->field_4 * 4);
                        if (p) (*p).address = addressOf(compactTrackItem);
                        ++postprocessItemPointers->field_4;
                        exe::TrackItem_RegisterAnimationNames(compactTrackItem, construct2);
                        ++value6;
                        if (value6 >= resourceInstance3.unused) break;
                    }
                }
            }
        }
        ResourceInstance resourceInstance2{};
        if (postprocessNodeTracks.field_4 > 0) {
            auto* child_03 = postprocessNodeTracks.field_0.get();
            s32 value_42 = postprocessNodeTracks.field_4;
            Object_5 local{};
            Object_5 local2{};
            s32 k{};
            s32* p2{};
            TrackItem* trackItem{};
            s32 n{};
            s32 index{};
            Object_17* object{};
            s32 stricmp{};
            s32 trackUnchecked{};
            Object_18* object2{};
            s32 m{};
            s32 value10{};
            Object_5* object3{};
            Object_19* object4{};
            s32 lowerBound{};
            s32 value_43{};
            s32 value_44{};
            for (;;) {
                resourceInstance.field_10 = child_03->field_0;
                auto* allocate5 = as<Object_11>(allocate(48u));
                if (!allocate5) {
                    allocate5 = nullptr;
                }
                else {
                    allocate5->table = kTable_LogicalTextureBase;
                    allocate5->field_4 = 1;
                    allocate5->table = kTable_NodeAnimator;
                    allocate5->field_20.field_0.address = 0;
                    allocate5->field_20.field_4 = 0;
                    allocate5->field_28 = 0;
                    allocate5->field_2C.address = 0;
                    allocate5->field_8 = 0.0f;
                    allocate5->field_C = 0.0f;
                    allocate5->field_10 = 0.0f;
                    allocate5->field_14 = 0.0f;
                    allocate5->field_18 = 0.0f;
                    resourceInstance4.field_1C = 0.0f;
                    resourceInstance4.field_20 = 0.0f;
                    resourceInstance4.field_24 = 0.0f;
                    allocate5->field_1C = 0.0f;
                }
                const s32 value_10 = construct2->field_10;
                auto* animatorTrackPointers = &allocate5->field_20;
                if (value_10 > allocate5->field_28) exe::AnimatorTrackPointers_Reserve(animatorTrackPointers, value_10);
                for (k = animatorTrackPointers->field_4; k < value_10; ++k) {
                    p2 = animatorTrackPointers->field_0.get() + k;
                    if (p2) *p2 = 0;
                }
                while (value_10 < animatorTrackPointers->field_4) --animatorTrackPointers->field_4;
                animatorTrackPointers->field_4 = value_10;
                for (n = 0; n < allocate5->field_20.field_4; ++n) animatorTrackPointers->field_0.get()[n] = 0;
                exe::Node_AssignAnimator(resourceInstance.field_10, allocate5);
                auto* child_2C2 = allocate5->field_2C.get();
                if (child_2C2 != construct2) {
                    allocate5->field_2C.address = addressOf(construct2);
                    hold(construct2);
                    if (child_2C2 && call<s32>(imported(kImport_InterlockedDecrement), 0, {&child_2C2->field_4}) == 0) callVirtual(child_2C2, 0);
                }
                letGo(allocate5);
                for (m = 0; m < child_03->field_8; ++m) {
                    trackItem = child_03->field_4.get()[m].get();
                    for (index = 0; index < exe::TrackItem_GetTrackCount(trackItem); ++index) {
                        do {
                            object = pointer<Object_17>(at<s32>(pointer<u8>(resourceInstance.field_10), 304));
                            trackUnchecked = exe::TrackItem_GetTrackUnchecked(trackItem, index);
                            object2 = pointer<Object_18>(trackUnchecked + 8);
                            object4 = pointer<Object_19>(object->field_2C + 8);
                            lowerBound = exe::STL_AnimationNameTree_LowerBound(object4, object2);
                            local2.field_4 = lowerBound;
                            value_44 = object4->field_4;
                            local2.field_0.address = addressOf(object4);
                            if (lowerBound != value_44) {
                                if (object2->field_0 == 0) {
                                    stricmp = pointer<Object_20>(lowerBound)->field_C != 0 ? -1 : 0;
                                }
                                else {
                                    if (pointer<Object_20>(lowerBound)->field_C == 0) {
                                        object3 = &local2;
                                        break;
                                    }
                                    stricmp = exe::stricmp(object2->field_4, pointer<Object_20>(lowerBound)->field_10);
                                }
                                if (stricmp >= 0) {
                                    object3 = &local2;
                                    break;
                                }
                            }
                            local.field_4 = object4->field_4;
                            local.field_0.address = addressOf(object4);
                            object3 = &local;
                        } while (false);
                        value_43 = object3->field_4;
                        resourceInstance2.field_14 = object4->field_4;
                        value10 = value_43 != resourceInstance2.field_14 ? pointer<Object_20>(value_43)->field_14 : -1;
                        object->field_20.get()[value10] = trackUnchecked;
                    }
                }
                child_03 = advance(child_03, 16);
                const s32 value11 = value_42 - 1;
                if (value_42 == 1) break;
                value_42 = value11;
            }
        }
        exe::ResourceInstance_GetSkinBindingRange(&resourceInstance2, self);
        s32 value_45 = postprocessNodeTracks.field_4;
        PostprocessPairs postprocessPairs{};
        u32 local3[3]{};
        struct { Matrix part; u8 rest[8]; } matrix_{};
        Matrix& matrix = matrix_.part;
        if (value_45 > 0) {
            auto* child_04 = postprocessNodeTracks.field_0.get();
            auto* resource3 = resourceInstance2.resource.get();
            SkinItem* item{};
            Object_22* object5{};
            s32 value12{};
            s32 value14{};
            Object_23* object6{};
            float scalar{};
            Object_24* name{};
            s32 value_0{};
            s32 angles{};
            s32 value_02{};
            Object_25* child_05{};
            s32 value15{};
            s32 value_82{};
            Object_27* object7{};
            s32 value16{};
            CompactTrackItem* compactTrackItem2{};
            bool leave3{};
            s32 value17{};
            s32 stricmp2{};
            s32 value18{};
            s32 value19{};
            s32 value20{};
            for (;;) {
                const s32 value_03 = child_04->field_0;
                if (!callVirtual<bool>(pointer<void>(value_03), 3, {exe::SkinModel_GetCurrentType()})) {
                    if (pointer<Node>(value_03)->field_130) {
                        const s32 localMatrix = exe::Node_GetLocalMatrix(value_03);
                        std::memcpy(&matrix, pointer<void>(localMatrix), 64u);
                        auto* child_130 = pointer<Node>(value_03)->field_130.get();
                        child_130->field_8 = matrix.place;
                        child_130->field_C = matrix.field_34;
                        child_130->field_10 = matrix.field_38;
                        auto* result = exe::Matrix_ExtractNodeAnimatorAngles(&matrix, local3);
                        child_130->field_14 = result->x;
                        child_130->field_18 = result->y;
                        child_130->field_1C = result->z;
                    }
                }
                else {
                    postprocessPairs.field_0.address = 0;
                    postprocessPairs.field_4 = 0;
                    postprocessPairs.field_8 = 0;
                    s32 value_46{};
                    if (resourceInstance2.unused == 0u) {
                        value_46 = 0;
                    }
                    else {
                        u32 value13 = 0u;
                        value_46 = 0;
                        do {
                            value14 = at<s32>(pointer<u8>(at<s32>(resource3->field_14, s32(value13) * 8)), 48);
                            if (value14 != 0 && (value14 == value_03 || exe::Node_HasAncestor(value14, value_03))) {
                                resourceInstance2.field_10 = at<s32>(resource3->field_14, s32(value13) * 8);
                                value_82 = postprocessPairs.field_8;
                                compactTrackItem2 = pointer<CompactTrackItem>(at<s32>(resource3->field_14, s32(value13) * 8 + 4));
                                if (value_46 == value_82) {
                                    value19 = value_82 * 2;
                                    if (value19 <= 1) value19 = 1;
                                    exe::PostprocessPairs_Reserve(&postprocessPairs, value19);
                                    value_46 = postprocessPairs.field_4;
                                }
                                object5 = as<Object_22>(advance(postprocessPairs.field_0.get(), value_46 * 8));
                                if (object5) {
                                    object5->field_0 = resourceInstance2.field_10;
                                    object5->compactTrackItem_4.address = addressOf(compactTrackItem2);
                                }
                                ++value_46;
                                postprocessPairs.field_4 = value_46;
                            }
                            ++value13;
                        } while (value13 < resourceInstance2.unused);
                    }
                    exe::SkinModel_ResizeBindings(value_03, value_46);
                    auto* weightNames = exe::Mesh_GetWeightNames(exe::GeneratedModel_GetGeometry(value_03, 0));
                    if (exe::ResourceInstance_GetItemCount(self) != 0u) {
                        u32 value21 = 0u;
                        for (;;) {
                            item = exe::ResourceInstance_GetItem(self, value21);
                            if (callVirtual<bool>(item, 3, {exe::SkinBindingItem_GetTypeDescriptor()}) && value_46 > 0) {
                                child_05 = postprocessPairs.field_0.get();
                                object7 = as<Object_27>(advance(child_05, 4));
                                value17 = 0;
                                leave3 = false;
                                do {
                                    if (item == object7->skinItem_0.get()) {
                                        leave3 = true;
                                        break;
                                    }
                                    ++value17;
                                    object7 = advance(object7, 8);
                                } while (value17 < value_46);
                                if (!leave3) {
                                    ++value21;
                                    if (value21 >= exe::ResourceInstance_GetItemCount(self)) break;
                                }
                                else {
                                    value18 = at<s32>(child_05, value17 * 8);
                                    if (value18 != 0 && weightNames->field_4 > 0) {
                                        value12 = 0;
                                        value16 = 0;
                                        do {
                                            object6 = pointer<Object_23>(weightNames->field_0 + value12 * 8);
                                            name = exe::SkinItem_GetName(item);
                                            value_0 = object6->field_0;
                                            value_02 = name->field_0;
                                            if (value_0 == value_02) {
                                                if (value_0 == 0) {
                                                    stricmp2 = value_02 != 0 ? -1 : 0;
                                                }
                                                else if (value_02 == 0) {
                                                    stricmp2 = value_02 + 1;
                                                }
                                                else {
                                                    stricmp2 = exe::stricmp(object6->field_4, name->field_4);
                                                }
                                                if (stricmp2 == 0 && at<s32>(pointer<Node>(value_03)->field_184, value16) == 0) {
                                                    scalar = exe::SkinItem_GetScalar(item);
                                                    angles = exe::SkinItem_GetAngles(item);
                                                    exe::SkinModel_BindNode(value_03, value12, value18, exe::SkinItem_GetTranslation(item), angles, scalar);
                                                }
                                            }
                                            ++value12;
                                            value16 += 96;
                                        } while (value12 < weightNames->field_4);
                                        value_46 = postprocessPairs.field_4;
                                        ++value21;
                                        if (value21 >= exe::ResourceInstance_GetItemCount(self)) break;
                                    }
                                    else {
                                        ++value21;
                                        if (value21 >= exe::ResourceInstance_GetItemCount(self)) break;
                                    }
                                }
                            }
                            else {
                                ++value21;
                                if (value21 >= exe::ResourceInstance_GetItemCount(self)) break;
                            }
                        }
                    }
                    exe::SkinModel_FinalizeBindings(value_03);
                    const s32 value_83 = postprocessPairs.field_8;
                    Object_25* new_{};
                    if (value_83 < 0 && value_83 < 1) {
                        new_ = exe::operator_new(8);
                        if (value_46 > 0) {
                            const s32 value22 = s32(postprocessPairs.field_0.address - addressOf(new_));
                            auto* object8 = new_;
                            s32 value23 = value_46;
                            for (;;) {
                                if (object8) {
                                    part<s32>(object8->items_0, 0) = at<s32>(object8, value22);
                                    part<s32>(object8->items_0, 4) = at<s32>(object8, value22 + 4);
                                }
                                object8 = advance(object8, 8);
                                value15 = value23 - 1;
                                if (value23 == 1) break;
                                value23 = value15;
                            }
                        }
                        exe::free(postprocessPairs.field_0);
                        postprocessPairs.field_8 = 1;
                    }
                    else {
                        new_ = postprocessPairs.field_0.get();
                    }
                    bool yes = value_46 <= 0;
                    if (value_46 < 0) {
                        auto* object9 = as<Object_26>(advance(new_, value_46 * 8));
                        s32 value24 = -value_46;
                        for (;;) {
                            if (object9) {
                                object9->field_0 = 0;
                                object9->field_4 = 0;
                            }
                            object9 = advance(object9, 8);
                            value20 = value24 - 1;
                            if (value24 == 1) break;
                            value24 = value20;
                        }
                        yes = value_46 <= 0;
                    }
                    if (!yes) {
                        do {
                            --value_46;
                        } while (value_46 > 0);
                    }
                    postprocessPairs.field_4 = 0;
                    exe::free(new_);
                    resource3 = resourceInstance2.resource.get();
                }
                child_04 = advance(child_04, 16);
                const s32 value25 = value_45 - 1;
                if (value_45 == 1) break;
                value_45 = value25;
            }
        }
        letGo(construct2);
        exe::PostprocessNodeTracks_Resize(&postprocessNodeTracks, 0);
        exe::free(postprocessNodeTracks.field_0);
    }
    for (s32 index2 = 0; index2 < exe::ResourceInstance_GetNodeCount(self); ++index2) {
        Object_17* object10 = pointer<Object_17>(at<s32>(pointer<u8>(at<s32>(pointer<u8>(self->field_14), index2 * 4)), 304));
        if (object10) callVirtual(object10, 8);
    }
    exe::ResourceInstance_GetCameraBindingRange(&resourceInstance4, self);
    String string{};
    s32 value_04{};
    s32 stricmp3{};
    s32 value_102{};
    Object_32* nameHeader{};
    for (u32 index3 = 0u; index3 < resourceInstance4.unused; ++index3) {
        auto* resource4 = resourceInstance4.resource.get();
        const s32 value26 = at<s32>(resource4->field_14, s32(index3) * 8);
        CompactTrackItem* compactTrackItem3 = pointer<CompactTrackItem>(at<s32>(resource4->field_14, s32(index3) * 8 + 4));
        string.length = 0;
        string.characters.address = 0;
        exe::NativeString_Resize(&string, 0, 1);
        auto* characters = string.characters.get();
        const s32 length2 = string.length;
        if (characters) std::memcpy(characters, pointer<void>(game::exe::var::strings::empty), u32(length2 + 1));
        s32 stricmp4{};
        if (compactTrackItem3->field_10 == 0) {
            stricmp4 = length2 != 0 ? -1 : 0;
        }
        else if (length2 == 0) {
            stricmp4 = 1;
        }
        else {
            stricmp4 = exe::stricmp(compactTrackItem3->field_14, characters);
        }
        const bool yes2 = stricmp4 != 0;
        if (characters) {
            auto* singleton = exe::SizedStoragePool_GetSingleton(0);
            exe::SizedStoragePool_ReturnBlock(singleton, singleton, characters, length2 + 1, 1);
        }
        if (yes2 && exe::ResourceInstance_GetNodeCount(self) > 0) {
            s32 value27 = 0;
            bool leave4 = false;
            for (;;) {
                nameHeader = exe::Node_GetNameHeader(at<s32>(pointer<u8>(self->field_14), value27 * 4));
                value_04 = nameHeader->field_0;
                value_102 = compactTrackItem3->field_10;
                if (value_102 == value_04) {
                    if (value_102 == 0) {
                        stricmp3 = value_04 != 0 ? -1 : 0;
                    }
                    else if (value_04 == 0) {
                        stricmp3 = value_04 + 1;
                    }
                    else {
                        stricmp3 = exe::stricmp(compactTrackItem3->field_14, nameHeader->field_4);
                    }
                    if (stricmp3 == 0) break;
                }
                ++value27;
                if (value27 >= exe::ResourceInstance_GetNodeCount(self)) {
                    leave4 = true;
                    break;
                }
            }
            if (!leave4) {
                const s32 value_438 = pointer<Node>(value26)->field_438;
                const s32 value28 = at<s32>(pointer<u8>(self->field_14), value27 * 4);
                if (value_438 != 0) {
                    letGo(pointer<void>(value_438));
                    pointer<Node>(value26)->field_438 = 0;
                }
                pointer<Node>(value26)->field_438 = value28;
                hold(pointer<void>(value28));
            }
        }
        exe::Camera_SetFieldOfView(value26, compactTrackItem3->field_8);
        exe::Camera_SetAspectRatio(value26, compactTrackItem3->field_C);
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::camera_and_input::ResourceInstance_BindAnimatorsSkinAndCameraTarge), "auto_camera_and_input", "ResourceInstance_BindAnimatorsSkinAndCameraTargets", GAME_MEMBER(ResourceInstance_BindAnimatorsSkinAndCameraTargets)},
};
const bool installed = install(rows);
}  // namespace
}
