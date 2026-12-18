// dyn_cap.h - dinh dang file chup Dyn (dyncap.bin), dung chung hook 32-bit va thu vien x64 (B7, 08/12).
// Moi struct Legacy32_ la anh chup gia tri (khong con tro): "key" la so nhan dien (dia chi 32-bit cu, chi de so khop),
// phia 64-bit khong bao gio dereference no.
//
// File: Legacy32_DynCapFileHeader, roi day chunk {Legacy32_DynCapChunk, bytes}:
//   DC_FRAME   : Legacy32_DynCapWorld, n_body * Legacy32_DynCapBody, n_shape * Legacy32_DynCapShape,
//                n_manifold * Legacy32_DynCapManifold
//   DC_HULL    : Legacy32_DynCapHull, n_vert * float[4]            (mot lan cho moi mesh key)
//   DC_TERRAIN : Legacy32_DynCapTerrain, rows*cols*elem_bytes       (mot lan cho moi mau dia hinh)
// Phase cua frame: 0 = truoc pha va cham (0xC5BB66, sau pha van toc), 1 = sau narrowphase (0xC5BBBE, truoc
// CreateGroups), 2 = sau solver (0xC5C491, truoc UpdatePosition). Ba frame cung substep co cung `step`.
#pragma once
#include <cstddef>
#include <cstdint>

#pragma pack(push, 4)
enum : uint32_t {
    DYNCAP_MAGIC = 0x50414344u,   // "DCAP"
    DYNCAP_VERSION = 1,
    DC_FRAME = 1, DC_HULL = 2, DC_TERRAIN = 3,
    DC_PHASE_PRE = 0, DC_PHASE_NARROW = 1, DC_PHASE_SOLVED = 2,
    DC_KIND_SPHERE = 0, DC_KIND_BOX = 1, DC_KIND_CONVEX = 4, DC_KIND_TERRAIN = 5,
    DC_WPAD_FAST = 1,             // World.pad bit 0 (chi trong ring STEP_IN, hook dyncap ghi 0): worker dung dynf (fast\dyn_fast.h)
};

struct Legacy32_DynCapFileHeader {
    uint32_t magic, version;
    uint32_t sizeof_body, sizeof_shape, sizeof_manifold;   // tu kiem phia doc
    uint32_t reserved[3];
};
static_assert(offsetof(Legacy32_DynCapFileHeader, magic) == 0, "Legacy32_DynCapFileHeader.magic");
static_assert(offsetof(Legacy32_DynCapFileHeader, version) == 4, "Legacy32_DynCapFileHeader.version");
static_assert(offsetof(Legacy32_DynCapFileHeader, sizeof_body) == 8, "Legacy32_DynCapFileHeader.sizeof_body");
static_assert(offsetof(Legacy32_DynCapFileHeader, sizeof_shape) == 12, "Legacy32_DynCapFileHeader.sizeof_shape");
static_assert(offsetof(Legacy32_DynCapFileHeader, sizeof_manifold) == 16, "Legacy32_DynCapFileHeader.sizeof_manifold");
static_assert(offsetof(Legacy32_DynCapFileHeader, reserved) == 20, "Legacy32_DynCapFileHeader.reserved");

struct Legacy32_DynCapChunk { uint32_t type, bytes; };     // bytes = do dai phan sau header chunk
static_assert(offsetof(Legacy32_DynCapChunk, type) == 0, "Legacy32_DynCapChunk.type");
static_assert(offsetof(Legacy32_DynCapChunk, bytes) == 4, "Legacy32_DynCapChunk.bytes");

