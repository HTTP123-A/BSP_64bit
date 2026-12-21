// xcontainers605320_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xcontainers605320_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xlayout605320 {
namespace {
// 60F0F0
s32 STL_HudScoreRowVector_CopyForward(s32 i, s32 arg2, s32 arg3) {
    const s32 value = (arg2 - i) / 36;
    const s32 value2 = arg3 + value * 36;
    const s32 value3 = arg3 - i;
    for (; i != arg2; i += 36) exe::HudScoreRow_Assign(value3 + i, i);
    return value2;
}

// 60F170
s32 STL_HudScoreRowVector_CopyBackward(s32 arg1, s32 arg2, s32 arg3) {
    const s32 value = (arg2 - arg1) / 36;
    const s32 value2 = arg3 - value * 36;
    if (arg1 != arg2) {
        const s32 value3 = arg3 - arg2;
        do {
            arg2 -= 36;
            exe::HudScoreRow_Assign(arg2 + value3, arg2);
        } while (arg2 != arg1);
    }
    return value2;
}

// 60F500
void STL_HudScoreRowVector_FillAssign(HudScoreRow* hudScoreRow, HudScoreRow* hudScoreRow2, s32 arg3) {
    for (; hudScoreRow != hudScoreRow2; hudScoreRow += 9) exe::HudScoreRow_Assign(hudScoreRow, arg3);
}

// 60F8C0
s32 STL_HudScoreRowVector_UninitializedFillThunk(u32 value, s32 arg1, s32 arg2, s32 arg3) {
    exe::STL_HudScoreRowVector_UninitializedFill(arg1, arg2, arg3, value, arg3, value & 0xFFFFFF00u);
    return arg1 + arg2 * 36;
}

// 60F900
void STL_HudScoreRowVector_DestroyRange(HudScoreRow* hudScoreRow, HudScoreRow* hudScoreRow2) {
    for (; hudScoreRow != hudScoreRow2; hudScoreRow += 9) exe::HudScoreRow_Destroy(hudScoreRow);
}

// 60F960
Object_14* STL_HudScoreRowVector_Erase(Object_13* self, Object_14* object, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    if (arg3 != arg5) {
        auto* copyForward = exe::STL_HudScoreRowVector_CopyForward(arg5, self->hudScoreRow_8, arg3);
        auto* hudScoreRow_8 = self->hudScoreRow_8.get();
        for (auto* hudScoreRow = copyForward; hudScoreRow != hudScoreRow_8; hudScoreRow += 9) exe::HudScoreRow_Destroy(hudScoreRow);
        self->hudScoreRow_8.address = addressOf(copyForward);
    }
    object->field_0 = arg2;
    object->field_4 = arg3;
    return object;
}

// 614FF0
// to polish: 3 places without a name
Object_15* STL_Tree_NodeConstruct(Object_15* self, s32 arg1, s32 arg2, s32 arg3, String* string, s32 arg5) {
    auto* string2 = as<String>(advance(self, 12));
    self->field_0 = arg1;
    self->field_4 = arg2;
    self->field_8 = arg3;
    string2->length = 0;
    string2->characters.address = 0;
    string2->assign(*string);
    at<s32>(string2, 8) = at<s32>(string, 8);
    self->field_18 = u8(arg5);
    self->field_19 = 0;
    return self;
}

// 615950
s32 STL_Tree_BuyNode(s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    const s32 allocate2 = addressOf(allocate(28u));
    if (allocate2 != 0) exe::STL_Tree_NodeConstruct(allocate2, arg1, arg2, arg3, arg4, arg5);
    return allocate2;
}

// 6170F0
void* STL_Map_Subscript(Object_17* self, s32* key) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_15 == 0) {
        const s32 key2 = *key;
        do {
            if (child_42->field_C >= key2) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_15 == 0);
    }
    struct { Object_18 part; u8 rest[4]; } local_{};
    Object_18& local = local_.part;
    if (child_4 == self->field_4.get() || *key < child_4->field_C) {
        local.field_0 = *key;
        local.field_4 = 0;
        auto* result = exe::function_616440(self, &local.field_8, self, child_4, &local);
        self = result->field_0.get();
        child_4 = result->field_4.get();
    }
    return &child_4->field_10;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::hud::STL_HudScoreRowVector_CopyForward), "lanec_shared_containers", "STL_HudScoreRowVector_CopyForward", GAME_CDECL(STL_HudScoreRowVector_CopyForward)},
    {EXE_ROW(fn::network::STL_HudScoreRowVector_CopyBackward), "lanec_shared_containers", "STL_HudScoreRowVector_CopyBackward", GAME_CDECL(STL_HudScoreRowVector_CopyBackward)},
    {EXE_ROW(fn::network::STL_HudScoreRowVector_FillAssign), "lanec_shared_containers", "STL_HudScoreRowVector_FillAssign", GAME_CDECL(STL_HudScoreRowVector_FillAssign)},
    {EXE_ROW(fn::network::STL_HudScoreRowVector_UninitializedFillThunk), "lanec_shared_containers", "STL_HudScoreRowVector_UninitializedFillThunk", GAME_MEMBER(STL_HudScoreRowVector_UninitializedFillThunk)},
    {EXE_ROW(fn::network::STL_HudScoreRowVector_DestroyRange), "lanec_shared_containers", "STL_HudScoreRowVector_DestroyRange", GAME_STDCALL(STL_HudScoreRowVector_DestroyRange)},
    {EXE_ROW(fn::hud::STL_HudScoreRowVector_Erase), "lanec_shared_containers", "STL_HudScoreRowVector_Erase", GAME_MEMBER(STL_HudScoreRowVector_Erase)},
    {EXE_ROW(fn::other::STL_Tree_NodeConstruct_00614FF0), "lanec_shared_containers", "STL_Tree_NodeConstruct", GAME_MEMBER(STL_Tree_NodeConstruct)},
    {EXE_ROW(fn::network::STL_Tree_BuyNode_615950), "lanec_shared_containers", "STL_Tree_BuyNode", GAME_STDCALL(STL_Tree_BuyNode)},
    {EXE_ROW(fn::script::STL_Map_Subscript_006170F0), "lanec_shared_containers", "STL_Map_Subscript", GAME_MEMBER(STL_Map_Subscript)},
};
extern "C" const x32::Fn k3a_00614FF0 = GAME_MEMBER(STL_Tree_NodeConstruct); extern "C" void k3_00614FF0(x32::Cpu& c) { k3a_00614FF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0060F0F0 = GAME_CDECL(STL_HudScoreRowVector_CopyForward); extern "C" void k3_0060F0F0(x32::Cpu& c) { k3a_0060F0F0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_006170F0 = GAME_MEMBER(STL_Map_Subscript); extern "C" void k3_006170F0(x32::Cpu& c) { k3a_006170F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
