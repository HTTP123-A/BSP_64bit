#ifdef X64_PORT
#include "own/camera_input/lens.h"
#endif
#include "bind_geometry.h"
#include "../render_misc/render_fields.h"
#include <cstring>
#include <algorithm>
#include <cmath>
#include "../../shared/n3/n3_shadow_cascade.h"

namespace bindgeom {
template<class T = Word>
static T field(const unsigned char* object, Word offset) {
    T value;
    std::memcpy(&value, object + offset, sizeof(value));
    return value;
}
namespace math = n64::n3::shadow_cascade;
constexpr auto precision = math::Precision::PC24;
struct Matrix { float m[16]; };

static Matrix world(Host& host, unsigned char* node) {
    if (!(node[0x5c] & 2)) {
        Matrix local = field<Matrix>(node, 0xb0);
        if (Word parent = field(node, 0x30)) {
            Matrix p = world(host, host.resolve(parent));
            Matrix product{};
            for (int r = 0; r < 4; ++r)
                for (int c = 0; c < 3; ++c) {
                    float sum = local.m[4*r]*p.m[c] + local.m[4*r+1]*p.m[4+c]
                              + local.m[4*r+2]*p.m[8+c];
                    product.m[4*r+c] = r == 3 ? sum + p.m[12+c] : sum;
                }
            product.m[15] = 1;
            local = product;
        }
        std::memcpy(node + 0xf0, &local, sizeof(local));
        node[0x5c] |= 2;
    }
    return field<Matrix>(node, 0xf0);
}

static Matrix projection(unsigned char* view) {
    if (!(view[0x2f0] & 8)) {
        Matrix p{};
#ifdef X64_PORT
        const float nearZ = optics::camera(view).nearest, farZ = optics::camera(view).farthest;
#else
        const float nearZ = field<float>(view, 0x1d4), farZ = field<float>(view, 0x1d8);
#endif
#ifdef X64_PORT
        p.m[5] = 1 / math::exe::Tan(optics::camera(view).angle * 0.5f, precision);
#else
        p.m[5] = 1 / math::exe::Tan(field<float>(view, 0x1c4) * 0.5f, precision);
#endif
        p.m[0] = p.m[5] / field<float>(view, 0x1c8);
        p.m[10] = farZ / (farZ - nearZ);
        p.m[11] = 1;
        p.m[14] = -nearZ * p.m[10];
        std::memcpy(view + 0x1e0, &p, sizeof(p));
        std::memcpy(view + 0x2a0, &p, sizeof(p));
        view[0x2f0] |= 8;
    }
    return field<Matrix>(view, 0x2a0);
}

// 0xB632D0 uses partial row pivoting, followed by row elimination.
static Matrix inverse(Matrix a) {
    Matrix b{};
    for (int i=0; i<4; ++i) b.m[5*i]=1;
    for (int i=0; i<4; ++i) {
        int pivot=i;
        for (int r=i+1; r<4; ++r)
            if (std::fabs(a.m[4*r+i]) > std::fabs(a.m[4*pivot+i])) pivot=r;
        for (int c=0; c<4; ++c) {
            std::swap(a.m[4*i+c], a.m[4*pivot+c]);
            std::swap(b.m[4*i+c], b.m[4*pivot+c]);
        }
        const float scale = a.m[5*i];
        for (int c=0; c<4; ++c) {
            a.m[4*i+c] /= scale;
            b.m[4*i+c] /= scale;
        }
        for (int r=0; r<4; ++r) {
            const float factor = a.m[4*r+i];
            if (r==i || factor==0) continue;
            for (int c=0; c<4; ++c) {
                a.m[4*r+c] -= factor*a.m[4*i+c];
                b.m[4*r+c] -= factor*b.m[4*i+c];
            }
        }
    }
    return b;
}

static void enableClip(Host& host, Word renderer, unsigned char* view,
                       const unsigned char* material) {
    auto* scene = host.resolve(field(host.resolve(host.sceneManager()), 0x30));
    Matrix camera = world(host, host.resolve(field(scene, 0xc)));
    float distance = field<float>(material, 0x140 + 4 * field(view, 0x198));
    float plane[4]{}, point[3];
    for (int i=0; i<3; ++i) {
        plane[i] = -camera.m[8+i];
        point[i] = camera.m[12+i] + distance*camera.m[8+i];
    }
    plane[3] = -(point[1]*plane[1] + point[0]*plane[0] + point[2]*plane[2]);

    if (!(view[0x5c] & 8)) {
        Matrix w = world(host,view), v;
        math::exe::InvertAffine(v.m,w.m,precision);
        std::memcpy(view+0x60,&v,sizeof(v));
        view[0x5c] |= 8;
    }
    Matrix v = field<Matrix>(view,0x60), invView, product, transposed;
    math::exe::InvertAffine(invView.m,v.m,precision);
    Matrix invProj = inverse(projection(view));
    math::exe::Multiply(product.m,invProj.m,invView.m,precision);
    for (int r=0; r<4; ++r)
        for (int c=0; c<4; ++c) transposed.m[4*r+c]=product.m[4*c+r];
    float result[4];
    math::exe::Transform4(result,plane,transposed.m,precision);

    host.enablePlane(renderer, result);
}

// B44750's clip plane part: only when the effect changes (render64_scne_1412: also called alone by the frame packet, ApplyPassStateLinear)
void applyClip(Host& host, Word self, Word packet) {
    auto* command = host.resolve(packet);
    const Word material = field(host.resolve(self), 0x14);
    const Word renderer = host.renderer();
    if (material != host.lastMaterial()) {
        host.lastMaterial() = material;
        auto* data = host.resolve(material);
        const Word view = field(command, 0x10);
        float distance = 0;
        if (data[0x13c]) distance = field<float>(data, 0x140 + 4 * field(host.resolve(view), 0x198));
        if (distance > 0) {
            enableClip(host, renderer, host.resolve(view), data);
        } else {
            host.disablePlane(renderer);
        }
    }
}

// Streams, stream frequencies, layout and index buffer of bindGeometryAndDraw (render64_scne_1412: the frame packet binds dynamic and
// instanced meshes for real, their offsets change with every lock). 1 = B24010 makes no draw call: too few vertices in stream 0.
Word bindMesh(Host& host, Word packet) {
    auto* command = host.resolve(packet);
    auto* geometry = host.resolve(field(command, 4));
    for (int slot = 0; slot < field<std::int32_t>(geometry, 0x4c); ++slot) {
        const Word stream = field(geometry, 0x3c + slot * 4u);
        host.bindStream(host.renderer(), slot, stream);
        if (const Word n = BSP_DrawSection_GetInstanceCount(geometry)) {
            const Word flags = field(host.resolve(stream), 0x54);
            host.frequency(host.renderer(), slot, flags | (flags == 0x80000000u ? 1 : n));
        }
    }
    if (!BSP_DrawSection_GetInstanceCount(geometry)) {
        host.frequency(host.renderer(), 0, 1);
        host.frequency(host.renderer(), 1, 1);
    }
    host.bindLayout(host.renderer(), field(geometry, 0x50));
    const Word indices = field(host.resolve(field(command, 8)), 0x60), stream0 = field(geometry, 0x3c);
    host.bindIndices(host.renderer(), indices, BSP_LogicalVertexStream_GetBaseVertex(host.resolve(stream0)));
    return indices && BSP_DrawSection_IsIndexed(geometry) && field(host.resolve(stream0), 0x54) == 0x40000001u &&
           field(geometry, 0x10) > host.vertexCount(stream0);
}

void bindGeometryAndDraw(Host& host, Word self, Word packet, Word arg) {
    auto* command = host.resolve(packet);
    auto* geometry = host.resolve(field(command, 4));
    if (field(geometry, 0x4c) == 0 ||
        host.streamStatus(field(geometry, 0x3c)) == UINT32_MAX) return;

    const bool instanced = BSP_DrawSection_GetInstanceCount(geometry) != 0;
    for (int slot = 0; slot < field<std::int32_t>(geometry, 0x4c); ++slot) {
        const Word offset = 0x3c + slot * 4u;
        host.bindStream(host.renderer(), slot, field(geometry, offset));
        if (instanced) {
            const Word flags = field(host.resolve(field(geometry, offset)), 0x54);
            const Word count = flags == 0x80000000u ? 1 : BSP_DrawSection_GetInstanceCount(geometry);
            host.frequency(host.renderer(), slot, flags | count);
        }
    }
    if (!instanced) {
        host.frequency(host.renderer(), 0, 1);
        host.frequency(host.renderer(), 1, 1);
    }

    applyClip(host, self, packet);

    host.bindLayout(host.renderer(), field(host.resolve(field(command, 4)), 0x50));
    const Word indices = field(host.resolve(field(command, 8)), 0x60);
    const Word count = indices ? field(host.resolve(indices), 0x20) : 0;
    const auto* stream = host.resolve(field(geometry, 0x3c));
    const Word indexRenderer = host.renderer();
    host.bindIndices(indexRenderer, indices, BSP_LogicalVertexStream_GetBaseVertex(stream));
    const bool indexed = indices && BSP_DrawSection_IsIndexed(geometry);
    host.applyDraw(self, packet, arg, (indexRenderer & 0xffffff00u) | Word(indexed), indices, count, BSP_LogicalVertexStream_GetBaseVertex(stream));
}
}

