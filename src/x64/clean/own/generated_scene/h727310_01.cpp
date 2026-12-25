// by hand: fix_scene, 15.12.2026; the judge: weak
#include "own/auto/checked_iterators.h"
#include "h727310_calls.h"

namespace game::h727310 {
namespace {
// 727310
// to polish: 17 places without a name, long
void GeomMeshResourceParser_ParsePayload(GeomMeshResourceParser* self, StructuredNode* nodeHandle) {
    if (exe::StructuredNode_GetControlWord(nodeHandle) < 4u) {
        exe::StructuredNode_SkipAndDetach(nodeHandle);
        return;
    }
    const s32 u32_ = exe::StructuredNode_ReadU32(nodeHandle);
    auto* geomMeshElementVector = &self->field_8;
    exe::GeomMeshElementVector_Reserve(geomMeshElementVector, u32_);
    Object_6 local{};
    Object_7 local3{};
    if (u32_ > 0) {
        local.field_4 = u32_;
        s32 value_4{};
        do {
            exe::StructuredNodeHandle_ReadString(nodeHandle, &local3.field_C.field_4);
            char* p = pointer<char>(at<s32>(&local3, 20));
            if (!p) p = pointer<char>(game::exe::var::data::data_E19BF4);
            s32 fromName = exe::MeshCategory_FromName(p);
            const s32 u32_2 = exe::StructuredNode_ReadU32(nodeHandle);
            if (fromName == 7) fromName = 9;
            local3.field_2C = kTable_GeomMeshElement;
            local3.field_40 = 0;
            local3.field_44 = 0;
            local3.field_48 = 0;
            local3.field_4C = 0;
            local3.field_50 = 0;
            local3.field_30 = fromName;
            local3.field_34 = u32_2;
            local3.geomMeshResourceParser_38.address = addressOf(self);
            local3.field_54 = 0;
            exe::GeomMeshElementVector_PushBack(geomMeshElementVector, &local3.field_2C);
            const s32 value_4C = local3.field_4C;
            local3.field_2C = kTable_GeomMeshElement;
            if (value_4C != 0) exe::free(value_4C);
            const s32 value_50 = local3.field_50;
            if (value_50 != 0) exe::free(value_50);
            const s32 value_40 = local3.field_40;
            if (value_40 != 0) exe::free_BF65AC(value_40);
            as<String>(&local3.field_C.field_4)->destroy();
            value_4 = local.field_4;
            local.field_4 = value_4 - 1;
        } while (value_4 != 1);
    }
    s32 u32_3 = exe::StructuredNode_ReadU32(nodeHandle);
    auto* msvc = &self->field_18;
    exe::function_725B40(msvc, u32_3);
    const u32 corners = u32(std::clamp(u32_3, 0, 32768));                  // memreview: the game reads the corner numbers of a triangle back as signed 16 bits
    s32 leftOut = 0;
    if (u32_3 > 0) {
        for (;;) {
            local3.field_20 = exe::StructuredNode_ReadFloat(nodeHandle);
            local3.field_24 = exe::StructuredNode_ReadFloat(nodeHandle);
            local3.field_28 = exe::StructuredNode_ReadFloat(nodeHandle);
            exe::MSVC_Vector12_PushBack(msvc, &local3.field_20);
            const s32 value = u32_3 - 1;
            if (u32_3 == 1) break;
            u32_3 = value;
        }
    }
    s32 u32_4 = exe::StructuredNode_ReadU32(nodeHandle);
    Object_6 local2{};
    if (u32_4 > 0) {
        for (;;) {
            exe::StructuredNode_ReadU32ToOutParam(nodeHandle, &local2);
            exe::StructuredNode_ReadU32ToOutParam(nodeHandle, &local2);
            const s32 value2 = u32_4 - 1;
            if (u32_4 == 1) break;
            u32_4 = value2;
        }
    }
    const s32 u32_5 = exe::StructuredNode_ReadU32(nodeHandle);
    local.field_4 = u32_5;
    if (u32_ > 0) {
        local2.field_0 = u32_5 / u32_;
        s32 value3 = 0;
        s32 value4 = 0;
        do {
            ::game::checked::checkIndex<44>(geomMeshElementVector, value3);
            exe::STL_VectorU16_Reserve(advance(&geomMeshElementVector->field_4->items_10[0], value4), local2.field_0);
            ++value3;
            value4 += 44;
        } while (value3 < u32_);
    }
    const s32 value_42 = local.field_4;
    exe::function_7262A0(&self->field_28, value_42);
    if (value_42 > 0) {
        s32 value5 = 0;
        do {
            auto* object = &self->field_28;
            local3.field_C.field_4 = 0;
            at<u16>(&local3, 20) = 0;
            exe::function_726670(object, &local3.field_C.field_4);
            auto* child_8 = object->field_8.get();
            ::game::checked::checkIteratorRange(at<u32>(object, 4), addressOf(child_8));
            local3.field_1C.address = addressOf(child_8);
            auto* object2 = advance(child_8, -6);
            ::game::checked::checkIteratorPoint(object, addressOf(object2));
            local3.field_1C.address = addressOf(object2);
            ::game::checked::checkIterator(addressOf(object2) < object->field_8.address);
            exe::StructuredNode_ReadU32ToOutParam(nodeHandle, &local2);
            const s32 value6 = u16(value5);
            const s32 value_0 = local2.field_0;
            local3.field_0 = u16(value6);
            if (exe::StructuredNode_GetControlWord(nodeHandle) >= 7u) exe::StructuredNode_ReadU32Discarded(nodeHandle);
            exe::StructuredNode_ReadU32ToOutParam(exe::StructuredNode_ReadU32ToOutParam(exe::StructuredNode_ReadU32ToOutParam(nodeHandle, &local3.field_4), &local3.field_4.field_4), &local3.field_C);
            Object_6 unused{};
            exe::StructuredNode_ReadU32ToOutParam(nodeHandle, &unused);
            exe::StructuredNode_ReadU32ToOutParam(nodeHandle, &unused);
            exe::StructuredNode_ReadU32ToOutParam(nodeHandle, &unused);
            if (u32(value_0) >= u32(std::max(u32_, 0)) || u32(local3.field_4.field_0) >= corners || u32(local3.field_4.field_4) >= corners || u32(local3.field_C.field_0) >= corners) {
                ++leftOut;                                                // memreview: a part or a corner that the file has not: the triangle belongs to no part, nobody asks for it
                ++value5;
                continue;
            }
            ::game::checked::checkIndex<44>(geomMeshElementVector, value_0);
            auto* child_43 = geomMeshElementVector->field_4.get();
            const s32 value7 = s32(u32(value_0) * 44);
            const s32 value8 = at<s32>(child_43, s32(u32(value7) + 20));
            auto* object3 = as<Object_10>(advance(child_43, s32(u32(value7) + 16)));
            const u32 value9 = value8 != 0 ? u32(s32(object3->field_8.address) - value8 >> 1) : 0u;
            if (value8 != 0 && value9 < u32(object3->field_C - value8 >> 1)) {
                auto* child_82 = object3->field_8.get();
                child_82->field_0 = u16(value6);
                object3->field_8.address = addressOf(&child_82->field_2);
            }
            else {
                auto* child_83 = object3->field_8.get();
                ::game::checked::checkIteratorRange(value8, addressOf(child_83));
                exe::STL_CheckedWordVector_InsertOne(object3, &local3.field_20, object3, child_83, &local3);
            }
            auto* child_1C = local3.field_1C.get();
            child_1C->field_0 = part<u16>(local3.field_4.field_0, 0);
            child_1C->field_2 = part<u16>(local3.field_4.field_4, 0);
            part<u16>(child_1C->field_4, 0) = part<u16>(local3.field_C.field_0, 0);
            ++value5;
        } while (value5 < local.field_4);
    }
    if (leftOut) x32::glog("model file: collision mesh: %d triangles with a part or a corner that the file has not (corners 0 to 32767) are left out", leftOut);
    s32 value10 = 0;
    s32 value_02 = 0;
    Object_13* child_84{};
    Object_10* object5{};
    Object_9* object6{};
    Object_14* object4{};
    s32 value_43{};
    Object_11* object7{};
    Object_8* child_48{};
    Object_13* child_85{};
    u16* p2{};
    s32 value11{};
    Object_10* object8{};
    u32 value12{};
    Object_8* child_49{};
    for (;;) {
        auto* child_410 = geomMeshElementVector->field_4.get();
        local2.field_0 = value_02;
        if (!child_410) break;
        const u32 value13 = s32(geomMeshElementVector->field_8.address - addressOf(child_410)) / 44;
        if (u32(value_02) >= value13) break;
        ::game::checked::checkIndex<44>(geomMeshElementVector, value_02);
        auto* child_412 = geomMeshElementVector->field_4.get();
        if (at<s32>(child_412, value10 + 4) == 13) {
            ++value_02;
            value10 += 44;
        }
        else if ((::game::checked::checkIndex<44>(geomMeshElementVector, value_02), at<s32>(geomMeshElementVector->field_4, value10 + 4) != 14) && value_02 > 0) {
            local.field_4 = 0;
            s32 value14 = 0;
            bool leave = false;
            do {
                ::game::checked::checkIndex<44>(geomMeshElementVector, value_02);
                object6 = as<Object_9>(advance(geomMeshElementVector->field_4.get(), value10));
                ::game::checked::checkIndex<44>(geomMeshElementVector, value14);
                if (object6->field_4 == at<s32>(geomMeshElementVector->field_4, local.field_4 + 4)) {
                    leave = true;
                    break;
                }
                local.field_4 += 44;
                ++value14;
            } while (value14 < value_02);
            if (!leave) {
                ++value_02;
                value10 += 44;
            }
            else {
                local.field_0 = value14;
                local.field_4 = 0;
                s32 value_44 = 0;
                for (;;) {
                    ::game::checked::checkIndex<44>(geomMeshElementVector, value_02);
                    child_48 = geomMeshElementVector->field_4.get();
                    value11 = at<s32>(child_48, value10 + 20);
                    object8 = as<Object_10>(advance(child_48, value10 + 16));
                    if (value11 == 0 || u32(value_44) >= u32(s32(object8->field_8.address) - value11 >> 1)) break;
                    ::game::checked::checkIndex<44>(geomMeshElementVector, value_02);
                    child_49 = geomMeshElementVector->field_4.get();
                    object5 = as<Object_10>(advance(child_49, value10 + 16));
                    ::game::checked::checkIndexShift<1>(object5, value_44);
                    p2 = pointer<u16>(u32(object5->field_4) + u32(local.field_4) * 2);
                    ::game::checked::checkIndex<44>(geomMeshElementVector, local.field_0);
                    object4 = as<Object_14>(advance(geomMeshElementVector->field_4.get(), s32(u32(local.field_0) * 44 + 16)));
                    value_43 = object4->field_4;
                    value12 = value_43 != 0 ? u32(s32(object4->field_8.address) - value_43 >> 1) : 0u;
                    if (value_43 != 0 && value12 < u32(object4->field_C - value_43 >> 1)) {
                        child_85 = object4->field_8.get();
                        value_02 = local2.field_0;
                        child_85->field_0 = *p2;
                        ++local.field_4;
                        value_44 = local.field_4;
                        object4->field_8.address = addressOf(&child_85->field_2);
                    }
                    else {
                        child_84 = object4->field_8.get();
                        ::game::checked::checkIteratorRange(value_43, addressOf(child_84));
                        exe::STL_CheckedWordVector_InsertOne(object4, &local3.field_20, object4, child_84, p2);
                        ++local.field_4;
                        value_44 = local.field_4;
                        value_02 = local2.field_0;
                    }
                }
                auto* child_86 = geomMeshElementVector->field_8.get();
                ::game::checked::checkIteratorRange(geomMeshElementVector->field_4.address, addressOf(child_86));
                local3.field_1C.address = addressOf(child_86);
                auto* object9 = advance(child_86, -44);
                ::game::checked::checkIteratorPoint(geomMeshElementVector, addressOf(object9));
                ::game::checked::checkIterator(addressOf(object9) < geomMeshElementVector->field_8.address);
                ::game::checked::checkIndex<44>(geomMeshElementVector, value_02);
                auto* object10 = as<Object_9>(advance(geomMeshElementVector->field_4.get(), value10));
                object10->field_4 = object9->field_4;
                object10->field_8 = object9->field_8;
                object10->field_C = object9->field_C;
                exe::STL_Vector_Assign_Words(&object10->field_10, &object9->field_10);
                object10->field_20 = object9->field_20;
                object10->field_24 = object9->field_24;
                object10->field_28 = object9->field_28;
                auto* child_414 = geomMeshElementVector->field_4.get();
                if (child_414) {
                    auto* child_87 = geomMeshElementVector->field_8.get();
                    const s32 value15 = s32(addressOf(child_87) - addressOf(child_414)) / 44;
                    if (value15 != 0) {
                        for (object7 = advance(child_87, -44); object7 != child_87; object7 = advance(object7, 44)) callVirtual(object7, 0, {0});
                        geomMeshElementVector->field_8.address = addressOf(advance(geomMeshElementVector->field_8.get(), -44));
                    }
                }
                --value_02;
                value10 -= 44;
                ++value_02;
                value10 += 44;
            }
        }
        else {
            ++value_02;
            value10 += 44;
        }
    }
    exe::GeomMesh_BuildBoundsAndTrees(self);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::scene::GeomMeshResourceParser_ParsePayload), "auto_scene", "GeomMeshResourceParser_ParsePayload", GAME_MEMBER(GeomMeshResourceParser_ParsePayload)},
};
const bool installed = install(rows);
}  // namespace
}