struct Legacy32_DynCapWorld {
    uint32_t step;              // dem substep cua hook (tang o phase 0)
    uint32_t phase;
    uint32_t sim_count;         // world+2Ch (dem Simulate, cung la stamp danh so solver)
    float dt;                   // dt substep
    float gravity[3];           // world+04h
    int32_t mode;               // world+10h (0 = LCPSolverTask)
    float w14, bias_frac, w1C, warm, max_depth;   // world+14h, +18h, +1Ch, +20h, +28h
    int32_t iterations;         // world+38h
    uint32_t n_body, n_shape, n_manifold;
    uint16_t x87_cw;            // control word luc chup (main thread PC24 = 0x007F)
    uint16_t pad;               // bit 0 = DC_WPAD_FAST (adapter [dyn64] fast=1); file dyncap: 0
    uint32_t mxcsr;
};
static_assert(offsetof(Legacy32_DynCapWorld, step) == 0, "Legacy32_DynCapWorld.step");
static_assert(offsetof(Legacy32_DynCapWorld, phase) == 4, "Legacy32_DynCapWorld.phase");
static_assert(offsetof(Legacy32_DynCapWorld, sim_count) == 8, "Legacy32_DynCapWorld.sim_count");
static_assert(offsetof(Legacy32_DynCapWorld, dt) == 12, "Legacy32_DynCapWorld.dt");
static_assert(offsetof(Legacy32_DynCapWorld, gravity) == 16, "Legacy32_DynCapWorld.gravity");
static_assert(offsetof(Legacy32_DynCapWorld, mode) == 28, "Legacy32_DynCapWorld.mode");
static_assert(offsetof(Legacy32_DynCapWorld, w14) == 32, "Legacy32_DynCapWorld.w14");
static_assert(offsetof(Legacy32_DynCapWorld, bias_frac) == 36, "Legacy32_DynCapWorld.bias_frac");
static_assert(offsetof(Legacy32_DynCapWorld, w1C) == 40, "Legacy32_DynCapWorld.w1C");
static_assert(offsetof(Legacy32_DynCapWorld, warm) == 44, "Legacy32_DynCapWorld.warm");
static_assert(offsetof(Legacy32_DynCapWorld, max_depth) == 48, "Legacy32_DynCapWorld.max_depth");
static_assert(offsetof(Legacy32_DynCapWorld, iterations) == 52, "Legacy32_DynCapWorld.iterations");
static_assert(offsetof(Legacy32_DynCapWorld, n_body) == 56, "Legacy32_DynCapWorld.n_body");
static_assert(offsetof(Legacy32_DynCapWorld, n_shape) == 60, "Legacy32_DynCapWorld.n_shape");
static_assert(offsetof(Legacy32_DynCapWorld, n_manifold) == 64, "Legacy32_DynCapWorld.n_manifold");
static_assert(offsetof(Legacy32_DynCapWorld, x87_cw) == 68, "Legacy32_DynCapWorld.x87_cw");
static_assert(offsetof(Legacy32_DynCapWorld, pad) == 70, "Legacy32_DynCapWorld.pad");
static_assert(offsetof(Legacy32_DynCapWorld, mxcsr) == 72, "Legacy32_DynCapWorld.mxcsr");

struct Legacy32_DynCapBody {
    uint32_t key;               // dia chi body cu (nhan dien)
    uint32_t flags;             // B+50h: bit0 static, bit1 ngu, bit2 khong trong luc, bit3 co proxy, bit4 bo tich phan
    float xf[12];               // B+08h: 3 hang + tinh tien (p' = px*r0 + py*r1 + pz*r2 + t)
    float box[6];               // B+38h/B+44h: hop bao local
    float proxy[6];             // [B+60h]+04h/+10h: AABB the gioi cua proxy SAP (0 neu khong co)
    float v[3], w[3];           // M+00h, M+0Ch
    float max_v, max_w;         // M+18h, M+1Ch
    float pv[3], pw[3];         // M+20h, M+2Ch (van toc gia cua bias)
    float force[3], torque[3];  // M+38h, M+44h
    float inv_mass;             // M+50h
    float inv_i_local[3];       // M+54h..5Ch
    float inv_i_world[9];       // M+60h..80h
    float lin_damp, ang_damp;   // M+B8h, M+BCh
    uint8_t confine;            // M+B4h
    uint8_t has_cb;             // B+68h != 0
    uint16_t n_shape;
    uint32_t cb_mask;           // [B+68h]+4h (mat na nhom listener), 0 neu khong co
    uint32_t first_shape;       // chi so shape dau trong frame
};
static_assert(offsetof(Legacy32_DynCapBody, key) == 0, "Legacy32_DynCapBody.key");
static_assert(offsetof(Legacy32_DynCapBody, flags) == 4, "Legacy32_DynCapBody.flags");
static_assert(offsetof(Legacy32_DynCapBody, xf) == 8, "Legacy32_DynCapBody.xf");
static_assert(offsetof(Legacy32_DynCapBody, box) == 56, "Legacy32_DynCapBody.box");
static_assert(offsetof(Legacy32_DynCapBody, proxy) == 80, "Legacy32_DynCapBody.proxy");
static_assert(offsetof(Legacy32_DynCapBody, v) == 104, "Legacy32_DynCapBody.v");
static_assert(offsetof(Legacy32_DynCapBody, w) == 116, "Legacy32_DynCapBody.w");
static_assert(offsetof(Legacy32_DynCapBody, max_v) == 128, "Legacy32_DynCapBody.max_v");
static_assert(offsetof(Legacy32_DynCapBody, max_w) == 132, "Legacy32_DynCapBody.max_w");
static_assert(offsetof(Legacy32_DynCapBody, pv) == 136, "Legacy32_DynCapBody.pv");
static_assert(offsetof(Legacy32_DynCapBody, pw) == 148, "Legacy32_DynCapBody.pw");
static_assert(offsetof(Legacy32_DynCapBody, force) == 160, "Legacy32_DynCapBody.force");
static_assert(offsetof(Legacy32_DynCapBody, torque) == 172, "Legacy32_DynCapBody.torque");
static_assert(offsetof(Legacy32_DynCapBody, inv_mass) == 184, "Legacy32_DynCapBody.inv_mass");
static_assert(offsetof(Legacy32_DynCapBody, inv_i_local) == 188, "Legacy32_DynCapBody.inv_i_local");
static_assert(offsetof(Legacy32_DynCapBody, inv_i_world) == 200, "Legacy32_DynCapBody.inv_i_world");
static_assert(offsetof(Legacy32_DynCapBody, lin_damp) == 236, "Legacy32_DynCapBody.lin_damp");
static_assert(offsetof(Legacy32_DynCapBody, ang_damp) == 240, "Legacy32_DynCapBody.ang_damp");
static_assert(offsetof(Legacy32_DynCapBody, confine) == 244, "Legacy32_DynCapBody.confine");
static_assert(offsetof(Legacy32_DynCapBody, has_cb) == 245, "Legacy32_DynCapBody.has_cb");
static_assert(offsetof(Legacy32_DynCapBody, n_shape) == 246, "Legacy32_DynCapBody.n_shape");
static_assert(offsetof(Legacy32_DynCapBody, cb_mask) == 248, "Legacy32_DynCapBody.cb_mask");
static_assert(offsetof(Legacy32_DynCapBody, first_shape) == 252, "Legacy32_DynCapBody.first_shape");

