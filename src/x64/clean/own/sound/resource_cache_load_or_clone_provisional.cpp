// by hand: fix_network, 15.12.2026; the judge: proven
#include "resource_cache_load_or_clone_provisional_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::sound_resource_cache_load_or_clone_provisional {
namespace {
// A84740
// to polish: 74 places without a name, block left with break, long
Object_9* SoundResourceCache_LoadOrClone_Provisional(SoundResourceCache* self, String* string, s32 arg2, s32 arg3, s32 arg4) {
    exe::Win32Platform_PumpLoadMessages(g_109CF04);
    struct { String part; u8 rest[80]; } string2_{};
    String& string2 = string2_.part;
    string2.length = 0;
    at<s32>(&string2, 16) = 0;
    at<s32>(&string2, 20) = 0;
    advance(&string2, 16)->assign(*string);
    exe::Path_NormalizeResourceName(advance(&string2, 16), self);
    auto* child_0 = self->field_4.field_0.get();
    auto* object = child_0 + self->field_8;
    auto* object2 = as<Object_7>(&child_0->field_C);
    s32 value{};
    s32 value_1C{};
    s32 stricmp{};
    s32 value_8{};
    for (; child_0 != object; ++child_0) {
        auto* child_02 = object2->field_0.get();
        auto* child_03 = child_02->field_0.get();
        bool leave = false;
        for (; child_03 != child_02; child_03 = child_03->field_0.get()) {
            value_8 = child_03->field_8;
            value = at<s32>(&string2, 16);
            if (value_8 == value) {
                if (value_8 == 0) {
                    stricmp = value != 0 ? -1 : 0;
                }
                else if (value == 0) {
                    stricmp = value + 1;
                }
                else {
                    stricmp = exe::stricmp(child_03->field_C, at<s32>(&string2, 20));
                }
                if (stricmp == 0) {
                    value_1C = object2->field_1C;
                    string2.length = value_1C;
                    if (value_1C == 0) break;
                    leave = true;
                    break;
                }
            }
        }
        if (leave) break;
        object2 = advance(object2, 44);
    }
    bool leave2 = false;
    at<s32>(&string2, 8) = 0;
    at<s32>(&string2, 12) = 0;
    Object_9* result{};
    if (string2.length == 0) {
        auto* result2 = callVirtual<String*>(self, 1, {&string2, advance(&string2, 16), arg2});
        advance(&string2, 8)->assign(*result2);
        string2.destroy();
        bool leave3 = false;
        bool leave4 = false;
        do {
            exe::Path_NormalizeResourceName(advance(&string2, 8), self);
            s32 stricmp2{};
            if (at<s32>(&string2, 8) == 0) {
                stricmp2 = at<s32>(&string2, 16) != 0 ? -1 : 0;
            }
            else {
                if (at<s32>(&string2, 16) == 0) break;
                stricmp2 = exe::stricmp(at<s32>(&string2, 12), at<s32>(&string2, 20));
            }
            if (stricmp2 == 0) {
                leave4 = true;
                break;
            }
        } while (false);
        if (!leave4) {
            auto* child_04 = self->field_4.field_0.get();
            auto* object3 = child_04 + self->field_8;
            if (child_04 != object3) {
                auto* object4 = as<Object_10>(&child_04->field_C);
                bool leave5 = false;
                for (;;) {
                    auto* child_05 = object4->field_0.get();
                    auto* child_052 = (*child_05).get();
                    const s32 value_82 = child_052->field_8;
                    const s32 value2 = at<s32>(&string2, 8);
                    if (value_82 == value2) {
                        s32 stricmp3{};
                        if (value_82 == 0) {
                            stricmp3 = value2 != 0 ? -1 : 0;
                        }
                        else if (value2 == 0) {
                            stricmp3 = value2 + 1;
                        }
                        else {
                            stricmp3 = exe::stricmp(child_052->field_C, at<s32>(&string2, 12));
                        }
                        if (stricmp3 == 0) break;
                    }
                    ++child_04;
                    object4 = advance(object4, 44);
                    if (child_04 == object3) {
                        leave5 = true;
                        break;
                    }
                }
                if (!leave5) {
                    auto* child_C = child_04->field_C.get();
                    auto* allocateCopy = exe::NativeRenderResourceAliasNode_AllocateCopy(child_C, child_C->field_4, advance(&string2, 16));
                    exe::NativeAliasList_GrowCount(&child_04->field_8, 1);
                    child_C->field_4.address = addressOf(allocateCopy);
                    (*allocateCopy->field_4.get()).address = addressOf(allocateCopy);
                    const s32 value_28 = child_04->field_28;
                    string2.length = value_28;
                    if (value_28 != 0) {
                        result = callVirtual<Object_9*>(self, 3, {string2.length});
                        leave3 = true;
                    }
                }
            }
        }
        if (!leave3) {
            if (u8(arg4) == 0) {
                result = nullptr;
            }
            else {
                auto* result3 = callVirtual<Object_9*>(self, 2, {advance(&string2, 8), arg2});
                at<s32>(&string2, 44) = 0;
                at<s32>(&string2, 48) = 0;
                at<s32>(&string2, 56) = addressOf(exe::PooledStringList_AllocateSentinel());
                at<s32>(&string2, 60) = 0;
                at<s32>(&string2, 80) = 0;
                at<s32>(&string2, 76) = 0;
                at<s32>(&string2, 72) = 0;
                at<s32>(&string2, 68) = 0;
                at<s32>(&string2, 64) = 0;
                exe::NativeString_Resize(advance(&string2, 44), at<s32>(&string2, 8), 1);
                if (at<s32>(&string2, 8) != 0) {
                    std::memcpy(pointer<void>(at<s32>(&string2, 48)), pointer<void>(at<s32>(&string2, 12)), u32(at<s32>(&string2, 44)));
                }
                bool leave6 = false;
                do {
                    Object_13* object5 = pointer<Object_13>(at<s32>(&string2, 56));
                    auto* allocateCopy2 = as<Object_14>(exe::NativeRenderResourceAliasNode_AllocateCopy(object5, object5->field_4, advance(&string2, 8)));
                    exe::NativeAliasList_GrowCount(advance(&string2, 52), 1);
                    object5->field_4.address = addressOf(allocateCopy2);
                    (*allocateCopy2->field_4.get()).address = addressOf(allocateCopy2);
                    auto* fileDate = exe::VFS_GetFileDate(g_109CEEC, advance(&string2, 24), advance(&string2, 8));
                    at<s32>(&string2, 64) = fileDate->field_0;
                    at<s32>(&string2, 68) = fileDate->field_4;
                    at<s32>(&string2, 72) = fileDate->field_8;
                    at<s32>(&string2, 76) = fileDate->field_C;
                    at<s32>(&string2, 80) = fileDate->field_10;
                    s32 stricmp4{};
                    if (at<s32>(&string2, 16) == 0) {
                        stricmp4 = at<s32>(&string2, 8) != 0 ? -1 : 0;
                    }
                    else {
                        if (at<s32>(&string2, 8) == 0) break;
                        stricmp4 = exe::stricmp(at<s32>(&string2, 20), at<s32>(&string2, 12));
                    }
                    if (stricmp4 == 0) {
                        leave6 = true;
                        break;
                    }
                } while (false);
                if (!leave6) {
                    Object_13* object6 = pointer<Object_13>(at<s32>(&string2, 56));
                    auto* allocateCopy3 = as<Object_14>(exe::NativeRenderResourceAliasNode_AllocateCopy(object6, object6->field_4, advance(&string2, 16)));
                    exe::NativeAliasList_GrowCount(advance(&string2, 52), 1);
                    object6->field_4.address = addressOf(allocateCopy3);
                    (*allocateCopy3->field_4.get()).address = addressOf(allocateCopy3);
                }
                at<s32>(&string2, 84) = addressOf(result3);
                exe::SoundResourceCacheRecord_Append_Provisional(&self->field_4, advance(&string2, 44));
                if (result3) {
                    const s32 result4 = callVirtual<s32>(result3, 3);
                    self->field_10 += result4;
                }
                if (u8(arg3) == 0 || !result3) {
                    exe::SoundResourceCacheRecord_DestroyStorage_Provisional(advance(&string2, 44));
                    advance(&string2, 8)->destroy();
                    advance(&string2, 16)->destroy();
                    return result3;
                }
                result = callVirtual<Object_9*>(self, 3, {result3});
                exe::SoundResourceCacheRecord_DestroyStorage_Provisional(advance(&string2, 44));
                SizedStoragePool* sizedStoragePool = pointer<SizedStoragePool>(at<s32>(&string2, 12));
                if (!sizedStoragePool) {
                    leave2 = true;
                }
                else {
                    SizedStoragePool* sizedStoragePool2 = pointer<SizedStoragePool>(at<s32>(&string2, 8) + 1);
                    exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(sizedStoragePool2), sizedStoragePool, sizedStoragePool2, 1);
                    leave2 = true;
                }
            }
        }
    }
    else {
        result = callVirtual<Object_9*>(self, 3, {string2.length});
    }
    if (!leave2) advance(&string2, 8)->destroy();
    SizedStoragePool* sizedStoragePool3 = pointer<SizedStoragePool>(at<s32>(&string2, 20));
    const bool yes = !sizedStoragePool3;
    if (!yes) {
        SizedStoragePool* sizedStoragePool4 = pointer<SizedStoragePool>(at<s32>(&string2, 16) + 1);
        exe::SizedStoragePool_ReturnBlock(exe::SizedStoragePool_GetSingleton(sizedStoragePool3), sizedStoragePool3, sizedStoragePool4, 1);
    }
    return result;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::files::BSP_SoundResourceCache_LoadOrClone_Provisional), "sound_resource_cache_load_or_clone_provisional", "SoundResourceCache_LoadOrClone_Provisional", GAME_MEMBER(SoundResourceCache_LoadOrClone_Provisional)},
};
extern "C" const x32::Fn k3a_00A84740 = GAME_MEMBER(SoundResourceCache_LoadOrClone_Provisional); extern "C" void k3_00A84740(x32::Cpu& c) { k3a_00A84740(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
