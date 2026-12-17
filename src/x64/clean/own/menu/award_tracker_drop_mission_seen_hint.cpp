// by hand: fix_menu, 15.12.2026; the judge: proven
#include "award_tracker_drop_mission_seen_hint_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::menu_award_tracker_drop_mission_seen_hint {
namespace {
// 68EE00
// to polish: 6 places without a name, block left with break
void AwardTracker_DropMissionSeenHint(AwardTracker* self, Object_3* name) {
    struct { Length_error_std part; u8 rest[4]; } length_error_std_{};
    Length_error_std& length_error_std = length_error_std_.part;
    length_error_std.field_4.address = addressOf(exe::PooledStringList_AllocateSentinel());
    length_error_std.field_8 = 0;
    auto* length_error_std2 = &self->field_48;
    auto* child_0 = length_error_std2->field_4->field_0.get();
    struct { String part; u8 rest[8]; } string2_{};
    String& string2 = string2_.part;
    at<s32>(&string2, 12) = addressOf(child_0);
    String string{};
    String* string3{};
    s32 stricmp{};
    u32 value{};
    char* characters{};
    for (;;) {
        auto* child_4 = length_error_std2->field_4.get();
        if (child_0 == child_4) break;
        do {
            string3 = &child_0->field_8;
            string2.length = 0;
            string2.characters.address = 0;
            if (&string2 == string3) {
                characters = nullptr;
            }
            else {
                exe::NativeString_Resize(&string2, string3->length, 1);
                characters = string2.characters.get();
                if (string3->length != 0) std::memcpy(characters, string3->characters.get(), u32(string2.length));
                if (string2.length != 0) {
                    if (name->field_0 != 0) {
                        stricmp = exe::stricmp(characters, name->field_4);
                        break;
                    }
                    stricmp = 1;
                    break;
                }
            }
            stricmp = name->field_0 != 0 ? -1 : 0;
        } while (false);
        value = (value & ~(0xFFu << 24)) | (stricmp != 0) << 24;
        if (characters) {
            const s32 value2 = string2.length + 1;
            exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(0), characters, value2, 1);
        }
        if (value >> 24 != 0u) {
            string.length = 0;
            string.characters.address = 0;
            char* characters2{};
            if (&string == string3) {
                characters2 = nullptr;
            }
            else {
                exe::NativeString_Resize(&string, string3->length, 1);
                characters2 = string.characters.get();
                if (string3->length != 0) std::memcpy(characters2, string3->characters.get(), u32(string.length));
            }
            auto* child_42 = length_error_std.field_4.get();
            auto* allocateCopy = exe::NativeRenderResourceAliasNode_AllocateCopy(child_42, child_42->field_4, &string);
            exe::NativeAliasList_GrowCount(&length_error_std, 1);
            child_42->field_4.address = addressOf(allocateCopy);
            (*allocateCopy->field_4.get()).address = addressOf(allocateCopy);
            if (characters2) {
                const s32 value3 = string.length + 1;
                exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(0), characters2, value3, 1);
            }
        }
        Object_5* object = pointer<Object_5>(at<s32>(&string2, 12));
        child_0 = object->field_0.get();
        at<s32>(&string2, 12) = addressOf(child_0);
    }
    if (length_error_std2 != &length_error_std) {
        auto* child_43 = length_error_std.field_4.get();
        at<s32>(&string2, 12) = child_43->field_0.address;
        exe::PooledStringList_ClearStorage(length_error_std2);
        exe::RenderAliasList_InsertRange(length_error_std2, length_error_std2, length_error_std2->field_4->field_0, &length_error_std, at<s32>(&string2, 12), &length_error_std, child_43, length_error_std2);
    }
    exe::PooledStringList_ClearStorage(&length_error_std);
    exe::free(length_error_std.field_4);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_AwardTracker_DropMissionSeenHint), "menu_award_tracker_drop_mission_seen_hint", "AwardTracker_DropMissionSeenHint", GAME_MEMBER(AwardTracker_DropMissionSeenHint)},
};
extern "C" const x32::Fn k3a_0068EE00 = GAME_MEMBER(AwardTracker_DropMissionSeenHint); extern "C" void k3_0068EE00(x32::Cpu& c) { k3a_0068EE00(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