struct Legacy32_DynCapShape {
    uint32_t body_key;
    uint32_t kind;              // shape+08h: 0 cau, 1 hop, 4 convex mesh, 5 dia hinh
    float restitution, friction;   // shape+24h, +28h
    uint32_t group, mask;       // shape+2Ch, +30h
    float xf[12];               // shape+34h: bien doi local trong body
    float p[8];                 // cau: r; hop: hx hy hz; dia hinh: cols rows sx sz mult bias mode (shape+214..22C)
    uint32_t data_key;          // mesh +210h (convex) / mau (dia hinh); 0 neu khong co
};
static_assert(offsetof(Legacy32_DynCapShape, body_key) == 0, "Legacy32_DynCapShape.body_key");
static_assert(offsetof(Legacy32_DynCapShape, kind) == 4, "Legacy32_DynCapShape.kind");
static_assert(offsetof(Legacy32_DynCapShape, restitution) == 8, "Legacy32_DynCapShape.restitution");
static_assert(offsetof(Legacy32_DynCapShape, friction) == 12, "Legacy32_DynCapShape.friction");
static_assert(offsetof(Legacy32_DynCapShape, group) == 16, "Legacy32_DynCapShape.group");
static_assert(offsetof(Legacy32_DynCapShape, mask) == 20, "Legacy32_DynCapShape.mask");
static_assert(offsetof(Legacy32_DynCapShape, xf) == 24, "Legacy32_DynCapShape.xf");
static_assert(offsetof(Legacy32_DynCapShape, p) == 72, "Legacy32_DynCapShape.p");
static_assert(offsetof(Legacy32_DynCapShape, data_key) == 104, "Legacy32_DynCapShape.data_key");

struct Legacy32_DynCapPoint {   // dung 30h byte cua diem tiep xuc
    float n[3];                 // +00h phap tuyen
    float la[3];                // +0Ch diem local tren A
    float lb[3];                // +18h diem local tren B
    float impulse;              // +24h xung luc phap tuyen tich luy
    float bias_impulse;         // +28h xung luc bias tich luy
    float depth;                // +2Ch do lun n.(wA - wB)
};
static_assert(offsetof(Legacy32_DynCapPoint, n) == 0, "Legacy32_DynCapPoint.n");
static_assert(offsetof(Legacy32_DynCapPoint, la) == 12, "Legacy32_DynCapPoint.la");
static_assert(offsetof(Legacy32_DynCapPoint, lb) == 24, "Legacy32_DynCapPoint.lb");
static_assert(offsetof(Legacy32_DynCapPoint, impulse) == 36, "Legacy32_DynCapPoint.impulse");
static_assert(offsetof(Legacy32_DynCapPoint, bias_impulse) == 40, "Legacy32_DynCapPoint.bias_impulse");
static_assert(offsetof(Legacy32_DynCapPoint, depth) == 44, "Legacy32_DynCapPoint.depth");

