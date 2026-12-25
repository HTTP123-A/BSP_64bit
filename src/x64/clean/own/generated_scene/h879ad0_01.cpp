// by hand: fix_scene, 15.12.2026; the judge: weak
#include "own/auto/checked_iterators.h"
#include "h879ad0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h879ad0 {
namespace {
// 879AD0
// to polish: block left with break, long
void DamageableClass_BindModelPoints(DamageableClass* self) {
    void* child_0 = &self->field_60;
    auto* child_02 = self->field_64->field_0.get();
    Object_3 local{};
    local.field_4.address = addressOf(child_02);
    local.field_0.address = addressOf(child_0);
    Matrix matrix{};
    CharacterString characterString{};
    for (;;) {
        auto* child_64 = self->field_64.get();
        void* p = &self->field_60;
        ::game::checked::checkIteratorOwner(addressOf(child_0), addressOf(p));
        if (child_02 == child_64) break;
        ::game::checked::checkIteratorNode(addressOf(child_0), addressOf(child_02));
        const s32 value_C = child_02->field_C;
        characterString.field_18 = 15u;
        characterString.field_14 = 0;
        characterString.field_4 = 0;
        exe::CharacterString_AssignCounted(&characterString, kText_emberke, 7);
        auto* namedPointGroup = exe::GameResource_LookupNamedPointGroup(self->gameResource_50, &characterString, value_C);
        if (characterString.field_18 >= 16u) exe::free(at<s32>(&characterString, 4));
        characterString.field_18 = 15u;
        characterString.field_14 = 0;
        characterString.field_4 = 0;
        matrix.row = 1.0f;
        matrix.field_4 = 0.0f;
        matrix.field_8 = 0.0f;
        matrix.w0 = 0.0f;
        matrix.up = 0.0f;
        matrix.field_14 = 1.0f;
        matrix.field_18 = 0.0f;
        matrix.w1 = 0.0f;
        matrix.forward = 0.0f;
        matrix.field_24 = 0.0f;
        matrix.field_28 = 1.0f;
        matrix.w2 = 0.0f;
        matrix.place = 0.0f;
        matrix.field_34 = 0.0f;
        matrix.field_38 = 0.0f;
        matrix.one = 1.0f;
        if (!namedPointGroup || !namedPointGroup->field_48 || at<u32>(namedPointGroup, 0x4C) - namedPointGroup->field_48.address < 36u) {   // memreview: the figure has its 3 points in the model or stands at the middle of it
            x32::glog("model points: \"emberke\" %d is missing or has fewer than 3 points, its figure stands at the middle", value_C);
            std::memcpy(&child_02->field_10, &matrix, 64);
            exe::STL_DamageableFrameTree_Advance(&local);
            child_02 = local.field_4.get();
            child_0 = local.field_0.get();
            continue;
        }
        ::game::checked::checkIndex<12>(advance(namedPointGroup, 0x44), 0);
        auto* child_482 = namedPointGroup->field_48.get();
        const float x_4 = child_482->field_4;
        const float x_8 = child_482->field_8;
        matrix.place = child_482->field_0;
        matrix.field_34 = x_4;
        matrix.field_38 = x_8;
        ::game::checked::checkIndex<12>(advance(namedPointGroup, 0x44), 0);
        auto* child_484 = namedPointGroup->field_48.get();
        characterString.field_58 = child_484->field_0;
        characterString.field_5C = child_484->field_4;
        characterString.field_60 = child_484->field_8;
        ::game::checked::checkIndex<12>(advance(namedPointGroup, 0x44), 2);
        auto* child_485 = namedPointGroup->field_48.get();
        auto* p2 = &child_485->field_18;
        local.field_8 = child_485->field_18.x;
        local.field_C = bitsOf(p2->y);
        local.field_10 = p2->z;
        characterString.field_34 = local.field_8 - characterString.field_58;
        characterString.field_38 = floatOf(local.field_C) - characterString.field_5C;
        characterString.field_3C = local.field_10 - characterString.field_60;
        matrix.forward = characterString.field_34;
        matrix.field_24 = characterString.field_38;
        matrix.field_28 = characterString.field_3C;
        ::game::checked::checkIndex<12>(advance(namedPointGroup, 0x44), 0);
        auto* child_487 = namedPointGroup->field_48.get();
        characterString.field_64 = child_487->field_0;
        characterString.field_68 = child_487->field_4;
        characterString.field_6C = child_487->field_8;
        ::game::checked::checkIndex<12>(advance(namedPointGroup, 0x44), 1);
        auto* child_488 = namedPointGroup->field_48.get();
        auto* p3 = &child_488->field_C;
        characterString.field_4C = child_488->field_C.x;
        characterString.field_50 = p3->y;
        characterString.field_54 = p3->z;
        characterString.field_70 = characterString.field_4C - characterString.field_64;
        characterString.field_74 = characterString.field_50 - characterString.field_68;
        characterString.field_78 = characterString.field_54 - characterString.field_6C;
        ::game::checked::checkIndex<12>(advance(namedPointGroup, 0x44), 0);
        auto* child_4810 = namedPointGroup->field_48.get();
        characterString.field_40 = child_4810->field_0;
        characterString.field_44 = child_4810->field_4;
        characterString.field_48 = child_4810->field_8;
        ::game::checked::checkIndex<12>(advance(namedPointGroup, 0x44), 2);
        auto* child_4811 = namedPointGroup->field_48.get();
        auto* p4 = &child_4811->field_18;
        characterString.field_1C = child_4811->field_18.x;
        characterString.field_20 = p4->y;
        characterString.field_24 = p4->z;
        characterString.field_28 = characterString.field_1C - characterString.field_40;
        characterString.field_2C = characterString.field_20 - characterString.field_44;
        characterString.field_30 = characterString.field_24 - characterString.field_48;
        const float x_2C = characterString.field_2C;
        const float x_78 = characterString.field_78;
        const float x_30 = characterString.field_30;
        const float x_74 = characterString.field_74;
        local.field_14 = x_2C * x_78 - x_30 * x_74;
        const float x_70 = characterString.field_70;
        matrix.up = local.field_14;
        const float x_28 = characterString.field_28;
        local.field_18 = x_30 * x_70 - x_78 * x_28;
        local.field_1C = x_74 * x_28 - x_2C * x_70;
        matrix.field_14 = local.field_18;
        matrix.field_18 = local.field_1C;
        exe::Matrix_OrthonormalizeBasisRows(&matrix);
        ::game::checked::checkIterator(addressOf(child_02) != at<u32>(local.field_0.address, 4));
        child_02->field_10 = matrix.row;
        child_02->field_14 = matrix.field_4;
        child_02->field_18 = matrix.field_8;
        child_02->field_1C = matrix.w0;
        child_02->field_20 = matrix.up;
        child_02->field_24 = matrix.field_14;
        child_02->field_28 = matrix.field_18;
        child_02->field_2C = matrix.w1;
        child_02->field_30 = matrix.forward;
        child_02->field_34 = matrix.field_24;
        child_02->field_38 = matrix.field_28;
        child_02->field_3C = matrix.w2;
        child_02->field_40 = matrix.place;
        child_02->field_44 = matrix.field_34;
        child_02->field_48 = matrix.field_38;
        child_02->field_4C = matrix.one;
        exe::STL_DamageableFrameTree_Advance(&local);
        child_02 = local.field_4.get();
        child_0 = local.field_0.get();
    }
    auto* gameResource_50 = self->gameResource_50.get();
    const s32 value_68 = gameResource_50->field_68;
    ::game::checked::checkIteratorRange(value_68, gameResource_50->field_6C);
    local.field_C = value_68;
    bool leave{};
    bool leave2{};
    s32 value{};
    s32* p5{};
    for (;;) {
        auto* gameResource_502 = self->gameResource_50.get();
        const s32 value_6C = gameResource_502->field_6C;
        ::game::checked::checkIteratorRange(gameResource_502->field_68, value_6C);
        ::game::checked::checkIterator(addressOf(gameResource_50) == addressOf(gameResource_502));
        const s32 value_C2 = local.field_C;
        if (value_C2 == value_6C) break;
        ::game::checked::checkIterator(u32(value_C2) < u32(gameResource_50->field_6C));
        PointGroup* pointGroup = pointer<PointGroup>(at<s32>(pointer<u8>(local.field_C), 0));
        exe::PointGroup_CopyCategoryString(pointGroup, &characterString);
        if (characterString.field_18 >= 16u) exe::free(at<s32>(&characterString, 4));
        const u32 value_1C = pointGroup->field_1C;
        const u32 value2 = value_1C < 9u ? value_1C : 9u;
        auto* object = pointGroup->field_20 < 16u ? &pointGroup->field_C : pointGroup->field_C.field_0.get();
        const u32 compare = exe::STL_UnsignedByteSequence_Compare(object, kText_explosion, value2);
        if (compare == 0u && value_1C >= 9u && ((compare & 0xFFFFFF00u) | (value_1C != 9u)) == 0u) {
            auto* copyCategoryString = exe::PointGroup_CopyCategoryString(pointGroup, &characterString);
            auto* cString = copyCategoryString->field_18 < 16u ? &copyCategoryString->field_4 : copyCategoryString->field_4.cString_0.get();
            do {
                leave = false;
                if (g_E08138 == 0) {
                    value = -1;
                }
                else {
                    p5 = pointer<s32>(game::exe::var::data::meshCategoryWords);
                    value = 0;
                    leave2 = false;
                    do {
                        if (exe::CString_CompareInsensitive(cString, *p5) == 0) {
                            leave2 = true;
                            break;
                        }
                        ++value;
                        p5 = pointer<s32>(value * 4 + game::exe::var::data::meshCategoryWords);
                    } while (table_E08138[value] != 0);
                    if (leave2) {
                        if (characterString.field_18 >= 16u) break;
                        leave = true;
                        break;
                    }
                    value = -1;
                }
                if (characterString.field_18 < 16u) leave = true;
            } while (false);
            if (!leave) exe::free(at<s32>(&characterString, 4));
            auto* firstEffectRow = exe::DamageableClass_FindFirstEffectRow(self, value, pointGroup->field_24);
            if (firstEffectRow) {
                ::game::checked::checkIndex<12>(advance(pointGroup, 0x44), 0);
                auto* child_4813 = pointGroup->field_48.get();
                const float y = child_4813->y;
                const float z = child_4813->z;
                firstEffectRow->field_C = child_4813->x;
                firstEffectRow->field_10 = y;
                firstEffectRow->field_14 = z;
            }
        }
        ::game::checked::checkIterator(u32(local.field_C) < u32(gameResource_50->field_6C));
        local.field_C += 4;
    }
    s32 value3 = 1;
    CharacterString characterString2{};
    for (;;) {
        characterString2.field_18 = 15u;
        characterString2.field_14 = 0;
        characterString2.field_4 = 0;
        exe::CharacterString_AssignCounted(&characterString2, kText_fakeexplosion, 13);
        auto* namedPointGroup2 = exe::GameResource_LookupNamedPointGroup(self->gameResource_50, &characterString2, value3);
        if (characterString2.field_18 >= 16u) exe::free(at<s32>(&characterString2, 4));
        characterString2.field_18 = 15u;
        characterString2.field_14 = 0;
        characterString2.field_4 = 0;
        if (!namedPointGroup2) break;
        ::game::checked::checkIndex<12>(advance(namedPointGroup2, 0x44), 0);
        auto* child_4815 = namedPointGroup2->field_48.get();
        const s32 buf54 = self->buf54;
        const s32 value_4 = self->str3cData.field_4;
        local.field_14 = child_4815->field_0;
        local.field_18 = child_4815->field_4;
        auto* pointsArray = &self->str3cData;
        local.field_1C = child_4815->field_8;
        if (value_4 == buf54) {
            s32 value4 = buf54 * 2;
            if (value4 <= 1) value4 = 1;
            exe::PointsArray_ReserveCapacity(pointsArray, value4);
        }
        Vec3* p6 = pointer<Vec3>(pointsArray->field_0 + pointsArray->field_4 * 12);
        if (p6) {
            p6->x = local.field_14;
            p6->y = local.field_18;
            p6->z = local.field_1C;
        }
        ++pointsArray->field_4;
        ++value3;
    }
    u32 value5 = 0u;
    s32 value6 = 0;
    for (;;) {
        const s32 pointsCapacitySign = self->pointsCapacitySign;
        if (pointsCapacitySign == 0) break;
        const u32 value7 = (self->pointsBuf - pointsCapacitySign) / 48;
        if (value5 >= value7) break;
        ::game::checked::checkIndex<48>(advance(self, 0x18), value5);
        Object_15* object2 = pointer<Object_15>(u32(self->pointsCapacitySign) + u32(value6));
        ::game::checked::checkIndex<48>(advance(self, 0x18), value5);
        Vec3* p7 = pointer<Vec3>(u32(self->pointsCapacitySign) + u32(value6) + 24);
        p7->x = object2->field_C;
        ++value5;
        value6 += 48;
        p7->y = object2->field_10;
        p7->z = object2->field_14;
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::models::BSP_DamageableClass_BindModelPoints_00879ad0), "auto_scene", "DamageableClass_BindModelPoints", GAME_MEMBER(DamageableClass_BindModelPoints)},
};
extern "C" const x32::Fn k3a_00879AD0 = GAME_MEMBER(DamageableClass_BindModelPoints); extern "C" void k3_00879AD0(x32::Cpu& c) { k3a_00879AD0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
