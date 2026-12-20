// hot_pose.cpp - the world pose of the game's entities and of their spatial nodes: the matrix and pose functions a frame calls about a hundred
// thousand times (Linux server profile 16.12: a fifth of the frame's translated time). Each is the exe's function as readable C++; the matrix
// arithmetic is the one of hot_math.cpp (SSE in float: the exe's x87 at 24 bits rounds the same way), the bounds follow the x87 precision of the
// calling thread; checked against the exe in the oracle (linux/native/rows_check.sh, TOL=1e-5; denormals may differ by one unit).
#include "shared/owners.h"
#include "hot_node.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "exe/addresses.h"
#include <cstring>

namespace {
using namespace hot;

// ---- entities (units, guns, parts): a local pose under a parent entity, and their world pose made from it on demand
struct Entity {
    u8 unknown00[0x3C];
    Ref<Entity> parent;
    u32 unknown40;
    Ref<Entity> nextSibling, firstChild;                                  // the parts hanging under this one
    u8 unknown4C[0x28];
    Matrix local;                                                         // under the parent
    u8 unknownB4[0x14];
    u8 worldIsFresh, unknownC9[3];
    Matrix world;
    u8 unknown10C_isInverseFresh;                                         // the inverse below, made by the spatial nodes
    u8 unknown10D[3];
    Matrix inverseWorld;
};
AT(Entity, parent, 0x3C); AT(Entity, nextSibling, 0x44); AT(Entity, firstChild, 0x48); AT(Entity, local, 0x74); AT(Entity, worldIsFresh, 0xC8);
AT(Entity, world, 0xCC); AT(Entity, unknown10C_isInverseFresh, 0x10C); AT(Entity, inverseWorld, 0x110);

// 0x414DB0: world = local * parent's world (the parent first made fresh), or the local pose itself at the root
void refreshWorld(Entity& entity, u16 controlWord) {
    if (entity.worldIsFresh) return;
    if (entity.parent) {
        refreshWorld(*entity.parent.get(), controlWord);
        entity.world = multipliedLikeExe(entity.local, entity.parent->world, controlWord);
    } else {
        store(entity.world, load(entity.local));
    }
    entity.worldIsFresh = 1;
    entity.unknown10C_isInverseFresh = 0;
}
// 0x42ED50: the world pose of the entity and of all its parts is out of date
void forgetWorld(Entity& entity) {
    entity.worldIsFresh = 0;
    entity.unknown10C_isInverseFresh = 0;
    for (Entity* part = entity.firstChild.get(); part; part = part->nextSibling.get()) forgetWorld(*part);
}

// ---- scene nodes (hot_node.h): 0xB6DA30, the children whose world matrix was made are out of date again, with their bounds
void forgetChildrenWorld(Node& node) {
    for (Node* child = node.firstChild.get(); child; child = child->next.get()) {
        if (!(child->flags & kWorldReady)) continue;                     // nothing under a stale child is fresh either
        child->boundsState &= ~0x30u;
        child->flags &= ~(kWorldReady | kInverseReady);
        if (child->firstChild) forgetChildrenWorld(*child);
    }
}

// ---- spatial nodes: an entity's box in the world grid (the game's spatial index)
struct SpatialNode {
    u8 unknown00[0x3C];
    u32 cellKey;                                                          // cells of the corners, a byte each: max.y max.x min.y min.x
    u32 inGrid;
    u8 unknown44[8];
    Ref<Entity> owner;
    Matrix pose, inversePose;                                             // copies of the owner's world and inverse world
    u8 unknownD0[0x2C];
    Ref<Ref<SpatialNode>> children;                                       // a vector of nodes
    u32 childCount;
    u8 unknown104[0x20];
    Vec3 centre, halfSize;                                                // a box in the owner's frame
    Vec3 low, high;                                                       // the box around it in the world
    u32 frameOfBounds;
};
AT(SpatialNode, cellKey, 0x3C); AT(SpatialNode, inGrid, 0x40); AT(SpatialNode, owner, 0x4C); AT(SpatialNode, pose, 0x50); AT(SpatialNode, inversePose, 0x90);
AT(SpatialNode, children, 0xFC); AT(SpatialNode, childCount, 0x100); AT(SpatialNode, centre, 0x124); AT(SpatialNode, halfSize, 0x130); AT(SpatialNode, low, 0x13C);
AT(SpatialNode, high, 0x148); AT(SpatialNode, frameOfBounds, 0x154);
namespace exe = ::game::exe;
struct GameView { u8 unknown000[0x648]; u32 frameNumber; };
AT(GameView, frameNumber, 0x648);

// 0x98A750: the world box of the node, once a frame: the turned box's half sizes along the world axes, around the turned centre.
// Precision as the exe's x87: T = float on the game thread (24 bits: every operation rounds to float), double on the workers (53 bits:
// a value is rounded to float only where the exe stores it: the half sizes after each row, the centre, the corners)
template <class T> void boxAround(SpatialNode& node) {
    const Matrix& m = node.pose;
    const float extent[3] = {node.halfSize.x, node.halfSize.y, node.halfSize.z};
    float half[3] = {0.0f, 0.0f, 0.0f};
    for (int row = 0; row < 3; ++row)                                     // 0x722C20: half += |row| * extent of that row
        for (int k = 0; k < 3; ++k) half[k] = static_cast<float>(static_cast<T>(half[k]) + static_cast<T>(static_cast<T>(std::fabs(m.row[row][k])) * static_cast<T>(extent[row])));
    float centre[3];                                                      // 0x4142E0: the centre through the pose
    const float p[3] = {node.centre.x, node.centre.y, node.centre.z};
    for (int k = 0; k < 3; ++k) {
        T sum = static_cast<T>(static_cast<T>(p[1]) * m.row[1][k]) + static_cast<T>(static_cast<T>(p[0]) * m.row[0][k]);
        sum = static_cast<T>(sum + static_cast<T>(static_cast<T>(p[2]) * m.row[2][k]));
        centre[k] = static_cast<float>(static_cast<T>(sum + static_cast<T>(m.row[3][k])));
    }
    float* low = &node.low.x; float* high = &node.high.x;
    for (int k = 0; k < 3; ++k) {
        low[k] = static_cast<float>(static_cast<T>(centre[k]) - static_cast<T>(half[k]));
        high[k] = static_cast<float>(static_cast<T>(centre[k]) + static_cast<T>(half[k]));
    }
}
void refreshBounds(SpatialNode& node, u16 controlWord) {
    const u32 frame = x32::gp<GameView>(owners::game<u32>())->frameNumber;
    if (node.frameOfBounds == frame) return;
    node.frameOfBounds = frame;
    if ((controlWord & 0x300) == 0) boxAround<float>(node);              // precision bits 00: 24 bits
    else boxAround<double>(node);
}

// the grid: the exe's own functions (cell of a point, the grid, take out, put in)
constexpr u32 kNoReturnAddress = 49374;                                   // a return address no code has (the callee returns into the host)
struct Cell { s32 x, y; };
Cell cellOf(Cpu& c, const Vec3& point) {                                  // fastcall (out, point)
    const u32 stack = c.esp;
    c.esp = (c.esp - sizeof(Cell)) & ~3u;
    const u32 out = c.esp;
    c.esp -= 4; x32::m32(c.esp) = kNoReturnAddress;
    c.ecx = out; c.edx = addressOf(&point);
    x32::call(c, exe::fn::other::BSP_SpatialIndex_CellOfPoint);
    const Cell cell = *x32::gp<Cell>(out);
    c.esp = stack;
    return cell;
}
// 0x98BC70: the node takes its owner's world pose and inverse, its world box, its cell in the grid; then its children
void refreshNode(Cpu& c, SpatialNode& node) {
    Entity& owner = *node.owner.get();
    if (!owner.worldIsFresh) refreshWorld(owner, c.cw);
    store(node.pose, load(owner.world));
    if (!owner.unknown10C_isInverseFresh) {
        refreshWorld(owner, c.cw);
        owner.unknown10C_isInverseFresh = 1;
        store(owner.inverseWorld, invertedAffine(load(owner.world)));
    }
    store(node.inversePose, load(owner.inverseWorld));
    refreshBounds(node, c.cw);
    if (node.inGrid) {
        const Cell low = cellOf(c, node.low), high = cellOf(c, node.high);
        u32 cellKey = static_cast<u32>(high.y);                            // the exe's sum: ((high.y * 256 + high.x) * 256 + low.y) * 256 + low.x
        cellKey = (cellKey << 8) + static_cast<u32>(high.x);
        cellKey = (cellKey << 8) + static_cast<u32>(low.y);
        cellKey = (cellKey << 8) + static_cast<u32>(low.x);
        if (cellKey != node.cellKey) {
            const u32 node32 = addressOf(&node);
            u32 grid = callGame(c, exe::fn::hit::space, {});
            c.edx = node32; callGame(c, exe::fn::other::BSP_SpatialIndex_UnregisterNodeCells, {}, grid);               // fastcall (grid, node)
            Cell corners[2] = {low, high};                                 // stdcall words: &low, &high
            const u32 stack = c.esp;
            c.esp = (c.esp - sizeof corners) & ~3u;
            std::memcpy(x32::gp(c.esp), corners, sizeof corners);
            const u32 at = c.esp;
            grid = callGame(c, exe::fn::hit::space, {});
            c.edx = node32; callGame(c, exe::fn::other::BSP_SpatialIndex_RegisterNodeCells, {at, at + 8}, grid);        // fastcall (grid, node, &low, &high), ret 8
            c.esp = stack;
        }
    }
    for (u32 i = 0; i < node.childCount; ++i) refreshNode(c, *node.children[i].get());
}

// ---- 0xC43EA0: a body's pose between its last and its new one (12 floats, rows of 3 and the position): b + (a - b) * t, at the thread's
// precision. The exe writes each element of b into its argument word t as it goes (the caller's stack): kept, the last one stays there.
struct MotionPose { u8 unknown00[0x84]; float pose[12]; };
AT(MotionPose, pose, 0x84);
template <class T> void blendPose(float* out, const float* a, const float* b, float t) {
    for (int i = 0; i < 12; ++i) out[i] = static_cast<float>(static_cast<T>(b[i]) + static_cast<T>(static_cast<T>(static_cast<T>(a[i]) - b[i]) * t));
}
void blendPoseRow(Cpu& c) {                                               // thiscall (out, t), ret 8; eax = out
    const u32 out = argument<u32>(c, 0);
    const float t = argument<float>(c, 1);
    const u8* body = self<u8>(c);
    const float* a = reinterpret_cast<const float*>(body + 8);
    const float* b = x32::gp<MotionPose>(*reinterpret_cast<const u32*>(body + 4))->pose;   // the body's motion: its pose of the last step
    float result[12], from[12];
    std::memcpy(from, b, sizeof from);                                    // out may be b
    if ((c.cw & 0x300) == 0) blendPose<float>(result, a, from, t); else blendPose<double>(result, a, from, t);
    std::memcpy(x32::gp(out), result, sizeof result);
    argument<float>(c, 1) = from[11];
    leave(c, 2, out);
}

// ---- the replaced functions
void refreshWorldRow(Cpu& c) {                                            // eax: the exe leaves its copy's result (the world matrix) when it made one
    Entity& entity = *self<Entity>(c);
    const bool made = !entity.worldIsFresh;
    refreshWorld(entity, c.cw);
    if (made) c.eax = addressOf(&entity.world);
    leave(c, 0);
}
void forgetWorldRow(Cpu& c) { forgetWorld(*self<Entity>(c)); leave(c, 0); }
void forgetChildrenWorldRow(Cpu& c) { forgetChildrenWorld(*self<Node>(c)); leave(c, 0); }
void refreshBoundsRow(Cpu& c) { refreshBounds(*self<SpatialNode>(c), c.cw); leave(c, 0); }
void refreshNodeRow(Cpu& c) { refreshNode(c, *self<SpatialNode>(c)); leave(c, 0); }

x32::Rep replaced[] = {
    {0x414DB0, "hot_pose", "refreshWorld", refreshWorldRow},
    {0x42ED50, "hot_pose", "forgetWorld", forgetWorldRow},
    {0xB6DA30, "hot_pose", "forgetChildrenWorld", forgetChildrenWorldRow},
    {0x98A750, "hot_pose", "refreshBounds", refreshBoundsRow},
    {0x98BC70, "hot_pose", "refreshNode", refreshNodeRow},
    {0xC43EA0, "hot_pose", "blendPose", blendPoseRow},
};
const bool registered = [] { for (x32::Rep& r : replaced) x32::rep_own(&r); return true; }();
}  // namespace
extern "C" int x64_keep_hot_pose() { return registered; }
extern "C" const x32::Fn k3a_00C43EA0 = blendPoseRow; extern "C" void k3_00C43EA0(x32::Cpu& c) { k3a_00C43EA0(c); }   // K3 direct target (batch 5: the row replace_install uses, was auto_* text)
extern "C" const x32::Fn k3a_00414DB0 = &::refreshWorldRow; extern "C" void k3_00414DB0(x32::Cpu& c) { k3a_00414DB0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_00B6DA30 = &::forgetChildrenWorldRow; extern "C" void k3_00B6DA30(x32::Cpu& c) { k3a_00B6DA30(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_0042ED50 = forgetWorldRow; extern "C" void k3_0042ED50(x32::Cpu& c) { k3a_0042ED50(c); }   // K3 direct target (17/12 lane B: the hot_* row wins at runtime since linuxlogic switched it on; was a k3_wrap entry = K3_BYPASS)
extern "C" const x32::Fn k3a_0098A750 = refreshBoundsRow; extern "C" void k3_0098A750(x32::Cpu& c) { k3a_0098A750(c); }   // K3 direct target (17/12 lane B: the hot_* row wins at runtime since linuxlogic switched it on; was a k3_wrap entry = K3_BYPASS)