struct Legacy32_DynCapManifold {
    uint32_t a_key, b_key;      // +0CCh, +0D0h
    float friction, restitution;   // +00h, +04h
    int32_t count;              // +0C8h
    int16_t mark;               // +0D4h
    uint16_t pad;
    Legacy32_DynCapPoint pt[4];
};
static_assert(offsetof(Legacy32_DynCapManifold, a_key) == 0, "Legacy32_DynCapManifold.a_key");
static_assert(offsetof(Legacy32_DynCapManifold, b_key) == 4, "Legacy32_DynCapManifold.b_key");
static_assert(offsetof(Legacy32_DynCapManifold, friction) == 8, "Legacy32_DynCapManifold.friction");
static_assert(offsetof(Legacy32_DynCapManifold, restitution) == 12, "Legacy32_DynCapManifold.restitution");
static_assert(offsetof(Legacy32_DynCapManifold, count) == 16, "Legacy32_DynCapManifold.count");
static_assert(offsetof(Legacy32_DynCapManifold, mark) == 20, "Legacy32_DynCapManifold.mark");
static_assert(offsetof(Legacy32_DynCapManifold, pad) == 22, "Legacy32_DynCapManifold.pad");
static_assert(offsetof(Legacy32_DynCapManifold, pt) == 24, "Legacy32_DynCapManifold.pt");

struct Legacy32_DynCapHull {
    uint32_t key;
    uint32_t n_vert;            // mesh+04h; dinh 16 byte (x y z w)
    float box[6];               // mesh+18h..+2Ch
};
static_assert(offsetof(Legacy32_DynCapHull, key) == 0, "Legacy32_DynCapHull.key");
static_assert(offsetof(Legacy32_DynCapHull, n_vert) == 4, "Legacy32_DynCapHull.n_vert");
static_assert(offsetof(Legacy32_DynCapHull, box) == 8, "Legacy32_DynCapHull.box");

struct Legacy32_DynCapTerrain {
    uint32_t key;
    uint32_t cols, rows;        // shape+214h / +218h
    uint32_t mode;              // shape+22Ch: 0 float, 1 uint16
    uint32_t elem_bytes;        // 4 hoac 2
    uint32_t dump_cols, dump_rows;   // so mau thuc da chep (cols+1, rows+1 neu doc duoc phan dem)
};
static_assert(offsetof(Legacy32_DynCapTerrain, key) == 0, "Legacy32_DynCapTerrain.key");
static_assert(offsetof(Legacy32_DynCapTerrain, cols) == 4, "Legacy32_DynCapTerrain.cols");
static_assert(offsetof(Legacy32_DynCapTerrain, rows) == 8, "Legacy32_DynCapTerrain.rows");
static_assert(offsetof(Legacy32_DynCapTerrain, mode) == 12, "Legacy32_DynCapTerrain.mode");
static_assert(offsetof(Legacy32_DynCapTerrain, elem_bytes) == 16, "Legacy32_DynCapTerrain.elem_bytes");
static_assert(offsetof(Legacy32_DynCapTerrain, dump_cols) == 20, "Legacy32_DynCapTerrain.dump_cols");
static_assert(offsetof(Legacy32_DynCapTerrain, dump_rows) == 24, "Legacy32_DynCapTerrain.dump_rows");
#pragma pack(pop)

static_assert(sizeof(Legacy32_DynCapFileHeader) == 32, "header");
static_assert(sizeof(Legacy32_DynCapChunk) == 8, "chunk");
static_assert(sizeof(Legacy32_DynCapWorld) == 76, "world");
static_assert(sizeof(Legacy32_DynCapBody) == 256, "body");
static_assert(sizeof(Legacy32_DynCapShape) == 108, "shape");
static_assert(sizeof(Legacy32_DynCapPoint) == 48, "point = 30h");
static_assert(sizeof(Legacy32_DynCapManifold) == 216, "manifold");
static_assert(sizeof(Legacy32_DynCapHull) == 32, "hull");
static_assert(sizeof(Legacy32_DynCapTerrain) == 28, "terrain");
